// LMB 16:10 v1.4.0 for LMB 0.8.1 and 0.9.1 | GPL-3.0-or-later | deferred startup only
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

static const char build[] = "build          Xbox Series master (2944a68e7111d7d71efb2dfba3cc9d09972f0b93cbde1743ff5752bcb2fadb7a)";
static const char mode[] = "resolution     native SDR display mode ";
static const char mapped[] = "mapped at      0x";
static char session[262145];
static char reported[24]="unknown";

#include "Port.h"
#include "Universal.h"
 // Reopen only this process's redirected stdout. Never use a previous play.log.
static bool readSession(){
    HANDLE out=GetStdHandle(STD_OUTPUT_HANDLE);
    if(GetFileType(out)!=FILE_TYPE_DISK) return false;
    HANDLE h=ReOpenFile(out,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,0);
    if(h==INVALID_HANDLE_VALUE) return false;
    DWORD n=0;
    bool ok=ReadFile(h,session,sizeof(session)-1,&n,nullptr) && n && n<sizeof(session)-1;
    CloseHandle(h);
    session[n]=0;
    return ok && strlen(session)==n;
}
static const char* inspect(char* data,bool enable){
    uintptr_t base=0;
    int stage=0;
    bool nativeStage=false;
    if(engine==Engine::unknown)return "SKIP unsupported host";
    layout={};
    strcpy_s(reported,"unknown");
    for(char* line=data; *line;){
        char* end=strchr(line,'\n');
        if(!end) return "SKIP incomplete launch log";
        *end=0;
        if(end>line && end[-1]=='\r') end[-1]=0;
        if(!strncmp(line,"build ",6)){
            if(stage || strcmp(line,engine==Engine::legacy?legacyBuild:build)) return "SKIP unknown or duplicate title build";
            stage=1;
        } else if(!strncmp(line,mapped,sizeof(mapped)-1)){
            char* tail=nullptr;
            base=_strtoui64(line+sizeof(mapped)-1,&tail,16);
            if(stage!=1 || strcmp(tail," (preferred 0x140000000)")) return "SKIP mapping line";
            stage=2;
        } else if(!strncmp(line,"console ",8)){
            if(stage!=2 || layout.profile)return "SKIP duplicate or misplaced console";
            if(!strcmp(line,"console        Xbox Series S"))layout.profile= 'S';
            else if(!strcmp(line,"console        Xbox Series X"))layout.profile= 'X';
            else return "SKIP expected Xbox Series S or X";

        } else if(!strncmp(line,"hud ",4) && strstr(line,"virtual stage")){
            if(engine!=Engine::legacy)return "SKIP virtual HUD";
            nativeStage=true;
        } else if(!strncmp(line,"resolution     native SDR",25)){
            if(stage!=2 || strncmp(line,mode,sizeof(mode)-1))return "SKIP invalid or repeated display mode";
            auto dims=line+sizeof(mode)-1;
            if(strlen(dims)<sizeof reported && strspn(dims,"0123456789x")==strlen(dims))
                strcpy_s(reported,dims);
            if(!strcmp(dims,"1920x1200")){layout.w=1920;layout.h=1200;}
            else if(!strcmp(dims,"2560x1600")){layout.w=2560;layout.h=1600;}
            else return "SKIP unsupported output, expected native 1920x1200 or 2560x1600";
            stage=3;
        }
        line=end+1;
    }
    if(stage==2 && layout.profile)return "SKIP no native SDR mode, check if launcher selected a 16:9 fallback";
    if(stage!=3||!layout.native())return "SKIP no native 1920x1200 or 2560x1600 SDR mode in launch log";
    if(engine==Engine::legacy)return legacy::install(base,enable,nativeStage);
    return installModule(base,enable);
}
static bool localDxgi(){
    HMODULE dx=GetModuleHandleW(L"dxgi.dll");
    if(!dx) return false;
    wchar_t path[MAX_PATH],system[MAX_PATH];
    UINT n=GetSystemDirectoryW(system,MAX_PATH);
    DWORD m=GetModuleFileNameW(dx,path,MAX_PATH);
    if(!n || n>=MAX_PATH-10 || !m || m>=MAX_PATH) return true;
    wcscat_s(system,L"\\dxgi.dll");
    return _wcsicmp(path,system)!=0;
}
static void start(HMODULE mod){
    auto runtime=(BYTE*)GetModuleHandleW(L"larp_runtime.dll");
    engine=identify(mainImage(),runtime);
    if(engine==Engine::unknown&&!runtime)return;
    static wchar_t path[32768];
    DWORD n=GetModuleFileNameW(mod,path,32768);
    if(!n || n>=32768-10) return;
    wcscpy_s(path+n,32768-n,L".enable");
    DWORD attr=GetFileAttributesW(path);
    bool enable=attr!=INVALID_FILE_ATTRIBUTES && !(attr&FILE_ATTRIBUTE_DIRECTORY);
    wcscpy_s(path+n,32768-n,L".log");
    HANDLE log=CreateFileW(path,FILE_APPEND_DATA,FILE_SHARE_READ,nullptr,OPEN_ALWAYS,
                            FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
    if(log==INVALID_HANDLE_VALUE) return;
    BY_HANDLE_FILE_INFORMATION fi{};
    if(!GetFileInformationByHandle(log,&fi) || fi.nNumberOfLinks!=1 ||
       fi.dwFileAttributes&FILE_ATTRIBUTE_REPARSE_POINT){ CloseHandle(log); return; }
    wchar_t value[64];
#ifdef HUD
    bool oldMap=false;
    wchar_t* leaf=wcsrchr(path,L'\\');
    if(leaf && engine==Engine::legacy){
        ++leaf;
        const size_t space=32768-size_t(leaf-path);
        if(space>=sizeof(L"LMB1610MapRing.dll.enable")/sizeof(wchar_t)){
            wcscpy_s(leaf,space,L"LMB1610MapRing.dll");
            if(GetFileAttributesW(path)!=INVALID_FILE_ATTRIBUTES){
                wcscat_s(leaf,space,L".enable");
                oldMap=GetFileAttributesW(path)!=INVALID_FILE_ATTRIBUTES;
            }
        }
    }
#endif
    const char* msg;
    if(engine==Engine::unknown)msg="SKIP unsupported executable or runtime";
#ifdef HUD
    else if(oldMap)msg="SKIP move the old LMB1610MapRing.dll and its .enable out of mods";
    else if(GetEnvironmentVariableW(L"LARP_EXPERIMENTAL_VIRTUAL_HUD",value,64) ||
       GetEnvironmentVariableW(L"LARP_HUD_PLACEMENT",value,64))
        msg="SKIP native HUD override";
    else if(GetEnvironmentVariableW(L"LARP_HUD_SCALE",value,64)) msg="SKIP HUD scale override";
#endif
    else if(localDxgi() || GetModuleHandleW(L"VI-Ultrawide.dll") || GetModuleHandleW(L"VI-Ultrawide.asi"))
        msg="SKIP DXGI proxy or VI-Ultrawide";

#ifndef HUD
    else if(GetEnvironmentVariableW(L"LARP_NO_LETTERBOX",value,64)||GetEnvironmentVariableW(L"LARP_ULTRAWIDE_LETTERBOX",value,64))msg="SKIP explicit letterbox mode";
#endif
    else msg=readSession()?inspect(session,enable):"SKIP launch log unavailable or too large, use native launcher";
    SYSTEMTIME t; GetSystemTime(&t);
    char line[384];
    int len=sprintf_s(line,"%04u-%02u-%02uT%02u:%02u:%02uZ pid=%lu " COMPONENT " v1.4.0 LMB %s profile=%c output=%s %s\r\n",
        t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,GetCurrentProcessId(),
        engine==Engine::legacy?"0.8.1":engine==Engine::native?"0.9.1":"unknown",layout.profile?layout.profile:'?',reported,msg);
    DWORD written;
    if(len>0) WriteFile(log,line,len,&written,nullptr);
    CloseHandle(log);
}
BOOL WINAPI DllMain(HINSTANCE mod,DWORD reason,LPVOID){
    if(reason==DLL_PROCESS_ATTACH) start(mod);
    return TRUE;
}
