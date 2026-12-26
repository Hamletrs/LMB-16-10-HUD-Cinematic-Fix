#include "Mod.cpp"
#include <assert.h>
#include <share.h>
#ifdef HUD
static int hits;
static void WINAPI mock(Regs*,void*){hits++;}
#define RUN(en) apply(b,en,mock,mock)
#else
#define RUN(en) apply(b,en)
#endif
int wmain(int argc,wchar_t** argv){
    assert(argc==3);
    auto file=CreateFileW(argv[1],GENERIC_READ,7,nullptr,OPEN_EXISTING,0,nullptr);
    assert(file!=INVALID_HANDLE_VALUE);
    auto map=CreateFileMappingW(file,nullptr,PAGE_READONLY|SEC_IMAGE_NO_EXECUTE,0,0,nullptr);
    auto b=(BYTE*)MapViewOfFile(map,FILE_MAP_READ,0,0,0);
    assert(b&&target(b));
    auto copy=(BYTE*)VirtualAlloc(nullptr,0xb545000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
    assert(copy);
    memcpy(copy,b,4096);
    auto nt=(IMAGE_NT_HEADERS64*)(b+((IMAGE_DOS_HEADER*)b)->e_lfanew);
    auto sec=IMAGE_FIRST_SECTION(nt);
    for(int i=0;i<nt->FileHeader.NumberOfSections;i++){
        auto& h=sec[i];
        if(!strcmp((char*)h.Name,".text")||!strncmp((char*)h.Name,".nv",3))
            memcpy(copy+h.VirtualAddress,b+h.VirtualAddress,h.Misc.VirtualSize);
    }
    UnmapViewOfFile(b);CloseHandle(map);CloseHandle(file);b=copy;
    printf("target %d writable %d\n",target(b),writable(cell(b,0)));fflush(stdout);assert(target(b)&&writable(cell(b,0)));
    FILE* log=nullptr;
    log=_wfsopen(argv[2],L"rt",_SH_DENYNO);
    assert(log);
    for(int i=0;i<70;i++)assert(fgets(session+strlen(session),int(sizeof session-strlen(session)),log));
    fclose(log);
    auto result=inspect(session,false);puts(result);assert(!strcmp(result,"SKIP base"));
    assert(!common(b));
    *(DWORD*)(b+0xb06d028)=1;
    *cell(b,0)=pairSize(2160);*cell(b,1)=pairSize(1080,1920);*cell(b,2)=1;*cell(b,3)=0x3f800000;
    *cell(b,4)=84<<20;*cell(b,5)=64<<20;
    assert(!strncmp(RUN(true),"SKIP",4));
    *cell(b,1)=pairSize(1200,1920);
    assert(common(b));
#ifdef HUD
    auto slots=(Observer*)(b+0xb0ee930);
    assert(writable(slots));
    for(int i=0;i<2;i++)assert(!strcmp((char*)b+((U*)slots)[i]+2,i?"cut10c_before_592e7e":"cut10c_before_232470f"));
    assert(!strncmp(RUN(true),"SKIP",4));
    slots[0]=slots[1]=mock;
#endif
    result=RUN(false);puts(result);assert(!strncmp(result,"PROBE",5));
    assert(*cell(b,0)==pairSize(2160)&&!*cell(b,11));
    result=RUN(true);puts(result);assert(!strncmp(result,"ACTIVE",6));
    assert(!strncmp(RUN(true),"SKIP",4));
#ifdef HUD
    assert(*cell(b,0)==pairSize(2400)&&*cell(b,4)==(90<<20)&&!*cell(b,11));
    struct Map {U table; BYTE pad[0x138];float x,y;} obj{vt,{},0,0};
    Regs r{};r.rcx=(U)&obj.x;slots[0](&r,nullptr);
    r.r8=7;slots[1](&r,nullptr);assert(r.rcx==(U)&obj.x);
    for(int i=0;i<=1200;i++){
        obj.y=float(i*2);r.rcx=(U)&obj.y;slots[1](&r,nullptr);
        assert(*(float*)r.rcx==float(i*2-120)&&obj.y==float(i*2));
    }
    r.rcx=(U)&obj.y;r.r8=6;slots[1](&r,nullptr);assert(r.rcx==(U)&obj.y);
    obj.table=0;r.r8=7;slots[1](&r,nullptr);assert(r.rcx==(U)&obj.y&&hits==1205);
#else
    assert(*cell(b,11)==1&&*cell(b,0)==pairSize(2160));
#endif
    assert(*cell(b,1)==pairSize(1200,1920)&&*cell(b,3)==0x3f800000);
    puts("PASS " COMPONENT);
}
