// Värdtest av core.h: simulerar segling med kända givarfel och kontrollerar förslagen.
// Bygg: g++ -std=c++11 -O1 -I../src -I<ArduinoJson>/src sim.cpp -o sim && ./sim
#include <stdio.h>
#include "core.h"
using namespace core;

Cal cal; Live L; Analysis A;
uint32_t now = 1000;
double TWD0 = 200, TWS0 = 12, VAR = 6, OSC = 0;
bool RSW = false; double RSW_TWS_UP = 1.08, RSW_TWA_UP = -2;   // simulerad RSW med egna fel på kryss
double rnd01() { return rand() / (double)RAND_MAX; }

// Båtens "sanna" fart ur TWA/TWS
double boatSpeed(double twa, double tws) { double a = fabs(twa); return fmin(7.5, tws * 0.55) * sin(d2r(fmin(a, 110))) * (a < 35 ? a / 35 : 1) * (a > 150 ? 0.85 : 1); }

// Givarfel
double awsErr(double awaAbs) { return awaAbs < 45 ? 1.10 : (awaAbs < 90 ? 1.10 - 0.10 * (awaAbs - 45) / 45 : 1.0); }
double awaErr = -3;              // |AWA| visas 3° för smalt på kryss
// Fel som beror på vindstyrkan (för testet av det avancerade läget): större i lätt vind
bool TWSDEP = false;
double awsUpErr() { return TWSDEP ? 1.18 - 0.008 * TWS0 : 1.10; }     // 6 kn: 1.13, 17 kn: 1.04
double awaErrNow() { return TWSDEP ? -(6 - 0.25 * TWS0) : awaErr; }    // 6 kn: −4.5°, 17 kn: −1.75°
double logFactor(double heel) { return 1.03 * (1 + 0.004 * heel); }   // babord (−) läser lägre
double compassErr(double h) { return 4 * sin(d2r(h)); }

void tick(double hdgTrueSteer, double twdNow, double heelDeg, double sogOverride = -1) {
  // sann vind relativt båten
  double twa = wrap180(twdNow - hdgTrueSteer);
  double stw = sogOverride >= 0 ? sogOverride : boatSpeed(twa, TWS0) * (0.97 + 0.06 * rnd01());
  // skenbar vind
  double x = TWS0 * cos(d2r(twa)) + stw, y = TWS0 * sin(d2r(twa));
  double aws = sqrt(x * x + y * y), awa = r2d(atan2(y, x));
  // mätta värden
  double ae = awaErrNow(), ue = awsUpErr(), aa = fabs(awa);
  double mAwa = sgn(awa) * fmax(0, aa + (aa < 60 ? ae : ae * fmax(0, (90 - aa) / 30)));
  double mAws = aws * (aa < 45 ? ue : (aa < 90 ? ue - (ue - 1) * (aa - 45) / 45 : 1.0)) + (rnd01() - 0.5) * 0.3;
  double magHdg = wrap360(hdgTrueSteer - VAR);
  double mHdg = wrap360(magHdg + compassErr(magHdg));
  double mStw = stw * logFactor(heelDeg);
  // in i kalibratorn som main.cpp gör
  double cAwa, cAws; calWind(cal, mAwa, mAws, cAwa, cAws, A.twOk ? A.twsS : NAN);
  L.awa.set(wrap180(mAwa), cAwa, 10, now); L.aws.set(mAws, cAws, 10, now);
  L.heel.set(heelDeg, heelDeg, 20, now);
  L.stwPre = mStw * cal.stwFactor; L.stw.set(mStw, calStw(cal, mStw, heelDeg, true), 20, now);
  L.hdg.set(mHdg, calHdg(cal, mHdg), 30, now);
  L.sog.set(stw, stw, 40, now); L.cog.set(wrap360(hdgTrueSteer), wrap360(hdgTrueSteer), 40, now);
  L.varBus = VAR; L.varT = now;
  if (RSW) {   // RSW skickar sann vind (vattenreferens) med egna fel på kryss
    bool up = fabs(twa) < 70;
    double rt = TWS0 * (up ? RSW_TWS_UP : 1.0), ra = sgn(twa) * (fabs(twa) + (up ? RSW_TWA_UP : 0));
    L.rTws.set(rt, rt, 50, now); L.rTwa.set(ra, ra, 50, now);
  }
  update10Hz(A, cal, L, now);
  if ((now / 100) % 10 == 0) update1Hz(A, cal, L, now);
  now += 100;
}

