// Functions of game/interface/menus/LockpickingMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14129d3f0
namespace ns_LockpickingMenu_SendLockInfoToMenu {
namespace Scaleform {
namespace GFx {

// A value exchanged with the Flash movie.
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetString(const char* pstring)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = pstring;
    }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_UInt;
        mValue.UInt = v;
    }
    bool Invoke(const char* pmethodName, Value* presult, const Value* pargs, size_t nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, pmethodName, pargs, nargs, (Type & VTC_TypeMask) == VT_DisplayObject);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        unsigned int UInt;
        const char* pString;
        void* pData;
    } mValue;
    size_t DataAux;
};

} // namespace GFx
} // namespace Scaleform

class TESBoundObject;

class TESObjectREFR {
public:
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
};

class IMenu {
public:
    virtual ~IMenu();

    uint8_t menuData[0x18];
    Scaleform::GFx::Value menuObj;
};

class LockpickingMenu : public IMenu {
protected:
    void SendLockInfoToMenu();
};

// The lock level names, indexed by the current lock's level.
extern Setting* pLockLevelNames[];
extern int LockpickingMenu_eLockLevel_S;
// The player, and the bobby pin.
extern TESObjectREFR* pPlayer_2;
extern TESBoundObject* pLockpick;

// Tells the menu the lock's level name and how many bobby pins the player has.  src: PC_PDB_2019 0x14129d3f0
void LockpickingMenu::SendLockInfoToMenu()
{
    Scaleform::GFx::Value params[2];
    params[0].SetString(pLockLevelNames[LockpickingMenu_eLockLevel_S]->uValue.str);
    params[1].SetUInt(pPlayer_2->GetInventoryObjectCount(pLockpick));
    menuObj.Invoke("SetLockInfo", 0, params, 2);
}
}   // namespace ns_LockpickingMenu_SendLockInfoToMenu

// @f4 0x14129d910
namespace ns_LockpickingMenu_OnLockOpen {
class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;  // 1A
};

class TESBoundObject : public TESForm
{
};

class TESObjectWEAP;
struct INSTANCE_FILTER;

struct REFR_LOCK
{
    char pad00[0x8];
    TESBoundObject* key;  // 08
};

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPointer);
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld) {
            RefManager<T>::Release(pOld);
        }
    }

    T* pObject;
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ~ExtraDataList();
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class TESObjectREFR : public TESForm
{
public:
    void AddLockChange();
    bool IsCrimeToActivate();
    REFR_LOCK* GetLock() const;
    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> apExtra, uint32_t auiCount, TESObjectREFR* apOldContainer,
                          const INSTANCE_FILTER* apFilter, const TESObjectREFR* apNewOwner);
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObject, int aiCount, bool abDefaultProcessingOnly, bool abFromScript,
                     bool abLooping);
};

class Actor : public TESObjectREFR
{
public:
    void RewardExperience(float afExperience, bool abDirect, TESObjectREFR* apSource, TESObjectWEAP* apWeapon);
};

class PlayerCharacter : public Actor
{
public:
    static PlayerCharacter* GetSingleton();

    char pad1B[0xDFC - 0x1B];
    uint8_t ucPlayerFlags;  // DFC
};

enum LOCK_LEVEL
{
    LOCK_LEVEL_VERY_EASY = 0
};

namespace GamePlayFormulas
{
float GetLockXPReward(LOCK_LEVEL aeLevel);
}

namespace LocksPicked
{
struct Event
{
};
}

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

class BGSPickLockEvent
{
public:
    BGSPickLockEvent(TESObjectREFR* apActor, TESObjectREFR* apTarget, bool abCrime);

    uint32_t uiActorHandle;
    uint32_t uiTargetHandle;
    bool bCrime;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    template <class T>
    uint32_t AddEvent(const T& arEvent);

protected:
    uint32_t AddEvent(uint32_t auiEventIndex, const void* apEvent);
};

extern uint32_t BGSPickLockEvent_uiIndex;

template <class T>
uint32_t BGSStoryEventManager::AddEvent(const T& arEvent)
{
    return AddEvent(BGSPickLockEvent_uiIndex, &arEvent);
}

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        ENTRY_POINT_CHANCE_FOR_LOCKPICK_KEY = 0x5A
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace BSRandom
{
uint32_t UnsignedInt(uint32_t auiMax);
}

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_HIDE = 3
};

class UIMessageQueue
{
public:
    static UIMessageQueue* GetSingleton();

    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
};

namespace InterfaceStrings
{
const BSFixedString& QLockpickingMenu();
}

