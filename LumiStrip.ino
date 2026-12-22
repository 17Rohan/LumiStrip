// LumiStrip / ESP32-C3 Super Mini. See the setup guide before applying strip power.
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <WiFi.h>
#include <esp_system.h>
#include <ESPmDNS.h>
#include <WiFiUdp.h>
#include <WebServer.h>
#include <Preferences.h>
#include <NimBLEDevice.h>
#include "Engine.h"
#include "Config.h"
#include "Page.h"

using namespace lumi;
constexpr char SERVICE[]="849da100-e5af-40be-bc15-16420e27adb1";
constexpr char CONTROL[]="849da101-e5af-40be-bc15-16420e27adb1";
constexpr char STATUS_UUID[] ="849da102-e5af-40be-bc15-16420e27adb1";
Engine led;
Adafruit_NeoPixel strip(MAX_PIXELS,DATA_PIN,NEO_RGB+NEO_KHZ800);
WebServer http(80);
Preferences prefs;
struct Command{ uint8_t n; uint8_t data[12]; };
QueueHandle_t inbox;
NimBLECharacteristic *statusChar;
NimBLEServer *ble;
uint8_t state[14];
WiFiUDP udp;
const uint16_t VU_PORT=4211;
bool onboarding=false,joined=false,hasNetwork=false;
uint32_t retryAt=0,offlineAt=0,restartAt=0;
bool dirty=false,stripStarted=false,bleStarted=false;
bool txSet=false,storageReady=false;
uint32_t setupAttempt=0;
void diagnostics(){
  if(!Serial)return;
  String address=onboarding ? WiFi.softAPIP().toString() :
    (joined ? WiFi.localIP().toString() : String("-"));
  Serial.printf("LumiStrip v2 | up=%lus | reset=%d | flash=%lu MB | storage=%d | %s | IP=%s | TXlimit=%s | clients=%u | heap=%lu\n",
    (unsigned long)(millis()/1000),int(esp_reset_reason()),
    (unsigned long)(ESP.getFlashChipSize()/1048576),int(storageReady),
    onboarding?AP_NAME:(joined?"HOME_OK":(hasNetwork?"JOINING":"AP_FAILED")),
    address.c_str(),txSet?"8.5dBm":"default",unsigned(onboarding?WiFi.softAPgetStationNum():0),
    (unsigned long)ESP.getFreeHeap());
}
uint32_t modified=0;
Settings saved;

