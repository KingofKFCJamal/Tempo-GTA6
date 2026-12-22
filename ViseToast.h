#pragma once
// Tempo adaptation of VISE core/src/game_ui.cpp, types 4 and 11.
// Copyright (c) 2026 letilav0. See LICENSES/VISE-LICENSE.txt.
namespace viseToast {
static bool verified(unsigned char* b){
 struct Check { unsigned offset; const char* bytes; size_t length; };
 #define CHECK(off,bytes) {off,bytes,sizeof(bytes)-1}
 static const Check checks[]={
 CHECK(0x1390610,"\x48\x8B\x05"), CHECK(0x1390617,"\xC3"),
 CHECK(0x1CA1CD0,"\x56\x57\x55\x53\x48\x83\xEC\x38\x4C\x89\xC6\x45\x8B\x40\x34"),
 CHECK(0x4F97130,"\xBA\x10\x00\x00\x00\xE9"),
 CHECK(0xC1B970,"\x56\x57\x48\x83\xEC\x28\x48\x89\xCE\x48\x89\xD1\xBA\xFF\xFF\xFF\xFF"),
 CHECK(0x4B40,"\x41\x57\x41\x56\x56\x57\x55\x53\x48\x83\xEC\x28\x8B\x69\x1C"),
 CHECK(0x4D9DAB0,"\x48\x8B\x01\xFF\x49\x10\x75\x2A\x49\xB8\x00\x00\x00\x00\xFF\xFF"),
 CHECK(0x5A7A130,"\x56\x48\x83\xEC\x20\xBA\x0B\x00\x00\x00\x48\x89\xCE\xE8")};
 #undef CHECK
 if(!b||getGameVersion()!=1794606036u)return false;
 for(auto& c:checks)if(memcmp(b+c.offset,c.bytes,c.length))return false;
 return true;
}
static bool post(unsigned char* b,const char* line,bool tip){
 if(tip&&memcmp(b+0x237EA50,"\x56\x48\x83\xEC\x20\xBA\x04\x00\x00\x00\x48\x89\xCE\xE8",14))return false;
 auto manager=reinterpret_cast<void*(*)()>(b+0x1390610)();
 if(!manager)return false;
 auto r=static_cast<unsigned char*>(reinterpret_cast<void*(*)(uint64_t)>(b+0x4F97130)(0x68));
 if(!r)return false;
 reinterpret_cast<void*(*)(void*)>(b+(tip?0x237EA50:0x5A7A130))(r);
 memset(r+0x34,0,16);
 uint32_t kind=tip?4:11;float seconds=tip?6.f:3.5f;
 if(tip){uint32_t category=0xEDE11BCFu;memcpy(r+0x34,&category,4);}
 memcpy(r+0x48,&kind,4);memcpy(r+0x4C,&seconds,4);
 reinterpret_cast<void(*)(void*,const char*)>(b+0xC1B970)(r+0x60,line);
 return reinterpret_cast<uint32_t(*)(void*,uint32_t,void*)>(b+0x1CA1CD0)(manager,kind,r)!=0;
}
static bool show(const char* line,bool tip=false){
 static bool disabled=false;
 if(disabled)return false;
 auto b=static_cast<unsigned char*>(getGameBase());
 bool ok=false;
 __try{
  if(!verified(b)){disabled=true;return false;}
  auto lock=b+0xAAD44E0;
  reinterpret_cast<void(*)(void*)>(b+0x4B40)(lock);
  __try{ok=post(b,line,tip);}
  __finally{reinterpret_cast<void(*)(void*)>(b+0x4D9DAB0)(lock);}
 }__except(EXCEPTION_EXECUTE_HANDLER){disabled=true;}
 return ok;
}
}
static void tempoNotice(const char* line){
 if(!viseToast::show(line)){logLine("Tempo: native toast unavailable");logLine(line);}
}