BSTEventSource<LocksPicked::Event>* LocksPicked_QEventSource();
void TESObjectREFR_UnLock(TESObjectREFR* apRef);

extern TESObjectREFR* LockpickingMenu_pLockTarget_S;
extern PlayerCharacter* pPlayer_2;
extern LOCK_LEVEL LockpickingMenu_eLockLevel_S;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;

inline PlayerCharacter* PlayerCharacter::GetSingleton()
{
    return pPlayer_2;
}

inline UIMessageQueue* UIMessageQueue::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_35;
}

class LockpickingMenu
{
protected:
    bool CheckForLockpickingCrime();
    void CleanupMenu();
    void OnLockOpen();

    char pad00[0x1B5];
    bool bCrimeChecked;  // 1B5
};

// src: PC_PDB_2019 0x14129d910
void LockpickingMenu::OnLockOpen()
{
    if (!LockpickingMenu_pLockTarget_S) {
        return;
    }
    PlayerCharacter::GetSingleton()->RewardExperience(GamePlayFormulas::GetLockXPReward(LockpickingMenu_eLockLevel_S), false, 0, 0);
    LockpickingMenu_pLockTarget_S->AddLockChange();
    LocksPicked_QEventSource()->Notify(LocksPicked::Event());
    if (!bCrimeChecked) {
        CheckForLockpickingCrime();
    }
    BGSPickLockEvent kPickLockEvent(PlayerCharacter::GetSingleton(), LockpickingMenu_pLockTarget_S, LockpickingMenu_pLockTarget_S->IsCrimeToActivate());
    BGSStoryEventManager::QInstance().AddEvent(kPickLockEvent);
    TESObjectREFR_UnLock(LockpickingMenu_pLockTarget_S);
    TESBoundObject* pKey = LockpickingMenu_pLockTarget_S->GetLock()->key;
    if (pKey) {
        float fChance = 0.0f;
        BGSObjectInstance kInstance(LockpickingMenu_pLockTarget_S, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_CHANCE_FOR_LOCKPICK_KEY, PlayerCharacter::GetSingleton(), &kInstance, &fChance);
        if (BSRandom::UnsignedInt(0xFFFFFFFF) % 100 < (uint32_t)fChance) {
            PlayerCharacter::GetSingleton()->AddInventoryItem(pKey, BSTSmartPointer<ExtraDataList>(), 1, 0, 0, 0);
        }
    }
    CleanupMenu();
    if (LockpickingMenu_pLockTarget_S->formType == 0x20) {
        PlayerCharacter::GetSingleton()->ucPlayerFlags |= 8;
    }
    LockpickingMenu_pLockTarget_S->ActivateRef(PlayerCharacter::GetSingleton(), 0, 1, false, false, false);
    if (LockpickingMenu_pLockTarget_S->formType == 0x20) {
        PlayerCharacter::GetSingleton()->ucPlayerFlags &= ~8;
    }
    UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QLockpickingMenu(), UI_MESSAGE_HIDE);
}
}   // namespace ns_LockpickingMenu_OnLockOpen

