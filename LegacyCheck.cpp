#define HUD
#define HUD_TEST
#include "Mod.cpp"
#include <assert.h>
#include <initializer_list>
const char* testCinema(char*,bool);
struct Mapping{
    HANDLE file,section;BYTE* ptr;
    explicit Mapping(const wchar_t* name){
        file=CreateFileW(name,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
            nullptr,OPEN_EXISTING,0,nullptr);
        assert(file!=INVALID_HANDLE_VALUE);
        section=CreateFileMappingW(file,nullptr,PAGE_READONLY|SEC_IMAGE,0,0,nullptr);
        if(!section)fprintf(stderr,"mapping error %lu\n",GetLastError());
        assert(section);
        ptr=(BYTE*)MapViewOfFile(section,FILE_MAP_READ,0,0,0);assert(ptr);
    }
    ~Mapping(){UnmapViewOfFile(ptr);CloseHandle(section);CloseHandle(file);}
};
static void simulate(BYTE* p,const void* data,size_t n){
    DWORD prev,tmp;
    assert(VirtualProtect(p,n,PAGE_EXECUTE_READWRITE,&prev));
    memcpy(p,data,n);
    assert(VirtualProtect(p,n,prev,&tmp));
}
static DWORD prot(BYTE* p){MEMORY_BASIC_INFORMATION i{};assert(VirtualQuery(p,&i,sizeof i));return i.Protect;}
static void setFloat(float* p,float f){*p=f;}
static float readFloat(float* p,int second,int kind,int fourth,int fifth){
    assert(second==44 && (kind==7 || kind==1) && fourth==90 && fifth==64);
    return *p;
}
static void run(const wchar_t* name,char model,int width,bool first,bool delegated){
    using namespace legacy;
    Mapping retail(name);BYTE* b=retail.ptr;
    int height=width*10/16;
    auto base=(uintptr_t)b;
    auto test=[&](bool cinema,bool on,const char* title=legacyBuild){
        char text[1024];
        sprintf_s(text,"%s\r\n%s%llx (preferred 0x140000000)\r\nconsole        Xbox Series %c\r\n%s%s%dx%d\r\n",
            title,mapped,base,model,delegated?"hud            experimental virtual stage 3840x2400 (66 verified patches)\r\n":"",mode,width,height);
        return cinema?testCinema(text,on):inspect(text,on);
    };
    for(auto bad:{"1280x800","1920x1080","2560x1440","3840x2400"}){
        char line[1024];
        sprintf_s(line,"%s\n%s%llx (preferred 0x140000000)\nconsole        Xbox Series %c\n%s%s\n",legacyBuild,mapped,base,model,mode,bad);
        char copy[1024];strcpy_s(copy,line);
        assert(strstr(inspect(line,true),"unsupported output")&&strstr(testCinema(copy,true),"unsupported output"));
    }
    assert(strstr(test(false,true,build),"SKIP unknown"));
    assert(strstr(test(true,true,build),"SKIP unknown"));
    assert(!memcmp(b+writer,uiCode,sizeof uiCode)&&!memcmp(b+legacy::target,planeCode,sizeof planeCode));
    assert(b[cave]==0xcc&&b[copySite]==0xc5&&b[pool]==0xb8&&b[pool+5]==0xb9);
    DWORD saved[]={prot(b+cave),prot(b+writer),prot(b+pool),prot(b+bindCall),prot(b+0x1914942)};
    BYTE output[8];int dims[]={width,height};memcpy(output,dims,8);
    BYTE stage[sizeof stageTemplate];memcpy(stage,stageTemplate,sizeof stage);memcpy(stage+34,output,8);
    DWORD stock=width==1920?84<<20:98<<20;
    DWORD active=width==1920?90<<20:104<<20;
    auto field=b+pool+(model=='S'?1:6);
    simulate(b+modeSite,output,8);
    if(!delegated){
        assert(!strncmp(test(false,true),"SKIP",4));
        simulate(b+cave,stage,sizeof stage);simulate(b+copySite,copyJump,sizeof copyJump);
        simulate(field,&stock,4);
    }
    assert(!strncmp(test(true,false),"PROBE",5));
    if(first)assert(!strncmp(test(true,true),"ACTIVE",6));
    if(delegated){
        assert(!strncmp(test(false,true),"NATIVE",6));
        assert(b[cave]==0xcc&&!memcmp(b+writer,uiCode,sizeof uiCode));
    }else{
        auto ready=[&](){assert(!strncmp(test(false,false),"PROBE",5));};
        ready();
        BYTE bad=0;simulate(b+bindCall,&bad,1);
        assert(strstr(test(false,true),"SKIP map conflict"));simulate(b+bindCall,bindSite+15,1);
        for(int k=0;k<3;k++){
            failAt=k;assert(!strncmp(test(false,true),"SKIP",4));ready();
        }
        failAt=-1;forceRollback=true;
        assert(strstr(test(false,true),"layout restored"));ready();forceRollback=false;
        assert(!strncmp(test(false,true),"ACTIVE",6));
        assert(!strncmp(test(false,true),"SKIP",4));
        assert(!memcmp(field,&active,4)&&!memcmp(b+cave+21,newHeight,2));
        assert(!memcmp(b+writer+7,loadHeight,7)&&!memcmp(b+cave+34,output,8));
        int sy,by;memcpy(&sy,b+yCall+1,4);memcpy(&by,b+bindCall+1,4);
        auto start=base+yCall+5+sy;auto bind=base+bindCall+5+by;
        auto state=(State*)(start+4096);
        assert(bind-start==(uintptr_t)RingBind-(uintptr_t)RingStart&&state->set==base+setter&&
            state->bind==base+binder&&state->vt==base+table);
        // Only the mod's assembly runs. Endpoints are mocks.
        state->set=(uintptr_t)&setFloat;state->bind=(uintptr_t)&readFloat;
        auto set=(decltype(&setFloat))start;auto show=(decltype(&readFloat))bind;
        struct Handler{uintptr_t id;BYTE pad[0x138];float x,y;} h{base+table,{},1920.f,1200.f};
        assert(show(&h.y,44,7,90,64)==1200.f);
        for(int py=0;py<=height;py++){
            float real=float(py)*2400.f/float(height);set(&h.y,real);
            assert(show(&h.y,44,7,90,64)==real-120.f&&h.y==real&&show(&h.x,44,7,90,64)==1920.f);
        }
        assert(show(&h.y,44,1,90,64)==2400.f);
        h.id=0;assert(show(&h.y,44,7,90,64)==2400.f);
        VirtualFree((void*)start,0,MEM_RELEASE);
    }
    if(!first)assert(!strncmp(test(true,true),"ACTIVE",6));
    assert(strstr(test(true,true),"already active"));
    assert(!memcmp(b+modeSite,output,8));
    if(!delegated){
        DWORD inactive=model=='S'?64<<20:82<<20;
        assert(!memcmp(b+pool+(model=='S'?6:1),&inactive,4));
    }
    assert(saved[0]==prot(b+cave)&&saved[1]==prot(b+writer)&&saved[2]==prot(b+pool)&&
        saved[3]==prot(b+bindCall)&&saved[4]==prot(b+0x1914942));
    printf("PASS 081 %c %dx%d %s first, %s\n",model,width,height,first?"Cinema":"HUD",delegated?"native handoff":"static HUD and rollback");
}
int wmain(int argc,wchar_t** argv){
    assert(argc==6);
    Mapping standard(argv[1]),zen(argv[2]),native(argv[3]),runtime(argv[4]);
    assert(identify(standard.ptr,nullptr)==Engine::legacy&&identify(zen.ptr,nullptr)==Engine::legacy);
    assert(identify(native.ptr,runtime.ptr)==Engine::native);
    assert(identify(standard.ptr,runtime.ptr)==Engine::unknown&&identify(native.ptr,nullptr)==Engine::unknown);
    assert(identify(mainImage(),nullptr)==Engine::unknown);
    for(auto dll:{L".\\LMB1610Hud.dll",L".\\LMB1610CinematicFix.dll"}){
        HMODULE plugin=LoadLibraryW(dll);assert(plugin);FreeLibrary(plugin);
    }
    puts("PASS standard / Zen 5 / native / mismatched hosts / inert DLLs");
    engine=Engine::legacy;
    for(bool first:{false,true})for(int width:{1920,2560}){
        run(argv[5],'S',width,first,false);
        run(argv[5],'X',width,first,true);
        run(argv[5],'X',width,first,false);
    }
}
