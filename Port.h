// Hamletrs | LMB 0.9.1 | GPL-3.0-or-later
#include "Layout.h"
using U=uintptr_t;
static bool image(BYTE* b,DWORD stamp,DWORD size){
    if(!b) return false;
    auto nt=(IMAGE_NT_HEADERS64*)(b+((IMAGE_DOS_HEADER*)b)->e_lfanew);
    return nt->Signature==IMAGE_NT_SIGNATURE && nt->FileHeader.Machine==IMAGE_FILE_MACHINE_AMD64 &&
        nt->FileHeader.TimeDateStamp==stamp && nt->OptionalHeader.SizeOfImage==size;
}
static bool target(BYTE* b){
    return image(b,0x6AF783D4,0xB545000) &&
        ((IMAGE_NT_HEADERS64*)(b+((IMAGE_DOS_HEADER*)b)->e_lfanew))->OptionalHeader.CheckSum==0x777E1D9;
}
static BYTE* mainImage(){return (BYTE*)GetModuleHandleW(nullptr);}
static bool host(){
    return target(mainImage()) && image((BYTE*)GetModuleHandleW(L"larp_runtime.dll"),0x6B2FDC8B,0x55CD000);
}
static bool writable(void* a){
    MEMORY_BASIC_INFORMATION m{};
    return VirtualQuery(a,&m,sizeof m) && m.State==MEM_COMMIT &&
        (m.Protect==PAGE_READWRITE || m.Protect==PAGE_WRITECOPY);
}
constexpr LONG64 pairSize(int h,int w=3840){return (LONG64(h)<<32)|w;}
static LONG64* cell(BYTE* b,int i){return (LONG64*)(b+0xb06d050+32*i);}
static bool exchange(LONG64* p,LONG64 old,LONG64 val){
    return InterlockedCompareExchange64(p,val,old)==old;
}
static bool common(BYTE* b){
    auto c=b+0xb06d000;
    const DWORD expected[]={1,0x804b8,64,32,35,1216,65535,8,1};
    const char* names[]={"hud","output","display","scale","pool_s","pool_x","relax_pool","hud_bounds","alias_s","alias_x","pieces","letterbox"};
    if(!target(b)||!writable(c)||memcmp(c,"NVIBC001",8)||memcmp(c+8,expected,sizeof expected)) return false;
    for(int i=0;i<12;i++) if(strncmp((char*)c+64+i*32,names[i],16))return false;
    return layout.native()&&*cell(b,1)==pairSize(layout.h,layout.w)&&*cell(b,2)==1&&*cell(b,3)==0x3f800000;
}
#ifdef HUD
#define COMPONENT "HUD"
struct Regs { U r11,r10,r9,r8,rdx,rcx,rax,flags,ret; };
using Observer=void(WINAPI*)(Regs*,void*);
static Observer previousX,previousBind;
static void* volatile cursor=nullptr;
static U vt;
static float offset,limit;
static thread_local float adjusted;
static void WINAPI track(Regs* r,void* stack){
    previousX(r,stack);
    const bool valid=r->rcx>=0x10140 && r->rcx<0x7ffffffff000 && !(r->rcx&3);
    InterlockedExchangePointer(&cursor,valid?(void*)(r->rcx+4):nullptr);
}
static void WINAPI bindValue(Regs* r,void* stack){
    previousBind(r,stack);
    if((r->r8&255)!=7 || !r->rcx || r->rcx!=(U)cursor)return;
    __try{
        if(*(U*)(r->rcx-0x144)!=vt){
            InterlockedCompareExchangePointer(&cursor,nullptr,(void*)r->rcx);
            return;
        }
        float value=*(float*)r->rcx;
        if(value>=0 && value<=limit){
            adjusted=value-offset;
            r->rcx=(U)&adjusted;
        }
    }__except(EXCEPTION_EXECUTE_HANDLER){return;}
}
static bool adapter(BYTE* b,int site,int stub,int slot){
    auto a=b+stub+116;
    int rel=0; memcpy(&rel,b+site+1,4);
    if(b[site]!=0xe8 || site+5+rel!=stub || memcmp(a,"\xff\x15",2))return false;
    memcpy(&rel,a+2,4);
    return stub+122+rel==slot && writable(b+slot);
}
static const char* apply(BYTE* b,bool enable,Observer x,Observer y){
    if(!common(b))return "SKIP boot layout, output or native scale mismatch";
    const int slot=layout.poolSlot();
    auto hud=cell(b,0),pool=cell(b,slot);
    const LONG64 stock=layout.bytes(2160),expanded=layout.bytes(layout.stage());
    const LONG64 other=slot==4 ? 64LL<<20 : 82LL<<20;
    if(*pool!=stock||*cell(b,9-slot)!=other)return "SKIP UI pool does not match profile and output";
    if(*hud!=pairSize(2160)||*cell(b,6)||*cell(b,7))
        return "SKIP layout conflict";
    if(memcmp(b+0x1204ca,"\xc5\xfa\x2a\x05\x7e\xcb\xf4\x0a",8)||
       memcmp(b+0x1204e1,"\xc5\xf2\x2a\x0d\x6b\xcb\xf4\x0a",8)||
       memcmp(b+0x1d70b98,"\xe8\x83\x84\x38\x09",5)||
       memcmp(b+0xb0f903a,"\x48\x8b\x05\x0f\x40\xf7\xff",7)||
       memcmp(b+0x247ad45,"\xe8\x46\xe8\xc7\x08",5)||
       memcmp(b+0x247ad4a,"\xe8\x51\xe8\xc7\x08",5)||
       memcmp(b+0xb0f95a0,"\x8b\x0d\x4a\x3b\xf7\xff\xc3",7)||
       memcmp(b+0xb0f9590,"\x8b\x05\x3a\x3b\xf7\xff\xc3",7))return "SKIP HUD consumers";
    auto sx=(LONG64*)(b+0xb0ee930),sy=sx+1;
    if(!x||!y||!adapter(b,0x232470f,0xb0f9410,0xb0ee930)||!adapter(b,0x592e7e,0xb0f85f0,0xb0ee938)||
       *sx!=(LONG64)x||*sy!=(LONG64)y)return "SKIP map observers unavailable or in use";
    if(!enable)return "PROBE ready";
    offset=float(layout.ringOffset());limit=float(layout.stage());
    previousX=x;previousBind=y;vt=(U)b+0x61bae50;
    if(exchange(sx,(LONG64)x,(LONG64)track)){
        if(exchange(sy,(LONG64)y,(LONG64)bindValue)){
            if(exchange(pool,stock,expanded)){
                if(exchange(hud,pairSize(2160),pairSize(layout.stage())))return "ACTIVE HUD 3840x2400 map Y -120 UI units";
                exchange(pool,expanded,stock);
            }
            exchange(sy,(LONG64)bindValue,(LONG64)y);
        }
        exchange(sx,(LONG64)track,(LONG64)x);
    }
    return "SKIP concurrent change";
}
#else
#define COMPONENT "Cinematic"
static const char* apply(BYTE* b,bool enable){
    if(!common(b))return "SKIP boot layout, output or native scale mismatch";
    if(memcmp(b+0x1914942,"\xe8\x49\x46\x7e\x09",5)||
       memcmp(b+0xb0f8f90,"\x9c\x80\x3d\x18\x42\xf7\xff\x00\x74\x06\xc5\xe8\x57\xc2",14))return "SKIP letterbox code";
    if(*cell(b,11))return "SKIP native letterbox override";
    if(!enable)return "PROBE ready";
    return exchange(cell(b,11),0,1)?"ACTIVE letterbox off":"SKIP conflict";
}
#endif
static const char* installModule(U base,bool enable){
    if(base!=(U)mainImage())return "SKIP launch address mismatch";
#ifdef HUD
    auto h=GetModuleHandleW(L"larp_hal.dll");
    if(!h)return "SKIP HAL";
    return apply((BYTE*)base,enable,(Observer)(U)GetProcAddress(h,"cut10c_before_232470f"),
        (Observer)(U)GetProcAddress(h,"cut10c_before_592e7e"));
#else
    return apply((BYTE*)base,enable);
#endif
}