// @f4 0x14129f5f0
namespace ns_TMenuFactory_LockpickingMenu_g_pLockpickingMenuNameA_CreateMenu {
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
class LockpickingMenu : public IMenu {
public:
    // LockpickingMenu::LockpickingMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    LockpickingMenu* LockpickingMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pLockpickingMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a LockpickingMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<LockpickingMenu, &g_pLockpickingMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x1C0);  // sizeof(LockpickingMenu)
    if (memory) {
        return static_cast<LockpickingMenu*>(memory)->LockpickingMenu_ctor(message);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_LockpickingMenu_g_pLockpickingMenuNameA_CreateMenu

// @f4 0x142acd060
namespace ns_init_fLockMaxAngle {
// src: PC_PDB_2019 0x142acd060: fLockMaxAngle. One definition, two functions: its dynamic initializer 0x142acd060 and its atexit
// destructor 0x142bf4280.
SettingT<INISettingCollection> fLockMaxAngle("fLockMaxAngle:Interface", 90.0f);
}   // namespace ns_init_fLockMaxAngle

// @f4 0x142acd7f0
namespace ns_init_fPickMouseRotationSpeed {
// src: PC_PDB_2019 0x142acd7f0: fPickMouseRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd7f0 and its atexit
// destructor 0x142bf46c0.
SettingT<INISettingCollection> fPickMouseRotationSpeed("fPickMouseRotationSpeed:Interface", 15.0f);
}   // namespace ns_init_fPickMouseRotationSpeed

// @f4 0x142bf4240
namespace ns_atexit_fLockCenterOffset {
// src: PC_PDB_2019 0x142accff0: fLockCenterOffset. One definition, two functions: its dynamic initializer 0x142accff0 and its atexit
// destructor 0x142bf4240.
SettingT<INISettingCollection> fLockCenterOffset("fLockCenterOffset:Interface", 1.3f);
}   // namespace ns_atexit_fLockCenterOffset

// @f4 0x142bf4280
namespace ns_atexit_fLockMaxAngle {
// src: PC_PDB_2019 0x142acd060: fLockMaxAngle. One definition, two functions: its dynamic initializer 0x142acd060 and its atexit
// destructor 0x142bf4280.
SettingT<INISettingCollection> fLockMaxAngle("fLockMaxAngle:Interface", 90.0f);
}   // namespace ns_atexit_fLockMaxAngle

// @f4 0x142bf42c0
namespace ns_atexit_fLockPositionX {
// src: PC_PDB_2019 0x142acd0d0: fLockPositionX. One definition, two functions: its dynamic initializer 0x142acd0d0 and its atexit
// destructor 0x142bf42c0.
SettingT<INISettingCollection> fLockPositionX("fLockPositionX:Interface", 0.0f);
}   // namespace ns_atexit_fLockPositionX

// @f4 0x142bf4300
namespace ns_atexit_fLockPositionY {
// src: PC_PDB_2019 0x142acd140: fLockPositionY. One definition, two functions: its dynamic initializer 0x142acd140 and its atexit
// destructor 0x142bf4300.
SettingT<INISettingCollection> fLockPositionY("fLockPositionY:Interface", -10.0f);
}   // namespace ns_atexit_fLockPositionY

// @f4 0x142bf4340
namespace ns_atexit_fLockPositionYWide {
// src: PC_PDB_2019 0x142acd1b0: fLockPositionYWide. One definition, two functions: its dynamic initializer 0x142acd1b0 and its atexit
// destructor 0x142bf4340.
SettingT<INISettingCollection> fLockPositionYWide("fLockPositionYWide:Interface", 70.0f);
}   // namespace ns_atexit_fLockPositionYWide

// @f4 0x142bf4380
namespace ns_atexit_fLockPositionZ {
// src: PC_PDB_2019 0x142acd220: fLockPositionZ. One definition, two functions: its dynamic initializer 0x142acd220 and its atexit
// destructor 0x142bf4380.
SettingT<INISettingCollection> fLockPositionZ("fLockPositionZ:Interface", 1.0f);
}   // namespace ns_atexit_fLockPositionZ

// @f4 0x142bf43c0
namespace ns_atexit_fLockRotCenterOffsetX {
// src: PC_PDB_2019 0x142acd290: fLockRotCenterOffsetX. One definition, two functions: its dynamic initializer 0x142acd290 and its atexit
// destructor 0x142bf43c0.
SettingT<INISettingCollection> fLockRotCenterOffsetX("fLockRotCenterOffsetX:Interface", -0.2f);
}   // namespace ns_atexit_fLockRotCenterOffsetX

// @f4 0x142bf4400
namespace ns_atexit_fLockRotCenterOffsetZ {
// src: PC_PDB_2019 0x142acd300: fLockRotCenterOffsetZ. One definition, two functions: its dynamic initializer 0x142acd300 and its atexit
// destructor 0x142bf4400.
SettingT<INISettingCollection> fLockRotCenterOffsetZ("fLockRotCenterOffsetZ:Interface", 1.4f);
}   // namespace ns_atexit_fLockRotCenterOffsetZ

// @f4 0x142bf4440
namespace ns_atexit_fLockRotationSpeed {
// src: PC_PDB_2019 0x142acd370: fLockRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd370 and its atexit
// destructor 0x142bf4440.
SettingT<INISettingCollection> fLockRotationSpeed("fLockRotationSpeed:Interface", 80.0f);
}   // namespace ns_atexit_fLockRotationSpeed

// @f4 0x142bf4480
namespace ns_atexit_fLockpickMenuLightDiffuseX {
// src: PC_PDB_2019 0x142acd3e0: fLockpickMenuLightDiffuseX. One definition, two functions: its dynamic initializer 0x142acd3e0 and its atexit
// destructor 0x142bf4480.
SettingT<INISettingCollection> fLockpickMenuLightDiffuseX("fLockpickMenuLightDiffuseX:Interface", 0.95f);
}   // namespace ns_atexit_fLockpickMenuLightDiffuseX

// @f4 0x142bf44c0
namespace ns_atexit_fLockpickMenuLightDiffuseY {
// src: PC_PDB_2019 0x142acd450: fLockpickMenuLightDiffuseY. One definition, two functions: its dynamic initializer 0x142acd450 and its atexit
// destructor 0x142bf44c0.
SettingT<INISettingCollection> fLockpickMenuLightDiffuseY("fLockpickMenuLightDiffuseY:Interface", 0.984f);
}   // namespace ns_atexit_fLockpickMenuLightDiffuseY

// @f4 0x142bf4500
namespace ns_atexit_fLockpickMenuLightDiffuseZ {
// src: PC_PDB_2019 0x142acd4c0: fLockpickMenuLightDiffuseZ. One definition, two functions: its dynamic initializer 0x142acd4c0 and its atexit
// destructor 0x142bf4500.
SettingT<INISettingCollection> fLockpickMenuLightDiffuseZ("fLockpickMenuLightDiffuseZ:Interface", 0.9f);
}   // namespace ns_atexit_fLockpickMenuLightDiffuseZ

// @f4 0x142bf4540
namespace ns_atexit_fLockpickMenuLightPosX {
// src: PC_PDB_2019 0x142acd530: fLockpickMenuLightPosX. One definition, two functions: its dynamic initializer 0x142acd530 and its atexit
// destructor 0x142bf4540.
SettingT<INISettingCollection> fLockpickMenuLightPosX("fLockpickMenuLightPosX:Interface", 30.0f);
}   // namespace ns_atexit_fLockpickMenuLightPosX

// @f4 0x142bf4580
namespace ns_atexit_fLockpickMenuLightPosY {
// src: PC_PDB_2019 0x142acd5a0: fLockpickMenuLightPosY. One definition, two functions: its dynamic initializer 0x142acd5a0 and its atexit
// destructor 0x142bf4580.
SettingT<INISettingCollection> fLockpickMenuLightPosY("fLockpickMenuLightPosY:Interface", -25.0f);
}   // namespace ns_atexit_fLockpickMenuLightPosY

// @f4 0x142bf45c0
namespace ns_atexit_fLockpickMenuLightPosZ {
// src: PC_PDB_2019 0x142acd610: fLockpickMenuLightPosZ. One definition, two functions: its dynamic initializer 0x142acd610 and its atexit
// destructor 0x142bf45c0.
SettingT<INISettingCollection> fLockpickMenuLightPosZ("fLockpickMenuLightPosZ:Interface", 100.0f);
}   // namespace ns_atexit_fLockpickMenuLightPosZ

// @f4 0x142bf4600
namespace ns_atexit_fLockpickMenuLightRadius {
// src: PC_PDB_2019 0x142acd680: fLockpickMenuLightRadius. One definition, two functions: its dynamic initializer 0x142acd680 and its atexit
// destructor 0x142bf4600.
SettingT<INISettingCollection> fLockpickMenuLightRadius("fLockpickMenuLightRadius:Interface", 480.0f);
}   // namespace ns_atexit_fLockpickMenuLightRadius

// @f4 0x142bf4680
namespace ns_atexit_fPickMaxAngle {
// src: PC_PDB_2019 0x142acd780: fPickMaxAngle. One definition, two functions: its dynamic initializer 0x142acd780 and its atexit
// destructor 0x142bf4680.
SettingT<GameSettingCollection> fPickMaxAngle("fPickMaxAngle", 90.0f);
}   // namespace ns_atexit_fPickMaxAngle

// @f4 0x142bf46c0
namespace ns_atexit_fPickMouseRotationSpeed {
// src: PC_PDB_2019 0x142acd7f0: fPickMouseRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd7f0 and its atexit
// destructor 0x142bf46c0.
SettingT<INISettingCollection> fPickMouseRotationSpeed("fPickMouseRotationSpeed:Interface", 15.0f);
}   // namespace ns_atexit_fPickMouseRotationSpeed

// @f4 0x142bf4700
namespace ns_atexit_fPickRotationSpeed {
// src: PC_PDB_2019 0x142acd860: fPickRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd860 and its atexit
// destructor 0x142bf4700.
SettingT<INISettingCollection> fPickRotationSpeed("fPickRotationSpeed:Interface", 400.0f);
}   // namespace ns_atexit_fPickRotationSpeed

// @f4 0x142bf4740
namespace ns_atexit_fUnlockDoorDelay {
// src: PC_PDB_2019 0x142acd910: fUnlockDoorDelay. One definition, two functions: its dynamic initializer 0x142acd910 and its atexit
// destructor 0x142bf4740.
SettingT<INISettingCollection> fUnlockDoorDelay("fUnlockDoorDelay:Interface", 1.5f);
}   // namespace ns_atexit_fUnlockDoorDelay
