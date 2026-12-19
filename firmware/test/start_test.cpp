// Test av startlinjens beräkning: g++ -std=c++17 -I src -I <ArduinoJson>/src test/start_test.cpp -o st && ./st
#include "core.h"
#include <cstdio>
using namespace core;
int main(){
  // linje 200 m öst-väst, vind från nord (0). Båten 100 m söder om mitten, kurs norr, 4 kn, polar 6 kn
  StartLine L; L.bLa=57.6; L.bLo=11.6; double dlo=200/(111320.0*cos(d2r(57.6))); L.pLa=57.6; L.pLo=11.6-dlo;  // pin väst
  double la=57.6-100/111320.0, lo=11.6-dlo/2;
  auto v=[](double){return 6.0;};
  StartRes r=startCalc(L,la,lo,0,0,4,v,42,0.15);
  printf("len %.0f dtl %.1f bias %.1f fav %d ttl %.1f over %d\n",r.len,r.dtl,r.bias,r.fav,r.ttl,r.over);
  // vind vriden 10 grader åt väst (350): pin (väst) ska vara gynnad
  r=startCalc(L,la,lo,350,0,4,v,42,0.15); printf("twd350 bias %.1f biasM %.1f fav %d\n",r.bias,r.biasM,r.fav);
  // båten på fel sida
  r=startCalc(L,57.6+20/111320.0,lo,0,0,4,v,42,0.15); printf("over %d dtl %.1f\n",r.over,r.dtl);
  // kurs bort från linjen: räknas på kryss
  r=startCalc(L,la,lo,0,180,6,v,42,0.15); printf("away closeHauled %d ttl %.1f (100/cos42/3.09=%.1f)\n",r.closeHauled,r.ttl,100/cos(d2r(42))/(6*0.514444));
}
