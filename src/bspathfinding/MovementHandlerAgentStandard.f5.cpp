// Functions of bspathfinding/MovementHandlerAgentStandard in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b3f900
namespace ns_init_fMaxAngleDeltaToTurnInPlaceS {
// dynamic initializer for 'fMaxAngleDeltaToTurnInPlaceS'  // src: PDB 1.10.155

extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_INISettingCollection_pCollection;                // INISettingCollection instance
extern unsigned char fMaxAngleDeltaToTurnInPlaceS_2[];                 // fMaxAngleDeltaToTurnInPlaceS setting
extern "C" __declspec(thread) int etMemContextS_2;      // dynamic-initialization guard

void SettingT_INISettingCollection_InitCollection();                    // initialize the INI settings collection
__int64 atexit_atonexit(__int64);          // register an atexit callback
void atexit_fMaxAngleDeltaToTurnInPlaceS();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_fMaxAngleDeltaToTurnInPlaceS()
{
    int savedGuard = etMemContextS_2;
    etMemContextS_2 = 99;

    SettingT_INISettingCollection_InitCollection();

    void* collection = (void*)SettingT_INISettingCollection_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, fMaxAngleDeltaToTurnInPlaceS_2);

    etMemContextS_2 = savedGuard;

    return atexit_atonexit((__int64)atexit_fMaxAngleDeltaToTurnInPlaceS);
}
}   // namespace ns_init_fMaxAngleDeltaToTurnInPlaceS

// @f4 0x142b3f970
namespace ns_init_fMaxAngleToConsiderFacingAndDirectionAlignedS {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fMaxAngleToConsiderFacingAndDirectionAlignedS();
extern "C" uint8_t fMaxAngleToConsiderFacingAndDirectionAlignedS_2[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fMaxAngleToConsiderFacingAndDirectionAlignedS_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fMaxAngleToConsiderFacingAndDirectionAlignedS);
}
}   // namespace ns_init_fMaxAngleToConsiderFacingAndDirectionAlignedS

// @f4 0x142b3fa00
namespace ns_init_fMaxAngleToCrossBlendS {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fMaxAngleToCrossBlendS;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fMaxAngleToCrossBlend_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxAngleToCrossBlendS()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fMaxAngleToCrossBlendS);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fMaxAngleToCrossBlend_Pathfinding);
}
}   // namespace ns_init_fMaxAngleToCrossBlendS
