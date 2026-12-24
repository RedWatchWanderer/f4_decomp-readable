// Functions of bspathfinding/MovementAgentActorAvoider in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b3da80
namespace ns_init_fAvoidNodeRadiusAddSC {
// dynamic initializer for 'fAvoidNodeRadiusAddSC'  // src: PDB 1.10.155

extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_INISettingCollection_pCollection;                // INISettingCollection instance
extern unsigned char fAvoidNodeRadiusAddSC_2[];                 // fAvoidNodeRadiusAddSC setting
extern "C" __declspec(thread) int etMemContextS_2;      // dynamic-initialization guard

void SettingT_INISettingCollection_InitCollection();                    // initialize the INI settings collection
__int64 atexit_atonexit(__int64);          // register an atexit callback
void atexit_fAvoidNodeRadiusAddSC();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_fAvoidNodeRadiusAddSC()
{
    int savedGuard = etMemContextS_2;
    etMemContextS_2 = 99;

    SettingT_INISettingCollection_InitCollection();

    void* collection = (void*)SettingT_INISettingCollection_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, fAvoidNodeRadiusAddSC_2);

    etMemContextS_2 = savedGuard;

    return atexit_atonexit((__int64)atexit_fAvoidNodeRadiusAddSC);
}
}   // namespace ns_init_fAvoidNodeRadiusAddSC
