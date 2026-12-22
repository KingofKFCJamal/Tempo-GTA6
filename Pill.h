#pragma once
// ScriptedAnimParams from VISE plugins/vise-menu/src/anim_player.hpp
// Copyright (c) 2026 letilav0, MIT. See LICENSES/VISE-LICENSE.txt.
namespace tempoAnim {
struct alignas(16) ScriptedAnimParams {
    uint64_t header = 0u;              // +0x00: reserved 8-byte header (unread)
    uint32_t anim_dict_hash = 0u;      // +0x08: JOAAT32 anim dict hash ([r14+0x70])
    uint32_t anim_clip_hash = 0u;      // +0x0C: JOAAT32 anim clip hash ([r14+0x74])
    float    start_phase = 0.0f;       // +0x10: initial phase [0..1] ([r14+0x78], SetPhase)
    float    playback_rate = 1.0f;     // +0x14: speed multiplier ([r14+0x7C], SetRate)
    float    weight = 1.0f;            // +0x18: blend weight [0..1] ([r14+0x94])
    uint32_t filter_hash = 0u;         // +0x1C: JOAAT32 bone/frame filter hash ([r14+0xC0], SetFilter)
    float    blend_in_duration = 0.25f;// +0x20: blend-in duration in seconds ([task+0xA94]/[r14+0xDC])
    float    blend_out_duration = 0.25f;// +0x24: blend-out duration in seconds ([task+0xA98]/[r14+0xFC])
    int32_t  duration_ms = -1;         // +0x28: duration in ms (-1 = full/loop, [r14+0x1A0])
    uint8_t  pad_2c[0x0C]{};           // +0x2C..+0x37: sync/time flags ([r14+0x1C4]) & extra flags ([task+0x518])
    uint64_t anim_flags = 0u;          // +0x38: eAnimFlags 64-bit bitfield ([task+0x500])
    uint64_t secondary_flags = 0u;     // +0x40: secondary anim flags ([task+0x510])
    uint64_t ik_control_flags = 0u;    // +0x48: eIkControlFlags 64-bit bitfield ([task+0x508])
    float    blend_in_override = -1.0f;// +0x50: [task+0xAA0]; <0 lets State 0 (0x0111638E) use +0x20
    uint32_t pad_54 = 0u;              // +0x54: [task+0xAF8]
    float    initial_pos[3]{};         // +0x58: optional world position
    uint32_t pad_64 = 0u;              // +0x64
    float    initial_rot[3]{};         // +0x68: optional world rotation (degrees)
    uint32_t pad_74 = 0u;              // +0x74
    uint32_t facial_clip_hash = 0u;    // +0x78: optional facial clip hash ([r14+0x19C])
    uint32_t pad_7c[3]{};              // +0x7C..+0x87 (+0x7C -> [r14+0x188])
    uint8_t  b_flag = 0u;              // +0x88: b_use_clip_set (0 = anim dict mode, 1 = clip set mode)
    uint8_t  pad_89[7]{};              // +0x89..+0x8F
};

static_assert(sizeof(ScriptedAnimParams) == 0x90u, "ScriptedAnimParams must be 0x90 bytes");
// References the installed game's ambient@iteminteraction@take@pills@male@quick@rh or lh.
// Only the actor clip is played. No inventory actions are sent to the game.
struct Dose {
 ScriptedAnimParams params{};
 ULONGLONG start=0;
 bool requested=false,playing=false,seen=false;
 void cancel(){
  if(requested)STREAMING::REMOVE_ANIM_DICT(params.anim_dict_hash);
  requested=playing=seen=false;
 }
 void begin(Ped p,ULONGLONG now){
  bool left=WEAPON::IS_PED_ARMED(p,7);
  params=ScriptedAnimParams{};
  params.anim_dict_hash=left?0xe2c07c1cu:0x6525865cu;
  params.anim_clip_hash=left?0x9b852dc6u:0xbbe14cebu;
  params.anim_flags=0x30;params.secondary_flags=1;
  params.blend_in_duration=.12f;params.blend_out_duration=.16f;
  start=now;
  if(getGameVersion()!=1794606036u||!STREAMING::DOES_ANIM_DICT_EXIST(params.anim_dict_hash)){
   logLine("Tempo: quick pill dictionary unavailable");return;
  }
  STREAMING::REQUEST_ANIM_DICT(params.anim_dict_hash);requested=true;
 }
 bool ready(Ped p,ULONGLONG now){
  if(!requested)return true;
  if(!playing&&(PED::IS_PED_IN_ANY_VEHICLE(p,0,0,0)||PED::IS_PED_RAGDOLL(p)||PED::IS_PED_SWIMMING(p)||PED::IS_PED_CLIMBING(p))){
   cancel();return true;
  }
  if(!playing){
   if(!STREAMING::HAS_ANIM_DICT_LOADED(params.anim_dict_hash)){
    if(now-start<1500)return false;
    logLine("Tempo: pill animation load timeout");cancel();return true;
   }
   auto pos=ENTITY::GET_ENTITY_COORDS(p,0),rot=ENTITY::GET_ENTITY_ROTATION(p,2);
   memcpy(params.initial_pos,&pos,12);memcpy(params.initial_rot,&rot,12);
   TASK::PLAY_ENTITY_SCRIPTED_ANIM(p,(Any)&params);
   playing=true;start=now;return false;
  }
  bool active=ENTITY::IS_ENTITY_PLAYING_ANIM(p,params.anim_dict_hash,params.anim_clip_hash,3);
  if(active&&!seen){seen=true;logLine("Tempo: quick pill animation playing");}
  // Never start slow motion during the clip. Timeout only applies before playback.
  if(active)return false;
  if(!seen && now-start<2500)return false;
  if(!seen)logLine("Tempo: pill playback unconfirmed");
  cancel();return true;
 }
};
}

