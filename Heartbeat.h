#pragma once
#include <mmsystem.h>
#pragma comment(lib,"winmm.lib")

// One paired beat per vignette cycle. Private output avoids interrupting
// other plugins' PlaySound effects. No callback or background thread.
struct Heartbeat {
 static constexpr unsigned rate=24000;
 // Integrated tempo: 50 BPM, then a linear rise to 150 BPM over 15 seconds.
 static float cycles(unsigned ms,unsigned left){
  float ramp=left<15000?float(15000-left):0.f;
  return (ms+ramp*ramp/15000.f)/1200.f;
 }
 HWAVEOUT device=nullptr;
 WAVEHDR block{};
 short pcm[rate*3/10]{};
 int last=-1;
 bool failed=false;
 bool open(){
  if(device)return true;
  if(failed)return false;
  WAVEFORMATEX fmt{WAVE_FORMAT_PCM,1,rate,rate*2,2,16,0};
  if(waveOutOpen(&device,WAVE_MAPPER,&fmt,0,0,CALLBACK_NULL)!=MMSYSERR_NOERROR){
   device=nullptr;failed=true;logLine("Tempo: heartbeat output unavailable");return false;
  }
  block.lpData=reinterpret_cast<LPSTR>(pcm);
  block.dwBufferLength=sizeof(pcm);
  if(waveOutPrepareHeader(device,&block,sizeof(block))!=MMSYSERR_NOERROR){
   waveOutClose(device);device=nullptr;failed=true;logLine("Tempo: heartbeat buffer unavailable");return false;
  }
  return true;
 }
 void stop(){
  last=-1;
  if(!device)return;
  waveOutReset(device);
  waveOutUnprepareHeader(device,&block,sizeof(block));
  waveOutClose(device);device=nullptr;block={};
 }
 static float thump(float t,float hz,float decay){
  if(t<0 || t>=.24f)return 0;
  float phase=6.2831853f*(hz*t+1.15f*(1-expf(-32*t)));
  float envelope=(1-expf(-140*t))*expf(-decay*t)*std::min(1.f,(.24f-t)*60);
  return envelope*(sinf(phase)+.34f*sinf(2*phase)+.11f*sinf(3*phase));
 }
 void update(unsigned ms,unsigned left){
  if(!open())return;
  if(left<230)return;
  float beat=cycles(ms+40,left-40)-.25f;
  int cycle=int(beat);
  if(beat<0||cycle==last||beat-cycle>.20f)return;
  last=cycle;
  if(block.dwFlags&WHDR_INQUEUE)return;
  for(unsigned i=0;i<rate*3/10;i++){
   float t=float(i)/rate;
   float fade=std::min(1.f,(.30f-t)*30.f);
   pcm[i]=short(13400*fade*(thump(t,54,19)+.70f*thump(t-.145f,68,24)));
  }
  if(waveOutWrite(device,&block,sizeof(block))!=MMSYSERR_NOERROR){
   stop();failed=true;logLine("Tempo: heartbeat playback failed");
  }
 }
};
static Heartbeat heart;



