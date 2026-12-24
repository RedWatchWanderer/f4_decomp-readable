// Functions of game/interface/menus/LooksMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140b44460
namespace ns_LooksMenuUtils_ExitConfirmCallback_operator_call {
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    const char* data;
};

enum UI_MESSAGE_TYPE { UI_MESSAGE_1 = 1, UI_MESSAGE_3 = 3 };

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;

struct MemoryContextGuard {
    uint32_t previous;
    MemoryContextGuard(uint32_t c) : previous(etMemContextS_2) { etMemContextS_2 = c; }
    ~MemoryContextGuard() { etMemContextS_2 = previous; }
};

class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char acButtonPressed) = 0;
    uint32_t refCount;
};

namespace LooksMenuUtils {
class ExitConfirmCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char acButtonPressed);
    bool* pChangesCanceled;
};

// src: PC_PDB_2019 0x140b44460
void ExitConfirmCallback::operator()(char acButtonPressed)
{
    MemoryContextGuard guard(0x42);
    if (pChangesCanceled)
        *pChangesCanceled = acButtonPressed != 0;
    if ((acButtonPressed == 1 && !pChangesCanceled) || acButtonPressed == 2) {
        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_35;
        queue->AddMessage(BSFixedString("LooksMenu"), UI_MESSAGE_1);
    } else {
        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_35;
        queue->AddMessage(BSFixedString("LooksMenu"), UI_MESSAGE_3);
    }
}
}
}   // namespace ns_LooksMenuUtils_ExitConfirmCallback_operator_call

