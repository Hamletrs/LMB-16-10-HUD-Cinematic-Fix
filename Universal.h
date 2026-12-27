// Hamletrs | GPL-3.0-or-later. Only one engine may match per launch.
enum class Engine {unknown,legacy,native};
static Engine identify(BYTE* exe,BYTE* runtime){
    if(!exe)return Engine::unknown;
    if(runtime)return target(exe)&&image(runtime,0x6B2FDC8B,0x55CD000)?Engine::native:Engine::unknown;
    return image(exe,0x6B28D0D3,0x4F7C000)||image(exe,0x6B28CEED,0x4FA0000)?
        Engine::legacy:Engine::unknown;
}
static Engine engine=Engine::unknown;
static const char legacyBuild[]="build          Xbox Series master (b99f876b74d4a77f03af5f878223b27bd647b5c35a79d5decd9f716504239e93)";
namespace legacy {
#ifdef HUD
#include "legacy/Static.h"
#include "legacy/Ring.h"
#else
#include "legacy/Cinema.h"
#endif
static const char* install(U base,bool enable,bool nativeStage){
    if(!layout.native())return "SKIP unsupported profile or output";
#ifdef HUD
    if(nativeStage)return layout.profile=='X'?"NATIVE LMB virtual HUD detected, leaving HUD and map to LMB":"SKIP unexpected virtual HUD";
    if(GetModuleHandleW(L"LMB1610MapRing.dll"))return "SKIP standalone map plugin loaded";
    auto state=applyLayout(base,false);
    if(strncmp(state,"PROBE",5))return state;
    auto b=(BYTE*)base;
    if(!same(b,yCall-12,setterSite,sizeof setterSite)||!same(b,bindCall-15,bindSite,sizeof bindSite)
        ||!same(b,setter,setCode,sizeof setCode)||!same(b,binder,bindCode,sizeof bindCode))return "SKIP map conflict";
    if(!enable)return "PROBE HUD and reticle ready";
    state=applyLayout(base,true);
    if(strncmp(state,"ACTIVE",6))return state;
    auto ring=applyRing(base,true);
    if(!strncmp(ring,"ACTIVE",6))return "ACTIVE HUD 3840x2400 map Y -120 UI units";
    if(!strncmp(ring,"ERROR",5))return ring;
    return !strncmp(applyLayout(base,true,true),"ACTIVE",6)?"SKIP map unavailable, layout restored":"ERROR layout rollback, exit game";
#else
    (void)nativeStage;
    return applyHeight(base,enable);
#endif
}
}
