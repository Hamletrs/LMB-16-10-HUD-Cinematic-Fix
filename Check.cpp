#include "Mod.cpp"
#include <assert.h>
#include <initializer_list>
#ifdef HUD
bool runCinema(BYTE*,Layout);
static int hits;
static void WINAPI mock(Regs*,void*){hits++;}
#define RUN(en) apply(b,en,mock,mock)
#else
#define RUN(en) apply(b,en)
#endif
int wmain(int argc,wchar_t** argv){
    assert(argc==2);
    engine=Engine::native;
    sprintf_s(session,"%s\n",legacyBuild);
    assert(strstr(inspect(session,true),"SKIP unknown"));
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
    // A fake address stops inspection just before process-specific activation.
    auto gate=[](char model,int w,int h,const char* extra){
        char lines[2048];
        sprintf_s(lines,"%s\nmapped at      0x10000 (preferred 0x140000000)\nconsole        Xbox Series %c\n%s%s%dx%d\n",build,model,extra,mode,w,h);
        return inspect(lines,false);
    };
    for(char model:{'S','X'}){
        struct Mode {int w,h;};
        const Mode excluded[]={{1664,936},{2560,1080},{2560,1440},{3440,1440},{3840,1600},{3840,2160},{5120,1440},{5120,2160}};
        for(auto dim:excluded)assert(strstr(gate(model,dim.w,dim.h,""),"unsupported output"));
        for(int w:{1280,1680,2304,2880,3840})
            assert(strstr(gate(model,w,w*10/16,""),"unsupported output"));
        assert(strstr(gate(model,1920,1080,""),"unsupported output"));
        assert(strstr(gate(model,1280,720,""),"unsupported output"));
        assert(strstr(gate(model,1920,1200,"hud            virtual stage\n"),"virtual HUD"));
        assert(strstr(gate(model,1920,1200,"console        Xbox Series S\n"),"duplicate"));
    }
    assert(strstr(gate('Z',1920,1200,""),"expected Xbox"));
    sprintf_s(session,"%s\nmapped at      0x10000 (preferred 0x140000000)\nconsole        Xbox Series S\nresolution     match_monitor: 1280x720 (monitor 1280x800)\n",build);
    assert(strstr(inspect(session,false),"16:9 fallback"));
    assert(strstr(gate('X',1280,800,""),"unsupported output")&&!strcmp(reported,"1280x800"));
    Layout small{'S',1280,800};
    assert(!small.native()&&small.stage()==2400&&small.ringOffset()==120);
#ifdef HUD
    for(bool cinemaFirst:{true,false})
#endif
    for(char model:{'S','X'})for(int width:{1920,2560}){
    int height=width*10/16;
    assert(strstr(gate(model,width,height,""),"launch address mismatch"));
    assert(layout.profile==model&&layout.w==width&&layout.h==height);
    LONG64 before=(width==1920?84LL:98LL)<<20,after=(width==1920?90LL:104LL)<<20;
    assert(layout.bytes(2160)==before&&layout.bytes(layout.stage())==after);
    assert(layout.ringOffset()*width/3840==height/20);
    printf("Series %c %dx%d pool %lld -> %lld MiB offset %d px\n",model,width,height,before>>20,after>>20,height/20);
    *(DWORD*)(b+0xb06d028)=0;
    assert(!common(b));
    *(DWORD*)(b+0xb06d028)=1;
    *cell(b,0)=pairSize(2160);*cell(b,1)=pairSize(1080,1920);*cell(b,2)=1;*cell(b,3)=0x3f800000;
    *cell(b,4)=model=='S'?before:82LL<<20;
    *cell(b,5)=model=='X'?before:64LL<<20;
    *cell(b,11)=0;
    assert(!strncmp(RUN(true),"SKIP",4));
    *cell(b,1)=pairSize(height,width);
    assert(common(b));
#ifdef HUD
    auto slots=(Observer*)(b+0xb0ee930);
    assert(writable(slots));
    U saved[2];memcpy(saved,slots,sizeof saved);
    for(int i=0;i<2;i++)assert(!strcmp((char*)b+((U*)slots)[i]+2,i?"cut10c_before_592e7e":"cut10c_before_232470f"));
    assert(!strncmp(RUN(true),"SKIP",4));
    slots[0]=slots[1]=mock;
#endif
    for(int id:{1,2,3}){
        auto value=*cell(b,id);*cell(b,id)=0;
        assert(!strncmp(RUN(true),"SKIP",4));*cell(b,id)=value;
    }
#ifdef HUD
    for(int id:{0,4,5,6,7}){
        auto value=*cell(b,id);*cell(b,id)=value+1;
        assert(!strncmp(RUN(true),"SKIP",4));*cell(b,id)=value;
        assert(slots[0]==mock&&slots[1]==mock);
    }
    *cell(b,11)=1;assert(!strncmp(RUN(false),"PROBE",5));*cell(b,11)=0;
#else
    *cell(b,11)=1;assert(!strncmp(RUN(true),"SKIP",4));*cell(b,11)=0;
    *cell(b,0)=pairSize(2400);*cell(b,layout.poolSlot())=after;
    assert(!strncmp(RUN(false),"PROBE",5));
    *cell(b,0)=pairSize(2160);*cell(b,layout.poolSlot())=before;
#endif
    auto result=RUN(false);puts(result);assert(!strncmp(result,"PROBE",5));
    assert(*cell(b,0)==pairSize(2160)&&!*cell(b,11));
    BYTE expected[35*32];
    memcpy(expected,b+0xb06d040,sizeof expected);
    auto expectCell=[&](int i,LONG64 val){memcpy(expected+16+32*i,&val,8);};
    expectCell(11,1);
#ifdef HUD
    expectCell(0,pairSize(2400));expectCell(layout.poolSlot(),after);
    if(cinemaFirst)assert(runCinema(b,layout));
#endif
    result=RUN(true);puts(result);assert(!strncmp(result,"ACTIVE",6));
    assert(!strncmp(RUN(true),"SKIP",4));
#ifdef HUD
    if(!cinemaFirst)assert(runCinema(b,layout));
    assert(*cell(b,0)==pairSize(2400)&&*cell(b,layout.poolSlot())==after&&*cell(b,11)==1);
    puts(cinemaFirst?"PASS Cinematic then HUD":"PASS HUD then Cinematic");
    assert(*cell(b,9-layout.poolSlot())==(model=='S'?64LL<<20:82LL<<20));
    hits=0;
    struct Map {U table; BYTE pad[0x138];float x,y;} obj{vt,{},0,0};
    Regs r{};r.rcx=(U)&obj.x;slots[0](&r,nullptr);
    r.r8=7;slots[1](&r,nullptr);assert(r.rcx==(U)&obj.x);
    for(int i=0;i<=height;i++){
        obj.y=float(i)*2400.f/float(height);float initial=obj.y;r.rcx=(U)&obj.y;slots[1](&r,nullptr);
        assert(*(float*)r.rcx==initial-120.f&&obj.y==initial);
    }
    r.rcx=(U)&obj.y;r.r8=6;slots[1](&r,nullptr);assert(r.rcx==(U)&obj.y);
    obj.table=0;r.r8=7;slots[1](&r,nullptr);assert(r.rcx==(U)&obj.y&&hits==height+5);
    obj.table=vt;slots[1](&r,nullptr);assert(r.rcx==(U)&obj.y);
    r.rcx=(U)&obj.x;slots[0](&r,nullptr);
    r.rcx=0;slots[0](&r,nullptr);
    r.rcx=(U)&obj.y;slots[1](&r,nullptr);assert(r.rcx==(U)&obj.y);
    memcpy(slots,saved,sizeof saved);
#else
    assert(*cell(b,11)==1&&*cell(b,0)==pairSize(2160));
#endif
    assert(*cell(b,1)==pairSize(height,width)&&*cell(b,3)==0x3f800000);
    assert(!memcmp(expected,b+0xb06d040,sizeof expected));
    puts("PASS " COMPONENT);
}
    VirtualFree(copy,0,MEM_RELEASE);
}