// Segla en sträcka med given TWA (signerad) i sek sekunder, med mjuk sväng in
void leg(double twa, int sec, double heelMag) {
  for (int i = 0; i < sec * 10; i++) {
    double twd = TWD0 + OSC * sin(now / 300000.0 * 2 * M_PI);       // ev. pendlande vind
    double hdg = wrap360(twd - twa + (rnd01() - 0.5) * 3);
    double heel = (fabs(twa) < 80 ? heelMag : heelMag * 0.3) * (twa > 0 ? -1 : 1);   // vind från styrbord → kränger åt babord (−)
    tick(hdg, twd, heel + (rnd01() - 0.5) * 2);
  }
}
void turn(double fromTwa, double toTwa, int sec) {
  for (int i = 0; i < sec * 10; i++) {
    double f = (i + 1) / (sec * 10.0), twa = fromTwa + (toTwa - fromTwa) * f;
    double twd = TWD0 + OSC * sin(now / 300000.0 * 2 * M_PI);
    tick(wrap360(twd - twa), twd, 0);
  }
}

int fails = 0;
void check(const char *what, bool ok, double v) { printf("%-46s %8.3f  %s\n", what, v, ok ? "OK" : "FEL"); if (!ok) fails++; }

int main() {
  srand(1); A.init(now, 3600);
  // Steg 1: kompassvarv – motora runt i 2,5 kn
  A.swingOn = true; A.swingUntil = now + 600000;
  for (int i = 0; i < 3600; i++) { double h = wrap360(i * 0.5); tick(h, TWD0, 0, 2.5); }
  int ns = applySwing(cal, A);
  check("Kompassvarv: sektorer tillämpade", ns == 8, ns);
  double worst = 0; for (int h = 0; h < 360; h += 15) { double mag = wrap360(h - VAR); double meas = wrap360(mag + compassErr(mag)); worst = fmax(worst, fabs(wrap180(calHdg(cal, meas) - mag))); }
  check("Kvarvarande kompassfel max (grader) < 1.5", worst < 1.5, worst);
  A.resetSession(now);
  // Steg 2: loggfaktor mot SOG (antas gjord) + krängning
  cal.stwFactor = 1 / 1.03;
  for (int r = 0; r < 2; r++) { leg(42, 150, 18); turn(42, -42, 8); leg(-42, 150, 18); turn(-42, 42, 8); }
  leg(90, 120, 3); leg(-90, 120, 3);
  double hf0[HEEL_N]; bool has0[HEEL_N];
  check("Krängning: bins med data", suggestHeel(A, hf0, has0) >= 3, suggestHeel(A, hf0, has0));
  check("Krängning −20°: faktor > 1 (läser lågt)", hf0[2] > 1.02, hf0[2]);
  check("Krängning +20°: faktor < 1 (läser högt)", hf0[10] < 0.98, hf0[10]);
  applyHeel(cal, A); A.resetBins(); A.resetSession(now);
  // 1) Kryss och läns, flera slag och gippar
  for (int r = 0; r < 4; r++) { leg(42, 150, 18); turn(42, -42, 8); leg(-42, 150, 18); turn(-42, 42, 8); }
  for (int r = 0; r < 2; r++) { leg(150, 150, 5); turn(150, -150, 8); leg(-150, 150, 5); turn(-150, 150, 8); }

  double at, f = suggestAws(A, at);
  check("AWS-förslag på kryss (fel 1.10 → ~0.91)", f > 0.86 && f < 0.95, f);
  double err, jump, dA = suggestTwa(A, err, jump);
  check("TWD-hopp mellan bogar (grader)", fabs(jump) > 2, jump);
  check("TWA-förslag ska öka |AWA| (förv. ~+3)", dA > 2 && dA < 4.5, dA);
  check("Manövrar hittade", A.manN >= 8, A.manN);
  if (A.manN) { check("Senaste manöver, vinkel", true, A.man[0].angle); }
  int tk = 0; double tang = 0; for (int i = 0; i < A.manN; i++) if (!A.man[i].gybe) { tk++; tang += A.man[i].angle; }
  check("Medel slagvinkel (förv. 75–95)", tk && tang / tk > 75 && tang / tk < 95, tk ? tang / tk : 0);
  check("Polarceller ifyllda", A.polarCells >= 3, A.polarCells);
  check("Logg: poster", A.logN > 1000, A.logN);
  printf("  slag: %d  gippar: %d  distans genom vatten %.2f nm  max TWS %.1f\n", A.tacks, A.gybes, A.distW, A.maxTws);

  // 2) Tillämpa och segla igen – skillnaden kryss/läns ska krympa
  double u0 = A.all.bins[0].twsCal / A.all.bins[0].n, d0 = A.all.bins[2].twsCal / A.all.bins[2].n;
  for (int it = 0; it < 2; it++) {      // två varv: tillämpa, segla igen
    applyAws(cal, A); applyTwa(cal, A);
    for (int r = 0; r < 3; r++) { leg(42, 150, 18); turn(42, -42, 8); leg(-42, 150, 18); turn(-42, 42, 8); }
    for (int r = 0; r < 2; r++) { leg(150, 150, 5); turn(150, -150, 8); leg(-150, 150, 5); turn(-150, 150, 8); }
  }
  double u1 = A.all.bins[0].twsCal / A.all.bins[0].n, d1 = A.all.bins[2].twsCal / A.all.bins[2].n;
  check("TWS kryss/läns före (%)", true, 100 * (u0 / d0 - 1));
  check("TWS kryss/läns efter (%), ska vara < 3", fabs(100 * (u1 / d1 - 1)) < 3, 100 * (u1 / d1 - 1));
  dA = suggestTwa(A, err, jump);
  check("TWD-hopp efter korrigering (< 1.5)", fabs(jump) < 1.5, jump);


  // Vindskift: 10 min stadigt, sedan vrider vinden 10° medurs på styrbords bog (= lyft)
  for (int i = 0; i < 6; i++) leg(42, 100, 18);
  TWD0 += 10; leg(42, 60, 18);
  check("Vindskift: skift (förv. ~+10)", A.shift > 6 && A.shift < 12, A.shift);
  check("Vindskift: lyft på styrbord (förv. +)", A.lift > 6, A.lift);
  // RSW-test: RSW visar +8 % TWS och 2° för smal TWA på kryss
  RSW = true; A.resetBins();
  for (int r = 0; r < 3; r++) { leg(42, 150, 18); turn(42, -42, 8); leg(-42, 150, 18); turn(-42, 42, 8); }
  for (int r = 0; r < 2; r++) { leg(150, 150, 5); turn(150, -150, 8); leg(-150, 150, 5); turn(-150, 150, 8); }
  {
    JsonDocument dj; JsonObject o = dj.to<JsonObject>(); buildStats(o, cal, A, now);
    double td = o["rsw"]["tdPct"] | 0.0, jp = o["rsw"]["jump"] | 0.0, cp = o["calPct"] | 99.0;
    check("RSW kryss/läns (förv. ~+8 %)", td > 6 && td < 10, td);
    check("RSW TWD-hopp (förv. ~+4°, för smal TWA)", jp > 2.5 && jp < 5.5, jp);
    check("Kalibratorn kryss/läns samtidigt (< 3 %)", fabs(cp) < 3, cp);
  }
  // 5) Avancerat läge: vindtabeller per vindstyrka. Felen beror på vindstyrkan, så en tabell för
  //    alla vindstyrkor kan inte bli rätt överallt. Kalibrera varje vindstyrka för sig och kontrollera.
  {
    RSW = false; TWSDEP = true; OSC = 0;
    auto session = [](int up, int dn) {
      for (int r = 0; r < up; r++) { leg(42, 150, 18); turn(42, -42, 8); leg(-42, 150, 18); turn(-42, 42, 8); }
      for (int r = 0; r < dn; r++) { leg(150, 150, 5); turn(150, -150, 8); leg(-150, 150, 5); turn(-150, 150, 8); }
    };
    auto pct = [](const WindStat &w) { return 100 * ((w.bins[0].twsCal / w.bins[0].n) / (w.bins[2].twsCal / w.bins[2].n) - 1); };
    const double TW[3] = {6, 11, 17};
    // a) Vanlig tabell, kalibrerad i medelvind: hur fel blir lätt och hård vind?
    Cal base = cal; for (int i = 0; i < 7; i++) { cal.awaCorr[i] = 0; cal.aws[i] = 1; }
    cal.twsBands = false; TWS0 = 11; A.resetBins();
    for (int it = 0; it < 2; it++) { session(3, 2); applyAws(cal, A); applyTwa(cal, A); }
    double single[3];
    for (int b = 0; b < 3; b++) { TWS0 = TW[b]; A.resetBins(); session(2, 2); single[b] = pct(A.all); }
    printf("  en tabell: kryss/läns %+.1f %% (6 kn)  %+.1f %% (11 kn)  %+.1f %% (17 kn)\n", single[0], single[1], single[2]);
    check("En tabell: fel i lätt vind kvar (> 2 %)", fabs(single[0]) > 2, single[0]);
    // b) Avancerat läge: börja från den vanliga tabellen och kalibrera varje vindstyrka
    bandsFromSingle(cal); cal.twsBands = true;
    for (int b = 0; b < 3; b++) {
      TWS0 = TW[b]; A.resetBins();
      for (int it = 0; it < 2; it++) {
        session(3, 2);
        bool okA = applyAws(cal, A, b), okT = applyTwa(cal, A, b);
        if (it == 0) { check(b == 0 ? "Vindstyrka lätt: förslag finns" : b == 1 ? "Vindstyrka medel: förslag finns" : "Vindstyrka hård: förslag finns", okA && okT, b); }
      }
    }
    for (int b = 0; b < 3; b++) {
      TWS0 = TW[b]; A.resetBins(); session(2, 2);
      double p = pct(A.band[b]), e = 0, j = 0, dA = suggestTwa(A.band[b], e, j);
      char t1[64], t2[64];
      snprintf(t1, sizeof(t1), "Per vindstyrka %2.0f kn: kryss/läns (%%) < 3", TW[b]);
      snprintf(t2, sizeof(t2), "Per vindstyrka %2.0f kn: TWD-hopp (°) < 1.5", TW[b]);
      check(t1, fabs(p) < 3, p);
      check(t2, !isnan(dA) && fabs(j) < 1.5, j);
    }
    // c) Mellan mittpunkterna vägs tabellerna ihop: 8.5 kn ska inte vara sämre än ändpunkterna i grova drag
    TWS0 = 8.5; A.resetBins(); session(2, 2);
    check("Mellan lätt och medel (8.5 kn): kryss/läns (%) < 4", fabs(pct(A.all)) < 4, pct(A.all));
    // d) JSON för det avancerade läget
    JsonDocument dj; JsonObject o = dj.to<JsonObject>(); buildStats(o, cal, A, now);
    check("Stats: tre vindstyrkor i JSON", o["bands"].size() == 3, o["bands"].size());
    cal = base; TWSDEP = false; TWS0 = 12; A.resetBins();
  }
  // 4) JSON byggs
  JsonDocument d1j, d2j, d3j; JsonObject o1 = d1j.to<JsonObject>(), o2 = d2j.to<JsonObject>(), o3 = d3j.to<JsonObject>();
  leg(42, 30, 18);
  buildLive(o1, cal, L, A, now); buildStats(o2, cal, A, now); buildPolar(o3, A);
  std::string s1, s2, s3; serializeJson(d1j, s1); serializeJson(d2j, s2); serializeJson(d3j, s3);
  check("JSON live (byte)", s1.size() > 200 && s1.size() < 3000, s1.size());
  check("JSON stats (byte)", s2.size() > 200 && s2.size() < 12000, s2.size());
  FILE *fp = fopen("live.json", "w"); fputs(s1.c_str(), fp); fclose(fp);
  fp = fopen("stats.json", "w"); fputs(s2.c_str(), fp); fclose(fp);
  fp = fopen("polar.json", "w"); fputs(s3.c_str(), fp); fclose(fp);
  printf("\n%s (%d fel)\n", fails ? "INTE GODKÄNT" : "ALLT GODKÄNT", fails);
  return fails ? 1 : 0;
}
