#include "../firmware/LumiStrip/Engine.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <assert.h>
#include <stdio.h>
int main(){
  lumi::Engine e;e.s.mode=lumi::VU;e.s.on=1;e.s.brightness=100;
  int fd=socket(AF_INET,SOCK_DGRAM,0);assert(fd>=0);
  sockaddr_in a{};a.sin_family=AF_INET;a.sin_addr.s_addr=htonl(INADDR_LOOPBACK);a.sin_port=htons(14211);
  assert(bind(fd,(sockaddr*)&a,sizeof(a))==0);puts("Receiver ready");fflush(stdout);alarm(8);
  int prev=-1;
  for(int i=0;i<6;i++){
    uint8_t b[32];int n=recv(fd,b,sizeof b,0);
    assert(e.receive(b,n,i*33));e.tick(i*33);
    int count=0;
    for(int k=0;k<e.s.count();k++){
      auto c=e.pixel(k);count+=c.r+c.g+c.b>0;
    }
    printf("frame %d   level %d   groups lit %d\n",i,e.input,count);
    if(i==0)assert(count==0);
    if(i<5)assert(count>prev);
    if(i==4)assert(count==20);
    if(i==5)assert(count<prev);
    prev=count;
  }
  e.tick(1000);assert(!e.live);close(fd);
}
