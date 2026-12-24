// Functions of bshavok/bhkMultithreadedSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x141db8ff0
namespace ns_bhkMultithreadedSystem_dtor {
uint64_t bhkMultithreadedSystem_QuitMTSystem();
uint64_t SettingT_INISettingCollection_InitCollection();
class DispatchInterface_36 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t Setting_dtor(uint64_t);

extern unsigned char SettingT_INISettingCollection_vftable[];
extern uint64_t SettingT_INISettingCollection_pCollection;
extern uint64_t BSTSingletonSDMBase_pinstanceS_90;

uint64_t bhkMultithreadedSystem_dtor(uint64_t arg1)
{
    bhkMultithreadedSystem_QuitMTSystem();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    static_cast<uint32_t>(CloseHandle(reinterpret_cast<void*>(value2)));
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(SettingT_INISettingCollection_vftable);
    SettingT_INISettingCollection_InitCollection();
    const uint64_t value6 = SettingT_INISettingCollection_pCollection;
    reinterpret_cast<DispatchInterface_36*>(value6)->Invoke(arg1 + 0x8);
    const uint64_t callResult5 = Setting_dtor(arg1 + 0x8);
    BSTSingletonSDMBase_pinstanceS_90 = 0;
    return callResult5;
}
}   // namespace ns_bhkMultithreadedSystem_dtor
