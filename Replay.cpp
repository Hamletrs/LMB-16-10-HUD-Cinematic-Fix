// Read existing launch logs only. Tests compile with production module checks.
// The recorded base cannot be used in this independent process.
#include "Mod.cpp"
#include <assert.h>
#include <share.h>
int wmain(int argc,wchar_t** argv){
    assert(argc==3);
    for(int i=1;i<=2;i++){
        auto f=_wfsopen(argv[i],L"rb",_SH_DENYNO);
        if(!f){puts("No existing launch log, optional replay skipped");continue;}
        size_t n=fread(session,1,sizeof(session)-1,f);fclose(f);session[n]=0;
        char* end=strstr(session,mode);assert(end);
        end=strchr(end,'\n');assert(end);end[1]=0;
        engine=i==1?Engine::legacy:Engine::native;
        auto result=inspect(session,false);
        assert(layout.native());
        assert(!strcmp(result,i==1?"SKIP module":"SKIP launch address mismatch"));
        printf("PASS launch log %s %c %dx%d, foreign process rejected\n",i==1?"081":"091",layout.profile,layout.w,layout.h);
    }
}
