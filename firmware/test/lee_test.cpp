// Test av avdrift, stadig vind före start och polar per bog.
// Bygg: g++ -std=c++17 -I src -I <ArduinoJson>/src test/lee_test.cpp -o lt && ./lt
#include <stdio.h>
#include "core.h"
using namespace core;

Cal cal; Live L; Analysis A;
uint32_t now = 1000;
double TWD0 = 200, TWS0 = 12, KTRUE = 12;
double rnd01() { return rand() / (double)RAND_MAX; }
int fails = 0;
void check(const char *n, double v, bool ok) { printf("%-46s %8.3f  %s\n", n, v, ok ? "OK" : "FEL"); if (!ok) fails++; }

// båten rör sig genom vattnet i kursen bog + avdrift
void tick(double hdg, double twd, double stw, double heelMag, double kTrue) {
  double twaB = wrap180(twd - hdg);
  double heel = heelMag * (twaB > 0 ? -1 : 1);
  double lam = stw > 1.5 ? -sgn(twaB) * fmin(10.0, kTrue * heelMag / (stw * stw)) : 0;
  double twaC = wrap180(twd - (hdg + lam));
  double x = TWS0 * cos(d2r(twaC)) + stw, y = TWS0 * sin(d2r(twaC));
  double aws = sqrt(x * x + y * y), awa = wrap180(r2d(atan2(y, x)) + lam);
  double cAwa, cAws; calWind(cal, awa, aws, cAwa, cAws, A.twOk ? A.twsS : NAN);
  L.awa.set(awa, cAwa, 10, now); L.aws.set(aws, cAws, 10, now);
  L.heel.set(heel, heel, 20, now);
  L.stwPre = stw; L.stw.set(stw, stw, 20, now);
  L.hdg.set(hdg, hdg, 30, now); L.varBus = 0; L.varT = now;
  L.sog.set(stw, stw, 40, now); L.cog.set(wrap360(hdg + lam), wrap360(hdg + lam), 40, now);
  update10Hz(A, cal, L, now);
  if ((now / 100) % 10 == 0) update1Hz(A, cal, L, now);
  now += 100;
}
void leg(double twa, int sec) {
  for (int i = 0; i < sec * 10; i++) tick(wrap360(TWD0 - twa + (rnd01() - 0.5) * 2), TWD0, 6.3 + (rnd01() - 0.5) * 0.2, 20 + (rnd01() - 0.5) * 2, KTRUE);
}
void tack(double from, double to) { for (int i = 0; i < 80; i++) { double t = from + (to - from) * (i + 1) / 80.0; tick(wrap360(TWD0 - t), TWD0, 4.5, 0, KTRUE); } }
double jumpNow() { double e, j; return isnan(suggestTwa(A.all, e, j)) ? NAN : j; }

int main() {
  { // utan kompass: ingen TWD (förr visades 0°)
    Analysis B; Live M; B.init(now, 300); uint32_t t = 1000;
    for (int i = 0; i < 50; i++, t += 100) { M.awa.set(40, 40, 1, t); M.aws.set(14, 14, 1, t); M.stw.set(6, 6, 1, t); update10Hz(B, cal, M, t); }
    JsonDocument d; buildLive(d.to<JsonObject>(), cal, M, B, t);
    check("utan kompass: twdS okänd", B.twdS(), isnan(B.twdS()) && d["tw"]["dS"].isNull() && !d["tw"]["sS"].isNull());
    for (int i = 0; i < 5; i++, t += 100) { M.awa.set(40, 40, 1, t); M.aws.set(14, 14, 1, t); M.stw.set(6, 6, 1, t); M.hdg.set(100, 100, 1, t); update10Hz(B, cal, M, t); }
    check("med kompass: twdS direkt rätt (inte från 0°)", B.twdS(), fabs(wrap180(B.twdS() - B.twd)) < 1);
  }
  A.init(now, 300); cal.enWind = true;
  // 1. Utan avdrift i beräkningen hoppar TWD vid slag
  for (int r = 0; r < 4; r++) { leg(40, 150); tack(40, -40); leg(-40, 150); tack(-40, 40); }
  double j0 = jumpNow(); check("hopp utan avdrift (°)", j0, fabs(j0) > 3);
  double x, k = suggestLee(cal, A.all, x);
  check("förslag leeK (sant 12)", k, fabs(k - KTRUE) < 2.5);
  check("avdrift på kryss enligt förslaget (°)", k * x, k * x > 3 && k * x < 9);
  // 2. Använd förslaget: hoppet ska försvinna
  bool ap = applyLee(cal, A); check("applyLee", cal.leeK, ap && cal.leeOn);
  for (int r = 0; r < 4; r++) { leg(40, 150); tack(40, -40); leg(-40, 150); tack(-40, 40); }
  leg(40, 20); double leeNow = A.lee;
  double j1 = jumpNow(); check("hopp med avdrift (°)", j1, fabs(j1) < 0.8);
  check("TWD styrbord nu (sant 200)", A.twd, fabs(wrap180(A.twd - TWD0)) < 1.5);
  check("avdrift nu (+ = åt styrbord, väntat −)", leeNow, leeNow < -3 && leeNow > -9);
  // 3. Stadig vind: i låg fart och girar under startsekvensen hålls TWD
  A.holdReq = true; leg(40, 30);
  check("stadig vind följer när båten seglar", A.hTwd(), fabs(wrap180(A.hTwd() - TWD0)) < 1.5 && !A.held);
  double worst = 0;
  for (int i = 0; i < 600; i++) {   // 60 s: driver i 1,5 kn och girar runt, vindgivaren slänger
    double h = wrap360(TWD0 - 60 + 50 * sin(i / 40.0));
    tick(h, TWD0 + (rnd01() - 0.5) * 30, 1.5, 3, KTRUE);
    if (A.held) worst = fmax(worst, fabs(wrap180(A.hTwd() - TWD0)));
  }
  check("vinden hålls i låg fart", A.held ? 1 : 0, A.held);
  check("hållen TWD avvikelse (°)", worst, worst < 2);
  A.holdReq = false; tick(0, TWD0, 1.5, 3, KTRUE);
  check("släpps utan startklocka", A.held ? 1 : 0, !A.held);
  // 4. Polar per bog
  int nb = 0, ns = 0; for (int i = 0; i < PT; i++) for (int j = 0; j < PA; j++) { if (A.polT[0].v[i][j]) nb++; if (A.polT[1].v[i][j]) ns++; }
  check("polar babord celler", nb, nb > 0); check("polar styrbord celler", ns, ns > 0);
  JsonDocument d; buildPolar(d.to<JsonObject>(), A);
  check("polar JSON tack.up.n", d["tack"]["up"]["n"] | 0, (d["tack"]["up"]["n"] | 0) > 0);
  printf("\n%s (%d fel)\n", fails ? "FEL FINNS" : "ALLT GODKÄNT", fails);
  return fails ? 1 : 0;
}
