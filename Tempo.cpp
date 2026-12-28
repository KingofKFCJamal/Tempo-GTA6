#define NOMINMAX
#include "natives.h"
#include <cmath>
#include "HudVisibility.h"
#include <cstdio>
#include <string>
#include <algorithm>
static HMODULE module;
static bool live(Entity e){return e.valid()&&ENTITY::DOES_ENTITY_EXIST(e)&&!ENTITY::IS_ENTITY_DEAD(e);}
#include <cstdarg>
#include "Wallet.h"
// The character hash of the persistent character a ped is, 0 for a ped without one.
// The game keeps every shopkeeper as a persistent character named after its shop,
// so this tells a gas station clerk from a barber where both wear one model.
static Ped asked{};static uint32_t answer=0;
static uint32_t identity(Ped c){
 if(c==asked)return answer;
 asked=c;answer=0;
 if(!nativeExists(0xE14D40F7F7B2B95Dull))return 0;
 answer=PERSCHAR::VI_GET_PERSCHAR_CHARACTER_HASH(c);
 // The hash native is verified on the character, so also ask for the one this ped is.
 if(answer||!nativeExists(0xC2AFEF69CD5E1C47ull))return answer;
 Ped character=PERSCHAR::_GET_PERSCHAR_INDEX_FROM_PED_INDEX(c);
 if(character.valid())answer=PERSCHAR::VI_GET_PERSCHAR_CHARACTER_HASH(character);
 return answer;
}
static bool noted=false;
static bool matches(Ped p,Ped c){
 if(c==p||!live(c)||!ENTITY::IS_ENTITY_A_PED(c))return false;
 auto a=ENTITY::GET_ENTITY_COORDS(p,0),v=ENTITY::GET_ENTITY_COORDS(c,0);
 float x=a.x-v.x,y=a.y-v.y,z=a.z-v.z;
 if(x*x+y*y+z*z>20.25f)return false;
 // Convenience stores and gas stations only: clerks by who they are, with the
 // models named for those shops for a clerk the game spawns without a record.
 auto model=vh::invoke<uint64_t>(0x6DEF2C9A2589560Cull,c);
 constexpr uint64_t models[]{
#include "ClerkModels.inc"
 };
 for(auto id:models)if(id==model)return true;
 constexpr uint32_t clerks[]{
#include "Clerks.inc"
 };
 auto who=identity(c);
 for(auto id:clerks)if(id==who){
  if(!noted){noted=true;char line[48];sprintf_s(line,"Tempo: shopkeeper %08X",who);logLine(line);}
  return true;
 }
 return false;
}
static bool clerk(Ped p){
 if(PED::IS_PED_IN_ANY_VEHICLE(p,0,0,0))return false;
 alignas(16) Ped target[4]{};
 if(PLAYER::GET_PLAYER_INTERACTION_TARGET_ENTITY(PLAYER::GET_PLAYER_INDEX(),(Any)target,0,0)&&target[0].valid())
  return matches(p,target[0]);
 return false;
}
#include <ctime>
struct Bag{int pills=0; long long freeAt=0;};
static std::wstring path;
static bool save(Bag b){
 auto temp=path+L".tmp";
 FILE* file=_wfopen(temp.c_str(),L"w");
 if(!file)return false;
 bool ok=fprintf(file,"%d %lld\n",b.pills,b.freeAt)>0;
 return fclose(file)==0&&ok&&MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
}
static void hud(Bag b,int seconds){
 RECT r{};GetClientRect(GetForegroundWindow(),&r);
 float u=r.right?float(r.bottom)/r.right:.5625f;
 // Reference layout in pixels at 1440p, anchored to the left safe margin. The game's
 // tray sets its tiles 168 apart, 252 units of its 4K layout (a 232-unit tile in a
 // 20-unit gap), from 12.5 past the margin: Zombix, Adrenaline, then Tempo.
 float x=.0125f+(12.5f+2.f*168.f)*u/1440.f,y=.826f;
 auto box=[&](float a,float b,float w,float h,unsigned color){
  drawRect(x+a*u/1440,y+b/1440,w*u/1440,h/1440,color);
 };
 auto rounded=[&](float a,float b,int w,int h,int radius,unsigned color){
  box(a,b+radius,w,h-2*radius,color);
  for(int i=0;i<radius;i++){
   float v=radius-i-.5f,inset=radius-sqrtf(radius*radius-v*v);
   box(a+inset,b+i,w-2*inset,1,color);
   box(a+inset,b+h-1-i,w-2*inset,1,color);
  }
 };
 constexpr unsigned white=0xFAFAFFFF;
 bool enabled=b.pills>0&&!seconds;
 box(0,0,144,144,0x11111999);
 box(1,1,142,100,0xACA69040);
 box(1,101,142,42,0x252530ED);
 // Capsule with a dark outline, split shell and gloss.
 rounded(51,13,42,80,20,0x090911DE);
 rounded(53,15,38,76,18,enabled?0xD0CDDDFF:0x64646AFF);
 rounded(53,15,38,38,18,enabled?0xF53570FF:0x77767BFF);
 box(53,34,38,18,enabled?0xF53570FF:0x77767BFF);
 box(53,51,38,2,0x16132099);
 rounded(59,22,5,60,2,enabled?0xFFFFFF82:0xFFFFFF24);
 box(66,18,11,2,0xFFFFFF55);
 char count[8];sprintf_s(count,"%d",b.pills);
 drawText(count,x+53*u/1440,y+102.f/1440,30.f/1440,white,1);
 rounded(66,104,36,36,17,0x08080BFF);
 rounded(68,106,32,32,15,0x45454AFF);
 rounded(78,111,12,22,5,0xFFF4FAFF);
 rounded(78,111,12,11,5,0xFF77ABFF);
 box(78,116,12,6,0xFF77ABFF);
 rounded(52,171,40,40,7,enabled?0xF4F4F3FF:0x626264FF);
 drawText("H",x+72*u/1440,y+175.f/1440,26.f/1440,0x09090AFF,1);
}
static void prompt(const char* label,bool active=false){
 RECT r{};if(!GetClientRect(GetForegroundWindow(),&r)||r.right<=0)return;
 float dx=1.f/r.right*r.bottom/1440.f,dy=1.f/1440;
 float x=1-58.5f*dx,y=1-287*dy;
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)if(i||j)
  drawText(label,x-(34-2*i)*dx,y+(2*j-18)*dy,28*dy,0x000000FF,2);
 drawText(label,x-34*dx,y-18*dy,28*dy,0xFFFFFFFF,2);
 unsigned fill=active?0xFAFAFAFF:0x68686AFF;
 drawRect(x-18.5f*dx,y-12.5f*dy,37*dx,25*dy,fill);
 for(int i=0;i<6;i++){
  float edge=6-sqrtf(36-(5.5f-i)*(5.5f-i));
  for(int sign:{-1,1})drawRect(x-(18.5f-edge)*dx,y+(sign*(18-i)-.5f)*dy,(37-2*edge)*dx,dy,fill);
 }
 drawText("G",x,y-15*dy,24*dy,0x090909FF,1);
}
#include "Heartbeat.h"
constexpr ULONGLONG durationMs=45000;
constexpr int audioMode=0;
static void tempoFx(ULONGLONG left){
 RECT r{};if(!GetClientRect(GetForegroundWindow(),&r)||r.right<=0)return;
 float u=float(r.bottom)/r.right;
 float fade=std::min(1.f,std::min(left/900.f,(durationMs-left)/350.f));
 float pulse=.5f+.5f*sinf(6.2831853f*Heartbeat::cycles(unsigned(durationMs-left),unsigned(left)));
 // Plum shadows overhead, warm amber below. Draw before the heartbeat.
 for(int j=0;j<96;j++){
  float y=(j+.5f)/96.f;
  float mix=std::clamp((y-.08f)/.56f,0.f,1.f);
  mix=mix*mix*(3-2*mix);
  unsigned rgb=(unsigned(66+166*mix)<<24)|(unsigned(23+95*mix)<<16)|(unsigned(83-47*mix)<<8);
  float opacity=34+68*(1-y)*(1-y)+12*y*y;
  drawRect(0,j/96.f,1,1.f/96,rgb|unsigned(opacity*fade));
 }
 for(int i=0;i<20;i++){
  float a=1-i/20.f;
  unsigned color=0xC4083700u|unsigned((105+22*pulse)*a*a*fade);
  float h=.008f+.0005f*pulse,w=h*u;
  drawRect(i*w,0,w,1,color);
  drawRect(1-(i+1)*w,0,w,1,color);
  drawRect(0,i*h,1,h,color);
  drawRect(0,1-(i+1)*h,1,h,color);
 }
}
#include "ViseToast.h"
#include "Pill.h"
void run(){
 wchar_t name[MAX_PATH]{};
 GetModuleFileNameW(module,name,MAX_PATH);
 path=std::wstring(name)+L".txt";
 std::wstring ini(name);
 ini=ini.substr(0,ini.find_last_of(L"."))+L".ini";
 bool heartbeatEnabled=true,slowAudioEnabled=true;
 // Import the final saved inventory from the old plugin once.
 auto legacy=ini.substr(0,ini.find_last_of(L"\\/")+1)+L"Adrenaline.asi.txt";
 if(GetFileAttributesW(path.c_str())==INVALID_FILE_ATTRIBUTES&&GetFileAttributesW(legacy.c_str())!=INVALID_FILE_ATTRIBUTES){
  if(!CopyFileW(legacy.c_str(),path.c_str(),TRUE)){logLine("Tempo: inventory migration failed");return;}
 }
 Bag b;
 if(auto file=_wfopen(path.c_str(),L"r")){
  bool ok=fscanf_s(file,"%d %lld",&b.pills,&b.freeAt)>=1&&b.pills>=0&&b.pills<=5;
  fclose(file);
  if(!ok){logLine("Tempo: invalid inventory");return;}
 }
 ULONGLONG end=0,until=0;
 HudVisibility visibility{};
 bool g=false,h=false,seller=false;
 const char* note="";
 Ped owner{};
 ULONGLONG nextWarning=0;
 ULONGLONG now=1,lastTick=GetTickCount64();
 tempoAnim::Dose dose;
 bool focused=false,queued=false;
 ULONGLONG released=0;
 for(;;){
  scriptWait(0);
  auto tick=GetTickCount64(),delta=tick-lastTick;lastTick=tick;
  DWORD id=0;GetWindowThreadProcessId(GetForegroundWindow(),&id);
  bool foreground=id==GetCurrentProcessId();
  if(foreground&&focused&&delta<500)now+=delta;
  focused=foreground;
  if(!focused){dose.cancel();queued=false;heart.stop();seller=false;until=0;g=h=true;continue;}
  Ped p=PLAYER::PLAYER_PED_ID();
  bool ready=live(p);
  bool buy=g,use=h;
  g=(GetAsyncKeyState('G')&32768)!=0;h=(GetAsyncKeyState('H')&32768)!=0;
  buy=g&&!buy;use=h&&!use;
  if(end&&(!ready||now>=end||owner!=p)){heart.stop();if(slowAudioEnabled)AUDIO::DEACTIVATE_AUDIO_SLOWMO_MODE(audioMode);MISC::SET_TIME_SCALE(1.f);end=0;}
  if(!ready||owner!=p){dose.cancel();queued=false;}
  if(!ready){seller=false;continue;}
  bool gameplay=visibility.gameplay();
  if(!gameplay){dose.cancel();queued=false;heart.stop();seller=false;until=0;if(end)MISC::SET_TIME_SCALE(.35f);continue;}
  bool tab=(GetAsyncKeyState(VK_TAB)&0x8000)!=0;
  bool alt=(GetAsyncKeyState(VK_MENU)&0x8000)!=0;
  if(alt)queued=false;
  const bool tileVisible=tab&&!alt&&quickSelectVisible();
  bool activate=false;
  if(queued&&!tab){
   if(!released)released=now;
   if(!quickSelectVisible()||now-released>=350){
    queued=false;
    activate=b.pills>0&&!end;
   }
  }else released=0;
  use=use&&tileVisible&&!dose.requested;
  seller=clerk(p);
  const long long stamp=std::time(nullptr);
  const bool waiting=b.freeAt>stamp;
  auto message=[&](const char* s){note=s;until=now+1600;};
  auto commit=[&](Bag a){if(!save(a)){message("Inventory write failed");return false;}b=a;return true;};
  int64_t cash=-1;
  bool known=seller&&wallet::balance(&cash)&&cash>=0;
  if(buy&&seller){
   if(b.pills==5)message("Inventory full");
   else if(!known)message("Wallet unavailable");
   else if(cash<=25){if(!waiting&&commit({b.pills+1,stamp+300})){until=0;tempoNotice("+1 Tempo");}}

   else if(save(b)){
    int64_t before=0,after=0;
    if(wallet::spend(p,cash-25,&before,&after)==wallet::Result::Ok&&after==cash-25){
     ++b.pills;
     if(save(b)){until=0;tempoNotice("+1 Tempo");}
     else message("Pill in memory only - save failed");
    }else message("Payment could not be verified");
   }else message("Inventory write failed");
  }else if(use&&end){
   if(now>=nextWarning){tempoNotice("Tempo already active");nextWarning=now+4000;}
  }else if(use&&!end){
   if(!b.pills)message("Find a store clerk");
   else if(!queued){owner=p;queued=true;released=0;}
  }
  if(activate)dose.begin(p,now);
  if((activate||dose.requested)&&dose.ready(p,now)){
    if(commit({b.pills-1,b.freeAt})){
     heartbeatEnabled=GetPrivateProfileIntW(L"Audio",L"Heartbeat",1,ini.c_str())!=0;
     slowAudioEnabled=GetPrivateProfileIntW(L"Audio",L"SlowMotionAudio",1,ini.c_str())!=0;
     end=now+durationMs;
     if(!viseToast::show("Tempo slows time for 45 seconds. The red pulse speeds up as the effect wears off.",true))logLine("Tempo: activation tip unavailable");
     if(slowAudioEnabled)AUDIO::ACTIVATE_AUDIO_SLOWMO_MODE(audioMode);
    }
  }
  if(end)MISC::SET_TIME_SCALE(.35f);
  if(end){if(heartbeatEnabled)heart.update(unsigned(durationMs-(end-now)),unsigned(end-now));tempoFx(end-now);}
  if(tileVisible)hud(b,end?int((end-now+999)/1000):0);
  if(seller){
   if(now<until)prompt(note);
   else if(b.pills>=5)prompt("INVENTORY FULL");
   else if(!known)prompt("WALLET UNAVAILABLE");
   else if(cash<=25&&waiting){
    long long sec=b.freeAt-stamp;
    char line[64];sprintf_s(line,"FREE TEMPO  %lld:%02lld",sec/60,sec%60);
    prompt(line);
   }else prompt(cash<=25?"TEMPO  FREE":"TEMPO  $25",true);
  }
 }
}
BOOL WINAPI DllMain(HMODULE m,DWORD reason,LPVOID){
 if(reason==DLL_PROCESS_ATTACH){module=m;DisableThreadLibraryCalls(m);scriptRegister(m, [](){
        // Some hosts start fibers before the native table is populated.
        // Bound the delay for hosts without this particular timer hash.
        for (int tries=0; tries<120 && !nativeExists(0x582C0998B0981713ull); ++tries)
            scriptWait(0);
        logLine("Tempo: runner preview entering run");
        run();
    });}
 if(reason==DLL_PROCESS_DETACH)scriptUnregister(m);
 return TRUE;
}
























