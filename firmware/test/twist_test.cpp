// Test av masttvist: rättning per bog som växer med AWS², vindriktning för motor som facit, och vad hoppet följer.
// Bygg: g++ -std=c++17 -I src -I <ArduinoJson>/src test/twist_test.cpp -o tt && ./tt
#include <stdio.h>
#include "core.h"
using namespace core;

Cal cal; Live L; Analysis A; uint32_t now = 1000;
double KP = 0, KS = 0, LEE = 0, CONST = 0, TWD0 = 220, DRIFT = 0, OSC = 0.7, PH = 0; uint32_t tD = 0;   // sant fel: |AWA| läses K·last för brett
double rnd01() { return rand() / (double)RAND_MAX; }
int fails = 0;
void check(const char *n, double v, bool ok) { printf("%-58s %8.2f  %s\n", n, v, ok ? "OK" : "FEL"); if (!ok) fails++; }
double twdTrue() { return wrap360(TWD0 + DRIFT * (now - tD) / 3600000.0); }

void tick(double hdg, double tws, double stw, double heelMag) {
  double twd = twdTrue() + OSC * (0.6 * sin(now / 71000.0 + PH) + 0.4 * sin(now / 29000.0 + 2 * PH)), twaB = wrap180(twd - hdg);   // 4° pendling
  double lam = -sgn(twaB) * (stw > 1.5 ? LEE * heelMag / (stw * stw) : 0), twaC = wrap180(twaB - lam);
  double x = tws * cos(d2r(twaC)) + stw, y = tws * sin(d2r(twaC)), aws = sqrt(x * x + y * y), awa = wrap180(r2d(atan2(y, x)) + lam);
  double load = heelMag > 1 ? twistLoad(fabs(awa), aws) : 0;
  double m = awa + sgn(awa) * ((awa > 0 ? KS : KP) * load + (heelMag > 1 ? CONST : 0)) + (rnd01() - 0.5) * 3, ca, cs;
  calWind(cal, m, aws, ca, cs, A.twOk ? A.twsS : NAN);
  L.awa.set(m, ca, 1, now); L.aws.set(aws, cs, 1, now); double h = heelMag * (twaB > 0 ? -1 : 1); L.heel.set(h, h, 2, now);
  L.stw.set(stw, stw, 2, now); L.hdg.set(hdg, hdg, 3, now); L.varBus = 0; L.varT = now; L.sog.set(stw, stw, 4, now); L.cog.set(hdg, hdg, 4, now);
  update10Hz(A, cal, L, now); if ((now / 100) % 10 == 0) update1Hz(A, cal, L, now); now += 100;
}
void leg(double twa, int sec, double tws) { double h0 = wrap360(twdTrue() - twa);
  for (int i = 0; i < sec * 10; i++) tick(wrap360(h0 + 2 * sin(now / 1900.0)), tws, fmin(7, 3.5 + tws * .22), fmin(26, tws * 1.7)); }
void beat(int r, double lo, double hi) { for (int i = 0; i < r; i++) { double w = r > 1 ? lo + (hi - lo) * i / (r - 1) : lo; leg(42, 150, w); leg(-42, 150, w); } }
void motor() { twistRefStart(A, now); for (int i = 0; i < 3000 && A.twist.refRun; i++) tick(wrap360(twdTrue() + 3 * sin(now / 2300.0)), 11, 5, 0); }
void fresh(double kp, double ks, double lee = 0, double cst = 0) { A.twist.reset(); A.resetBins(); cal = Cal(); cal.twistOn = true; KP = kp; KS = ks; LEE = lee; CONST = cst; DRIFT = 0; tD = now; leg(42, 20, 12); A.twist.reset(); }
double meanTwd(double twa, double tws) { leg(twa, 60, tws); double s = 0; Circ c; for (int i = 0; i < 235; i++) { leg(twa, 1, tws); c.add(A.twd); } (void)s; return wrap180(c.mean() - TWD0); }
double k[2], ref; int use;

