// Link a separate cinematic instance into the HUD tests only.
#undef HUD
#define DllMain TestCinematicEntry
#include "Mod.cpp"
bool runCinema(BYTE* b,Layout config){
    layout=config;
    return !strncmp(apply(b,true),"ACTIVE",6);
}