// @f4 0x140b44bd0
namespace ns_TMenuFactory_LooksMenu_g_pLooksMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class LooksMenu : public IMenu {
public:
    // LooksMenu::LooksMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    LooksMenu* LooksMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pLooksMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a LooksMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<LooksMenu, &g_pLooksMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x218);  // sizeof(LooksMenu)
    if (memory) {
        return static_cast<LooksMenu*>(memory)->LooksMenu_ctor(message);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_LooksMenu_g_pLooksMenuNameA_CreateMenu

// @f4 0x142a84df0
namespace ns_init_fLooksMenuBodyMouseScale {
// src: PC_PDB_2019 0x142a84df0: fLooksMenuBodyMouseScale. One definition, two functions: its dynamic initializer 0x142a84df0 and its atexit
// destructor 0x142bccb70.
SettingT<INISettingCollection> fLooksMenuBodyMouseScale("fLooksMenuBodyMouseScale:Interface", 0.001f);
}   // namespace ns_init_fLooksMenuBodyMouseScale

// @f4 0x142a853a0
namespace ns_init_fLooksMenuHeadTrackYawMax {
// src: PC_PDB_2019 0x142a853a0: fLooksMenuHeadTrackYawMax. One definition, two functions: its dynamic initializer 0x142a853a0 and its atexit
// destructor 0x142bcceb0.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMax("fLooksMenuHeadTrackYawMax:Interface", 60.0f);
}   // namespace ns_init_fLooksMenuHeadTrackYawMax

// @f4 0x142a85410
namespace ns_init_fLooksMenuHeadTrackYawMin {
// src: PC_PDB_2019 0x142a85410: fLooksMenuHeadTrackYawMin. One definition, two functions: its dynamic initializer 0x142a85410 and its atexit
// destructor 0x142bccef0.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMin("fLooksMenuHeadTrackYawMin:Interface", -60.0f);
}   // namespace ns_init_fLooksMenuHeadTrackYawMin

// @f4 0x142a85480
namespace ns_init_fLooksMenuHeadTrackYawScale {
// src: PC_PDB_2019 0x142a85480: fLooksMenuHeadTrackYawScale. One definition, two functions: its dynamic initializer 0x142a85480 and its atexit
// destructor 0x142bccf30.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawScale("fLooksMenuHeadTrackYawScale:Interface", 70.0f);
}   // namespace ns_init_fLooksMenuHeadTrackYawScale

// @f4 0x142a85680
namespace ns_init_sFaceRegionMaskFemale {
// src: PC_PDB_2019 0x142a85680: sFaceRegionMaskFemale. One definition, two functions: its dynamic initializer 0x142a85680 and its atexit
// destructor 0x142bccfd0.
SettingT<GameSettingCollection> sFaceRegionMaskFemale("sFaceRegionMaskFemale", "Interface\\CharacterGen\\FemaleHeadMask.dds");
}   // namespace ns_init_sFaceRegionMaskFemale

// @f4 0x142a856e0
namespace ns_init_sFaceRegionMaskMale {
// src: PC_PDB_2019 0x142a856e0: sFaceRegionMaskMale. One definition, two functions: its dynamic initializer 0x142a856e0 and its atexit
// destructor 0x142bcd010.
SettingT<GameSettingCollection> sFaceRegionMaskMale("sFaceRegionMaskMale", "Interface\\CharacterGen\\MaleHeadMask.dds");
}   // namespace ns_init_sFaceRegionMaskMale

// @f4 0x142a85800
namespace ns_init_uMaxLooksMenuFaceUpdateRate {
// src: PC_PDB_2019 0x142a85800: uMaxLooksMenuFaceUpdateRate. One definition, two functions: its dynamic initializer 0x142a85800 and its atexit
// destructor 0x142bcd090.
SettingT<INISettingCollection> uMaxLooksMenuFaceUpdateRate("uMaxLooksMenuFaceUpdateRate:Interface", 100u);
}   // namespace ns_init_uMaxLooksMenuFaceUpdateRate

// @f4 0x142bccb30
namespace ns_atexit_fGamepadCursorSpeedLooksMenu_G {
// src: PC_PDB_2019 0x142a84d80: fGamepadCursorSpeedLooksMenu_G. One definition, two functions: its dynamic initializer 0x142a84d80 and its atexit
// destructor 0x142bccb30.
SettingT<INISettingCollection> fGamepadCursorSpeedLooksMenu_G("fGamepadCursorSpeedLooksMenu_G:Interface", 650.0f);
}   // namespace ns_atexit_fGamepadCursorSpeedLooksMenu_G

// @f4 0x142bccb70
namespace ns_atexit_fLooksMenuBodyMouseScale {
// src: PC_PDB_2019 0x142a84df0: fLooksMenuBodyMouseScale. One definition, two functions: its dynamic initializer 0x142a84df0 and its atexit
// destructor 0x142bccb70.
SettingT<INISettingCollection> fLooksMenuBodyMouseScale("fLooksMenuBodyMouseScale:Interface", 0.001f);
}   // namespace ns_atexit_fLooksMenuBodyMouseScale

// @f4 0x142bccbb0
namespace ns_atexit_fLooksMenuBoneTintColorB {
// src: PC_PDB_2019 0x142a84e60: fLooksMenuBoneTintColorB. One definition, two functions: its dynamic initializer 0x142a84e60 and its atexit
// destructor 0x142bccbb0.
SettingT<INISettingCollection> fLooksMenuBoneTintColorB("fLooksMenuBoneTintColorB:Interface", 0.0f);
}   // namespace ns_atexit_fLooksMenuBoneTintColorB

// @f4 0x142bccbf0
namespace ns_atexit_fLooksMenuBoneTintColorG {
// src: PC_PDB_2019 0x142a84ed0: fLooksMenuBoneTintColorG. One definition, two functions: its dynamic initializer 0x142a84ed0 and its atexit
// destructor 0x142bccbf0.
SettingT<INISettingCollection> fLooksMenuBoneTintColorG("fLooksMenuBoneTintColorG:Interface", 1.0f);
}   // namespace ns_atexit_fLooksMenuBoneTintColorG

// @f4 0x142bccc30
namespace ns_atexit_fLooksMenuBoneTintColorR {
// src: PC_PDB_2019 0x142a84f40: fLooksMenuBoneTintColorR. One definition, two functions: its dynamic initializer 0x142a84f40 and its atexit
// destructor 0x142bccc30.
SettingT<INISettingCollection> fLooksMenuBoneTintColorR("fLooksMenuBoneTintColorR:Interface", 0.0f);
}   // namespace ns_atexit_fLooksMenuBoneTintColorR

// @f4 0x142bccc70
namespace ns_atexit_fLooksMenuBoneTintPulseRate {
// src: PC_PDB_2019 0x142a84fb0: fLooksMenuBoneTintPulseRate. One definition, two functions: its dynamic initializer 0x142a84fb0 and its atexit
// destructor 0x142bccc70.
SettingT<INISettingCollection> fLooksMenuBoneTintPulseRate("fLooksMenuBoneTintPulseRate:Interface", 0.005f);
}   // namespace ns_atexit_fLooksMenuBoneTintPulseRate

// @f4 0x142bcccb0
namespace ns_atexit_fLooksMenuDirectionRepeatRateLong {
// src: PC_PDB_2019 0x142a85020: fLooksMenuDirectionRepeatRateLong. One definition, two functions: its dynamic initializer 0x142a85020 and its atexit
// destructor 0x142bcccb0.
SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateLong("fLooksMenuDirectionRepeatRateLong:Interface", 0.2f);
}   // namespace ns_atexit_fLooksMenuDirectionRepeatRateLong

// @f4 0x142bcccf0
namespace ns_atexit_fLooksMenuDirectionRepeatRateShort {
// src: PC_PDB_2019 0x142a85090: fLooksMenuDirectionRepeatRateShort. One definition, two functions: its dynamic initializer 0x142a85090 and its atexit
// destructor 0x142bcccf0.
SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateShort("fLooksMenuDirectionRepeatRateShort:Interface", 0.05f);
}   // namespace ns_atexit_fLooksMenuDirectionRepeatRateShort

// @f4 0x142bccd30
namespace ns_atexit_fLooksMenuHeadMousePitchScale {
// src: PC_PDB_2019 0x142a85100: fLooksMenuHeadMousePitchScale. One definition, two functions: its dynamic initializer 0x142a85100 and its atexit
// destructor 0x142bccd30.
SettingT<INISettingCollection> fLooksMenuHeadMousePitchScale("fLooksMenuHeadMousePitchScale:Interface", 0.11f);
}   // namespace ns_atexit_fLooksMenuHeadMousePitchScale

// @f4 0x142bccd70
namespace ns_atexit_fLooksMenuHeadMouseSculptScale {
// src: PC_PDB_2019 0x142a85170: fLooksMenuHeadMouseSculptScale. One definition, two functions: its dynamic initializer 0x142a85170 and its atexit
// destructor 0x142bccd70.
SettingT<INISettingCollection> fLooksMenuHeadMouseSculptScale("fLooksMenuHeadMouseSculptScale:Interface", 0.1f);
}   // namespace ns_atexit_fLooksMenuHeadMouseSculptScale

// @f4 0x142bccdb0
namespace ns_atexit_fLooksMenuHeadMouseYawScale {
// src: PC_PDB_2019 0x142a851e0: fLooksMenuHeadMouseYawScale. One definition, two functions: its dynamic initializer 0x142a851e0 and its atexit
// destructor 0x142bccdb0.
SettingT<INISettingCollection> fLooksMenuHeadMouseYawScale("fLooksMenuHeadMouseYawScale:Interface", 0.11f);
}   // namespace ns_atexit_fLooksMenuHeadMouseYawScale

// @f4 0x142bccdf0
namespace ns_atexit_fLooksMenuHeadTrackPitchMax {
// src: PC_PDB_2019 0x142a85250: fLooksMenuHeadTrackPitchMax. One definition, two functions: its dynamic initializer 0x142a85250 and its atexit
// destructor 0x142bccdf0.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMax("fLooksMenuHeadTrackPitchMax:Interface", 30.0f);
}   // namespace ns_atexit_fLooksMenuHeadTrackPitchMax

// @f4 0x142bcce30
namespace ns_atexit_fLooksMenuHeadTrackPitchMin {
// src: PC_PDB_2019 0x142a852c0: fLooksMenuHeadTrackPitchMin. One definition, two functions: its dynamic initializer 0x142a852c0 and its atexit
// destructor 0x142bcce30.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMin("fLooksMenuHeadTrackPitchMin:Interface", -30.0f);
}   // namespace ns_atexit_fLooksMenuHeadTrackPitchMin

// @f4 0x142bcce70
namespace ns_atexit_fLooksMenuHeadTrackPitchScale {
// src: PC_PDB_2019 0x142a85330: fLooksMenuHeadTrackPitchScale. One definition, two functions: its dynamic initializer 0x142a85330 and its atexit
// destructor 0x142bcce70.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchScale("fLooksMenuHeadTrackPitchScale:Interface", 70.0f);
}   // namespace ns_atexit_fLooksMenuHeadTrackPitchScale

// @f4 0x142bcceb0
namespace ns_atexit_fLooksMenuHeadTrackYawMax {
// src: PC_PDB_2019 0x142a853a0: fLooksMenuHeadTrackYawMax. One definition, two functions: its dynamic initializer 0x142a853a0 and its atexit
// destructor 0x142bcceb0.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMax("fLooksMenuHeadTrackYawMax:Interface", 60.0f);
}   // namespace ns_atexit_fLooksMenuHeadTrackYawMax

// @f4 0x142bccef0
namespace ns_atexit_fLooksMenuHeadTrackYawMin {
// src: PC_PDB_2019 0x142a85410: fLooksMenuHeadTrackYawMin. One definition, two functions: its dynamic initializer 0x142a85410 and its atexit
// destructor 0x142bccef0.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMin("fLooksMenuHeadTrackYawMin:Interface", -60.0f);
}   // namespace ns_atexit_fLooksMenuHeadTrackYawMin

// @f4 0x142bccf30
namespace ns_atexit_fLooksMenuHeadTrackYawScale {
// src: PC_PDB_2019 0x142a85480: fLooksMenuHeadTrackYawScale. One definition, two functions: its dynamic initializer 0x142a85480 and its atexit
// destructor 0x142bccf30.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawScale("fLooksMenuHeadTrackYawScale:Interface", 70.0f);
}   // namespace ns_atexit_fLooksMenuHeadTrackYawScale

// @f4 0x142bccf70
namespace ns_atexit_fLooksMenuLookAtHeadOnGain {
// src: PC_PDB_2019 0x142a854f0: fLooksMenuLookAtHeadOnGain. One definition, two functions: its dynamic initializer 0x142a854f0 and its atexit
// destructor 0x142bccf70.
SettingT<INISettingCollection> fLooksMenuLookAtHeadOnGain("fLooksMenuLookAtHeadOnGain:Interface", 0.1f);
}   // namespace ns_atexit_fLooksMenuLookAtHeadOnGain

// @f4 0x142bccfd0
namespace ns_atexit_sFaceRegionMaskFemale {
// src: PC_PDB_2019 0x142a85680: sFaceRegionMaskFemale. One definition, two functions: its dynamic initializer 0x142a85680 and its atexit
// destructor 0x142bccfd0.
SettingT<GameSettingCollection> sFaceRegionMaskFemale("sFaceRegionMaskFemale", "Interface\\CharacterGen\\FemaleHeadMask.dds");
}   // namespace ns_atexit_sFaceRegionMaskFemale

// @f4 0x142bcd010
namespace ns_atexit_sFaceRegionMaskMale {
// src: PC_PDB_2019 0x142a856e0: sFaceRegionMaskMale. One definition, two functions: its dynamic initializer 0x142a856e0 and its atexit
// destructor 0x142bcd010.
SettingT<GameSettingCollection> sFaceRegionMaskMale("sFaceRegionMaskMale", "Interface\\CharacterGen\\MaleHeadMask.dds");
}   // namespace ns_atexit_sFaceRegionMaskMale

// @f4 0x142bcd090
namespace ns_atexit_uMaxLooksMenuFaceUpdateRate {
// src: PC_PDB_2019 0x142a85800: uMaxLooksMenuFaceUpdateRate. One definition, two functions: its dynamic initializer 0x142a85800 and its atexit
// destructor 0x142bcd090.
SettingT<INISettingCollection> uMaxLooksMenuFaceUpdateRate("uMaxLooksMenuFaceUpdateRate:Interface", 100u);
}   // namespace ns_atexit_uMaxLooksMenuFaceUpdateRate