class Receiver: public NimBLECharacteristicCallbacks {
  void onWrite(NimBLECharacteristic* c,NimBLEConnInfo&) override {
    auto v=c->getValue();
    if(v.size()!=2 && v.size()!=12)return;
    Command cmd={}; cmd.n=v.size(); memcpy(cmd.data,v.data(),cmd.n);
    xQueueSend(inbox,&cmd,0); // Only loop() touches the LED state.
  }
} receiver;
void updateState(){
  memcpy(state,&led.s,12);state[12]=uint8_t(led.level*255+.5f);state[13]=led.live;
  if(statusChar)statusChar->setValue(state,sizeof state);
}
bool process(const uint8_t* data,int n){
  if(!led.apply(data,n,millis()))return false;
  if(n==12){dirty=true;modified=millis();}
  return true;
}
void writeHttp(){
  if(http.header("X-Lumi")!="1"){http.send(403);return;}
  String hex=http.arg("plain");
  if(hex.length()!=24 && hex.length()!=4){http.send(400);return;}
  uint8_t buf[12]={};
  for(size_t i=0;i<hex.length();i++){
    char ch=hex[i]; int v=(ch>='0' && ch<='9')?ch-'0':(ch>='a' && ch<='f')?ch-'a'+10:-1;
    if(v<0){http.send(400);return;}
    buf[i/2]=(buf[i/2]<<4)|v;
  }
  http.send(process(buf,hex.length()/2)?204:400);
}
void startSetup(){
  // A new install has exactly one radio task: a visible WPA2 setup AP.
  setupAttempt=millis();
  bool ready=WiFi.mode(hasNetwork ? WIFI_AP_STA : WIFI_AP);
  onboarding=ready && WiFi.softAP(AP_NAME,AP_PASSWORD,6,false,3);
  if(onboarding){
    txSet=WiFi.setTxPower(WIFI_POWER_8_5dBm);
    WiFi.softAPConfig(IPAddress(192,168,4,1),IPAddress(192,168,4,1),IPAddress(255,255,255,0));
  }
  diagnostics();
}
void networkLoop(){
  const uint32_t now=millis();
  if(restartAt && int32_t(now-restartAt)>=0)ESP.restart();
  if(!hasNetwork){
    if(!onboarding && now-setupAttempt>6000)startSetup();
    return;
  }
  if(WiFi.status()==WL_CONNECTED){
    if(!joined){
      if(onboarding){WiFi.softAPdisconnect(true);onboarding=false;}
      MDNS.begin("lumistrip");MDNS.addService("http","tcp",80);
      joined=udp.begin(VU_PORT)!=0;
    }
    // Drain old readings together, render only the most recent one.
    for(int i=0;i<12;i++){
      int size=udp.parsePacket();if(size<=0)break;
      IPAddress src=udp.remoteIP();uint16_t port=udp.remotePort();
      uint8_t b[8];int got=udp.read(b,sizeof b);udp.clear();
      if(size!=5 || got!=5)continue;
      if(!memcmp(b,"LVM?",4) && b[4]==1){
        uint8_t reply[]={'L','V','M','!',1,led.s.mode,led.s.on};
        udp.beginPacket(src,port);udp.write(reply,sizeof reply);udp.endPacket();
      }else led.receive(b,got,now);
    }
  }else{
    if(joined){udp.stop();MDNS.end();joined=false;offlineAt=retryAt=now;}
    if(!onboarding && now-offlineAt>18000 && now-setupAttempt>6000)startSetup();
    if(hasNetwork && now-retryAt>32000){retryAt=now;WiFi.reconnect();}
  }
}
void setupRadios(){
  WiFi.persistent(false);
  WiFi.setHostname("lumistrip");
  String ssid=prefs.getString("ssid","");
  hasNetwork=ssid.length()>0;
  if(hasNetwork){
    WiFi.mode(WIFI_STA);
    txSet=WiFi.setTxPower(WIFI_POWER_8_5dBm);
    WiFi.setAutoReconnect(true);WiFi.begin(ssid.c_str(),prefs.getString("key","").c_str());
    offlineAt=retryAt=millis();
  } else startSetup();
  const char *headers[]={"X-Lumi"};http.collectHeaders(headers,1);
  http.on("/",HTTP_GET,[]{http.sendHeader("Cache-Control","no-store");http.send_P(200,"text/html; charset=utf-8",PAGE,sizeof(PAGE)-1);});
  http.on("/state",HTTP_GET,[]{
    updateState(); http.sendHeader("Cache-Control","no-store");
    http.send_P(200,"application/octet-stream",(const char*)state,sizeof state);
  });
  http.on("/write",HTTP_POST,writeHttp);
  // The provisioning form is served only through the device's own access point.
  http.on("/join",HTTP_POST,[]{
    if(!onboarding || http.client().localIP()!=WiFi.softAPIP() ||
       http.header("X-Lumi")!="1"){http.send(403);return;}
    String ssid=http.arg("ssid"), key=http.arg("key");
    if(ssid.isEmpty() || ssid.length()>32 || key.length()<8 || key.length()>63){http.send(400);return;}
    if(!prefs.putString("ssid",ssid) || !prefs.putString("key",key)){http.send(500);return;}
    http.send(200,"text/plain","Restarting");restartAt=millis()+1100;
  });
  http.begin();
}
// Start BLE only when the user explicitly requests pairing by tapping BOOT.
bool startBluetooth(){
  if(bleStarted)return true;
  if(!inbox || !NimBLEDevice::init(BLE_NAME))return false;
  ble=NimBLEDevice::createServer();if(!ble)return false;
  NimBLEService *service=ble->createService(SERVICE);
  service->createCharacteristic(CONTROL,NIMBLE_PROPERTY::WRITE,12)->setCallbacks(&receiver);
  statusChar=service->createCharacteristic(STATUS_UUID,NIMBLE_PROPERTY::READ,14);
  updateState();
  service->start();
  NimBLEAdvertising *adv=NimBLEDevice::getAdvertising();
  adv->enableScanResponse(true);adv->addServiceUUID(SERVICE);adv->setName(BLE_NAME);
  bleStarted=true;return true;
  // Advertising is available for 90 s only after BOOT is tapped.
}
void handleButton(){
  static uint32_t start=0;static bool held=false;
  bool low=digitalRead(PAIR_BUTTON)==LOW;
  if(low && !held){held=true;start=millis();}
  if(held && low && millis()-start>6000){
    prefs.remove("ssid");prefs.remove("key");hasNetwork=false;
    WiFi.setAutoReconnect(false);
    while(digitalRead(PAIR_BUTTON)==LOW)delay(10);
    ESP.restart();
  }
  if(!low && held){
    held=false;
    if(millis()-start>40 && startBluetooth() && ble->getConnectedCount()==0){
      auto a=NimBLEDevice::getAdvertising();a->stop();a->start(90000);
    }
  }
}
void setup(){
  Serial.begin(115200); // No wait for USB. The wall adapter is sufficient.
  delay(350);
  Serial.println("LumiStrip v2 starting Wi-Fi");
  pinMode(PAIR_BUTTON,INPUT_PULLUP);
  pinMode(DATA_PIN,OUTPUT);digitalWrite(DATA_PIN,LOW);
  storageReady=prefs.begin("lumistrip",false);
  Settings st;
  if(prefs.getBytesLength("settings")==sizeof st && prefs.getBytes("settings",&st,sizeof st)==sizeof st && st.valid())led.s=st;
  saved=led.s;
  inbox=xQueueCreate(12,sizeof(Command));
  setupRadios();
  diagnostics();
}
void loop(){
  static uint32_t frameAt=0,lastStatus=0;
  networkLoop();handleButton();http.handleClient();
  Command cmd;
  while(inbox && xQueueReceive(inbox,&cmd,0)==pdTRUE)process(cmd.data,cmd.n);
  uint32_t now=millis();
  static uint32_t logAt=0;
  if(now-logAt>=4000){logAt=now;diagnostics();}
  // On first boot leave the LED peripheral idle through Wi-Fi setup.
  if(!stripStarted && led.s.on){
    strip.begin();stripStarted=true;
  }
  if(now-frameAt>=33){
    frameAt=now;led.tick(now);
    // A full black tail clears previously active groups when shortening the strip.
    strip.clear();
    for(int i=0;i<led.s.count();i++){
      auto c=led.pixel(i);strip.setPixelColor(i,c.r,c.g,c.b);
    }
    if(stripStarted)strip.show();
  }
  if(now-lastStatus>=100){updateState();lastStatus=now;}
  if(dirty && now-modified>1800){
    Settings copy=led.s;
    if(copy.mode==BLADE)copy.mode=saved.mode;
    if(memcmp(&copy,&saved,sizeof copy)!=0 && prefs.putBytes("settings",&copy,sizeof copy)==sizeof copy) saved=copy;
    dirty=false;
  }
  delay(1);
}
