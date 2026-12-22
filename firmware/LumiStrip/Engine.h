#pragma once
#include <stdint.h>
#include <math.h>
#include <string.h>

// Portable renderer. Times are wrapping milliseconds, levels are 0..255.
namespace lumi {
constexpr int MAX_PIXELS = 300;
constexpr int CEILING = 85; // 100% in the UI = 85/255 per channel. Not a current limiter.
enum Mode { SUNSET, AURORA, OCEAN, EMBER, MOON, DAYLIGHT, SOLID, VU, MIRROR, BLADE };
enum Cue { IDLE, WAIT, GO, SLASH, HIT, MISS };
struct Settings {
  uint8_t version=1, mode=SUNSET, brightness=25, speed=42, on=0;
  uint8_t lo=20, hi=0, order=0, r=170, g=88, b=255, reverse=0;
  int count() const { return lo + hi*256; }
  bool valid() const {
    return version==1 && mode<=BLADE && brightness<=100 && speed<=100 &&
      on<=1 && count()>=1 && count()<=MAX_PIXELS && order<6 && reverse<=1;
  }
};
static_assert(sizeof(Settings)==12, "Unexpected packet layout");
struct RGB { uint8_t r,g,b; };
inline float unit(float v){ return v<0?0:(v>1?1:v); }
inline uint8_t blend(uint8_t a, uint8_t b, float x) {return uint8_t(a+(int(b)-a)*unit(x)+.5f);}
inline RGB mix(RGB a, RGB b, float x) {
  return {blend(a.r,b.r,x),blend(a.g,b.g,x),blend(a.b,b.b,x)};
}
inline RGB dim(RGB a,float x){return mix({0,0,0},a,x);}
inline RGB rgb(uint32_t c){return {uint8_t(c>>16),uint8_t(c>>8),uint8_t(c)};}
inline RGB palette(unsigned id,float x) {
  static const uint32_t colors[6][3]={
    {0x6822ff,0xff326c,0xff941b}, {0x153eff,0x00efac,0x8744ff},
    {0x0822ad,0x008aff,0x2df5ff}, {0x920600,0xf42b02,0xffae23},
    {0x231082,0x7252ff,0x82aaff}, {0xff7523,0xffb951,0xffe7b7}
  };
  const auto &p=colors[id%6];
  return x<.5f?mix(rgb(p[0]),rgb(p[1]),2*x):mix(rgb(p[1]),rgb(p[2]),2*x-1);
}
inline RGB ordered(RGB c,int order) {
  switch(order){
    case 1:return {c.g,c.r,c.b};
    case 2:return {c.b,c.g,c.r};
    case 3:return {c.r,c.b,c.g};
    case 4:return {c.g,c.b,c.r};
    case 5:return {c.b,c.r,c.g};
    default:return c;
  }
}
struct Engine {
  Settings s;
  uint32_t packetAt=0,cueAt=0,lastFrame=0;
  bool live=false;
  uint8_t input=0,cue=IDLE;
  float phase=0,level=0,age=0,peak=0;
  bool receive(const uint8_t* d,int n,uint32_t now){
    if(n!=5 || memcmp(d,"LVM1",4)!=0)return false;
    input=d[4];packetAt=now;live=true;return true;
  }
  bool apply(const uint8_t* data, int len, uint32_t now){
    if(len==12 && data[0]==1) {
      Settings next;
      memcpy(&next,data,sizeof next);
      if(!next.valid())return false;
      if(next.mode!=s.mode || !next.on) {level=0;cue=IDLE;cueAt=now;peak=0;}
      s=next;return true;
    }
    if(len==2 && data[0]==3 && s.mode==BLADE && data[1]<=MISS){
      cue=data[1];cueAt=now;return true;
    }
    return false;
  }
  void tick(uint32_t now){
    uint32_t dt=now-lastFrame; lastFrame=now;
    phase=fmodf(phase+(dt>100?100:dt)*s.speed*.000022f,6.28318531f);
    if(now-packetAt>650)live=false;
    float target=live ? input/255.f : 0;
    level=target>level ? target : level*.79f+target*.21f;
    if(level<.004f)level=0;
    peak=fmaxf(level,peak-fminf(1,dt*.00064f));
    age=(now-cueAt)*.001f;
    if(cue!=IDLE && age > ((cue==GO||cue==WAIT)?4.f:.58f)) cue=IDLE;
  }
  RGB pixel(int i) const {
    if(!s.on || !s.brightness || i<0 || i>=s.count()) return {0,0,0};
    float x=s.count()==1?.5f:float(i)/(s.count()-1);
    if(s.reverse)x=1-x;
    RGB c={s.r,s.g,s.b};
    if(s.mode<SOLID){
      float t=phase;
      float p=x+.14f*sinf(t+4*x);
      if(s.mode==EMBER)p=.49f+.3f*sinf(5*t+13*x)+.2f*sinf(11*t-32*x);
      if(s.mode==DAYLIGHT)p=.67f;
      c=palette(s.mode,unit(p));
      if(s.mode==MOON)c=dim(c,.48f+.15f*sinf(t));
    } else if(s.mode==VU || s.mode==MIRROR){
      // A falling peak dot, plus green / amber / red zones on the one-way meter.
      float d=s.mode==VU?x:fabsf(2*x-1);
      float width=(s.mode==VU?1.f:2.f)/s.count();
      if(s.count()<3)d=0;
      RGB shade=s.mode==VU ? (d<.60f?rgb(0x00ea7a):d<.84f?rgb(0xffaf10):rgb(0xff1935)) : palette(1,d);
      if(!live)c=dim(palette(1,x),.07f); // dim idle glow when the sender is closed
      else if(peak>.03f && fabsf(peak-d)<width*.54f)c={220,235,255};
      else c=dim(shade,unit((level-d)/width+.9f)*unit(level*16));
    } else if(s.mode==BLADE){
      c=dim(mix(c,{255,255,255},.14f),.63f+.15f*sinf(phase*3+5*x));
      if(cue==WAIT)c={45,5,2};
      if(cue==GO)c={9,252,106};
      if(cue==MISS)c=mix({245,15,3},c,unit(age*2));
      if(cue==HIT||cue==SLASH){
        float wave=unit(1-fabsf(x-(age*3-.2f))*4);
        c=mix(c,cue==HIT?RGB{66,255,150}:RGB{255,255,255},wave);
      }else if(cue==IDLE && age<.4f) c=dim(c,unit((age*3-x)*9));
    }
    return ordered(dim(c,(s.brightness*CEILING)/(100.f*255.f)),s.order);
  }
};
}