int main() {
  A.init(now, 300);
  // 0. Av: inget ändras
  { Cal a, b; b.twistK[0] = 5; double x, y, x2, y2; calWind(a, 28, 18, x, y); calWind(b, 28, 18, x2, y2); check("av från början, påverkar inget", x - x2, x == x2 && y == y2 && !a.twistOn); }
  { Cal a; a.twistOn = true; a.twistK[0] = a.twistK[1] = 5; double x, y; calWind(a, 5, 15, x, y); check("ingen rättning för motor mot vinden", x, fabs(x - 5) < 1e-9); calWind(a, 140, 15, x, y); check("ingen rättning på läns", x, fabs(x - 140) < 1e-9); }
  // 1. Olika tvist per bog, med facit för motor
  fresh(3, 1); motor(); check("vindriktning för motor klar", A.twist.refN, A.twist.refN == 1 && !A.twist.refRun);
  beat(4, 13, 13); bool ok = suggestTwist(cal, A, k, use, ref);
  check("förslag babord (sant -3)", k[0], ok && use == 1 && fabs(k[0] + 3) < .5); check("förslag styrbord (sant -1)", k[1], fabs(k[1] + 1) < .5);
  double b0 = meanTwd(-42, 13), b1 = meanTwd(42, 13); check("före: TWD-fel vind från babord", b0, fabs(b0) > 2); check("före: TWD-fel vind från styrbord", b1, fabs(b1) > .6);
  check("applyTwist", 1, applyTwist(cal, A));
  b0 = meanTwd(-42, 13); b1 = meanTwd(42, 13); check("efter: TWD-fel vind från babord", b0, fabs(b0) < .7); check("efter: TWD-fel vind från styrbord", b1, fabs(b1) < .7);
  b0 = meanTwd(-42, 8); check("efter, i 8 kn (inlärt i 13)", b0, fabs(b0) < .7); b0 = meanTwd(-42, 18); check("efter, i 18 kn (inlärt i 13)", b0, fabs(b0) < .8);
  A.twist.resetLegs(); beat(3, 13, 13); double o0 = cal.twistK[0]; suggestTwist(cal, A, k, use, ref); check("andra omgången ändrar nästan inget", k[0] - o0, fabs(k[0] - o0) < .5);
  // 2. AWA-tabell samtidigt stör inte facit
  fresh(2, 2); for (float &v : cal.awaCorr) v = 4; motor(); double e = wrap180(A.twist.base + A.twist.refD[0] - TWD0); check("facit rätt trots AWA-tabell", e, fabs(e) < 1.5);
  // 3. Utan facit: lika på båda bogarna, hoppet försvinner
  fresh(3, 1); beat(4, 13, 13); suggestTwist(cal, A, k, use, ref); check("utan facit: lika (sant medel -2)", k[0], use == 0 && fabs(k[0] - k[1]) < .01 && fabs(k[0] + 2) < .5);
  // 4. Vinden vrider 12°/h: två mätningar räknar bort det
  fresh(3, 1); DRIFT = 12; tD = now; motor(); beat(5, 13, 13); suggestTwist(cal, A, k, use, ref); double one = fabs(k[0] + 3) + fabs(k[1] + 1);
  motor(); suggestTwist(cal, A, k, use, ref); double two = fabs(k[0] + 3) + fabs(k[1] + 1);
  check("vridande vind, en mätning: summa fel", one, use == 2); check("vridande vind, två mätningar: summa fel", two, two < .9 && two < one);
  // 5. Facit äldre än en timme används inte
  fresh(3, 1); motor(); now += 3700000; tD = now; beat(2, 13, 13); suggestTwist(cal, A, k, use, ref); check("gammal mätning används inte", use, use == 0);
  // 6. Vad följer hoppet?
  fresh(4, 4); beat(6, 7, 18); check("orsak vid tvist (0)", twistCause(A), twistCause(A) == 0);
  fresh(0, 0, 14); beat(6, 7, 18); check("orsak vid avdrift (inte tvist)", twistCause(A), twistCause(A) == 1 || twistCause(A) == -1);
  fresh(0, 0, 0, 3); beat(6, 7, 18); check("orsak vid konstant fel (inte tvist)", twistCause(A), twistCause(A) == 2 || twistCause(A) == -1);
  fresh(3, 3); beat(6, 13, 13); check("samma vind hela tiden: för lite (-2)", twistCause(A), twistCause(A) == -2);
  fresh(0, 0); beat(6, 7, 18); check("inget fel: inget hopp (-3)", twistCause(A), twistCause(A) == -3);
  // 6b. Hur mycket stör pendlande vind? 40 omgångar per pendling, värsta och typiska felet i tvistförslaget (° vid 20 kn)
  for (double o : {2.0, 4.0, 7.0}) for (int two = 0; two < 2; two++) { double s = 0, w = 0; int N = 40, wrong = 0;
    for (int i = 0; i < N; i++) { OSC = o; PH = i * 0.7; fresh(3, 1); motor(); beat(4, 11, 16); if (two) motor(); suggestTwist(cal, A, k, use, ref);
      double e = fmax(fabs(k[0] + 3), fabs(k[1] + 1)); s += e; w = fmax(w, e); int cz = twistCause(A); wrong += cz == 1 || cz == 2; }
    printf("  pendling ±%.0f°, %d mätning(ar), sant 3°/1°: fel typiskt %.1f°, värst %.1f°, fel orsak %d/%d\n", o, two + 1, s / N, w, wrong, N); }
  OSC = 0.7; PH = 0;
  // 6c. Pendling: hellre lika på båda bogarna än en påhittad skillnad
  { int split = 0; double worst = 0; for (int i = 0; i < 40; i++) { OSC = 5; PH = i * .7; fresh(2, 2); motor(); beat(4, 11, 16); suggestTwist(cal, A, k, use, ref); split += use != 3; worst = fmax(worst, fabs(k[0] - k[1])); }
    check("lika tvist, vind ±5°: påhittad skillnad (av 40)", split, split <= 4); OSC = 0.7; PH = 0; }
  { int split = 0; for (int i = 0; i < 40; i++) { OSC = 2; PH = i * .7; fresh(5, 0); motor(); beat(4, 11, 16); suggestTwist(cal, A, k, use, ref); split += use == 1; }
    check("stor skillnad (5° mot 0°), vind ±2°: hittad (av 40)", split, split >= 32); OSC = 0.7; PH = 0; }
  // 7. JSON
  fresh(3, 1); motor(); beat(4, 13, 13); { JsonDocument d; buildStats(d.to<JsonObject>(), cal, A, now); check("JSON förslag", d["twist"]["sP"] | 99.0, (d["twist"]["sP"] | 99.0) < -2 && d["twist"]["use"] == 1); }
  cal.twistOn = false; { JsonDocument d; buildStats(d.to<JsonObject>(), cal, A, now); check("JSON tyst när funktionen är av", 0, d["twist"].isNull()); }
  printf("\n%s (%d fel)\n", fails ? "FEL FINNS" : "ALLT GODKÄNT", fails); return fails ? 1 : 0;
}
