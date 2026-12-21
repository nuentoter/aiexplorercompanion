#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Preferences.h>
#include <WiFi.h>
#include <esp_timer.h>
#include <cstdio>
#include <cstring>
#include "Explorer.h"
#include "SystemInfo.h"
#include "HardwareMap.h"
using namespace explorer;

namespace {
Adafruit_ST7789 lcd(hardware::CS,hardware::DC,hardware::RESET);
Preferences prefs;
State state{};
bool storage=false, dirty=false, saveFailed=false;
bool paused=false, radioEnabled=false, scanning=false;
uint32_t lastExperiment=0,lastHeap=0,lastSave=0,lastScan=0,lastPaint=0,scanStart=0;
uint32_t heapPrevious=0;
int radioCount=-1;
unsigned page=0;
bool stableButton=HIGH, rawButton=HIGH;
uint32_t buttonChanged=0, pressedAt=0;
bool held=false;
char cached[15][29]{};
constexpr uint16_t BG=0x0863, FG=0xE71C, ACCENT=0x5EF9, DIM=0x94D3;
constexpr uint32_t SAVE_PERIOD=300000, EXPERIMENT_PERIOD=30000, SCAN_PERIOD=90000;

uint32_t seconds() { return uint32_t(esp_timer_get_time()/1000000ULL); }
bool elapsed(uint32_t now,uint32_t then,uint32_t interval) { return uint32_t(now-then)>=interval; }
void note(Kind kind,uint32_t subject,uint32_t val,uint32_t detail) {
    record(state,seconds(),kind,subject,val,detail); dirty=true;
    Serial.printf("observation %lu kind=%lu subject=%lu value=%lu detail=%lu\n",
                  (unsigned long)state.sequence,(unsigned long)kind,
                  (unsigned long)subject,(unsigned long)val,(unsigned long)detail);
}
void save(uint32_t now) {
    lastSave=now;
    if (!storage || !dirty) return;
    saveFailed=prefs.putBytes("state",&state,sizeof(state))!=sizeof(state);
    if (!saveFailed) dirty=false;
    Serial.println(saveFailed?"NVS write failed":"NVS checkpoint saved");
}
void load() {
    reset(state);
    storage=prefs.begin("explorer",false);
    if (storage && prefs.getBytesLength("state")==sizeof(state)) {
        if (prefs.getBytes("state",&state,sizeof(state))!=sizeof(state) || !valid(state)) {
            Serial.println("Invalid state; starting fresh"); reset(state);
        }
    }
    if (state.boots!=UINT32_MAX) ++state.boots;
    auto hw=readSystemInfo();
    heapPrevious=hw.heapBytes;
    note(Kind::Boot,hw.cores,hw.flashBytes,hw.revision);
}
void runExperiment(uint32_t now) {
    lastExperiment=now;
    unsigned id=choose(state);
    uint32_t seed=state.sequence ^ state.boots ^ 0xC7319A2Du;
    auto r=experiment(id,seed);
    recordResult(state,seconds(),id,r); dirty=true;
    Serial.printf("experiment %s: %u/%u failures; seed=%08lx\n",
                  experimentName(id),r.failures,r.checks,(unsigned long)seed);
}
void stopRadio() {
    WiFi.scanDelete();
    WiFi.mode(WIFI_OFF);
    scanning=false;
}
void radioTick(uint32_t now) {
    if (!radioEnabled) return;
    if (scanning) {
        const int n=WiFi.scanComplete();
        if (n>=0) {
            radioCount=n;
            // Only aggregate AP count; no identifier, network name, packet or credential stored.
            note(Kind::Radio,0,uint32_t(n),0);
            stopRadio();
        } else if (n==-2 || elapsed(now,scanStart,20000)) {
            radioCount=-1;
            stopRadio();
        }
    } else if (elapsed(now,lastScan,SCAN_PERIOD)) {
        lastScan=now;
        WiFi.mode(WIFI_STA);
        WiFi.disconnect(false,false);
        // async, show hidden, passive, 150 ms per channel; no association or internet.
        const int n=WiFi.scanNetworks(true,true,true,150);
        if (n>=0) {
            radioCount=n; note(Kind::Radio,0,uint32_t(n),0); stopRadio();
        } else if (n==-1) {
            scanning=true; scanStart=now;
        } else { radioCount=-1; stopRadio(); }
    }
}
void toggleRadio(uint32_t now) {
    radioEnabled=!radioEnabled;
    if (radioEnabled) lastScan=now-SCAN_PERIOD;
    else stopRadio();
}
void line(unsigned row,const char* str) {
    if (row>=15) return;
    char padded[29]; snprintf(padded,sizeof(padded),"%-27.27s",str);
    if (!strcmp(cached[row],padded)) return;
    strcpy(cached[row],padded);
    lcd.setTextColor(FG,BG);
    lcd.setTextSize(1);
    lcd.setCursor(5,55+row*15);
    lcd.print(padded);
}
void value(unsigned row,const char* label,uint32_t val,const char* suffix="") {
    char b[64]; snprintf(b,sizeof(b),"%s %lu%s",label,(unsigned long)val,suffix); line(row,b);
}
void resetPage() {
    memset(cached,0,sizeof(cached));
    lcd.fillScreen(BG);
    lcd.setTextColor(ACCENT); lcd.setTextSize(2);
    lcd.setCursor(5,7); lcd.print("EXPLORER");
    lcd.setTextSize(1); lcd.setTextColor(DIM); lcd.setCursor(5,30);
    const char* titles[]={"01  SELF","02  EXPERIMENTS","03  MEMORY","04  SURROUNDINGS"};
    lcd.print(titles[page]);
    lcd.drawFastHLine(5,44,160,ACCENT);
    lcd.drawFastHLine(5,285,160,ACCENT);
    lcd.setTextColor(FG); lcd.setCursor(5,295); lcd.print("Tap: next screen");
    lcd.setCursor(5,307);
    const char* actions[]={"Hold: save memory","Hold: pause/resume","Hold: save memory","Hold: toggle passive scan"};
    lcd.print(actions[page]);
}
void paint() {
    char b[80];
    auto hw=readSystemInfo();
    if (page==0) {
        line(0,"INTERNAL MODEL");
        line(1,hw.model);
        value(2,"CPU:",hw.mhz," MHz");
        value(3,"Cores:",hw.cores);
        value(4,"Revision:",hw.revision);
        value(5,"Flash:",hw.flashBytes/1024," KiB");
        value(6,"Heap:",hw.heapBytes/1024," KiB");
        value(7,"Min heap:",hw.minHeapBytes/1024," KiB");
        value(9,"Boots:",state.boots);
        value(10,"Uptime:",seconds()," s");
        line(12,!storage?"Memory: unavailable":saveFailed?"Memory: write failed":dirty?"Memory: unsaved":"Memory: saved");
        line(13,paused?"Experiments paused":"Experiments active");
    } else if (page==1) {
        line(0,paused?"PAUSED":"AUTONOMOUS RESEARCH");
        line(2,"Next hypothesis:");
        line(3,experimentName(choose(state)));
        for (unsigned i=0;i<EXPERIMENTS;++i) {
            line(5+i*3,experimentName(i));
            snprintf(b,sizeof(b),"Runs %lu | failed %lu",(unsigned long)state.scores[i].trials,
                     (unsigned long)state.scores[i].failures);
            line(6+i*3,b);
        }
        line(14,"64 seeded checks/run");
    } else if (page==2) {
        value(0,"Events recorded:",state.sequence);
        value(1,"Journal retained:",state.size);
        for(unsigned i=0;i<6;++i) {
            auto* o=recent(state,i);
            if (!o) { line(3+i*2,""); line(4+i*2,""); continue; }
            const char* k=o->kind==Kind::Boot?"Boot":o->kind==Kind::Heap?"Heap":
                          o->kind==Kind::Radio?"AP count":"Experiment";
            snprintf(b,sizeof(b),"#%lu %s",(unsigned long)o->sequence,k); line(3+i*2,b);
            if (o->kind==Kind::Experiment)
                snprintf(b,sizeof(b),"%s: %lu bad",experimentName(o->subject),(unsigned long)o->detail);
            else snprintf(b,sizeof(b),"Boot %lu / %lus: %lu",(unsigned long)o->boot,
                          (unsigned long)o->seconds,(unsigned long)o->value);
            line(4+i*2,b);
        }
    } else {
        line(0,"LOCAL RADIO ENVIRONMENT");
        line(2,radioEnabled?"Passive scanning: ON":"Passive scanning: OFF");
        line(4,scanning?"Observing...":radioCount>=0?"Last aggregate sample":"No sample yet");
        if(radioCount>=0) value(5,"Access points:",uint32_t(radioCount)); else line(5,"");
        line(7,"No network association");
        line(8,"No SSIDs or MACs saved");
        line(10,"Counts are not location.");
        line(11,"No GPS or internet.");
        line(13,"Radio resets OFF at boot.");
    }
}
void buttonTick(uint32_t now) {
    bool raw=digitalRead(hardware::BUTTON);
    if(raw!=rawButton){rawButton=raw;buttonChanged=now;}
    if(raw!=stableButton && elapsed(now,buttonChanged,35)) {
        stableButton=raw;
        if(stableButton==LOW){pressedAt=now;held=false;}
        else if(!held){page=(page+1)%4;resetPage();paint();}
    }
    if(stableButton==LOW && !held && elapsed(now,pressedAt,850)) {
        held=true;
        if(page==1) paused=!paused;
        else if(page==3) toggleRadio(now);
        else save(now);
        paint();
    }
}
}
void setup() {
    Serial.begin(115200);
    pinMode(hardware::BUTTON,INPUT_PULLUP);
    pinMode(hardware::BACKLIGHT,OUTPUT);
    digitalWrite(hardware::BACKLIGHT,LOW);
    SPI.begin(hardware::SCLK,-1,hardware::MOSI,hardware::CS);
    lcd.init(hardware::WIDTH,hardware::HEIGHT);
    lcd.setRotation(0);
    lcd.setTextWrap(false);
    digitalWrite(hardware::BACKLIGHT,HIGH);
    WiFi.persistent(false);
    WiFi.setAutoReconnect(false);
    WiFi.mode(WIFI_OFF);
    load();
    resetPage(); paint();
    lastExperiment=millis()-EXPERIMENT_PERIOD;
    lastSave=millis();
}
void loop() {
    const uint32_t now=millis();
    buttonTick(now);
    if(!paused && elapsed(now,lastExperiment,EXPERIMENT_PERIOD)) runExperiment(now);
    if(elapsed(now,lastHeap,5000)) {
        lastHeap=now; uint32_t h=ESP.getFreeHeap();
        uint32_t delta=h>heapPrevious?h-heapPrevious:heapPrevious-h;
        if(delta>=1024) { note(Kind::Heap,0,h,heapPrevious); heapPrevious=h; }
    }
    radioTick(now);
    if(elapsed(now,lastSave,SAVE_PERIOD)) save(now);
    if(elapsed(now,lastPaint,1000)) { lastPaint=now; paint(); }
    delay(10);
}
