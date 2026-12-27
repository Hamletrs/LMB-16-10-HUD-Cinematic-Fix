#define FIX_TEST
#define DllMain TestLegacyEntry
#include "Mod.cpp"
const char* testCinema(char* data,bool on){
    engine=Engine::legacy;
    return inspect(data,on);
}
