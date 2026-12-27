static const BYTE windowBytes[] = {
  0xc5,0xfb,0x10,0x15,0x92,0xcd,0xfa,0x07,0xc5,0xf0,0x59,0xcb,0xc5,0xf8,0x54,0xc1,
  0xc5,0xe8,0x59,0xc0,0xc5,0xf8,0x13,0x05,0x8a,0xcd,0xfa,0x07
};
static const BYTE zeroHeight[] = {0xc5,0xe8,0x57,0xc2};
static constexpr uintptr_t offset = 0x1914932;
static const char* applyHeight(uintptr_t base,bool enable){
    if(!base || (base&0xffff) || base>0x7fffffffffffULL-0xb06d000) return "SKIP address";
    BYTE* p=(BYTE*)(base+offset);
    MEMORY_BASIC_INFORMATION info{};
    if(!VirtualQuery(p,&info,sizeof(info)) || info.AllocationBase!=(void*)base ||
       info.State!=MEM_COMMIT || (info.Protect & PAGE_GUARD)) return "SKIP mapping";
    bool cow=info.Protect==PAGE_EXECUTE_WRITECOPY;
#ifdef FIX_TEST
    if(info.Type!=MEM_PRIVATE && info.Type!=MEM_IMAGE) return "SKIP mapping type";
#else
    if(info.Type!=MEM_IMAGE || (uintptr_t)GetModuleHandleW(L"larp-image-b99f876b74d4a77f.dll")!=base)
        return "SKIP module";
#endif
    if(!cow && info.Protect!=PAGE_EXECUTE_READ && info.Protect!=PAGE_EXECUTE_READWRITE)
        return "SKIP protection";
    if(memcmp(p,windowBytes,16) || memcmp(p+20,windowBytes+20,8)) return "SKIP context";
    p+=16;
    if(!memcmp(p,zeroHeight,4)) return "SKIP already active";
    if(memcmp(p,windowBytes+16,4)) return "SKIP conflict";
    if(!enable) return "PROBE signature OK, no changes";
    DWORD old=0,temp=0;
    if(!VirtualProtect(p,4,cow?PAGE_EXECUTE_WRITECOPY:PAGE_EXECUTE_READWRITE,&old))
        return "SKIP VirtualProtect";
    // Only the two differing bytes of the four-byte instruction are written.
    WORD prior=InterlockedCompareExchange16((volatile SHORT*)(p+2),-15785,-16295);
    bool changed=prior==0xc059;
    bool flushed=!changed || FlushInstructionCache(GetCurrentProcess(),p,4);
    if(!VirtualProtect(p,4,old,&temp)) return "ERROR restoring protection, exit game";
    if(!flushed) return "ERROR instruction cache, exit game";
    return changed?"ACTIVE bar height zero":"SKIP concurrent change";
}
