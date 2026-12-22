#include "../firmware/LumiStrip/Engine.h"
#include <assert.h>
#include <stdio.h>
#include <algorithm>
using namespace lumi;
int energy(RGB c){return c.r+c.b+c.g;}
int main(){
  Engine e;
  assert(e.s.valid() && e.s.count()==20 && !energy(e.pixel(0)));
  uint8_t b[]={1,7,100,42,1,20,0,0,161,98,255,0};
  assert(e.apply(b,12,0));
  b[5]=0;assert(!e.apply(b,12,0));
  b[5]=45;b[6]=1;assert(!e.apply(b,12,0));
  b[5]=44;assert(e.apply(b,12,0));assert(e.s.count()==300);
  b[1]=10;assert(!e.apply(b,12,0));b[1]=7;
  b[7]=6;assert(!e.apply(b,12,0));b[7]=0;
  b[2]=101;assert(!e.apply(b,12,0));b[2]=100;
  uint8_t v[]={'L','V','M','1',255};
  assert(!e.receive(v,4,0));v[0]='!';assert(!e.receive(v,5,0));v[0]='L';
  e.receive(v,5,100);e.tick(100);
  assert(e.live && e.level==1 && e.pixel(0).g>70 && e.pixel(202).r>70 && e.pixel(268).g<20);
  for(int n:{1,2,3,20,60,100,300})for(int mode=0;mode<10;mode++)for(int order=0;order<6;order++){
    b[5]=n&255;b[6]=n>>8;b[1]=mode;b[7]=order;
    assert(e.apply(b,12,130));
    e.tick(140);
    for(int i=0;i<n;i++){
      auto c=e.pixel(i);assert(c.r<=CEILING && c.b<=CEILING && c.g<=CEILING);
      e.s.reverse=1;auto r=e.pixel(n-i-1);e.s.reverse=0;
      assert(abs(energy(c)-energy(r))<4);
    }
    assert(!energy(e.pixel(n)));
  }
  e.s.order=0;
  uint8_t cue[]={3,GO};assert(e.apply(cue,2,300));e.tick(305);
  assert(e.pixel(1).g>e.pixel(1).r);
  cue[1]=6;assert(!e.apply(cue,2,300));e.tick(5012);assert(e.cue==IDLE);
  e.s.mode=MIRROR;v[4]=0;e.receive(v,5,6010);
  for(int i=0;i<40;i++)e.tick(6010+15*i);
  assert(e.level==0 && e.live);
  e.tick(6810);assert(!e.live);
  e.receive(v,5,0xfffffff0u);e.tick(100);assert(e.live);e.tick(700);assert(!e.live);
  puts("Passed bounds, all modes, RGB orders, reversal, ceiling, packet loss, silence, sword cues and timer wrap.");
}
