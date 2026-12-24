// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <new>
#include "BSScrapArray.h"
#include "BSFaceGenAnimationData.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiExtraData.h"
#include "BSSimpleList.h"
#include "ActorPackage.h"
#include "Actor.h"
#include "Setting.h"
#include "BSPointerHandle.h"
#include "AITimer.h"
#include "NiPointer.h"

// @f4 0x140e6e8c0
namespace ns_EquippedItem_LoadGame {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator MemoryManager_Instance_cbuffer;
inline void* Allocate(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}
class TESForm{public:virtual void Delete();};class BGSEquipSlot:public TESForm{};TESForm* TESForm_GetFormByNumericID(unsigned);
class BGSLoadFormBuffer{public:void BGSLoadGameBuffer_LoadFormID(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};class EquippedItem;
struct Instance{void* base;void* extra;void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(BGSLoadFormBuffer*);};struct Index{unsigned value;void BGSEquipIndex_LoadGame(BGSLoadFormBuffer*);};
class EquippedWeaponData{public:virtual void Delete();virtual void Release();virtual void Save();virtual void Load(BGSLoadFormBuffer*,EquippedItem*);long count;unsigned unk0c;
unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;unsigned long long unk68;unsigned long long unk70;unsigned long long unk78;unsigned long long unk80;unsigned long long unk88;unsigned long long unk90;unsigned long long unk98;unsigned long long unka0;EquippedWeaponData();static void* operator new(size_t n){return Allocate(n);}};
extern unsigned EquippedWeaponData_GetClassType_local_static_guard,EquippedWeaponData_GetClassType_uitype;extern char string_843[];void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned*,const char*,unsigned,bool);
class EquippedItem{public:Instance item;BGSEquipSlot* slot;Index index;EquippedWeaponData* data;void LoadGame(BGSLoadFormBuffer*);};
// src: PC_PDB_2019 0x140e6e8c0
void EquippedItem::LoadGame(BGSLoadFormBuffer* b){item.BGSObjectInstance_LoadGame_BGSLoadFormBuffer(b);unsigned formid=0;b->BGSLoadGameBuffer_LoadFormID(&formid);slot=dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(formid));index.BGSEquipIndex_LoadGame(b);unsigned type=0;b->BGSLoadGameBuffer_LoadDataEndian(&type,4,4);if(type){unsigned crc;if(!(EquippedWeaponData_GetClassType_local_static_guard&1)){EquippedWeaponData_GetClassType_local_static_guard|=1;unsigned generated;BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&generated,string_843,0,false);crc=generated;EquippedWeaponData_GetClassType_uitype=crc;}else crc=EquippedWeaponData_GetClassType_uitype;EquippedWeaponData* created=0;if(type==crc)created=new EquippedWeaponData;EquippedWeaponData* old=data;if(old!=created){if(created)_InterlockedIncrement(&created->count);data=created;if(old&&!_InterlockedDecrement(&old->count))old->Release();}data->Load(b,this);}}
}   // namespace ns_EquippedItem_LoadGame

// @f4 0x140e6eaf0
namespace ns_EquippedWeaponData_ctor_Actor_BGSObjectInstanceT_TESObjectWEAP_BGSEquipIndex {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

extern volatile long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject
{
public:
    NiRefObject() : uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t uiRefCount;
};

class EquippedItemData : public NiRefObject
{
public:
    virtual ~EquippedItemData();
};

class Actor;
class TESAmmo;
class MuzzleFlash;
class NiAVObject;
class QueuedFile;
class BSCloneReserver;
class BGSSoundKeywordMapping;

class BGSAimModel : public TESForm
{
public:
    struct Data
    {
        float fMinConeDegrees;
    };

    Data AimModelData;  // +0x20
};

class AimModel
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    AimModel(Actor& arActor, const BGSAimModel::Data& arData);

    // Members not modelled yet; the object is 0xa0 bytes.
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
};

class TBO_InstanceData;

class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP
{
public:
    struct InstanceData
    {
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        BGSAimModel* pAimModel;  // +0x88
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unka0;
        uint64_t unka8;
        uint64_t unkb0;
        uint64_t unkb8;
        uint64_t unkc0;
        uint64_t unkc8;
        uint64_t unkd0;
        uint64_t unkd8;
        uint64_t unke0;
        uint64_t unke8;
        uint64_t unkf0;
        uint64_t unkf8;
        uint64_t unk100;
        uint64_t unk108;
        uint64_t unk110;
        uint64_t unk118;
        uint64_t unk120;
        uint64_t unk128;
        uint32_t unk130;
        uint8_t unk134;
        uint8_t unk135;
        uint8_t unk136;
        uint8_t eType;  // +0x137
    };

    // Base classes not modelled yet; weaponData starts at +0x198.
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    InstanceData weaponData;  // +0x198
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* GetObject() const { return (T*)pObject; }
    typename T::InstanceData* GetInstanceData() const { return (typename T::InstanceData*)pInstanceData; }
};

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}

    T* pObject;
};

class BSSoundHandle
{
public:
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

struct FireLocationEntry;

class EquippedWeaponData : public EquippedItemData
{
public:
    EquippedWeaponData(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual ~EquippedWeaponData();

    void PreloadWeapon(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
    void SetupFireSounds(const Actor& arActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
    void GenerateFireLocationData(const Actor& arActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);

    TESAmmo* pAmmo;  // +0x10
    uint32_t uiAmmoCount;  // +0x18
    AimModel* pAimModel;  // +0x20
    MuzzleFlash* pMuzzleFlash;  // +0x28
    NiAVObject* pFireNode;  // +0x30
    ATTACK_STATE_ENUM eAttackState;  // +0x38
    BSTArray<FireLocationEntry, BSTArrayHeapAllocator> FireLocationArray;  // +0x40
    NiPointer<QueuedFile> spWeaponPreload;  // +0x58
    NiPointer<QueuedFile> spProjectilePreload;  // +0x60
    NiPointer<BSCloneReserver> spReserveProjectileClones;  // +0x68
    BSSoundHandle hIdleSound;  // +0x70
    BSSoundHandle hAttackSound;  // +0x78
    BSSoundHandle hReverbSound;  // +0x80
    BSSoundHandle hPrevAttack;  // +0x88
    BSSoundHandle hPrevReverb;  // +0x90
    const BGSSoundKeywordMapping* pAttackSoundData;  // +0x98
    bool bReverbSoundIsTail;  // +0xa0
};

class BGSAimModelStandIn;

// src: PC_PDB_2019 0x140e6eaf0
EquippedWeaponData::EquippedWeaponData(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex)
    : pAmmo(0), uiAmmoCount(0), pAimModel(0), pMuzzleFlash(0), pFireNode(0), eAttackState(ATTACK_STATE_NONE),
      pAttackSoundData(0), bReverbSoundIsTail(false)
{
    TESObjectWEAP::InstanceData* pData = arWeapon.GetInstanceData();
    BGSAimModel* pAimModelForm = pData ? pData->pAimModel : arWeapon.GetObject()->weaponData.pAimModel;
    pAimModel = pAimModelForm ? new AimModel(*apActor, pAimModelForm->AimModelData) : 0;
    PreloadWeapon(apActor, arWeapon);
    SetupFireSounds(*apActor, arWeapon);
    uint8_t eType = arWeapon.GetObject()->weaponData.eType;
    if (eType == 10 || eType == 11)
        GenerateFireLocationData(*apActor, arWeapon, aEquipIndex);
}
}   // namespace ns_EquippedWeaponData_ctor_Actor_BGSObjectInstanceT_TESObjectWEAP_BGSEquipIndex

// @f4 0x140e6f170
namespace ns_EquippedWeaponData_PreloadWeapon {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_HIGH = 0, IO_TASK_PRIORITY_DEFAULT = 3 };

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
  }
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  BSTSmartPointer &operator=(T *file) {
    T *old = ptr;
    if (old != file) {
      if (file)
        _InterlockedIncrement(&file->refCount);
      ptr = file;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
      : spCollection(), pParent(apParent), ePriority(aePriority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      spCollection.ptr->QueueMe();
  }
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
} // namespace AnimationSystemUtils

class TBO_InstanceData;

class BGSPreloadable {
public:
  virtual ~BGSPreloadable();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Vf05();
  virtual void Vf06();
  virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueue,
                               IO_TASK_PRIORITY aePriority, QueuedFile *apParent,
                               const TBO_InstanceData *apInstanceData) const;
};

class TESObjectWEAP {
public:
  char formData[0x100];
  BGSPreloadable preloadable;
};

class Actor;
extern Actor *TESObjectREFR_pPlayerRefr;

template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  const TBO_InstanceData *spInstanceData;
};

class EquippedWeaponData {
public:
  char base[0x58];
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spWeaponPreload;
  void PreloadWeapon(Actor *apActor, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
};

// src: PC_PDB_2019 0x140e6f170
void EquippedWeaponData::PreloadWeapon(Actor *apActor, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) {
  if (arWeapon.pObject) {
    IO_TASK_PRIORITY ePriority = apActor == TESObjectREFR_pPlayerRefr ? IO_TASK_PRIORITY_HIGH : IO_TASK_PRIORITY_DEFAULT;
    spWeaponPreload = new QueuedFile(ePriority, 0, true);
    BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> queued(ePriority, spWeaponPreload.ptr);
    arWeapon.pObject->preloadable.QueueModelsImpl(queued, ePriority, spWeaponPreload.ptr, arWeapon.spInstanceData);
  }
}
}   // namespace ns_EquippedWeaponData_PreloadWeapon

// @f4 0x140e6fbc0
namespace ns_AIProcess_ClearFurniture {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Makes the handle invalid.
    void reset() { kHandle.uiBits = 0; }

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class Actor;

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    bool SetMarkerReserved(unsigned int auiMarker, Actor* apActor, bool abReserved, bool abForce);
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_COUNT = 9,
};

// src: PC_PDB_2019 (ActorState: SetSitSleepState in vtable slot 35)
class ActorState
{
public:
    virtual ~ActorState();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void SetSitSleepState(SIT_SLEEP_STATE aNewState);   // slot 35 (+0x118)

    // Whether the actor sits or sleeps in furniture (flags 18-19 of the second flags).
    bool IsInFurniture() const { return (uiFlags2 & 0xc0000) != 0; }

    unsigned int uiFlags1;   // 0x08
    unsigned int uiFlags2;   // 0x0c
};

// src: PC_PDB_2019 (Actor: ActorState at 0x128, the interaction flags at 0x134)
class Actor
{
public:
    void StopInteractingQuick(bool abAllowMovement, bool abExitImmediately, bool abResetSitSleepState);

    char cData000[0x128];
    ActorState kActorState;   // 0x128
};

struct SubgraphHandle;
template <class T, int N>
class BSTSmallArray;

namespace BGSAnimationSystemUtils
{
    void ReleaseSubGraph(const Actor& arActor, BSTSmallArray<SubgraphHandle, 2>& arHandles, bool abImmediate);
}

// The subgraph handle lists of a process (the furniture's at 0xc0).
struct ProcessSubGraphs
{
    char cData00[0xc0];
    char cFurnitureHandles[0x60];   // 0xc0
};

// src: PC_PDB_2019 (MiddleHighProcessData)
struct MiddleHighProcessData
{
    char cData000[0xdc];
    NiPoint3 kFurnitureOffset;                          // 0xdc
    char cData0E8[0x1d0];
    ProcessSubGraphs* pSubGraphs;                       // 0x2b8
    char cData2C0[0xe4];
    BSPointerHandle<TESObjectREFR> hOccupiedFurniture;  // 0x3a4
    char cData3A8[0x18];
    void* pFurnitureData;                               // 0x3c0
    char cData3C8[0x50];
    int iFurnitureEntry;                                // 0x418
    float fFurnitureAngle;                              // 0x41c
    char cData420[0x50];
    void* pFurnitureMarkerData;                         // 0x470
    unsigned int uiOccupiedMarker;                      // 0x478
};

extern const NiPoint3 NiPoint3_ZERO_2;   // NiPoint3::ZERO

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// src: PC_PDB_2019 (AIProcess: middleHigh at 0x08)
class AIProcess
{
public:
    void ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState);
    void ClearOccupiedFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState);

    char cData00[0x08];
    MiddleHighProcessData* middleHigh;   // 0x08
};

// Leaves the occupied furniture: frees its marker, stops the interaction and clears the furniture data.
// src: PC_PDB_2019 0x140e6fbc0
void AIProcess::ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState)
{
    if (!middleHigh)
        return;
    NiPointer<TESObjectREFR> spFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(middleHigh->hOccupiedFurniture, spFurniture);
    if (spFurniture)
        spFurniture->SetMarkerReserved(middleHigh->uiOccupiedMarker, &arActor, false, false);
    if (!arActor.kActorState.IsInFurniture())
        ClearOccupiedFurniture(arActor, aNewState);
    else if (aNewState == SIT_SLEEP_STATE_NORMAL)
        arActor.StopInteractingQuick(true, false, true);
    middleHigh->pFurnitureData = 0;
    NiPoint3& rOffset = middleHigh->kFurnitureOffset;
    rOffset.x = NiPoint3_ZERO_2.x;
    rOffset.y = NiPoint3_ZERO_2.y;
    rOffset.z = NiPoint3_ZERO_2.z;
    middleHigh->iFurnitureEntry = 0;
    middleHigh->fFurnitureAngle = -1.0f;
    middleHigh->pFurnitureMarkerData = 0;
    middleHigh->uiOccupiedMarker = 0xffffffff;
    middleHigh->hOccupiedFurniture.reset();
    if (aNewState != SIT_SLEEP_STATE_COUNT)
        arActor.kActorState.SetSitSleepState(aNewState);
    BGSAnimationSystemUtils::ReleaseSubGraph(arActor, *reinterpret_cast<BSTSmallArray<SubgraphHandle, 2>*>(middleHigh->pSubGraphs->cFurnitureHandles), true);
}
}   // namespace ns_AIProcess_ClearFurniture

// @f4 0x140e6fd50
namespace ns_AIProcess_ClearOccupiedFurniture {
// src: PC_PDB_2019 0x140e6fd50

class Actor;
class TESObjectREFR;
class HandleManager;

enum SIT_SLEEP_STATE {
    SIT_SLEEP_STATE_NONE = 0,
    SIT_SLEEP_STATE_SIT = 1,
    SIT_SLEEP_STATE_SLEEP = 9
};

template <int Bits, int Base>
class BSUntypedPointerHandle {};

template <class T, class H>
class BSPointerHandle {
public:
    uint32_t handle;
};

class NiRefObject {
public:
    virtual void unkVirtual0();
    virtual void releaseAtZero();

    void DecRef() {
        const long previous = _InterlockedExchangeAdd(&refCount, -1L);
        if (((previous - 1) & 0x3ff) == 0)
            releaseAtZero();
    }

    volatile long refCount;   // +0x08
};

class TESObjectREFR {
public:
    unsigned __int64 unk00, unk08, unk10, unk18;
    NiRefObject handleRef;    // +0x20

    __declspec(noalias) bool SetMarkerUsed(unsigned int marker, Actor& actor, bool flag1, bool flag2);
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->handleRef.DecRef(); }
    operator T*() const { return ptr; }

    T* ptr;
};

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

struct SubgraphHandle {};
template <class T, unsigned int N>
class BSTSmallArray {};

namespace BGSAnimationSystemUtils {
    __declspec(noalias) void ReleaseSubGraph(const Actor& actor, BSTSmallArray<SubgraphHandle, 2>& subgraphs, bool release);
}

struct AnimSubGraphHolder {
    char pad0[0xa0];
    BSTSmallArray<SubgraphHandle, 2> subgraphs;   // +0xa0
};

struct MiddleHighProcessData {
    char pad0[0x2b8];
    AnimSubGraphHolder* pAnim;                    // +0x2b8
    char pad1[0x3a8 - 0x2c0];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > occupiedFurniture; // +0x3a8
    char pad2[0x47c - 0x3ac];
    unsigned int markerValue;                     // +0x47c
    char pad3[0x4b7 - 0x480];
    bool bFurnitureOccupied;                      // +0x4b7
};

struct ActorState {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0a();
    virtual void unk0b();
    virtual void unk0c();
    virtual void unk0d();
    virtual void unk0e();
    virtual void unk0f();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1a();
    virtual void unk1b();
    virtual void unk1c();
    virtual void unk1d();
    virtual void unk1e();
    virtual void unk1f();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void SetSleepState(SIT_SLEEP_STATE state);
};

class Actor {
public:
    char pad0[0x128];
    ActorState actorState;                        // +0x128
    char pad1[0xbc0 - 0x148];
};

class PlayerCharacter {
public:
    char pad0[0xbc0];
    int playerField;                              // +0xbc0
};

extern PlayerCharacter* pPlayer_2;

class AIProcess {
public:
    void ClearOccupiedFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState);
    // src: PC_PDB_2019 0x140e6fd50

    char pad0[8];
    MiddleHighProcessData* pMiddleHigh;           // +0x08
};

void AIProcess::ClearOccupiedFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState)
{
    if (!pMiddleHigh)
        return;

    NiPointer<TESObjectREFR> spoccupiedFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->occupiedFurniture, spoccupiedFurniture);
    if (TESObjectREFR* pFurniture = spoccupiedFurniture)
        pFurniture->SetMarkerUsed(pMiddleHigh->markerValue, arActor, false, true);

    if (reinterpret_cast<PlayerCharacter*>(&arActor) == pPlayer_2)
        pPlayer_2->playerField = 0;

    pMiddleHigh->bFurnitureOccupied = false;
    pMiddleHigh->occupiedFurniture.handle = 0;
    pMiddleHigh->markerValue = static_cast<unsigned int>(-1);

    if (aNewState != SIT_SLEEP_STATE_SLEEP)
        arActor.actorState.SetSleepState(aNewState);

    BGSAnimationSystemUtils::ReleaseSubGraph(arActor, pMiddleHigh->pAnim->subgraphs, true);
}
}   // namespace ns_AIProcess_ClearOccupiedFurniture

// @f4 0x140e701e0
namespace ns_AIProcess_SetTarget_MiddleHigh {
class Actor;
class HandleManager;

class TESPackage
{
public:
    bool GetShouldReserveTarget() const;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arOther)
    {
        uiHandle = arOther.uiHandle;
        return *this;
    }
    bool operator==(const BSUntypedPointerHandle& arOther) const { return uiHandle == arOther.uiHandle; }
    bool operator!=(const BSUntypedPointerHandle& arOther) const { return uiHandle != arOther.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// The intrusive reference count every handle-managed object carries.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;      // +0x08
    uint32_t uiFormFlags;    // +0x10
    uint32_t uiFormID;       // +0x14
    uint16_t usInGameFlags;  // +0x18
    uint8_t ucFormType;      // +0x1a
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned int SetFirstFreeMarkerReserved(Actor* apActor, bool abReserve);
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// One slot of the global handle table.
struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.uiHandle = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }};

typedef BSPointerHandle<TESObjectREFR> RefHandle;

// The package an actor is running and the reference it is aimed at.
struct ActorPackage
{
    void SetTarget(RefHandle ahTarget) { hTarget = ahTarget; }

    uint64_t uiPackageLock;  // +0x00
    TESPackage* pPackage;    // +0x08
    void* pPackageData;      // +0x10
    RefHandle hTarget;       // +0x18
    int32_t iCurrentProcedureIndex;  // +0x1c
    float fPackageStartTime;         // +0x20
    uint32_t uiModifiedFlags;        // +0x24
    uint64_t uiPackageState;         // +0x28
};

struct MiddleHighProcessData;
class AIProcess;

namespace MiddleHighUtil
{
    void ClearReservation(AIProcess& arProcess, MiddleHighProcessData& arData);
}

struct MiddleHighProcessData
{
    uint8_t aDataBeforeRunOncePackage[0x60];  // +0x00, not used here
    ActorPackage RunOncePackage;            // +0x60
    uint8_t aDataBeforeMarkerIndex[0x3dc];  // +0x90, not used here
    unsigned int uiReservedMarkerIndex;     // +0x46c
};

class AIProcess
{
public:
    ActorPackage* GetRunningPackage()
    {
        if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage)
        {
            return &pMiddleHigh->RunOncePackage;
        }
        return &CurrentPackage;
    }

    void SetTarget_MiddleHigh(Actor* apActor, RefHandle ahRef);

    void* pMiddleLow;                    // +0x00
    MiddleHighProcessData* pMiddleHigh;  // +0x08
    void* pHigh;                         // +0x10
    ActorPackage CurrentPackage;         // +0x18
    float fHourLastProcessed;            // +0x48
    float fTimeAdjustmentsMade;          // +0x4c
    unsigned int iDateLastProcessed;     // +0x50
    void* pCachedValues;                 // +0x58
    int iNumberItemsActivate;            // +0x60
    void* pObjectListItem;               // +0x68 ObjectList
    void* pObjectListNext;
    void* pGenericLocationsItem;         // +0x78 GenericLocationsList
    void* pGenericLocationsNext;
    void* pAcquireObject;                // +0x88
    void* pSavedAcquireObject;           // +0x90
    float fEssentialDownTimer;           // +0x98
    float fDeathTime;                    // +0x9c
    float fTrackedDamage;                // +0xa0
    void* pItemBeingUsed;                // +0xa8
    float fCombatDelayTimerStart;        // +0xb0 fCombatDelayTimer
    float fCombatDelayTimerDuration;     // +0xb4
    RefHandle hFollowTarget;             // +0xb8
    RefHandle hTarget;                   // +0xbc
};

// src: PC_PDB_2019 0x140e701e0
void AIProcess::SetTarget_MiddleHigh(Actor* apActor, RefHandle ahRef)
{
    if (ahRef != hTarget)
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, spref);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, sptarget);

        if (spref)
        {
            MiddleHighUtil::ClearReservation(*this, *pMiddleHigh);
        }

        GetRunningPackage()->SetTarget(ahRef);
        hTarget = ahRef;

        if (sptarget)
        {
            if (CurrentPackage.pPackage && CurrentPackage.pPackage->GetShouldReserveTarget())
            {
                pMiddleHigh->uiReservedMarkerIndex = sptarget->SetFirstFreeMarkerReserved(apActor, true);
            }
        }
    }
}
}   // namespace ns_AIProcess_SetTarget_MiddleHigh

// @f4 0x140e70310
namespace ns_AIProcess_ClearTarget_MiddleHigh {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// The null handle.  Read by AIProcess::ClearTarget (PC_PDB_2019 0x140e2a310).
extern "C" const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

class TESPackage;
class ActorPackageData;

// A package an actor runs.  src: PC_PDB_2019 ActorPackage
class ActorPackage {
public:
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    ActorPackageData* pData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned short iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags;
    unsigned char ucPreferredSpeed;
};

// A BSTArray of event sinks on the heap allocator.
struct UnknownE70310SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    UnknownE70310SinkArray sinks;
    UnknownE70310SinkArray pendingRegisters;
    UnknownE70310SinkArray pendingUnregisters;
    int8_t notifying;
};

struct ActorInventoryEvent;
class bhkNPCollisionObject;

// Process data of actors in the middle-high and high process levels.  src: PC_PDB_2019 MiddleHighProcessData
struct MiddleHighProcessData {
    BSTEventSource<ActorInventoryEvent> InventoryEventSource;
    NiPointer<bhkNPCollisionObject> spPoseBound;
    ActorPackage RunOncePackage;
};

struct MiddleLowProcessData;
struct HighProcessData;
class CachedValues;
class ObjectstoAcquire;
class TESBoundObject;

// A singly linked list.  src: PC_PDB_2019 BSSimpleList<T>
template <class T>
class BSSimpleList {
public:
    T item;
    BSSimpleList* pNext;
};

// A timer.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    float fStartTime;
    float fTargetTime;
};

// The process data of an actor.  src: PC_PDB_2019 AIProcess
class AIProcess {
public:
    // src: PC_PDB_2019 0x140e72d30
    ActorPackage* GetActorPackageThatIsRunning()
    {
        if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
            return &pMiddleHigh->RunOncePackage;
        }
        return &CurrentPackage;
    }

    void ClearTarget_MiddleHigh();

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

// src: PC_PDB_2019 MiddleHighUtil
namespace MiddleHighUtil {
// src: PC_PDB_2019 ClearReservation
void ClearReservation(AIProcess& arProcess, MiddleHighProcessData& arData);
}

// Clears the target of the process and of the running package.
// src: PC_PDB_2019 0x140e70310
void AIProcess::ClearTarget_MiddleHigh()
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget) {
        MiddleHighUtil::ClearReservation(*this, *pMiddleHigh);
    }
    GetActorPackageThatIsRunning()->hTarget = BSUntypedPointerHandle_21_5_hNull;
    hTarget = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_AIProcess_ClearTarget_MiddleHigh

// @f4 0x140e708a0
namespace ns_AIProcess_ResolveEquipmentQueue {
// Runs the queued equip and unequip requests of an actor whose files have finished loading.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

class TESForm;
class Actor;
class BGSEquipSlot;

// Instance data of an object; reference counted.  src: PC_PDB_2019 (class name)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    uint32_t DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        return newRefCount;
    }

    long refCount;
};

// An object form together with its instance data.  src: PC_PDB_2019 (class name)
class BGSObjectInstance {
public:
    // src: PC_PDB_2019 0x1402f7b50
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);

    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0) {
            delete data;
        }
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

// A file being loaded in the background.  src: PC_PDB_2019 (class name)
class QueuedFile {
public:
    virtual ~QueuedFile();

    // src: PC_PDB_2019 0x141ca7d20
    bool GetAllChildrenFinished() const;

    uint32_t DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        return newRefCount;
    }

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// src: PC_PDB_2019 (class name)
class ActorEquipManager {
public:
    // src: PC_PDB_2019 0x140e1bcd0
    bool EquipObject(Actor* actor, const BGSObjectInstance& object, uint32_t stackID, uint32_t number, const BGSEquipSlot* slot, bool queueEquip, bool forceEquip, bool playSounds, bool applyNow, bool locked);
    // src: PC_PDB_2019 0x140e1c0b0
    bool UnequipObject(Actor* actor, const BGSObjectInstance& object, uint32_t number, const BGSEquipSlot* slot, uint32_t stackID, bool queueEquip, bool forceEquip, bool playSounds, bool applyNow, const BGSEquipSlot* slotBeingReplaced);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;

// One queued equip or unequip request.
struct QueuedEquipment {
    ~QueuedEquipment()
    {
        QueuedFile* loadingFile = file;
        if (loadingFile && loadingFile->DecRef() == 0) {
            delete loadingFile;
        }
    }

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    QueuedEquipment* next;
    TESForm* object;
    uint32_t stackID;
    uint32_t number;
    const BGSEquipSlot* slot;
    const BGSEquipSlot* slotBeingReplaced;
    uint8_t unk28;
    bool forceEquip;
    bool playSounds;
    bool applyNow;
    bool locked;
    QueuedFile* file;
    bool equip;
};

struct MiddleHighProcessData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    QueuedEquipment* equipmentQueue;
};

// src: PC_PDB_2019 (class name)
class AIProcess {
public:
    void ResolveEquipmentQueue(Actor* actor);

    uint64_t unk00;
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e708a0
void AIProcess::ResolveEquipmentQueue(Actor* actor)
{
    if (!middleHigh || !middleHigh->equipmentQueue) {
        return;
    }
    QueuedEquipment** link = &middleHigh->equipmentQueue;
    for (QueuedEquipment* entry = *link; entry; entry = *link) {
        if (entry->file && !entry->file->GetAllChildrenFinished()) {
            link = &entry->next;
            continue;
        }
        *link = entry->next;
        if (entry->equip) {
            BGSObjectInstance instance(entry->object, 0);
            BSTSingletonSDMBase_pinstanceS_71->EquipObject(actor, instance, entry->stackID, entry->number, entry->slot, false, entry->forceEquip, entry->playSounds, entry->applyNow, entry->locked);
        } else {
            BGSObjectInstance instance(entry->object, 0);
            BSTSingletonSDMBase_pinstanceS_71->UnequipObject(actor, instance, entry->number, entry->slot, 0xFFFFFFFF, false, entry->forceEquip, entry->playSounds, entry->applyNow, entry->slotBeingReplaced);
        }
        delete entry;
    }
}
}   // namespace ns_AIProcess_ResolveEquipmentQueue

// @f4 0x140e71920
namespace ns_AIProcess_GetSubGraphIdleManagerRoots_bool_BSScrapArray_BSFixedString {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    const char* data;
};

namespace BehaviorNameRemappingSingleton {
    bool GetRemappedBehaviorName(BSFixedString& arRootBehaviorName) throw();
}

struct SubgraphIdentifier {
    unsigned __int64 identifier;
};

struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    unsigned char count;
    unsigned char activeCount;
    bool forFirstPerson;
};

extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, void* arFunctor, unsigned int auiAllocSize,
                          unsigned int auiNewAllocSize, unsigned int auiElemSize) throw();

class ScrapHeap;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct ScrapArrayFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T* Data() { return static_cast<T*>(data); }
    void Push(const T& aItem) {
        ScrapArrayFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        unsigned int index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff)
            new (&Data()[index]) T(aItem);
    }
    void ReserveExtra(unsigned int auiCount) {
        if (size + auiCount > capacity) {
            ScrapArrayFunctor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = this;
            BSTArrayBase_SetAllocSize(this, &functor, capacity, size + auiCount, sizeof(T));
        }
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
};

struct MiddleHighProcessData {
    char pad000[0x268];
    BSTArray<SubGraphIdleRootData> subGraphIdleManagerRoots;
};

class AIProcess {
public:
    bool GetSubGraphIdleManagerRoots(bool abForFirst, BSScrapArray<BSFixedString>& arBehaviorRootA) const;

    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e71920
bool AIProcess::GetSubGraphIdleManagerRoots(bool abForFirst, BSScrapArray<BSFixedString>& arBehaviorRootA) const
{
    bool result = false;
    if (pMiddleHigh) {
        arBehaviorRootA.ReserveExtra(pMiddleHigh->subGraphIdleManagerRoots.size);

        for (int i = pMiddleHigh->subGraphIdleManagerRoots.size - 1; i >= 0; --i) {
            if (pMiddleHigh->subGraphIdleManagerRoots[i].forFirstPerson == abForFirst
                && pMiddleHigh->subGraphIdleManagerRoots[i].count > 0) {
                BSFixedString idleRootName(pMiddleHigh->subGraphIdleManagerRoots[i].idleRootName);
                BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);
                arBehaviorRootA.Push(idleRootName);
                result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_AIProcess_GetSubGraphIdleManagerRoots_bool_BSScrapArray_BSFixedString

// @f4 0x140e71aa0
namespace ns_AIProcess_GetSubGraphRootData {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    const char* data;
};

namespace BehaviorNameRemappingSingleton {
    bool GetRemappedBehaviorName(BSFixedString& arRootBehaviorName) throw();
}

struct SubgraphIdentifier {
    unsigned __int64 identifier;
};

struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    unsigned char count;
    unsigned char activeCount;
    bool forFirstPerson;
};

struct BGSBehaviorRootData {
    BGSBehaviorRootData(const BSFixedString& idleManagerRoot, const BSFixedString& behaviorRoot,
                        const SubgraphIdentifier& id, bool firstPerson) throw();

    BSFixedString idleManagerRootToUse;
    BSFixedString behaviorRootFilename;
    SubgraphIdentifier identifier;
    bool firstPerson;
};

extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, void* arFunctor, unsigned int auiAllocSize,
                          unsigned int auiNewAllocSize, unsigned int auiElemSize) throw();

class ScrapHeap;


// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct ScrapArrayFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T* Data() { return static_cast<T*>(data); }
    void Emplace(const BSFixedString& aP0, const BSFixedString& aP1, const SubgraphIdentifier& aP2, bool aP3) {
        ScrapArrayFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        unsigned int index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff)
            new (&Data()[index]) T(aP0, aP1, aP2, aP3);
    }
    void ReserveExtra(unsigned int auiCount) {
        if (size + auiCount > capacity) {
            ScrapArrayFunctor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = this;
            BSTArrayBase_SetAllocSize(this, &functor, capacity, size + auiCount, sizeof(T));
        }
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
};

struct MiddleHighProcessData {
    char pad000[0x268];
    BSTArray<SubGraphIdleRootData> subGraphIdleManagerRoots;
};

class AIProcess {
public:
    bool GetSubGraphRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA,
                             bool abAllowReleasedRoots) const;

    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e71aa0
bool AIProcess::GetSubGraphRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA,
                                    bool abAllowReleasedRoots) const
{
    if (pMiddleHigh) {
        arBehaviorRootA.ReserveExtra(pMiddleHigh->subGraphIdleManagerRoots.size);

        for (unsigned int i = 0; i < pMiddleHigh->subGraphIdleManagerRoots.size; ++i) {
            if (abOnlyCollectActiveRoots && pMiddleHigh->subGraphIdleManagerRoots[i].activeCount <= 0)
                continue;
            if (!abAllowReleasedRoots && pMiddleHigh->subGraphIdleManagerRoots[i].count <= 0)
                continue;

            BSFixedString idleRootName(pMiddleHigh->subGraphIdleManagerRoots[i].idleRootName);
            BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);

            SubGraphIdleRootData& root = pMiddleHigh->subGraphIdleManagerRoots[i];
            arBehaviorRootA.Emplace(idleRootName, root.idleRootName, root.subGraphID, root.forFirstPerson);
        }
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetSubGraphRootData

// @f4 0x140e71c50
namespace ns_AIProcess_GetActiveButReleasedRootData {
class BSFixedString {
public:
    uint64_t value;

    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
};

struct SubgraphIdentifier {
    uint64_t value;
};

namespace BehaviorNameRemappingSingleton {
bool GetRemappedBehaviorName(BSFixedString& name);
}

struct BSTObjectArenaScrapAlloc {
};

struct BGSBehaviorRootData {
    BGSBehaviorRootData(const BSFixedString& rootName, const BSFixedString& behaviorName,
                        const SubgraphIdentifier& identifier, bool isIdle);
};

class AIProcess;

template <class T, class Allocator, uint32_t PageSize>
class BSTObjectArena {
private:
    void* Reserve();
    friend class AIProcess;
};

// One animation-graph root recorded by the middle-high process.
struct BehaviorRootRecord {
    SubgraphIdentifier identifier;  // +0x00
    BSFixedString behaviorName;     // +0x08
    uint8_t released;               // +0x10
    uint8_t active;                 // +0x11
    bool idle;                      // +0x12
};

struct MiddleHighProcessData {
    unsigned char reserved[0x268];
    BehaviorRootRecord* rootData;  // +0x268
    uint64_t reserved270;          // +0x270
    uint32_t rootDataCount;        // +0x278
};

class AIProcess {
public:
    bool GetActiveButReleasedRootData(
        BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>& arBehaviorRootA) const;

    void* pMiddleLow;                   // +0x00
    MiddleHighProcessData* pMiddleHigh;  // +0x08
};

// src: PC_PDB_2019 0x140e71c50
bool AIProcess::GetActiveButReleasedRootData(
    BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>& arBehaviorRootA) const
{
    bool found = false;
    if (pMiddleHigh)
    {
        for (uint32_t i = 0; i < pMiddleHigh->rootDataCount; ++i)
        {
            BehaviorRootRecord& record = pMiddleHigh->rootData[i];
            if (record.active > 0 && record.released == 0)
            {
                BSFixedString idleRootName(pMiddleHigh->rootData[i].behaviorName);
                BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);

                BehaviorRootRecord& remappedRecord = pMiddleHigh->rootData[i];
                const bool isIdle = pMiddleHigh->rootData[i].idle;
                void* storage = arBehaviorRootA.Reserve();
                if (storage)
                {
                    new (storage) BGSBehaviorRootData(idleRootName, remappedRecord.behaviorName,
                                                      remappedRecord.identifier, isIdle);
                }
                found = true;
            }
        }
    }
    return found;
}
}   // namespace ns_AIProcess_GetActiveButReleasedRootData

// @f4 0x140e72e30
namespace ns_AIProcess_GetRagdollPenetrationUtil {
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* ptr)
    {
        ptr->IncRef();
    }
    template <class T>
    static void Release(T* ptr)
    {
        if (ptr->DecRef() == 0) {
            delete ptr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer()
    {
        if (ptr) {
            RefManager::Release(ptr);
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* newPtr = rhs.ptr;
        T* oldPtr = ptr;
        if (newPtr != oldPtr) {
            if (newPtr) {
                RefManager::Acquire(newPtr);
            }
            ptr = newPtr;
            if (oldPtr) {
                RefManager::Release(oldPtr);
            }
        }
        return *this;
    }
    T* get() const { return ptr; }

    T* ptr;
};

class bhkRagdollPenetrationUtil
{
public:
    virtual ~bhkRagdollPenetrationUtil();

    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }

    volatile long refCount;  // 08
};

class MiddleHighProcessData
{
public:
    char pad000[0x3E8];
    BSTSmartPointer<bhkRagdollPenetrationUtil> spRagdollPenetrationUtil;  // 3E8
};

class AIProcess
{
public:
    bool GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil>& util) const;

    char pad00[0x8];
    MiddleHighProcessData* middleHigh;  // 08
};

// src: PC_PDB_2019 0x140e72e30
bool AIProcess::GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil>& util) const
{
    BSTSmartPointer<bhkRagdollPenetrationUtil> nullUtil;
    util = middleHigh ? middleHigh->spRagdollPenetrationUtil : nullUtil;
    return util.get() != nullptr;
}
}   // namespace ns_AIProcess_GetRagdollPenetrationUtil

// @f4 0x140e72ed0
namespace ns_AIProcess_SitOrSleep {
class AIProcess;
class Actor;
class BGSDefaultObjectManager;
class BGSKeyword;
class ExtraDataList;
class NiPoint3;
class TES;
class TESFurniture;
class TESIdleForm;
class TESObjectCELL;
class TESObjectREFR;
class TESPackage;
struct SubgraphIdentifier;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    void Delete() throw() { DeleteThis(); }
    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            Delete();
    }
};

class NiAVObject;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) { handle = o.handle; }
    bool operator==(const BSPointerHandle& o) const { return handle == o.handle; }
};

class TESForm {
public:
    virtual ~TESForm();
    char formData[0x18];
};
class NiAVObject {
public:
    char properties[0x6c];
    float scale;
};
class NiPoint3 { public: float x, y, z; };
class KeywordBase {
public:
    virtual ~KeywordBase();
    bool Has(const BGSKeyword* k) const { return HasKeyword(k, 0); }
    virtual bool HasKeyword(const BGSKeyword*, unsigned int) const;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
class TESFurniture { public: char formData[0x17c]; unsigned iFurnFlags; };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char graphData[0x20];
    KeywordBase keywords;
    char referenceState[0x60];
    TESObjectCELL* pParentCell;
    char transform[0x20];
    TESFurniture* objectReference;
    char refData[0x18];
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
    NiAVObject* Get3D() const { return (*(NiAVObject* (***)(const TESObjectREFR*))this)[0x8c](this); }
    ActorHandle GetMarkerUser(unsigned int, bool) const;
};
class ActorState {
public:
    void** table;
    unsigned movement, weapon;
    int sitSleepState() const { return reinterpret_cast<int (*)(const ActorState*)>(table[0x24])(this); }
};
class Actor : public TESObjectREFR {
public:
    char magicTarget[0x18];
    ActorState state;
    void draw(bool value) { (*(void (***)(Actor*,bool))this)[0xc9](this,value); }
    bool AddChange(unsigned flag) { return (*(bool (***)(Actor*,unsigned))this)[13](this,flag); }
};
template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    NiPointer(const NiPointer& o) throw() : ptr(o.ptr)
    {
        if (ptr)
            ptr->IncRefCount();
    }
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    void Set(T* value) throw()
    {
        T* old = ptr;
        if (old != value) {
            if (value)
                value->IncRefCount();
            ptr = value;
            if (old)
                old->DecRefCount();
        }
    }
};

// One slot of the handle manager's table.
struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    // Resolves a handle; a stale handle is cleared.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.handle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
                aHandle.handle = 0;
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.ptr != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.handle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.ptr != 0;
    }
};

class MarkerUserPointer : public NiPointer<Actor> {
public:
    MarkerUserPointer(const ActorHandle& handle) {
        BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer(handle, *this);
    }
};
class TESPackage { public: char info[0x24]; unsigned char type; };
class GraphContainer { public: char data[0x20]; };
struct SubgraphIdentifier { unsigned graph, index; };
struct MiddleHighProcessData {
    char state[0xdc];
    NiPoint3 FurniturePathPoint;
    char animState[0x2b8-0xe8];
    GraphContainer* SubGraphHandleA;
    char furnitureState[0x3a4-0x2c0];
    RefHandle hCurrentFurniture;
    char handles[0x18];
    TESIdleForm* pFurnitureIdle;
    char animation[0x50];
    float fFurnitureAngle;
    char locations[0x54];
    SubgraphIdentifier CurrentFurnitureSubgraphID;
    unsigned iCurrentFurnitureMarkerId;
};
class AIProcess {
public:
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    char packageState[0xb0];
    RefHandle hGenericLocation;
    bool SitOrSleep(Actor& arActor);
};
class BGSDefaultObjectManager {
public:
    char objects[0x8a8];
    BGSKeyword* scaleKeyword;
};
extern RefHandle BSUntypedPointerHandle_21_5_hNull;
extern TES* tes_2;
extern Actor* TESObjectREFR_pPlayerRefr;
extern bool AIProcess_QAggroRadiusStarted(const AIProcess*);
extern class TESPackage * AIProcess_GetPackageThatIsRunning_AIProcess_2(AIProcess *self);
extern bool TESObjectREFR_IsPerch(TESObjectREFR const *self);
extern bool AIProcess_GetAlert(AIProcess const *self);
extern bool Actor_IsInActiveCombat(Actor const *self);
extern void Actor_HideShield(Actor *self, bool abHide);
extern bool AIProcess_GetIsFurnitureForSleeping(AIProcess const *self, bool bCheckOccupied);
extern void Actor_StopSneaking(Actor *self);
extern void AIProcess_SetSitSleepState(AIProcess *self, class Actor * apActor, int aeState);
extern void BGSAnimationSystemUtils_SwapSubGraphContainers(void * arFirstContainer, void * arSecondContainer);
extern void BGSAnimationSystemUtils_ReleaseSubGraph(class Actor const & arActorC, void * arSubGraphHandleA, bool abShouldPerformRelinkC);
extern bool TESObjectREFR_SetMarkerUsed(TESObjectREFR *self, unsigned int aiMarkerIndex, class Actor & arActor, bool abVal, bool abIgnoreReservations);
extern void Actor_ClearPath(Actor *self);
extern int TES_GetCellPriority(TES *self, class TESObjectCELL const * apCell, class NiPoint3 * apPos);
extern bool BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(class Actor const & arActorC, void * arSubGraphHandleAC, void * arePriorityC);
extern bool PlayFurnitureAnimation_AIProcess_MiddleHigh(class AIProcess & arProcess, class Actor & arActor, class TESObjectREFR const & arFurnitureRef, class NiPoint3 const & arEntryPoint, float afEntryHeading, class TESIdleForm const * apFurnitureIdle, struct SubgraphIdentifier const & arSubGraphID);
extern bool TESObjectREFR_IsFurniture(TESObjectREFR const *self);
extern bool TESFurniture_IsWorkbench(TESFurniture const *self, class TESObjectREFR const * apRef);
extern void UIUtils_ShowCraftingMenu(class TESObjectREFR * apFurniture);
extern class BGSDefaultObjectManager & BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern void Actor_StartFurnitureScaleAnim(Actor *self, float afNewScale);
extern void ExtraDataList_SetCachedScale(ExtraDataList *self, float af3DScale, float afRefScale);
extern class BGSKeyword * PowerArmor_GetFurnitureKeyword();
extern void PowerArmor_InitiatePowerArmorEnter(class Actor & arWearer, class TESObjectREFR & arArmorFurniture, bool abInstant);

// src: PC_PDB_2019 0x140e72ed0
bool AIProcess::SitOrSleep(Actor& arActor) {
    if (pMiddleHigh && !AIProcess_QAggroRadiusStarted(this)) {
        TESPackage* package = AIProcess_GetPackageThatIsRunning_AIProcess_2(this);
        NiPointer<TESObjectREFR> spcurrentFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
        TESObjectREFR* furniture = spcurrentFurniture.ptr;
        if (!furniture || (!furniture->Get3D() && !TESObjectREFR_IsPerch(furniture) && (!package || package->type != 0x25)))
            return false;
        bool allowWeapon = ((furniture->objectReference->iFurnFlags >> 23) & 1) != 0;
        if ((arActor.state.weapon & 0xe) && !AIProcess_GetAlert(this) && !Actor_IsInActiveCombat(&arActor) && !allowWeapon) {
            arActor.draw(false);
            return true;
        }
        Actor_HideShield(&arActor, true);
        hGenericLocation = BSUntypedPointerHandle_21_5_hNull;
        bool sleep = AIProcess_GetIsFurnitureForSleeping(this, false);
        if (!arActor.state.sitSleepState()) {
            Actor_StopSneaking(&arActor);
            if (!package || package->type != 0x25) {
                MarkerUserPointer spactor(furniture->GetMarkerUser(pMiddleHigh->iCurrentFurnitureMarkerId, true));
                if (spactor.ptr && spactor.ptr != &arActor) {
                    AIProcess_SetSitSleepState(this, &arActor, 0);
                    return true;
                }
            }
            if (pMiddleHigh->pFurnitureIdle) {
                BGSAnimationSystemUtils_SwapSubGraphContainers(pMiddleHigh->SubGraphHandleA + 5, pMiddleHigh->SubGraphHandleA + 6);
                BGSAnimationSystemUtils_ReleaseSubGraph(arActor, pMiddleHigh->SubGraphHandleA + 6, true);
            }
            AIProcess_SetSitSleepState(this, &arActor, sleep ? 5 : 1);
            TESObjectREFR_SetMarkerUsed(furniture, pMiddleHigh->iCurrentFurnitureMarkerId, arActor, true, true);
        }
        switch (arActor.state.sitSleepState()) {
        case 1:
        case 5: {
            Actor_ClearPath(&arActor);
            int epriority = TES_GetCellPriority(tes_2, arActor.pParentCell, 0);
            if (BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(arActor, pMiddleHigh->SubGraphHandleA + 5, &epriority) &&
                PlayFurnitureAnimation_AIProcess_MiddleHigh(*this, arActor, *furniture, pMiddleHigh->FurniturePathPoint,
                              pMiddleHigh->fFurnitureAngle, pMiddleHigh->pFurnitureIdle, pMiddleHigh->CurrentFurnitureSubgraphID)) {
                AIProcess_SetSitSleepState(this, &arActor, sleep ? 6 : 2);
                if (&arActor == TESObjectREFR_pPlayerRefr && TESObjectREFR_IsFurniture(furniture) &&
                    TESFurniture_IsWorkbench(furniture->objectReference, furniture))
                    UIUtils_ShowCraftingMenu(furniture);
                BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
                BGSDefaultObjectManager& defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
                if (furniture->keywords.HasKeyword(defaults.scaleKeyword, 0)) {
                    Actor_StartFurnitureScaleAnim(&arActor, 1.0f);
                    arActor.AddChange(0x80000000u);
                    float scale = arActor.Get3D() ? arActor.Get3D()->scale : 1.0f;
                    ExtraDataList_SetCachedScale(arActor.spExtraList, scale, arActor.usRefScale * 0.01f);
                }
                if (furniture->keywords.Has(PowerArmor_GetFurnitureKeyword()))
                    PowerArmor_InitiatePowerArmorEnter(arActor, *furniture, false);
            }
            break;
        }
        }
    }
    return true;
}
}   // namespace ns_AIProcess_SitOrSleep

// @f4 0x140e743e0
#pragma push_macro("VSLOT")
namespace ns_AIProcess_ClearKnockState {
#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44)
};

class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};


class BipedAnim
{
public:
    ~BipedAnim();
    void ClearDroppedWeapons();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    uint32_t uiRefCount;   // 00 (BSIntrusiveRefCounted)
};

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    template <class F>
    void ForEachAnimationGraph(F& arFunctor);

    uint32_t uiRefCount;   // 08 (BSIntrusiveRefCounted)
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
        {
            __assume(apObject != 0);   // __assume (project rules allow it): the game deletes with no second null test
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager<T>::Acquire(arRhs.pObject);
    }
    ~BSTSmartPointer()
    {
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace RagdollSystemUtils
{
    struct RemoveRagdollFromWorldFunctor
    {
        RemoveRagdollFromWorldFunctor() : bRemoved(false) {}
        bool bRemoved;
    };

    struct UpdateRagdollConstraints
    {
        UpdateRagdollConstraints() : bUpdated(false) {}
        bool bUpdated;
    };
}

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

class bhkNPCollisionObject;

// stand-in for the closure of the lambda in AIProcess::ClearKnockState
struct ClearKnockStateVisitor
{
    BSVisit::BSVisitControl operator()(bhkNPCollisionObject* apObject) const;
};

// BSVisit::TraverseScenegraphNPCollision<lambda> (the lambda's mangled name cannot be reproduced)
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_2811bfb7(NiAVObject* apObject, const ClearKnockStateVisitor& arFunctor);

class IAnimationGraphManagerHolder
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3)
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;   // +0x20

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const
    {
        return GetAnimationGraphManagerImpl(arspManager);
    }
};

class TESObjectREFR;

class ExtraDataList
{
public:
    void SetRagDollData(TESObjectREFR* apRef);
};

struct LOADED_REF_DATA
{
    uint8_t pad00[0x20];
    uint8_t ucFlags;   // 20
};

// stand-in for NiTFlags<unsigned int, Actor>
template <class T, class OWNER>
class NiTFlags
{
public:
    bool GetBit31() const { return (m_uFlags >> 31) & 1; }

    T m_uFlags;
};

enum WEAPON_STATE
{
    WEAPON_STATE_SHEATHED = 0,
    WEAPON_STATE_WANT_TO_DRAW = 1,
    WEAPON_STATE_DRAWING = 2,
    WEAPON_STATE_DRAWN = 3,
    WEAPON_STATE_WANT_TO_SHEATHE = 4,
    WEAPON_STATE_SHEATHING = 5
};

enum KNOCK_STATE_ENUM
{
    KNOCK_STATE_NORMAL = 0,
    KNOCK_STATE_QUEUED = 7
};

class ActorState
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33)
    virtual bool SetWeaponState(WEAPON_STATE aeState);   // +0x110

    KNOCK_STATE_ENUM GetKnockState() const { return static_cast<KNOCK_STATE_ENUM>((uiFlags1 >> 21) & 0xf); }
    void SetKnockState(KNOCK_STATE_ENUM aeState)
    {
        uiFlags1 &= ~0x1e00000;
        uiFlags1 |= (aeState & 0xf) << 21;
    }
    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>((uiFlags2 >> 1) & 7); }

    uint32_t uiFlags1;   // 08
    uint32_t uiFlags2;   // 0C
};

class TESObjectREFRBase
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13)
    virtual void AddChange(uint32_t auiChangeFlags);   // +0x70
    VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68) VSLOT(69)
    VSLOT(70) VSLOT(71) VSLOT(72) VSLOT(73) VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159)
    VSLOT(160)
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;   // +0x508
    VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169)
    VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189)
    VSLOT(190) VSLOT(191)
    virtual bool QKnockStateBlocked(bool abCheck);   // +0x600 (stand-in name)

    uint8_t pad008[0x48 - 0x8];
};

class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder
{
public:
    uint8_t pad050[0xb8 - 0x50];
    TESObjectCELL* pParentCell;          // B8
    uint8_t pad0c0[0xf0 - 0xc0];
    LOADED_REF_DATA* pLoadedData;        // F0
    bool IsLoadedFlag0() const { if (pLoadedData) return (pLoadedData->ucFlags & 1) != 0; return false; }
    uint8_t pad0f8[0x100 - 0xf8];
    ExtraDataList* pExtraList;           // 100
    uint8_t pad108[0x110 - 0x108];
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint8_t pad08[0x18 - 0x8];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    NiAVObject* GetRoot3D() const;
    unsigned char GetMobilityCrippled() const;
    void UpdateWeaponState();

    uint8_t pad138[0x2d0 - 0x138];
    NiTFlags<unsigned int, Actor> m_uFlags;   // 2D0
};

class PlayerCharacter : public Actor
{
};

extern PlayerCharacter* TESObjectREFR_pPlayerRefr;   // PlayerCharacter singleton

class PlayerCamera
{
public:
    void StopBleedoutMode(bool abInstant);
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;   // PlayerCamera::pinstanceS

class MiddleHighProcessData;

class AIProcess
{
public:
    void ClearKnockState(Actor& arActor, bool aQueryMobilityForKnockState);
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& arActor);

    void* pMiddleLow;                    // 00
    MiddleHighProcessData* pMiddleHigh;  // 08
};

// Uses __assume in BSTSmartPointerIntrusiveRefCount::Release (no null test before the delete, as in the game).
// src: PC_PDB_2019 0x140e743e0
void AIProcess::ClearKnockState(Actor& arActor, bool aQueryMobilityForKnockState)
{
    if (!pMiddleHigh || !arActor.GetKnockState() || arActor.m_uFlags.GetBit31())
        return;
    if (arActor.QKnockStateBlocked(true))
    {
        arActor.SetKnockState(KNOCK_STATE_NORMAL);
        return;
    }
    if (arActor.IsLoadedFlag0())
    {
        NiAVObject* pRoot = arActor.GetRoot3D();
        RagdollSystemUtils::RemoveRagdollFromWorldFunctor remRagdollFunc;
        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager->ForEachAnimationGraph(remRagdollFunc);
        }
        if (remRagdollFunc.bRemoved)
        {
            bhkWorld* pWorld = arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
            bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
            BSVisit_TraverseScenegraphNPCollision_lambda_2811bfb7(pRoot, ClearKnockStateVisitor());
        }
        else
        {
            RagdollSystemUtils::UpdateRagdollConstraints updateRagdollConstraintsFunc;
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager->ForEachAnimationGraph(updateRagdollConstraintsFunc);
        }
    }
    BSTSmartPointer<BipedAnim> spBiped(arActor.GetBiped(false));
    if (spBiped)
        spBiped->ClearDroppedWeapons();
    arActor.pExtraList->SetRagDollData(0);
    arActor.AddChange(4);
    BSFaceGenAnimationData* pFaceData = GetFaceAnimationData(arActor);
    if (pFaceData && pFaceData->bDead)
        pFaceData->SetDead(false, false);
    KNOCK_STATE_ENUM eKnockState;
    if (aQueryMobilityForKnockState && &arActor != TESObjectREFR_pPlayerRefr && arActor.GetMobilityCrippled() == 2)
        eKnockState = KNOCK_STATE_QUEUED;
    else
        eKnockState = KNOCK_STATE_NORMAL;
    arActor.SetKnockState(eKnockState);
    if (&arActor == TESObjectREFR_pPlayerRefr)
        BSTSingletonSDMBase_pinstanceS_6->StopBleedoutMode(true);
    if (arActor.GetWeaponState() == WEAPON_STATE_DRAWING)
        arActor.SetWeaponState(WEAPON_STATE_WANT_TO_DRAW);
    else if (arActor.GetWeaponState() == WEAPON_STATE_SHEATHING)
        arActor.SetWeaponState(WEAPON_STATE_WANT_TO_SHEATHE);
    arActor.UpdateWeaponState();
}
}   // namespace ns_AIProcess_ClearKnockState
#pragma pop_macro("VSLOT")

// @f4 0x140e74780
namespace ns_AIProcess_QueueBodyPartData {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3 };

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
  }
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  BSTSmartPointer &operator=(T *file) {
    T *old = ptr;
    if (old != file) {
      if (file)
        _InterlockedIncrement(&file->refCount);
      ptr = file;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
      : spCollection(), pParent(apParent), ePriority(aePriority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      spCollection.ptr->QueueMe();
  }
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
} // namespace AnimationSystemUtils

class TBO_InstanceData;

class BGSPreloadable {
public:
  virtual ~BGSPreloadable();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Vf05();
  virtual void Vf06();
  virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueue,
                               IO_TASK_PRIORITY aePriority, QueuedFile *apParent,
                               const TBO_InstanceData *apInstanceData) const;
};

class BGSBodyPartData {
public:
  char formAndModel[0x50];
  BGSPreloadable preloadable;
};

class TESRace {
public:
  char raceData[0xb8];
  BGSPreloadable preloadable;
};

class TESObjectREFR {
public:
  bool GetEditorDead() const;
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x418];
  TESRace *pRace;
  BGSBodyPartData *GetBodyPartData() const;
};

class MiddleHighProcessData {
public:
  char data[0x3f0];
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spBodyPartPreload;
};

class AIProcess {
public:
  void *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  void QueueBodyPartData(const Actor &arActor, IO_TASK_PRIORITY aePriority);
};

// src: PC_PDB_2019 0x140e74780
void AIProcess::QueueBodyPartData(const Actor &arActor, IO_TASK_PRIORITY aePriority) {
  if (pMiddleHigh) {
    BGSBodyPartData *pBodyPartData = arActor.GetBodyPartData();
    if (pBodyPartData) {
      pMiddleHigh->spBodyPartPreload = new QueuedFile(aePriority, 0, true);
      BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> autoq(
          aePriority, pMiddleHigh->spBodyPartPreload.ptr);
      pBodyPartData->preloadable.QueueModelsImpl(autoq, aePriority, pMiddleHigh->spBodyPartPreload.ptr, 0);
      if (arActor.pRace)
        arActor.pRace->preloadable.QueueModelsImpl(autoq, aePriority, pMiddleHigh->spBodyPartPreload.ptr, 0);
    }
  } else {
    arActor.GetEditorDead();
  }
}
}   // namespace ns_AIProcess_QueueBodyPartData

// @f4 0x140e749c0
namespace ns_AIProcess_SetSitSleepState {
class Actor;
class BGSKeyword;
class BSAnimationGraphManager;
class ExtraDataList;
class NiAVObject;
class RefrInteraction;
class SpellItem;
class TESBoundObject;
class TESObjectCELL;
class TESObjectREFR;
class TBO_InstanceData;
class bhkWorld;

namespace RagdollSystemUtils {
struct ResetRagdollFunctor {
    bool preserveVelocity;
};
struct SetPhysicsWorldFunctor {
    bhkWorld* world;
    bool addToWorld;
};
}

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    enum FormType { kSpell = 0x19, kActor = 0x41 };
    uint8_t GetFormType() const { return formType; }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class BGSKeyword : public TESForm {};
class TESBoundObject : public TESForm {};
class SpellItem : public TESForm {};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : pointer(0) {}
    explicit NiPointer(T* object) : pointer(object)
    {
        if (pointer)
            pointer->IncRefCount();
    }
    ~NiPointer()
    {
        if (pointer)
            pointer->DecRefCount();
    }
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BSIntrusiveRefCounted {
public:
    long DecRefCount() const { return _InterlockedDecrement(&refCount); }

private:
    mutable volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* object)
    {
        if (object && object->DecRefCount() == 0)
            delete object;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer()
    {
        RefCount::Release(pointer);
    }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BSAnimationGraphManager : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphManager();
    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager>&);
    template <class Functor> void ForEachAnimationGraph(Functor&);
};

class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    virtual ~SyncQueueObj();
};

class RefrInteraction : public SyncQueueObj {
public:
    bool GetActor(NiPointer<Actor>&) const;
    bool GetTargetAsActor(NiPointer<Actor>&) const;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class HandleManager;
template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};

extern "C" const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle*, NiPointer<TESObjectREFR>&);

class ObjectRefHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    explicit ObjectRefHandleSmartPointer(const ObjectRefHandle& handle)
    {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, *this);
    }
};

class TESFurniture : public TESBoundObject {
public:
    bool UsesAllMarkers() const { return (furnitureFlags & 0x01000000) != 0; }
    void HandleMultiActorFurniture(TESObjectREFR&, TESObjectREFR&, bool) const;

private:
    char furnitureData[0x17c - sizeof(TESBoundObject)];
    uint32_t furnitureFlags;

public:
    TESForm* interactionSpell;
};

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
class BSFixedString;

class IAnimationGraphManagerHolder {
public:
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& manager) const
    {
        return DoGetAnimationGraphManager(manager);
    }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();
    virtual void UpdateAnimationGraph(float);
    virtual bool DoGetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>&) const;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class ExtraDataList {
public:
    float GetCached3DScale();
    float GetCachedRefScale();
    void SetCachedScale(float, float);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner {
public:
    virtual NiAVObject* Get3D() const;
    ObjectRefHandle GetHandle();
    bool IsFurniture() const;
    bool AllMarkerUsersInteracting();
    bool HasExtraDataA9();
    bool GetInteraction(BSTSmartPointer<RefrInteraction>&) const;
    bool SetMarkerUsed(unsigned, Actor&, bool, bool);

    template <class T> T* As()
    {
        return GetFormType() == T::FORM_TYPE ? static_cast<T*>(this) : 0;
    }

    TESObjectCELL* GetParentCell() const { return pParentCell; }
    TESBoundObject* GetObjectReference() const { return objectReference; }
    ExtraDataList* GetExtraList() const { return spExtraList; }
    void SetRawScale(uint16_t scale) { refScale = scale; }

private:
    char referenceEvents[0x58];
    TESObjectCELL* pParentCell;
    char transform[0x20];
    TESBoundObject* objectReference;
    char referenceData[0x18];
    ExtraDataList* spExtraList;
    uint16_t refScale;
    char remainingReferenceData[6];
};

enum SIT_SLEEP_STATE {
    kNormal,
    kWantToSit,
    kWaitingForSitAnimation,
    kSitting,
    kWantToStand,
    kWantToSleep,
    kWaitingForSleepAnimation,
    kSleeping,
    kWantToWake
};

class MagicTarget {
public:
    virtual ~MagicTarget();

private:
    char targetData[0x10];
};

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return dispatch->getSitSleepState(this); }
    bool SetSitSleepState(SIT_SLEEP_STATE state) { return dispatch->setSitSleepState(this, state); }

private:
    struct VTable {
        const void* earlierMethods[35];
        bool (*setSitSleepState)(ActorState*, SIT_SLEEP_STATE);
        SIT_SLEEP_STATE (*getSitSleepState)(const ActorState*);
    };
    const VTable* dispatch;
    unsigned stateFlags[2];
};

class TESRace {
public:
    bool UsesBipedCollisionWithoutController() const { return ((raceFlags >> 18) & 1) != 0; }

private:
    char raceData[0x1a0];
    unsigned raceFlags;
};

enum COL_LAYER { kLayerBiped = 8, kLayerCharController = 30, kLayerBipedNoCC = 33 };
enum BIPED_PART { kNoBipedPart = 32 };

class CFilter {
public:
    unsigned GetLayer() const { return filterInfo & 0x7f; }
    unsigned GetGroup() const { return filterInfo >> 16; }
    void EnableCharacterCollision() { filterInfo &= ~(1u << 15); }
    unsigned GetFilterInfo() const { return filterInfo; }

private:
    unsigned filterInfo;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject {
    char controllerData[0x328];

public:
    float fFallStartHeight;
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    enum { FORM_TYPE = kActor };
    bool IsMount() const { return ((uiFlags >> 1) & 1) != 0; }
    void UseGraphTransform() { uiFlags |= 0x100; }
    void HideShield(bool);
    void ApplySpell(SpellItem*, Actor*, TESBoundObject*);
    void StartFurnitureScaleAnim(float);
    bool ShouldBeRagdolled() const;
    CFilter GetCollisionFilter() const;
    TESRace* GetRace() const { return pRace; }

private:
    char actorData[0x418 - 0x138];
    TESRace* pRace;
    char raceAndActorFlags[0x43c - 0x420];
    unsigned uiFlags;
};

extern "C" void Actor_SetMountDismount(Actor* actor, bool isMounting);

class PlayerCharacter : public Actor {
public:
    bool AllowsFurnitureEvents() const { return (furnitureEventFlags & 2) != 0; }

private:
    char playerData[0xdfe - 0x440];
    uint8_t furnitureEventFlags;
};

extern "C" Actor* TESObjectREFR_pPlayerRefr;
extern "C" PlayerCharacter* pPlayer_2;
extern "C" bool bhkWorld_bAddBipedWhenKeyframed;

namespace TESFurnitureEvent {
enum FurnitureEventType { kEnter, kExit };
}

namespace TESObjectREFR_Events {
void SendFurniture(const NiPointer<TESObjectREFR>&, const NiPointer<TESObjectREFR>&,
                   TESFurnitureEvent::FurnitureEventType);
void SendExitFurniture(const NiPointer<TESObjectREFR>&, const NiPointer<TESObjectREFR>&);
void SendActivate(const NiPointer<TESObjectREFR>&, const NiPointer<TESObjectREFR>&);
}

namespace ActorSounds {
void UpdateAwakeSound(Actor&);
}

class BGSDefaultObjectManager;
template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    const BGSKeyword* GetFurnitureScaleKeyword() const
    {
        return static_cast<const BGSKeyword*>(QInstance().objects[0x8a8 / sizeof(TESForm*)]);
    }

private:
    TESForm* objects[0x8a8 / sizeof(TESForm*) + 1];
};

class TaskQueueInterface {
public:
    void QueueHavokCollisionFilterChange(bhkNPCollisionObject*, unsigned);
    void QueueHavokRemove(NiAVObject* __restrict);
    void QueueHavokCollisionLayerGroupChange(NiAVObject* __restrict, COL_LAYER, unsigned);
    void QueueHavokAdd(NiAVObject* __restrict, bhkWorld*, unsigned, BIPED_PART);
};
extern "C" TaskQueueInterface* TaskQueueInterface_pInstance;

class RagdollFurnitureModifier {
public:
    void SetRagdollInFurnitureForScene(NiAVObject&, bool);
};
extern "C" RagdollFurnitureModifier* BSTSingletonSDMBase_pinstanceS_66;

extern "C" float fFurnitureAnimationStartTimeout_uValue_str;
extern "C" float fFurnitureAnimationTimeout_uValue_str;

struct MiddleLowProcessData;
struct MiddleHighProcessData {
    char beforeFurnitureHandles[0x3a4];
    ObjectRefHandle reservedFurniture;
    ObjectRefHandle occupiedFurniture;
    char beforeCharacterController[0x3e0 - 0x3ac];
    bhkCharacterController* characterController;
    char beforeFurnitureTimers[0x440 - 0x3e8];
    float furnitureTimer;
    char beforeSleepTimer[0x450 - 0x444];
    float sleepTimer;
    char beforeFurnitureMarkers[0x478 - 0x454];
    unsigned reservedFurnitureMarker;
    unsigned occupiedFurnitureMarker;
};

class AIProcess {
public:
    void SetSitSleepState(Actor* actor, SIT_SLEEP_STATE state);
    void SetupAnimationForSitSleep(Actor&, TESObjectREFR*);
    void SetupCharacterControllerForSitSleep(Actor&, TESObjectREFR*, unsigned);
    void ClearFurniture(Actor&, SIT_SLEEP_STATE);
    void ClearOccupiedFurniture(Actor&, SIT_SLEEP_STATE);

private:
    ObjectRefHandle GetFurnitureHandle() const
    {
        return pMiddleHigh ? pMiddleHigh->reservedFurniture : BSUntypedPointerHandle_21_5_hNull;
    }
    ObjectRefHandle GetOccupiedFurnitureHandle() const
    {
        return pMiddleHigh ? pMiddleHigh->occupiedFurniture : BSUntypedPointerHandle_21_5_hNull;
    }

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e749c0
void AIProcess::SetSitSleepState(Actor* actor, SIT_SLEEP_STATE state)
{
    if (!pMiddleHigh || !actor)
        return;

    const SIT_SLEEP_STATE oldState = actor->GetSitSleepState();
    const bool wasOccupied = oldState == kSitting || oldState == kSleeping;
    const bool nowOccupied = state == kSitting || state == kSleeping;
    if ((state == kWantToSit || state == kWantToSleep || (oldState == kNormal && nowOccupied)) && pMiddleHigh) {
        pMiddleHigh->occupiedFurniture = pMiddleHigh->reservedFurniture;
        pMiddleHigh->occupiedFurnitureMarker = pMiddleHigh->reservedFurnitureMarker;
    }

    NiPointer<TESObjectREFR> furniture;
    BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(pMiddleHigh->occupiedFurniture, furniture);
    const unsigned marker = pMiddleHigh->occupiedFurnitureMarker;
    const bool isMount = (furniture.get() && furniture->As<Actor>()) ? furniture->As<Actor>()->IsMount() : false;
    TESFurniture* furnitureBase = furniture.get() && furniture->IsFurniture()
        ? static_cast<TESFurniture*>(furniture->GetObjectReference()) : 0;
    const bool wasFull = furnitureBase && furnitureBase->UsesAllMarkers() && furniture->AllMarkerUsersInteracting();
    NiAVObject* actor3D = actor->TESObjectREFR::Get3D();
    if (actor3D && actor != TESObjectREFR_pPlayerRefr && nowOccupied && !wasOccupied && furniture.get() && !isMount)
        furniture->SetMarkerUsed(marker, *actor, true, true);

    if (state != oldState) {
        switch (state) {
        case kWantToSit:
        case kWantToSleep:
            pMiddleHigh->furnitureTimer = fFurnitureAnimationStartTimeout_uValue_str;
            break;
        case kWaitingForSitAnimation:
        case kWantToStand:
        case kWaitingForSleepAnimation:
        case kWantToWake:
            pMiddleHigh->furnitureTimer = fFurnitureAnimationTimeout_uValue_str;
            break;
        case kSleeping:
            if (pMiddleHigh)
                pMiddleHigh->sleepTimer = 5.0f;
            // Fall through to the effects common to sitting and sleeping.
        case kSitting:
            actor->HideShield(true);
            if (furniture.get() && !isMount) {
                ObjectRefHandleSmartPointer actorRef(actor->GetHandle());
                TESObjectREFR_Events::SendFurniture(actorRef, furniture, TESFurnitureEvent::kEnter);
            }
            if (furnitureBase && furnitureBase->interactionSpell && furnitureBase->interactionSpell->GetFormType() == TESForm::kSpell) {
                SpellItem* spell = static_cast<SpellItem*>(furnitureBase->interactionSpell);
                actor->ApplySpell(spell, actor, furnitureBase);
            }
            pMiddleHigh->furnitureTimer = 0.0f;
            break;
        case kNormal:
            if (furniture.get()) {
                ObjectRefHandleSmartPointer actorRef(actor->GetHandle());
                TESObjectREFR_Events::SendFurniture(actorRef, furniture, TESFurnitureEvent::kExit);
            }
            actor->HideShield(false);
            if (furniture.get()) {
                const BGSKeyword* scaleKeyword = BGSDefaultObjectManager::QInstance().GetFurnitureScaleKeyword();
                if (furniture->HasKeyword(scaleKeyword, 0)) {
                    actor->StartFurnitureScaleAnim(actor->GetExtraList()->GetCached3DScale());
                    const float percent = actor->GetExtraList()->GetCachedRefScale() * 100.0f;
                    const int whole = static_cast<int>(percent);
                    actor->SetRawScale(static_cast<uint16_t>(whole + (percent - static_cast<float>(whole) >= 0.5f)));
                    actor->GetExtraList()->SetCachedScale(0.0f, 0.0f);
                }
            }
            pMiddleHigh->furnitureTimer = 0.0f;
            break;
        default:
            break;
        }

        if (state == kWantToSit || state == kWantToSleep || (oldState == kNormal && nowOccupied))
            SetupAnimationForSitSleep(*actor, furniture.get());

        if (!isMount && state == kNormal) {
            BSTSmartPointer<BSAnimationGraphManager> furnitureManager;
            BSTSmartPointer<BSAnimationGraphManager> actorManager;
            if (furniture.get() && furniture->GetAnimationGraphManager(furnitureManager) && actor->GetAnimationGraphManager(actorManager))
                actorManager->RemoveDependentManager(furnitureManager);
        }

        BSTSmartPointer<RefrInteraction> interaction;
        if (actor->HasExtraDataA9() && (state == kNormal || state == kSitting) && actor->GetInteraction(interaction)) {
            NiPointer<Actor> interactingActor;
            NiPointer<Actor> targetActor;
            if (interaction->GetActor(interactingActor) && interaction->GetTargetAsActor(targetActor)) {
                Actor_SetMountDismount(interactingActor.get(), false);
                Actor_SetMountDismount(targetActor.get(), false);
            }
        }
        if (oldState == kSleeping)
            actor->UseGraphTransform();
    }

    bhkCharacterController* controller = pMiddleHigh->characterController;
    if (controller) {
        bhkWorld* world = actor->GetParentCell() ? actor->GetParentCell()->GetHavokWorld() : 0;
        if (state == kWantToSit || state == kWantToSleep) {
            SetupCharacterControllerForSitSleep(*actor, furniture.get(), marker);
        } else if (state == kNormal && oldState != state) {
            CFilter filter = controller->GetCollisionFilterInfo();
            if (filter.GetLayer() == kLayerCharController)
                filter.EnableCharacterCollision();
            TaskQueueInterface_pInstance->QueueHavokCollisionFilterChange(controller, filter.GetFilterInfo());
            if (actor3D)
                BSTSingletonSDMBase_pinstanceS_66->SetRagdollInFurnitureForScene(*actor3D, false);
            if (!actor->ShouldBeRagdolled()) {
                controller->fFallStartHeight = 0.0f;
                const COL_LAYER layer = actor->GetRace() && actor->GetRace()->UsesBipedCollisionWithoutController()
                    ? kLayerBipedNoCC : kLayerBiped;
                if (!bhkWorld_bAddBipedWhenKeyframed && layer != kLayerBipedNoCC)
                    TaskQueueInterface_pInstance->QueueHavokRemove(actor3D);
                TaskQueueInterface_pInstance->QueueHavokCollisionLayerGroupChange(actor3D, layer, actor->GetCollisionFilter().GetGroup());
                if (layer == kLayerBipedNoCC)
                    TaskQueueInterface_pInstance->QueueHavokAdd(actor3D, world, 0, kNoBipedPart);
                RagdollSystemUtils::ResetRagdollFunctor resetRagdoll = { false };
                BSTSmartPointer<BSAnimationGraphManager> animationManager;
                if (actor->GetAnimationGraphManager(animationManager))
                    animationManager->ForEachAnimationGraph(resetRagdoll);
            }
            RagdollSystemUtils::SetPhysicsWorldFunctor setPhysicsWorld = { world, false };
            BSTSmartPointer<BSAnimationGraphManager> animationManager;
            if (actor->GetAnimationGraphManager(animationManager))
                animationManager->ForEachAnimationGraph(setPhysicsWorld);
        }
    }

    actor->ActorState::SetSitSleepState(state);
    if (state == kNormal && oldState != kNormal) {
        if (GetOccupiedFurnitureHandle() == GetFurnitureHandle())
            ClearFurniture(*actor, kNormal);
        ClearOccupiedFurniture(*actor, kNormal);
    }
    ActorSounds::UpdateAwakeSound(*actor);

    const bool exitingFurniture = wasOccupied && !nowOccupied;
    if (furniture.get() && ((oldState == kNormal && state != kNormal) || exitingFurniture)) {
        if (actor != TESObjectREFR_pPlayerRefr || pPlayer_2->AllowsFurnitureEvents()) {
            if (exitingFurniture)
                TESObjectREFR_Events::SendExitFurniture(furniture, NiPointer<TESObjectREFR>(actor));
            else
                TESObjectREFR_Events::SendActivate(furniture, NiPointer<TESObjectREFR>(actor));
        }
    }

    if (!((nowOccupied && !wasOccupied) || (!nowOccupied && wasOccupied)))
        return;
    const bool entering = nowOccupied && !wasOccupied;
    if (furnitureBase && furnitureBase->UsesAllMarkers() &&
        ((entering && furniture->AllMarkerUsersInteracting()) || (wasFull && !entering)))
        furnitureBase->HandleMultiActorFurniture(*furniture.get(), *actor, entering);
}
}   // namespace ns_AIProcess_SetSitSleepState

// @f4 0x140e753d0
namespace ns_AIProcess_GetIsFurnitureForSleeping {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle != arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// The null handle (bss).
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the smart pointer
    // stays in a register across later calls instead of being re-read from the stack); noalias makes callers here
    // assume the same.
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

enum ENUM_FORM_ID {
    FORM_TYPE_ACHR = 0x41
};

class TESForm {
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    void* pUnknown08;
    uint32_t iFormFlags;                  // +0x10
    uint32_t iFormID;                     // +0x14
    uint16_t sInGameFormFlags;            // +0x18
    uint8_t cFormType;                    // +0x1a
};

class TESBoundObject : public TESForm {
};

class TESFurniture : public TESBoundObject {
public:
    bool CanSleepOn();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsFurniture() const;
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    float Angle[4];                       // +0xc0, data.Angle (NiPoint3A)
    float Location[4];                    // +0xd0, data.Location (NiPoint3A)
    TESBoundObject* pObjectReference;     // +0xe0, data.pObjectReference
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
};

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

class Actor : public TESObjectREFR {
public:
    bool IsAMount() const { return (uiFlags & 2) != 0; }

    UnknownBlock100 Unknown110[3];
    void* pUnknown410;
    void* pUnknown418;
    void* pUnknown420;
    void* pUnknown428;
    uint32_t AddingToOrRemovingFromScene;    // +0x430
    uint32_t uiUnknown434;
    uint32_t uiUnknown438;
    uint32_t uiFlags;                        // +0x43c
};

// Reference cast by form type (null when the reference is not an actor).
inline Actor* AsActor(TESObjectREFR* pRef)
{
    return pRef->GetFormType() == FORM_TYPE_ACHR ? static_cast<Actor*>(pRef) : nullptr;
}

class MiddleHighProcessData {
public:
    UnknownBlock100 Unknown000[3];
    void* pUnknown300;
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    void* pUnknown398;
    uint32_t uiUnknown3A0;
    ObjectRefHandle hCurrentFurniture;    // +0x3a4
    ObjectRefHandle hOccupiedFurniture;   // +0x3a8
};

class AIProcess {
public:
    bool GetIsFurnitureForSleeping(bool bCheckOccupied) const;

    ObjectRefHandle GetOccupiedFurniture() const { return pMiddleHigh ? pMiddleHigh->hOccupiedFurniture : BSUntypedPointerHandle_21_5_hNull; }
    ObjectRefHandle GetCurrentFurniture() const { return pMiddleHigh ? pMiddleHigh->hCurrentFurniture : BSUntypedPointerHandle_21_5_hNull; }

    void* pMiddleLow;                     // +0x00
    MiddleHighProcessData* pMiddleHigh;   // +0x08
};

// src: PC_PDB_2019 0x140e753d0
bool AIProcess::GetIsFurnitureForSleeping(bool bCheckOccupied) const
{
    ObjectRefHandle furnHandle = bCheckOccupied ? GetOccupiedFurniture() : GetCurrentFurniture();
    const bool bHasFurniture = furnHandle != BSUntypedPointerHandle_21_5_hNull;
    NiPointer<TESObjectREFR> spfurn;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(furnHandle, spfurn);
    TESFurniture* pFurniture = (spfurn && spfurn->IsFurniture()) ? static_cast<TESFurniture*>(spfurn->GetObjectReference()) : nullptr;
    return (pFurniture && pFurniture->CanSleepOn()) ||
           (!pFurniture && bHasFurniture && !(spfurn && AsActor(spfurn) && AsActor(spfurn)->IsAMount()));
}
}   // namespace ns_AIProcess_GetIsFurnitureForSleeping

// @f4 0x140e754f0
namespace ns_AIProcess_GetIsFurnitureForSitting {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle != arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// The null handle (bss).
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the smart pointer
    // stays in a register across later calls instead of being re-read from the stack); noalias makes callers here
    // assume the same.
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class TESBoundObject : public TESForm {
};

class TESFurniture : public TESBoundObject {
public:
    bool CanSitOn();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsFurniture() const;
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    float Angle[4];                       // +0xc0, data.Angle (NiPoint3A)
    float Location[4];                    // +0xd0, data.Location (NiPoint3A)
    TESBoundObject* pObjectReference;     // +0xe0, data.pObjectReference
};

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

class MiddleHighProcessData {
public:
    UnknownBlock100 Unknown000[3];
    void* pUnknown300;
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    void* pUnknown398;
    uint32_t uiUnknown3A0;
    ObjectRefHandle hCurrentFurniture;    // +0x3a4
    ObjectRefHandle hOccupiedFurniture;   // +0x3a8
};

class AIProcess {
public:
    bool GetIsFurnitureForSitting(bool bCheckOccupied) const;

    ObjectRefHandle GetOccupiedFurniture() const { return pMiddleHigh ? pMiddleHigh->hOccupiedFurniture : BSUntypedPointerHandle_21_5_hNull; }
    ObjectRefHandle GetCurrentFurniture() const { return pMiddleHigh ? pMiddleHigh->hCurrentFurniture : BSUntypedPointerHandle_21_5_hNull; }

    void* pMiddleLow;                     // +0x00
    MiddleHighProcessData* pMiddleHigh;   // +0x08
};

// src: PC_PDB_2019 0x140e754f0
bool AIProcess::GetIsFurnitureForSitting(bool bCheckOccupied) const
{
    ObjectRefHandle furnHandle = bCheckOccupied ? GetOccupiedFurniture() : GetCurrentFurniture();
    const bool bHasFurniture = furnHandle != BSUntypedPointerHandle_21_5_hNull;
    NiPointer<TESObjectREFR> spfurn;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(furnHandle, spfurn);
    TESFurniture* pFurniture = (spfurn && spfurn->IsFurniture()) ? static_cast<TESFurniture*>(spfurn->GetObjectReference()) : nullptr;
    return (pFurniture && pFurniture->CanSitOn()) || (!pFurniture && bHasFurniture);
}
}   // namespace ns_AIProcess_GetIsFurnitureForSitting

// @f4 0x140e75ff0
namespace ns_AIProcess_IsInCombatFurniture {
// src: PC_PDB_2019 TESFurniture
class TESFurniture {
public:
    // src: PC_PDB_2019 0x140315370
    static bool CanUseForCombat(const TESObjectREFR& arRef);
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A smart pointer filled from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// The null handle, returned when there is no process data.  Read by AIProcess::GetOccupiedFurniture (PC_PDB_2019 0x140e753a0).
extern "C" const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// Process data of actors in the middle-high and high process levels.  src: PC_PDB_2019 MiddleHighProcessData
struct MiddleHighProcessData {
    // Fields before 0x3a0 are not used here.
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    float fHeadHeightOffset;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentFurniture;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOccupiedFurniture;
};

struct MiddleLowProcessData;

// The process data of an actor.  src: PC_PDB_2019 AIProcess
class AIProcess {
public:
    // src: PC_PDB_2019 0x140e753a0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOccupiedFurniture() const
    {
        return pMiddleHigh ? pMiddleHigh->hOccupiedFurniture : BSUntypedPointerHandle_21_5_hNull;
    }

    bool IsInCombatFurniture() const;

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// Whether the actor sits in furniture it can use in combat.
// src: PC_PDB_2019 0x140e75ff0
bool AIProcess::IsInCombatFurniture() const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfurniture(GetOccupiedFurniture());
    return spfurniture && TESFurniture::CanUseForCombat(*spfurniture);
}
}   // namespace ns_AIProcess_IsInCombatFurniture

// @f4 0x140e76980
namespace ns_AIProcess_GetLightingShaderProperty {
// src: PDB 1.10.155

class BSLightingShaderProperty;

// Intrusive reference-counted base: the count sits just past the vtable pointer,
// and the virtual DeleteThis is the vtable slot at +0x08.
class NiRefObject
{
public:
    virtual ~NiRefObject() {}
    virtual void DeleteThis() {}
    void IncRefCount() { _InterlockedIncrement(&referenceCount); }
    void IncRefCountFast() { ++referenceCount; }
    void DecRefCount()
    {
        long r = _InterlockedDecrement(&referenceCount);
        if (r == 0) {
            DeleteThis();
        }
    }

protected:
    long referenceCount;   // +0x08
};

class BSLightingShaderProperty : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pointer(0) {}
    NiPointer(T* a_pointer)
    {
        if (a_pointer) {
            a_pointer->IncRefCount();
        }
        pointer = a_pointer;
    }
    NiPointer(const NiPointer& a_rhs) : pointer(a_rhs.pointer)
    {
        if (pointer) {
            pointer->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (pointer) {
            pointer->DecRefCount();
        }
    }
    operator T*() const { return Get(); }
    T* Get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// Stand-in for the AI process's shader data; the lighting property lives at +0x218.
class BSShaderData
{
public:
    NiPointer<BSLightingShaderProperty> GetLightingShaderProperty() const
    {
        return lightingShaderProperty;
    }

    char unk000[0x218];
    BSLightingShaderProperty* lightingShaderProperty;   // +0x218
};

class AIProcess
{
public:
    char unk000[0x08u];
    BSShaderData* __restrict shaderData;   // +0x08

    BSLightingShaderProperty* GetLightingShaderProperty();
};

BSLightingShaderProperty* AIProcess::GetLightingShaderProperty()
{
    BSShaderData* sd = this->shaderData;
    return sd ? NiPointer<BSLightingShaderProperty>(sd->lightingShaderProperty) : NiPointer<BSLightingShaderProperty>();
}
}   // namespace ns_AIProcess_GetLightingShaderProperty

// @f4 0x140e78250
namespace ns_AIProcess_GetCurrentMuzzleFlash {
// A reference-counted object (count at 8; slot 1 destroys it).
struct RefCounted
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
    uint8_t       unk0C[0x28 - 0xc];
    void*         value;    // 0x28
};

// A smart pointer released on destruction.
struct Pointer
{
    Pointer() : object(NULL) {}
    ~Pointer()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis();
        }
    }

    RefCounted* object;
};

struct Object;
bool AIProcess_GetEquippedWeaponData(Object* object, void* key, Pointer* result);

struct Object
{
    void* AIProcess_GetCurrentMuzzleFlash(void* key, void* unused);
};

void* Object::AIProcess_GetCurrentMuzzleFlash(void* key, void* unused)
{
    void* value = NULL;
    Pointer result;
    if (AIProcess_GetEquippedWeaponData(this, key, &result))
    {
        value = result.object->value;
    }
    return value;
}
}   // namespace ns_AIProcess_GetCurrentMuzzleFlash

// @f4 0x140e78370
namespace ns_AIProcess_GetAimModel {
// A reference-counted object (count at 8; slot 1 destroys it).
struct RefCounted
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
    uint8_t       unk0C[0x20 - 0xc];
    void*         value;    // 0x20
};

// A smart pointer released on destruction.
struct Pointer
{
    Pointer() : object(NULL) {}
    ~Pointer()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis();
        }
    }

    RefCounted* object;
};

struct Object;
bool AIProcess_GetEquippedWeaponData(Object* object, void* key, Pointer* result);

struct Object
{
    void* AIProcess_GetAimModel(void* key, void* unused);
};

void* Object::AIProcess_GetAimModel(void* key, void* unused)
{
    void* value = NULL;
    Pointer result;
    if (AIProcess_GetEquippedWeaponData(this, key, &result))
    {
        value = result.object->value;
    }
    return value;
}
}   // namespace ns_AIProcess_GetAimModel

// @f4 0x140e78a30
namespace ns_AIProcess_SetFaceSkinnedNode {
// src: PC_PDB_2019 0x140e78a30 (function name)
// src: PDB 1.10.155 (class, base, member, method, parameter names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, destructor, the conversion to the pointer; the size, 0x8)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    operator T*() const { return m_pObject; }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the base chain, shortened to NiRefObject, which holds the reference count; the size, 0x2e8)
class BSFaceGenAnimationData : public NiRefObject
{
    uint8_t unknown010[0x2d8];
};

// src: PDB 1.10.155 (member; the size, 0x190)
class BSFaceGenNiNode
{
public:
    uint8_t unknown000[0x170];
    NiPointer<BSFaceGenAnimationData> spAnimationData;
    uint8_t unknown178[0x18];
};

// src: PDB 1.10.155 (members; the size, 0x4c0)
class MiddleHighProcessData
{
public:
    uint8_t unknown000[0x210];
    BSFaceGenNiNode* pFaceNodeSkinned;
    uint8_t unknown218[0x1b0];
    BSFaceGenAnimationData* pFaceAnimationData;
    uint8_t unknown3d0[0xf0];
};

class MiddleLowProcessData;

// src: PDB 1.10.155 (members, SetFaceSkinnedNode and its parameter; the size, 0xe8)
class AIProcess
{
public:
    void SetFaceSkinnedNode(BSFaceGenNiNode* apNode);

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    uint8_t unknown010[0xd8];
};

// Sets the actor's skinned face node and the face animation data it carries (none without a node).
void AIProcess::SetFaceSkinnedNode(BSFaceGenNiNode* apNode)
{
    if (pMiddleHigh)
    {
        pMiddleHigh->pFaceNodeSkinned = apNode;
        pMiddleHigh->pFaceAnimationData = apNode ? apNode->spAnimationData : NiPointer<BSFaceGenAnimationData>();
    }
}
}   // namespace ns_AIProcess_SetFaceSkinnedNode

// @f4 0x140e78eb0
namespace ns_AIProcess_GetPoseBound {
// src: PC_PDB_2019 0x140e78eb0 (function name)
// src: PDB 1.10.155 (class, base, member, method names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, destructor, the conversion to the pointer; the size, 0x8)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    operator T*() const { return m_pObject; }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the base chain, shortened to NiRefObject, which holds the reference count; the size, 0x30)
class bhkNPCollisionObject : public NiRefObject
{
    uint8_t unknown010[0x20];
};

class MiddleLowProcessData;

// src: PDB 1.10.155 (members; the size, 0x4c0)
class MiddleHighProcessData
{
public:
    uint8_t unknown000[0x58];
    NiPointer<bhkNPCollisionObject> spPoseBound;
    uint8_t unknown060[0x460];
};

// src: PDB 1.10.155 (members, GetPoseBound; the size, 0xe8)
class AIProcess
{
public:
    bhkNPCollisionObject* GetPoseBound() const;

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    uint8_t unknown010[0xd8];
};

// The pose bound of the actor's middle-high process data (none without the data).
bhkNPCollisionObject* AIProcess::GetPoseBound() const
{
    return pMiddleHigh ? pMiddleHigh->spPoseBound : NiPointer<bhkNPCollisionObject>();
}
}   // namespace ns_AIProcess_GetPoseBound

// @f4 0x140e78fb0
namespace ns_AIProcess_RefreshClothExtraDataCache {
class Actor;
class BSClothExtraData;
class ScrapHeap;
class NiObjectNET {
public:
    bool AddExtraData(NiExtraData* data);
};
class NiAVObject : public NiObjectNET {};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear() {
        if (data) {
            this->Deallocate();
            size = 0;
        }
    }
};

typedef BSTArray<BSClothExtraData*> ClothCache;
class EditorDeadClothCacheExtraData : public NiExtraData {
public:
    ClothCache cache;
};

void* AllocateDefaultAlignedBytes(size_t size);
extern "C" EditorDeadClothCacheExtraData* EditorDeadClothCacheExtraData_ctor(EditorDeadClothCacheExtraData* data);

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();
private:
    ScrapHeap* heap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena : public Allocator {
public:
    BSTObjectArena() : firstBlock(0), tailLink(&firstBlock), lastBlock(0), freeBlock(0), write(0), read(0), size(0) {}
    ~BSTObjectArena();
    template <class ArrayAllocator> bool CopyTo(BSTArray<T, ArrayAllocator>& destination) const;
    bool Empty() const { return size == 0; }
private:
    struct Block;
    Block* firstBlock;
    Block** tailLink;
    Block* lastBlock;
    Block* freeBlock;
    T* write;
    T* read;
    unsigned int size;
};

typedef BSTObjectArena<BSClothExtraData*, BSTObjectArenaScrapAlloc, 32> ClothArena;
class AIProcess {
public:
    void RefreshClothExtraDataCache(const Actor& actor);
private:
    ClothCache* AccessClothExtraDataCache(const Actor& actor) const;
};

struct CollectRootCloth {
    AIProcess& process;
    ClothArena& cloth;
};
struct CollectBipedCloth {
    ClothArena& cloth;
};
extern "C" void BSVisit_TraverseScenegraphAVObjects_lambda_c0f2f1cc(NiAVObject* root, const CollectRootCloth& visitor);
extern "C" void BSVisit_TraverseScenegraphAVObjects_lambda_6edc2712(NiAVObject* part, const CollectBipedCloth& visitor);

struct BIPOBJECT {
    unsigned char beforePartClone[0x30];
    NiAVObject* partClone;
    unsigned char afterPartClone[0x20];
};
class BipedAnim {
    unsigned char beforeObjects[0x10];
public:
    BIPOBJECT objects[44];
};

template <class T> class BSTSmartPointer {
public:
    T* get() const { return pointer; }
private:
    T* pointer;
};

class TESObjectREFR {
public:
    bool GetEditorDead() const;
    NiAVObject* Get3D(bool firstPerson) const { return vtable->get3D(this, firstPerson); }
    const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const { return vtable->getBiped(this, firstPerson); }
private:
    struct VTable {
        void* beforeGet3D[0x458 / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*, bool);
        void* beforeGetBiped[(0x508 - 0x460) / sizeof(void*)];
        const BSTSmartPointer<BipedAnim>& (*getBiped)(const TESObjectREFR*, bool);
    };
    const VTable* vtable;
};
class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 0x140e78fb0
void AIProcess::RefreshClothExtraDataCache(const Actor& actor) {
    if (ClothCache* cache = AccessClothExtraDataCache(actor))
        cache->Clear();

    ClothArena cloth;
    NiAVObject* root = actor.Get3D(false);
    if (root) {
        CollectRootCloth visitor = {*this, cloth};
        BSVisit_TraverseScenegraphAVObjects_lambda_c0f2f1cc(root, visitor);
    }
    if (BipedAnim* biped = actor.GetBiped(false).get()) {
        for (unsigned int slot = 0; slot < 44; ++slot) {
            CollectBipedCloth visitor = {cloth};
            BSVisit_TraverseScenegraphAVObjects_lambda_6edc2712(biped->objects[slot].partClone, visitor);
        }
    }
    if (!cloth.Empty()) {
        ClothCache* cache = AccessClothExtraDataCache(actor);
        if (!cache && actor.GetEditorDead() && root) {
            EditorDeadClothCacheExtraData* extra = 0;
            if (void* memory = AllocateDefaultAlignedBytes(sizeof(EditorDeadClothCacheExtraData)))
                extra = EditorDeadClothCacheExtraData_ctor(static_cast<EditorDeadClothCacheExtraData*>(memory));
            root->AddExtraData(extra);
            cache = &extra->cache;
        }
        if (cache)
            cloth.CopyTo(*cache);
    }
}
}   // namespace ns_AIProcess_RefreshClothExtraDataCache

// @f4 0x140e797c0
namespace ns_AIProcess_AddPerkEntry {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class BGSPerkEntry {
public:
    enum PERK_ENTRY_TYPE { kQuest, kAbility, kEntryPoint };
    virtual bool CheckConditionFilters();
    virtual void GetFunctionData();
    virtual void SetFunctionData();
    virtual void SetRank();
    virtual PERK_ENTRY_TYPE GetType() const;
};

class BGSEntryPointPerkEntry : public BGSPerkEntry {
public:
    unsigned char GetEntryPoint() const { return entryPoint; }

private:
    char precedingFields[8];
    unsigned char entryPoint;
};

extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase&, const BSTArrayBase::IAllocatorFunctor&, void*, unsigned int,
                               unsigned int, unsigned int);
extern "C" int BGSPerk_PerkEntryPrioritySortFunction(BGSPerkEntry*, BGSPerkEntry*);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase array;
};

template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>&, const Key&, Compare&);

class AIPerkData {
public:
    AIPerkData();
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    enum { kEntryPointCount = 158 };
    BSTArray<BGSPerkEntry*> entries[kEntryPointCount];
};

class MiddleLowProcessData {
public:
    char precedingFields[0x400];
    AIPerkData* perkData;
};

class AIProcess {
public:
    void AddPerkEntry(BGSPerkEntry* entry);

private:
    char precedingFields[8];
    MiddleLowProcessData* middleLow;
};

// src: PC_PDB_2019 0x140e797c0
void AIProcess::AddPerkEntry(BGSPerkEntry* entry)
{
    BGSPerkEntry* const perkEntry = entry;
    if (middleLow) {
        if (!middleLow->perkData)
            middleLow->perkData = new AIPerkData;
        if (perkEntry && perkEntry->GetType() == BGSPerkEntry::kEntryPoint) {
            const unsigned char point = static_cast<BGSEntryPointPerkEntry*>(perkEntry)->GetEntryPoint();
            if (point < AIPerkData::kEntryPointCount) {
                BSTArray<BGSPerkEntry*>& entries = middleLow->perkData->entries[point];
                const unsigned int index = FindFirstGreaterEqualSorted(entries, entry, BGSPerk_PerkEntryPrioritySortFunction);
                if (index != static_cast<unsigned int>(-1)) {
                    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&entries.allocator);
                    if (BSTArrayBase_InsertUninitialized(entries.array, allocator, entries.allocator.data,
                                     entries.allocator.capacity, index, sizeof(perkEntry)))
                        new (static_cast<BGSPerkEntry**>(entries.allocator.data) + index) BGSPerkEntry*(perkEntry);
                }
            }
        }
    }
}
}   // namespace ns_AIProcess_AddPerkEntry

// @f4 0x140e7b990
namespace ns_AIProcess_EvaluateOrderAcquireList_MiddleHigh {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

static __forceinline bool ResolveRef(ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arOut)
{
    arOut.pObject = 0;
    return RefHandleManager::GetSmartPointer(arHandle, arOut);
}

static __forceinline bool ResolveActor(const ActorHandle& arHandle, NiPointer<Actor>& arOut)
{
    arOut.pObject = 0;
    return ActorHandleManager::GetSmartPointer(arHandle, arOut);
}

class TBO_InstanceData;
class TESFaction;
struct REFR_LOCK;
class TESBoundObject : public TESForm {};
class TESActorBase : public TESForm {};
class TESNPC : public TESActorBase {};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;

    long iRefCount;
};

template <class T>
struct ExtraDataSmartPtr
{
    ExtraDataSmartPtr(const ExtraDataSmartPtr& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->iRefCount);
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESValueForm
{
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apInstance);
};

enum PACKAGE_OBJECT_TYPE
{
    POT_NONE = 0
};

struct ObjectstoAcquire
{
    ObjectstoAcquire(const ObjectstoAcquire& arOther)
        : hRef(arOther.hRef)
        , pObject(arOther.pObject)
        , iamount(arOther.iamount)
        , iWantValue(arOther.iWantValue)
        , spExtra(arOther.spExtra)
        , eType(arOther.eType)
        , bSteal(arOther.bSteal)
        , bKill(arOther.bKill)
    {}

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

    ObjectRefHandle hRef;               // 0x00
    TESBoundObject* pObject;            // 0x08
    int iamount;                        // 0x10
    int iWantValue;                     // 0x14
    ExtraDataSmartPtr<ExtraDataList> spExtra; // 0x18
    int eType;                          // 0x20
    bool bSteal;                        // 0x24
    bool bKill;                         // 0x25
};

struct EvaluateForAcquire_Results
{
    Actor* pActor;                                         // 0x00
    class AIProcess* pProcess;                             // 0x08
    PACKAGE_OBJECT_TYPE eFormType;                         // 0x10
    TESBoundObject* pObjecttoAcquire;                      // 0x18
    TESFaction* pFactionToAcquire;                         // 0x20
    BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> resultsA; // 0x28
};

class TESPackage : public TESForm
{
public:
    unsigned char pad_020[0x0a];
    unsigned short usFlags; // 0x2a
};

class ProcessLists
{
public:
    ActorHandle GetActorRefInHigh(TESNPC* apNPC, bool abFlag);
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;
extern TESBoundObject* pLockpick;

TESForm* TESObjectREFR_GetOwner(const TESObjectREFR* apRef);
float TESObjectREFR_GetDistanceFromReference(const TESObjectREFR* apRef, const TESObjectREFR* apOther, bool abA, bool abB);
unsigned int TESObjectREFR_GetGoldAmount(const TESObjectREFR* apRef);
bool Actor_CalculateSellsBuysObject(Actor* apActor, TESBoundObject* apObj, bool abA, bool abB, bool abC, bool abD);
bool Actor_HasObjects(const Actor* apActor, TESBoundObject* apObj, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFlags, PACKAGE_OBJECT_TYPE& aeOut);
REFR_LOCK* TESObjectREFR_GetLock(const TESObjectREFR* apRef);
void TESObjectREFR_SetTargeted(TESObjectREFR* apRef, bool abFlag);

static inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

static inline bool IsDead(TESObjectREFR* apRef, bool abNotEssential)
{
    typedef bool (__fastcall *Fn)(TESObjectREFR*, bool);
    return (*reinterpret_cast<Fn**>(apRef))[0x600 / 8](apRef, abNotEssential);
}

static inline bool IsPlayerTeammate(Actor* apActor)
{
    typedef bool (__fastcall *Fn)(Actor*);
    return (*reinterpret_cast<Fn**>(apActor))[0x7f0 / 8](apActor);
}

static __forceinline void AddTail(BSSimpleList<ObjectstoAcquire*>& arList, ObjectstoAcquire* apItem)
{
    BSSimpleList<ObjectstoAcquire*>* pTail = &arList;
    while (pTail->m_pkNext)
        pTail = pTail->m_pkNext;
    if (pTail->m_item) {
        struct ListNode : BSSimpleList<ObjectstoAcquire*> {
            ListNode(ObjectstoAcquire* p) { m_item = p; m_pkNext = 0; }
            static void* operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
        };
        pTail->m_pkNext = new ListNode(apItem);
    } else {
        pTail->m_item = apItem;
    }
}

class AIProcess
{
public:
    TESPackage* GetPackageThatIsRunning();

private:
    void EvaluateOrderAcquireList_MiddleHigh(EvaluateForAcquire_Results& arResults);
    void SortObjectListByType();
    void SortObjectListByDistance();

public:
    void* pMiddleLow;                           // 0x00
    void* pMiddleHigh;                          // 0x08
    void* pHigh;                                // 0x10
    ActorPackage CurrentPackage;                // 0x18
    unsigned char pad_048[0x20];
    BSSimpleList<ObjectstoAcquire*> ObjectList; // 0x68
};

// src: PC_PDB_2019 0x140e7b990
void AIProcess::EvaluateOrderAcquireList_MiddleHigh(EvaluateForAcquire_Results& arResults)
{
    TESPackage* pPackage = GetPackageThatIsRunning();
    bool bAllowBuy;
    bool bAllowSteal;
    bool bAllowKill;
    if (pPackage) {
        unsigned short usFlags = pPackage->usFlags;
        bAllowBuy = ((usFlags >> 8) & 1) != 0;
        bAllowSteal = ((usFlags >> 10) & 1) != 0;
        bAllowKill = ((usFlags >> 9) & 1) != 0;
    } else {
        bAllowBuy = false;
        bAllowSteal = false;
        bAllowKill = false;
    }

    for (unsigned int i = 0; i < arResults.resultsA.size; ++i) {
        ObjectstoAcquire& rEntry = static_cast<ObjectstoAcquire*>(arResults.resultsA.data)[i];
        NiPointer<TESObjectREFR> spref;
        ResolveRef(rEntry.hRef, spref);
        TESBoundObject* pObj = rEntry.pObject;
        if (spref) {
            bool bAdd = true;
            bool bReady = false;
            if (!TESObjectREFR_GetOwner(spref) && !AsActor(spref)) {
                rEntry.iWantValue = static_cast<int>(TESObjectREFR_GetDistanceFromReference(arResults.pActor, spref, false, false));
                bReady = true;
            } else {
                TBO_InstanceData* pInst;
                if (rEntry.spExtra)
                    pInst = rEntry.spExtra->GetInstanceData();
                else
                    pInst = 0;
                int iValue = TESValueForm::GetFormValue(pObj, pInst);
                if (!IsDead(spref, false) && static_cast<int>(TESObjectREFR_GetGoldAmount(arResults.pActor)) >= iValue) {
                    Actor* pSeller = AsActor(spref);
                    if (!pSeller) {
                        TESNPC* pNPC = dynamic_cast<TESNPC*>(TESObjectREFR_GetOwner(spref));
                        if (pNPC) {
                            NiPointer<Actor> spSeller;
                            ResolveActor(BSTSingletonSDMBase_pinstanceS_15->GetActorRefInHigh(pNPC, false), spSeller);
                            pSeller = spSeller;
                        }
                    }
                    if (pSeller && bAllowBuy && Actor_CalculateSellsBuysObject(pSeller, pObj, false, false, false, false)
                        && static_cast<int>(TESObjectREFR_GetGoldAmount(arResults.pActor)) >= iValue) {
                        if (!IsPlayerTeammate(arResults.pActor)) {
                            rEntry.eType = 3;
                            rEntry.iWantValue = static_cast<int>(TESObjectREFR_GetDistanceFromReference(arResults.pActor, spref, false, false));
                            bReady = true;
                        } else {
                            bAdd = false;
                        }
                    }
                }
                if (!bReady) {
                    if (AsActor(spref) && IsDead(spref, false))
                        bAdd = true;
                    if (bAllowSteal || bAllowKill) {
                        if (!AsActor(spref)) {
                            if (rEntry.eType == 2) {
                                rEntry.eType = 5;
                                PACKAGE_OBJECT_TYPE eUseItem = POT_NONE;
                                if (!Actor_HasObjects(arResults.pActor, pLockpick, POT_NONE, 1, 0, eUseItem) && TESObjectREFR_GetLock(spref))
                                    bAdd = false;
                            } else {
                                rEntry.eType = 4;
                            }
                        } else if (bAllowSteal) {
                            if (!IsPlayerTeammate(arResults.pActor))
                                rEntry.eType = 5;
                            else
                                bAdd = false;
                        } else if (bAllowKill) {
                            if (!IsPlayerTeammate(arResults.pActor))
                                rEntry.eType = 6;
                            else
                                bAdd = false;
                        }
                        rEntry.bSteal = bAllowSteal;
                        rEntry.bKill = bAllowKill;
                        bReady = bAdd;
                    }
                }
            }

            if (bReady) {
                TESObjectREFR_SetTargeted(spref, true);
                ObjectstoAcquire* pNew = new ObjectstoAcquire(rEntry);
                if (pNew)
                    AddTail(ObjectList, pNew);
            }
        }
    }

    SortObjectListByType();
    SortObjectListByDistance();
}
}   // namespace ns_AIProcess_EvaluateOrderAcquireList_MiddleHigh

// @f4 0x140e7bea0
namespace ns_AIProcess_AddCommandedActor {
class Actor;
class TESForm;

class ActiveEffect {
public:
    void Dispel(bool force);
    char beforeMagicItem[0x48];
    TESForm* magicItem;
};

struct CommandedActorData {
    uint32_t actorHandle;
    ActiveEffect* effect;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
};

struct CommandedActorSearch {
    CommandedActorData* weakest;
    const CommandedActorData& candidate;
    bool alreadyCommanded;
};

extern "C" void BSTArray_ForEach_SearchCommandedActorsFunctor(BSTArray<CommandedActorData>*, CommandedActorSearch*);

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }
private:
    volatile long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }
private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModMaxCommandedActors = 0x44 };
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

class BGSSaveLoadGame {
public:
    bool IsLoading() const { return ((flags >> 1) & 1) != 0; }
private:
    char beforeFlags[0x360];
    uint32_t flags;
};

extern BGSSaveLoadGame* pSaveLoadGame_2;
extern "C" const uint32_t iMaxSummonedCreatures_uValue_str;
extern "C" const float real_3f000000;

class MiddleHighProcessData {
public:
    char beforeCommandedActors[0x108];
    BSTArray<CommandedActorData> commandedActors;
};

class AIProcess {
    void AddCommandedActor(CommandedActorData&, Actor*);
    void RemoveCommandedActor(CommandedActorData&);
    char beforeMiddleHigh[8];
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e7bea0
void AIProcess::AddCommandedActor(CommandedActorData& actorData, Actor* commander)
{
    if (!middleHigh)
        return;

    CommandedActorSearch search = { nullptr, actorData, false };
    BSTArray_ForEach_SearchCommandedActorsFunctor(&middleHigh->commandedActors, &search);
    if (search.alreadyCommanded)
        return;

    if (!pSaveLoadGame_2->IsLoading()) {
        float maximum = static_cast<float>(iMaxSummonedCreatures_uValue_str);
        BGSObjectInstance source(actorData.effect ? actorData.effect->magicItem : nullptr, nullptr);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModMaxCommandedActors, commander, &source, &maximum);
        const int whole = static_cast<int>(maximum);
        const float roundedMaximum = static_cast<float>(whole + (maximum - static_cast<float>(whole) >= real_3f000000));
        int excess = middleHigh->commandedActors.size - static_cast<int>(roundedMaximum) + 1;
        if (excess > 0) {
            CommandedActorData* weakest = search.weakest;
            do {
                if (weakest) {
                    if (weakest->effect)
                        weakest->effect->Dispel(false);
                    RemoveCommandedActor(*weakest);
                }
                if (--excess) {
                    search.weakest = nullptr;
                    search.alreadyCommanded = false;
                    BSTArray_ForEach_SearchCommandedActorsFunctor(&middleHigh->commandedActors, &search);
                    weakest = search.weakest;
                }
            } while (excess > 0);
        }
    }
    middleHigh->commandedActors.Add(actorData);
}
}   // namespace ns_AIProcess_AddCommandedActor

// @f4 0x140e7d130
namespace ns_AIProcess_UpdateMiddleHigh_Actor {
class Actor;
class AIProcess;
class Calendar;
class NiAVObject;
class PackageTarget;
class TESObjectREFR;
class TESPackage;
class TESWorldSpace;
class HandleManager;
struct ObjectstoAcquire;
struct Owner;

enum IO_TASK_PRIORITY : int;
enum SIT_SLEEP_STATE { kNotSittingOrSleeping = 0 };

class TESObjectCELL {
public:
    enum LoadState { kAttached = 4 };

    bool IsInterior() const { return (cellFlags & 1) != 0; }

    char cellData[0x40];
    unsigned short cellFlags;
    char cellStateData[2];
    unsigned char loadState;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR {
public:
    enum { kActor = 0x41 };

    NiAVObject* Get3D() const { return dispatch->get3D(this); }
    void Set3D(NiAVObject* object, bool update) { dispatch->set3D(this, object, update); }
    bool IsDeleted() const { return deleted; }
    bool IsDisabled() const { return disabled; }
    void DecRefCount() { handleRef.DecRefCount(); }

    TESWorldSpace* GetWorldspace();
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    static void MoveRefToNewSpace(TESObjectREFR*, TESObjectCELL*, TESWorldSpace*);

protected:
    struct Dispatch {
        void* beforeSet3D[0x440 / sizeof(void*)];
        void (*set3D)(TESObjectREFR*, NiAVObject*, bool);
        void* beforeGet3D[(0x460 - 0x448) / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*);
        void* beforeSetPosition[(0x650 - 0x468) / sizeof(void*)];
        void (*setPosition)(TESObjectREFR*, const NiPoint3&, bool);
        void* killDying;
        void (*resurrect)(Actor*, bool, bool);
    };

    const Dispatch* dispatch;
    const void* sourceFiles;
    unsigned int : 5;
    unsigned int deleted : 1;
    unsigned int : 5;
    unsigned int disabled : 1;
    unsigned int : 20;
    char formIdentity[0xc];
    BSHandleRefObject handleRef;
    char referenceData[0x88];

public:
    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    float rotationAlignment;
    NiPoint3 position;
    char referenceTail[0x34];
};

static_assert(sizeof(TESObjectREFR) == 0x110, "Reference layout");

// The handle manager writes one owning pointer into its output slot.
template <class T>
class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}
    T* get() const { return pointer; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    T* pointer;
};

class ResolvedReference {
public:
    explicit ResolvedReference(TESObjectREFR* value) : pointer(value) {}
    ~ResolvedReference() { if (pointer) pointer->DecRefCount(); }

    TESObjectREFR* get() const { return pointer; }
    TESObjectREFR* operator->() const { return pointer; }

private:
    ResolvedReference(const ResolvedReference&);
    ResolvedReference& operator=(const ResolvedReference&);

    TESObjectREFR* pointer;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
protected:
    unsigned int bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    bool HasValue() const { return this->bits != 0; }
    const unsigned int* GetUntypedHandle() const { return &this->bits; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
struct SmartPtr {
    TESObjectREFR* pointer;
};
bool ResolveHandle(const unsigned int*, SmartPtr&);

inline void ResolveCurrentTarget(const ObjectRefHandle& handle, SmartPtr& result)
{
    result.pointer = nullptr;
    ResolveHandle(handle.GetUntypedHandle(), result);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandleManager;

class ActorState {
public:
    enum LifeState { kUnconscious = 3, kRecycle = 5 };

    LifeState GetLifeState() const { return static_cast<LifeState>(lifeState); }
    SIT_SLEEP_STATE GetSitSleepState() const { return dispatch->getSitSleepState(this); }

private:
    struct Dispatch {
        void* beforeGetSitSleepState[0x120 / sizeof(void*)];
        SIT_SLEEP_STATE (*getSitSleepState)(const ActorState*);
    };

    const Dispatch* dispatch;
    unsigned int : 17;
    unsigned int lifeState : 4;
    unsigned int : 11;
    unsigned int actionFlags;
};

class Actor : public TESObjectREFR {
public:
    ObjectRefHandle GetCurrentTarget();
    void SetCurrentTarget(TESObjectREFR*);
    void AlertAccompanyToPackageChange();
    TESPackage* GetCurrentPackage() const;
    void SetRunOnceExtraPackage(TESPackage*, char);

    void SetPosition(const NiPoint3& point, bool update) { dispatch->setPosition(this, point, update); }
    void Resurrect(bool resetInventory, bool attach3D) { dispatch->resurrect(this, resetInventory, attach3D); }

    char magicTargetData[0x18];
    ActorState actorState;
    char actorData[0x1c8];
    AIProcess* currentProcess;
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL*, bool);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};

class ModelLoader {
public:
    void QueueReference(TESObjectREFR*, IO_TASK_PRIORITY, bool);
};

class PlayerCharacter : public Actor {
public:
    bool IsPlayerFollower(Actor*);
    int GetNumberOfFollowers();
};

class PackageTarget {
public:
    int GetTargValue() const;
};

struct PackageSchedule {
    char dateAndTime[8];
    int duration;
};

class TESUseWeaponPackageData {
public:
    void* dispatch;
    bool repeat;
};

enum PROCEDURE {
    kTravel = 0,
    kActivate = 2,
    kAcquire = 3,
    kEat = 5,
    kFollow = 6,
    kEscort = 7,
    kAlarm = 8,
    kFlee = 9,
    kDialogue = 11,
    kTravelToTarget = 12,
    kActivateTarget = 13,
    kPursue = 14,
    kStartEscort = 16,
    kGetUp = 21,
    kNotify = 25,
    kFollowWithoutAdvance = 26,
    kUseItem = 27,
    kAmbushWait = 29,
    kFleeNonCombat = 33,
    kRemoveWorn = 34,
    kAvoidArea = 38,
    kAdvanceTwice = 40,
    kDialogueActivate = 48,
    kUseItemAtTarget = 49,
    kMovementBlocked = 50,
    kCustom = 52,
    kLand = 53,
    kDone = 55,
};

enum PACKAGE_PROCEDURE_TYPE {
    kNoProcedureType = -1,
    kCustomProcedureType = 33,
    kUseWeaponProcedureType = 36,
    kCustomInterruptProcedureType = 46,
    kCustomProcedureType48 = 48,
    kCustomProcedureType49 = 49,
};

class TESPackage {
public:
    enum PackageType { kFollowPackage = 1, kEatPackage = 3, kSleepPackage = 4, kTravelPackage = 6 };
    enum PackageFlag { kWaiting = 1 << 16 };

    bool IsWaiting() const { return (packageFlags & kWaiting) != 0; }
    const PackageTarget* GetPackageTarget() const { return target; }
    PackageSchedule* GetSchedule() { return &schedule; }
    bool IsActorAtLocation(Actor* actor, bool testFullDistance, float radius, bool checkCell)
    {
        return dispatch->isActorAtLocation(this, actor, testFullDistance, radius, checkCell);
    }

    bool GetIsCreated();
    bool IsInterruptPackage();
    bool GetOncePerDay();
    void SetWaiting(bool);

    struct Dispatch {
        void* beforeIsActorAtLocation[0x250 / sizeof(void*)];
        bool (*isActorAtLocation)(TESPackage*, Actor*, bool, float, bool);
    };

    const Dispatch* dispatch;
    char formData[0x18];
    unsigned int packageFlags;
    unsigned char packageType;
    char packageData[0x1b];
    PackageTarget* target;
    char beforeSchedule[8];
    PackageSchedule schedule;
    char procedureData[0x64];
    PACKAGE_PROCEDURE_TYPE procedureType;
};

class ActorPackage {
public:
    void Clear(Actor&);
    TESPackage* GetPackage() const { return package; }

    BSSpinLock lock;
    TESPackage* package;
    char runtimeState[0x38];
};

struct MiddleHighProcessData {
    char beforeInterruptPackage[0x60];
    ActorPackage interruptPackage;
    char beforeFurnitureState[0x496 - 0xa8];
    unsigned short furnitureState;
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
    friend class AIProcess;

protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    void Deallocate(void*, bool);
};

extern TES* tes_2;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_14;
extern PlayerCharacter* pPlayer_2;
extern Calendar* BSTSingletonSDMBase_pinstanceS_34;
extern float appTimer_fDelta;
extern "C" const float real_bf800000;
extern const PROCEDURE* const Procedure_Action[];
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior;
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior;
extern SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer;

extern "C" TESPackage* AIProcess_GetPackageThatIsRunning_AIProcess_2(AIProcess*); // Get the effective package, including an interrupt package.
extern "C" bool Actor_IsPathingComplete(const Actor*); // Query whether the actor's pathing is complete.
extern "C" bool Actor_IsWaitingOnPath(const Actor*); // Query the actor mover's active path state.
extern "C" TESUseWeaponPackageData* TESPackage_GetPatrolPackageData(TESPackage*); // Get existing use-weapon package data.
extern "C" char Calendar_GetDay(const Calendar*); // Day of the month.
extern "C" void BSSimpleList_ObjectstoAcquire_Remove(BSSimpleList<ObjectstoAcquire*>*, ObjectstoAcquire* const&,
                             void (*)(BSSimpleList<ObjectstoAcquire*>*, void*), void*); // BSSimpleList::Remove
extern "C" void BSSimpleList_TESObjectREFR_RemoveAll(BSSimpleList<TESObjectREFR*>*,
                             void (*)(BSSimpleList<TESObjectREFR*>*, void*), void*); // BSSimpleList::RemoveAll
Owner* ReleaseOwner(Owner*, unsigned int);
void SetByteBitAtDEMask20(unsigned char*, bool);

class AIProcess {
public:
    bool CheckforNewPackage(Actor*, bool);
    void ClearCurrentDataforProcess(Actor*);
    TESObjectREFR* SetLocationForPackage(Actor*, bool);
    void ResetTarget(Actor*);
    void UpdateTimers(Actor&, float);
    bool CanProcessPackage(Actor*, TESPackage*) const;
    int GetProcedureIndexRunning() const;
    void ProcessTravel(Actor*, bool, bool, int, bool);
    void AddToProcedureIndexRunning(Actor*, int);
    void ProcessRemoveWorn(Actor*, bool);
    bool SetTargetForPackage(Actor*);
    void CreateFollowforEscort(Actor*, TESPackage*);
    bool ProcessGetUp(Actor*);
    void ProcessFollow(Actor*, bool, int, bool);
    void ProcessPursue(Actor*, int);
    void ProcessFlee(Actor*);
    bool IsPackageDoneOnce() const;
    void PackageDone(Actor*, TESPackage*);
    void SetCurrentActionComplete(bool);
    void ClearCurrentPackage(Actor&);
    void ClearTarget();
    void SetEvalTimer(float);
    void SetProcedureEvalTimer(float);
    void SetupNewPackage();
    void ComputeLastTimeProcessed();
    void HandleExtraArrow3DUpdate(Actor*, bool);

private:
    void UpdateMiddleHigh(Actor*);
    void UpdateAnimGraphEventTimeout(Actor&, float);
    void ProcessAvoidArea_Low(Actor*);
    bool ProcessActivate_MiddleHigh(Actor*, bool);
    void ProcessLand_Low(Actor*);
    void ProcessAmbushWait_Low(Actor*);
    void ProcessNotify(Actor*);
    void ProcessFleeNonCombat_MiddleHigh(Actor*);
    void ProcessAcquire_MiddleHigh(Actor*);
    bool ProcessUseItem_Low_Generic(Actor*);
    void ProcessFollow_MiddleHigh(Actor*, bool, int);
    void ProcessEat_MiddleHigh(Actor&);
    void ProcessEscort_MiddleHigh(Actor*);
    void ProcessDialogue_MiddleHigh(Actor*);
    bool ProcessDialogueActivate_MiddleHigh(Actor*);
    void ProcessAlarm_MiddleHigh(Actor*);
    void ProcessCustom(Actor*, bool, bool, float);
    void ProcessMovementBlocked(Actor*);

    void* middleLow;
    MiddleHighProcessData* middleHigh;
    void* high;
    ActorPackage currentPackage;
    char packageData[8];
    BSSimpleList<ObjectstoAcquire*> objectsToAcquire;
    BSSimpleList<TESObjectREFR*> acquiredReferences;
    Owner* activationData;
    char processData[0x2c];
    ObjectRefHandle packageTarget;
};

// src: PC_PDB_2019 0x140e7d130
void AIProcess::UpdateMiddleHigh(Actor* actor)
{
    if (!actor)
        return;
    if (!actor->Get3D() || actor->IsDeleted() || actor->IsDisabled() || !actor->parentCell ||
        actor->parentCell->loadState != TESObjectCELL::kAttached || actor->actorState.GetLifeState() == ActorState::kUnconscious) {
        ComputeLastTimeProcessed();
        return;
    }

    if (actor->actorState.GetLifeState() == ActorState::kRecycle) {
        SmartPtr resolvedTarget;
        ResolveCurrentTarget(actor->GetCurrentTarget(), resolvedTarget);
        actor->SetCurrentTarget(nullptr);
        const ResolvedReference target(resolvedTarget.pointer);
        if (target.get()) {
            actor->SetPosition(target->position, true);
            TESObjectCELL* targetCell = target->parentCell;
            TESWorldSpace* targetWorld = target->GetWorldspace();
            TESObjectREFR::MoveRefToNewSpace(actor, targetCell, targetWorld);
        }
        actor->Resurrect(true, true);
        if (middleHigh)
            middleHigh->furnitureState = 0;
        TESObjectCELL* cell = actor->parentCell;
        if (cell && tes_2->IsCellLoaded(cell, false)) {
            actor->Set3D(nullptr, true);
            ModelLoader* loader = BSTSingletonSDMBase_pinstanceS_14;
            loader->QueueReference(actor, tes_2->GetCellPriority(cell, nullptr), false);
        }
        return;
    }

    const bool changedPackage = CheckforNewPackage(actor, false);
    TESPackage* package = AIProcess_GetPackageThatIsRunning_AIProcess_2(this);
    if (changedPackage || (!package && !Actor_IsPathingComplete(actor)))
        ClearCurrentDataforProcess(actor);
    package = AIProcess_GetPackageThatIsRunning_AIProcess_2(this);
    ResetTarget(actor);
    if (changedPackage) {
        actor->AlertAccompanyToPackageChange();
        SetLocationForPackage(actor, false);
    }
    UpdateTimers(*actor, appTimer_fDelta);
    UpdateAnimGraphEventTimeout(*actor, appTimer_fDelta);

    if (package && package->procedureType != kNoProcedureType && !package->IsWaiting() && CanProcessPackage(actor, package)) {
        const PACKAGE_PROCEDURE_TYPE procedureType = package->procedureType;
        const int procedureIndex = GetProcedureIndexRunning();
        switch (Procedure_Action[procedureType][procedureIndex]) {
        case kTravel:
            ProcessTravel(actor, changedPackage, true, TESObjectREFR::kActor, false);
            break;
        case kAvoidArea:
            ProcessAvoidArea_Low(actor);
            break;
        case kActivate:
            ProcessActivate_MiddleHigh(actor, true);
            break;
        case kAdvanceTwice:
            AddToProcedureIndexRunning(actor, 2);
            break;
        case kLand:
            ProcessLand_Low(actor);
            break;
        case kAmbushWait:
            ProcessAmbushWait_Low(actor);
            break;
        case kNotify:
            ProcessNotify(actor);
            break;
        case kRemoveWorn:
            ProcessRemoveWorn(actor, true);
            break;
        case kFleeNonCombat:
            ProcessFleeNonCombat_MiddleHigh(actor);
            break;
        case kAcquire:
            ProcessAcquire_MiddleHigh(actor);
            break;
        case kUseItem:
        case kUseItemAtTarget:
            ProcessUseItem_Low_Generic(actor);
            break;
        case kFollowWithoutAdvance:
            ProcessFollow_MiddleHigh(actor, true, -1);
            break;
        case kStartEscort: {
            if (!packageTarget.HasValue()) {
                SetTargetForPackage(actor);
                if (!packageTarget.HasValue()) {
                    AddToProcedureIndexRunning(actor, 1);
                    Actor_IsPathingComplete(actor);
                }
            }
            NiPointer<TESObjectREFR> resolvedTarget;
            RefrHandleManager::GetSmartPointer(packageTarget, resolvedTarget);
            const ResolvedReference target(resolvedTarget.get());
            if (target.get() != pPlayer_2)
                CreateFollowforEscort(actor, package);
            AddToProcedureIndexRunning(actor, 1);
            break;
        }
        case kTravelToTarget: {
            NiPointer<TESObjectREFR> resolvedTarget;
            RefrHandleManager::GetSmartPointer(packageTarget, resolvedTarget);
            TESObjectREFR* targetRef = resolvedTarget.get();
            if (!targetRef) {
                SetTargetForPackage(actor);
                RefrHandleManager::GetSmartPointer(packageTarget, resolvedTarget);
                targetRef = resolvedTarget.get();
            }
            const ResolvedReference target(targetRef);
            if (!target.get() || target->IsDeleted())
                AddToProcedureIndexRunning(actor, 1);
            if (!package->IsWaiting()) {
                if (actor->GetCurrentPackage()->packageType == TESPackage::kFollowPackage) {
                    const PackageTarget* followTarget = currentPackage.GetPackage()->GetPackageTarget();
                    const float radius = static_cast<float>(followTarget->GetTargValue());
                    const float distanceSquared = actor->GetDistanceSqFromReference(target.get(), false, false, true);
                    if (!(distanceSquared > radius * radius))
                        AddToProcedureIndexRunning(actor, 1);
                } else {
                    int targetDistance = package->target->GetTargValue();
                    if (targetDistance <= 0)
                        targetDistance = 200;
                    const float radius = actor->parentCell->IsInterior() ? fAIEscortWaitDistanceInterior.uValue.f :
                        static_cast<float>(targetDistance) * fAIEscortWaitDistanceExterior.uValue.f;
                    const float distanceSquared = actor->GetDistanceSqFromReference(target.get(), false, false, true);
                    if (!(distanceSquared > radius * radius * 0.25f))
                        AddToProcedureIndexRunning(actor, 1);
                }
            } else if (!pPlayer_2->IsPlayerFollower(actor)) {
                const int followerLimit = iNumberActorsAllowedToFollowPlayer.uValue.i;
                if (pPlayer_2->GetNumberOfFollowers() < followerLimit)
                    package->SetWaiting(false);
            }
            break;
        }
        case kGetUp:
            ProcessGetUp(actor);
            if (actor->actorState.GetSitSleepState() == kNotSittingOrSleeping)
                AddToProcedureIndexRunning(actor, 1);
            break;
        case kActivateTarget:
            ProcessActivate_MiddleHigh(actor, false);
            break;
        case kEat:
            ProcessEat_MiddleHigh(*actor);
            break;
        case kFollow:
            ProcessFollow(actor, true, -1, false);
            break;
        case kEscort:
            ProcessEscort_MiddleHigh(actor);
            break;
        case kDialogue:
            ProcessDialogue_MiddleHigh(actor);
            break;
        case kDialogueActivate:
            ProcessDialogueActivate_MiddleHigh(actor);
            break;
        case kAlarm:
            ProcessAlarm_MiddleHigh(actor);
            break;
        case kPursue:
            ProcessPursue(actor, 0);
            break;
        case kFlee:
            ProcessFlee(actor);
            break;
        case kCustom:
            ProcessCustom(actor, changedPackage, false, appTimer_fDelta);
            break;
        case kMovementBlocked:
            ProcessMovementBlocked(actor);
            break;
        case kDone: {
            if (!IsPackageDoneOnce() && !package->GetIsCreated() && package->IsInterruptPackage()) {
                PackageDone(actor, package);
                SetByteBitAtDEMask20(reinterpret_cast<unsigned char*>(this), true);
            }
            if (package->procedureType == kUseWeaponProcedureType) {
                const PackageSchedule* schedule = package->GetSchedule();
                if (schedule && static_cast<float>(schedule->duration) > 0.0f)
                    return;
                const TESUseWeaponPackageData* weaponData = TESPackage_GetPatrolPackageData(package);
                if (weaponData && !weaponData->repeat) {
                    SetCurrentActionComplete(true);
                    ClearCurrentDataforProcess(actor);
                    ClearCurrentPackage(*actor);
                    CheckforNewPackage(actor, true);
                }
                return;
            }
            const unsigned char packageType = package->packageType;
            if (packageType == TESPackage::kEatPackage || packageType == TESPackage::kSleepPackage ||
                (packageType == TESPackage::kTravelPackage && !package->IsActorAtLocation(actor, false, real_bf800000, false))) {
                AddToProcedureIndexRunning(actor, -1);
                return;
            }
            switch (package->procedureType) {
            case kCustomProcedureType:
            case kCustomInterruptProcedureType:
            case kCustomProcedureType48:
            case kCustomProcedureType49:
                ProcessCustom(actor, changedPackage, true, appTimer_fDelta);
                break;
            default:
                break;
            }
            if (package->GetOncePerDay())
                actor->SetRunOnceExtraPackage(package, Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_34));
            if (package->schedule.duration != 0)
                break;

            ClearTarget();
            if (middleHigh && middleHigh->interruptPackage.package) {
                TESPackage* interrupt = middleHigh->interruptPackage.package;
                middleHigh->interruptPackage.Clear(*actor);
                SetEvalTimer(0.0f);
                SetProcedureEvalTimer(0.0f);
                if (interrupt)
                    SetupNewPackage();
            } else if (currentPackage.package->GetIsCreated()) {
                ClearCurrentPackage(*actor);
                Actor_IsPathingComplete(actor);
            }
            if (activationData)
                ReleaseOwner(activationData, 1);
            activationData = nullptr;
            while (objectsToAcquire.m_pkNext || objectsToAcquire.m_item) {
                ObjectstoAcquire* item = objectsToAcquire.m_item;
                if (item)
                    ReleaseOwner(reinterpret_cast<Owner*>(item), 1);
                BSSimpleList_ObjectstoAcquire_Remove(&objectsToAcquire, item, nullptr, nullptr);
            }
            while (acquiredReferences.m_pkNext) {
                BSSimpleList<TESObjectREFR*>* next = acquiredReferences.m_pkNext->m_pkNext;
                acquiredReferences.m_pkNext->m_pkNext = nullptr;
                BSSimpleList<TESObjectREFR*>* entry = acquiredReferences.m_pkNext;
                if (entry) {
                    BSSimpleList_TESObjectREFR_RemoveAll(entry, nullptr, nullptr);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(entry, false);
                }
                acquiredReferences.m_pkNext = next;
            }
            acquiredReferences.m_item = nullptr;
            break;
        }
        }
    }

    if (!Actor_IsWaitingOnPath(actor))
        actor->currentProcess->ComputeLastTimeProcessed();
    HandleExtraArrow3DUpdate(actor, false);
}
}   // namespace ns_AIProcess_UpdateMiddleHigh_Actor

// @f4 0x140e7dbd0
namespace ns_AIProcess_UpdateMiddleHigh_Actor_float {
class Actor;
class Calendar;
class TESPackage;
class TESFileArray;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct ObjectstoAcquire;
struct Owner;

class TESForm {
public:
    virtual ~TESForm();

    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
    uint8_t GetFormType() const { return formType; }

    enum { kActor = 0x41 };

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t formPadding[5];
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsFurniture() const;
    Actor* AsActor();

private:
    uint8_t referenceData[0x110 - 0x30];
};

class MagicTarget {
public:
    virtual ~MagicTarget();

private:
    uint8_t targetData[0x10];
};

enum SIT_SLEEP_STATE { kNotSittingOrSleeping = 0 };
enum PROCESS_TYPE { kMiddleHighProcess = 1 };

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return methods->getSitSleepState(this); }

private:
    struct Methods {
        void* beforeGetSitSleepState[0x120 / sizeof(void*)];
        SIT_SLEEP_STATE (*getSitSleepState)(const ActorState*);
    };
    const Methods* methods;
    uint32_t movementFlags;
    uint32_t actionFlags;
};

class AIProcess;

class Actor : public TESObjectREFR, public MagicTarget {
public:
    TESPackage* GetCurrentPackage() const;
    PROCESS_TYPE GetCurrentProcessType() const;
    void StopInteractingQuick(bool, bool, bool);
    void SetRunOnceExtraPackage(TESPackage*, char);
    void RemoveExtraArrows3D();

    SIT_SLEEP_STATE GetSitSleepState() const { return actorState.GetSitSleepState(); }
    AIProcess* GetCurrentProcess() const { return currentProcess; }

    ActorState actorState;

private:
    uint8_t beforeCurrentProcess[0x300 - 0x138];
    AIProcess* currentProcess;
};

inline Actor* TESObjectREFR::AsActor()
{
    return GetFormType() == kActor ? static_cast<Actor*>(this) : nullptr;
}

// GetSmartPointer writes a retained reference into this ABI output slot.
// RetainedReference owns the resolved pointer for the rest of the procedure.
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    T* get() const { return ptr; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    T* ptr;
};

class RetainedReference {
public:
    explicit RetainedReference(TESObjectREFR* reference) : reference(reference) {}
    ~RetainedReference()
    {
        if (reference)
            reference->DecRefCount();
    }

private:
    RetainedReference(const RetainedReference&);
    RetainedReference& operator=(const RetainedReference&);
    TESObjectREFR* reference;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

class PackageLocation {
public:
    TESObjectREFR* GetLocReference() const;
};

enum PROCEDURE {
    kTravel = 0,
    kWander = 1,
    kActivate = 2,
    kSleep = 4,
    kEat = 5,
    kFollow = 6,
    kEscort = 7,
    kAlarm = 8,
    kFlee = 9,
    kDialogue = 11,
    kTravelToTarget = 12,
    kActivateTarget = 13,
    kPursue = 14,
    kSkipToCustom = 17,
    kGetUp = 21,
    kAdvance = 22,
    kNotify = 25,
    kFollowWithoutAdvance = 26,
    kUseItem = 27,
    kWaitWithoutProcessing = 32,
    kRemoveWorn = 34,
    kAvoidArea = 38,
    kAdvanceTwice = 40,
    kGuard = 46,
    kUseItemAtTarget = 49,
    kMovementBlocked = 50,
    kCustom = 52,
    kLand = 53,
    kDone = 55
};

enum PACKAGE_PROCEDURE_TYPE {
    kNoProcedureList = -1,
    kTravelOnly = 0,
    kTravelThenAcquire = 3
};

class TESPackage : public TESForm {
public:
    enum PackageType { kEscortPackage = 2, kEatPackage = 3, kSleepPackage = 4, kTravelPackage = 6 };

    bool GetOncePerDay();
    bool GetIsCreated();
    bool IsInterruptPackage();
    unsigned int GetLocationRadius(Actor*);

    bool IsActorAtLocation(Actor* actor, bool fullTest, float radius, bool useLinkedLocation)
    {
        return GetPackageMethods().isActorAtLocation(this, actor, fullTest, radius, useLinkedLocation);
    }
    bool IsActorAtRefTarget(Actor* actor, int radius)
    {
        return GetPackageMethods().isActorAtRefTarget(this, actor, radius);
    }
    bool IsWaiting() const { return (packageFlags & (1u << 16)) != 0; }

    uint32_t packageFlags;
    uint8_t packageType;
    uint8_t beforeLocation[0x38 - 0x25];
    PackageLocation* location;
    uint8_t beforeDuration[0x58 - 0x40];
    int duration;
    uint8_t beforeProcedureType[0xc0 - 0x5c];
    PACKAGE_PROCEDURE_TYPE procedureType;

private:
    struct PackageMethods {
        void* beforeIsActorAtLocation[0x250 / sizeof(void*)];
        bool (*isActorAtLocation)(TESPackage*, Actor*, bool, float, bool);
        void* betweenLocationAndTarget;
        bool (*isActorAtRefTarget)(TESPackage*, Actor*, int);
    };
    const PackageMethods& GetPackageMethods() const { return **reinterpret_cast<const PackageMethods* const*>(this); }
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
    friend class AIProcess;

protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    void Deallocate(void*, bool);
};

typedef BSSimpleList<ObjectstoAcquire*> AcquireList;
typedef BSSimpleList<TESObjectREFR*> ReferenceList;

// The shared list layout does not declare Remove or RemoveAll.
extern "C" void BSSimpleList_ObjectstoAcquire_Remove(AcquireList*, ObjectstoAcquire* const&, void (*)(AcquireList*, void*), void*);
extern "C" void BSSimpleList_TESObjectREFR_RemoveAll(ReferenceList*, void (*)(ReferenceList*, void*), void*);
Owner* ReleaseOwner(Owner*, unsigned int);
bool HasOptionalByteAt10Offset577(const uint8_t* const*);

class AIProcess {
public:
    bool CheckforNewPackage(Actor*, bool);
    void ResetTarget(Actor*);
    bool CanProcessPackage(Actor*, TESPackage*) const;
    int GetProcedureIndexRunning() const;
    void ProcessTravel(Actor*, bool, bool, int, bool);
    bool ProcessActivateOneHour(Actor*);
    void AddToProcedureIndexRunning(Actor*, int);
    void ProcessRemoveWorn(Actor*, bool);
    bool SetTargetForPackage(Actor*);
    void CreateFollowforEscort(Actor*, TESPackage*);
    void ProcessPursue(Actor*, int);
    void ProcessFlee(Actor*);
    void ClearTarget();
    void ClearRunOncePackage(Actor&);
    void LoadPackageFromExtraData(Actor*);
    void ClearCurrentPackage(Actor&);
    void ComputeLastTimeProcessed();

private:
    void UpdateMiddleHigh(Actor*, float);
    void ProcessAvoidArea_Low(Actor*);
    void ProcessDialogue_MiddleHigh(Actor*);
    void ProcessNotify(Actor*);
    void ProcessMovementBlocked(Actor*);
    bool ProcessFollowOneHour_MiddleHigh(Actor*, bool);
    void ProcessLand_Low(Actor*);
    bool ProcessUseItem_Low_Generic(Actor*);
    bool ProcessEatOneHour_MiddleHigh(Actor*);
    bool ProcessEscortOneHour_MiddleHigh(Actor*);
    void ProcessAlarm_MiddleHigh(Actor*);
    void ProcessCustom(Actor*, bool, bool, float);

    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
    uint8_t beforeCurrentPackage[0x20 - 0x10];
    TESPackage* currentPackage;
    uint8_t beforeAcquireList[0x68 - 0x28];
    AcquireList objectsToAcquire;
    ReferenceList acquiredReferences;
    Owner* activationData;
    uint8_t beforeActivationTarget[0xa8 - 0x90];
    TESObjectREFR* activationTarget;
    uint8_t beforeTargetHandle[0xbc - 0xb0];
    ObjectRefHandle targetHandle;
    ObjectRefHandle locationHandle;
};

extern "C" const PROCEDURE* const Procedure_Action[];
extern "C" Actor* pPlayer_2;
extern "C" Calendar* BSTSingletonSDMBase_pinstanceS_34;
extern "C" bool TESObjectREFR_GetRefPersists(const TESForm* form);
extern "C" TESPackage* AIProcess_GetPackageThatIsRunning_AIProcess_2(AIProcess* process);
extern "C" TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* process);
extern "C" PROCESS_TYPE Actor_GetProcessLevel(const Actor* actor);
extern "C" char Calendar_GetDay(const Calendar* calendar);
extern "C" bool Actor_IsPathingComplete(const Actor* actor);
extern "C" bool Actor_IsWaitingOnPath(const Actor* actor);

// src: PC_PDB_2019 0x140e7dbd0
void AIProcess::UpdateMiddleHigh(Actor* actor, float deltaTime)
{
    bool advance = true;
    if (TESObjectREFR_GetRefPersists(actor)) {
        CheckforNewPackage(actor, true);
        TESPackage* package = AIProcess_GetPackageThatIsRunning_AIProcess_2(this);
        ResetTarget(actor);
        if (package && package->procedureType != kNoProcedureList && !package->IsWaiting() &&
            CanProcessPackage(actor, package)) {
            while (advance) {
                const PACKAGE_PROCEDURE_TYPE procedureType = package->procedureType;
                const int procedureIndex = GetProcedureIndexRunning();
                switch (Procedure_Action[procedureType][procedureIndex]) {
                case kTravel: {
                    TESObjectREFR* location = nullptr;
                    NiPointer<TESObjectREFR> locationRef;
                    ObjectRefHandleManager::GetSmartPointer(locationHandle, locationRef);
                    if (package->location)
                        location = package->location->GetLocReference();
                    TESObjectREFR* resolvedLocation = locationRef.get();
                    const RetainedReference retainedLocation(resolvedLocation);
                    if (resolvedLocation && !AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this))
                        location = resolvedLocation;
                    const ActorState& state = actor->actorState;
                    if (state.GetSitSleepState() != kNotSittingOrSleeping &&
                        !actor->GetCurrentPackage()->IsActorAtLocation(actor, false, -1.0f, false) && middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    ProcessTravel(actor, true, true, -1, false);
                    advance = state.GetSitSleepState() == kNotSittingOrSleeping && actor->GetCurrentPackage() &&
                              actor->GetCurrentPackage()->packageType != TESPackage::kTravelPackage &&
                              actor->GetCurrentPackage()->IsActorAtLocation(actor, false, -1.0f, false) &&
                              Actor_GetProcessLevel(actor) == kMiddleHighProcess && (!location || !location->IsFurniture());
                    break;
                }
                case kActivate:
                    advance = ProcessActivateOneHour(actor);
                    break;
                case kAvoidArea:
                    ProcessAvoidArea_Low(actor);
                    advance = false;
                    break;
                case kDialogue:
                    ProcessDialogue_MiddleHigh(actor);
                    advance = false;
                    break;
                case kAdvanceTwice:
                    AddToProcedureIndexRunning(actor, 2);
                    break;
                case kGetUp:
                    if (middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    AddToProcedureIndexRunning(actor, 1);
                    break;
                case kAdvance:
                    AddToProcedureIndexRunning(actor, 1);
                    advance = false;
                    break;
                case kNotify:
                    ProcessNotify(actor);
                    advance = false;
                    break;
                case kMovementBlocked:
                    ProcessMovementBlocked(actor);
                    advance = false;
                    break;
                case kRemoveWorn:
                    ProcessRemoveWorn(actor, true);
                    advance = false;
                    break;
                case kFollowWithoutAdvance:
                    ProcessFollowOneHour_MiddleHigh(actor, true);
                    advance = false;
                    break;
                case kLand:
                    ProcessLand_Low(actor);
                    advance = false;
                    break;
                case kUseItem:
                case kUseItemAtTarget:
                    ProcessUseItem_Low_Generic(actor);
                    advance = false;
                    break;
                case kTravelToTarget: {
                    NiPointer<TESObjectREFR> target;
                    ObjectRefHandleManager::GetSmartPointer(targetHandle, target);
                    TESObjectREFR* reference = target.get();
                    if (!reference) {
                        SetTargetForPackage(actor);
                        ObjectRefHandleManager::GetSmartPointer(targetHandle, target);
                        reference = target.get();
                    }
                    const RetainedReference retainedTarget(reference);
                    if (!reference || reference->IsDeleted()) {
                        AddToProcedureIndexRunning(actor, 1);
                    } else {
                        const unsigned int locationRadius = currentPackage->GetLocationRadius(actor);
                        const int targetRadius = locationRadius >= 1 ? 0 : 400;
                        if (package->IsActorAtRefTarget(actor, targetRadius))
                            AddToProcedureIndexRunning(actor, 1);
                    }
                    advance = false;
                    break;
                }
                case kActivateTarget: {
                    NiPointer<TESObjectREFR> target;
                    ObjectRefHandleManager::GetSmartPointer(targetHandle, target);
                    TESObjectREFR* reference = target.get();
                    if (!reference) {
                        SetTargetForPackage(actor);
                        ObjectRefHandleManager::GetSmartPointer(targetHandle, target);
                        reference = target.get();
                    }
                    const RetainedReference retainedTarget(reference);
                    if (!reference) {
                        AddToProcedureIndexRunning(actor, 1);
                    } else {
                        if (reference->AsActor() && reference != pPlayer_2 && package->packageType == TESPackage::kEscortPackage)
                            CreateFollowforEscort(actor, currentPackage);
                    }
                    ProcessActivateOneHour(actor);
                    advance = actor->GetCurrentPackage() && actor->GetCurrentPackage()->IsActorAtRefTarget(actor, 0) &&
                              Actor_GetProcessLevel(actor) == kMiddleHighProcess;
                    break;
                }
                case kEat:
                    advance = ProcessEatOneHour_MiddleHigh(actor);
                    break;
                case kFollow:
                    if (actor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    advance = ProcessFollowOneHour_MiddleHigh(actor, true);
                    break;
                case kEscort:
                    if (actor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    advance = ProcessEscortOneHour_MiddleHigh(actor);
                    break;
                case kAlarm:
                    if (actor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    ProcessAlarm_MiddleHigh(actor);
                    advance = false;
                    break;
                case kPursue:
                    if (actor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    ProcessPursue(actor, 0);
                    advance = false;
                    break;
                case kFlee:
                    if (actor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    ProcessFlee(actor);
                    advance = false;
                    break;
                case kSkipToCustom:
                    AddToProcedureIndexRunning(actor, 1);
                    // Fall through to update the next procedure.
                case kCustom:
                    ProcessCustom(actor, true, false, deltaTime);
                    advance = false;
                    break;
                case kDone:
                    ProcessCustom(actor, true, true, deltaTime);
                    advance = false;
                    break;
                case kWander:
                case kSleep:
                case kWaitWithoutProcessing:
                case kGuard:
                    advance = false;
                    break;
                default:
                    advance = false;
                    break;
                }

                if (actor->GetCurrentProcessType() == kMiddleHighProcess) {
                    const PACKAGE_PROCEDURE_TYPE finishedType = package->procedureType;
                    const int finishedIndex = GetProcedureIndexRunning();
                    if (Procedure_Action[finishedType][finishedIndex] != kDone)
                        goto refreshPackage;
                    if (package->procedureType == kTravelOnly) {
                        package = AIProcess_GetPackageThatIsRunning_AIProcess_2(this);
                        if (!package->IsActorAtLocation(actor, false, -1.0f, false)) {
                            AddToProcedureIndexRunning(actor, -1);
                            return;
                        }
                    } else if (package->procedureType == kTravelThenAcquire || package->packageType == TESPackage::kEatPackage ||
                               package->packageType == TESPackage::kSleepPackage) {
                        AddToProcedureIndexRunning(actor, -1);
                        return;
                    }
                    if (package->GetOncePerDay())
                        actor->SetRunOnceExtraPackage(package, Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_34));
                    if (!package->duration) {
                        ClearTarget();
                        if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this) && !HasOptionalByteAt10Offset577(reinterpret_cast<const uint8_t* const*>(this))) {
                            ClearRunOncePackage(*actor);
                        } else if (currentPackage->GetIsCreated()) {
                            if (currentPackage->IsInterruptPackage())
                                LoadPackageFromExtraData(actor);
                            else
                                ClearCurrentPackage(*actor);
                            Actor_IsPathingComplete(actor);
                        }

                        if (activationData)
                            ReleaseOwner(activationData, 1);
                        activationData = nullptr;
                        activationTarget = nullptr;
                        while (objectsToAcquire.m_pkNext || objectsToAcquire.m_item) {
                            ObjectstoAcquire* object = objectsToAcquire.m_item;
                            if (object)
                                ReleaseOwner(reinterpret_cast<Owner*>(object), 1);
                            BSSimpleList_ObjectstoAcquire_Remove(&objectsToAcquire, object, nullptr, nullptr);
                        }
                        while (acquiredReferences.m_pkNext) {
                            ReferenceList* next = acquiredReferences.m_pkNext->m_pkNext;
                            acquiredReferences.m_pkNext->m_pkNext = nullptr;
                            ReferenceList* removed = acquiredReferences.m_pkNext;
                            if (removed) {
                                BSSimpleList_TESObjectREFR_RemoveAll(removed, nullptr, nullptr);
                                if (MemoryManager_Instance_uiinitFence != 2)
                                    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                                reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(removed, false);
                            }
                            acquiredReferences.m_pkNext = next;
                        }
                        acquiredReferences.m_item = nullptr;
                    }
                }
            refreshPackage:
                package = AIProcess_GetPackageThatIsRunning_AIProcess_2(this);
            }
        }
    }

    if (!Actor_IsWaitingOnPath(actor))
        actor->GetCurrentProcess()->ComputeLastTimeProcessed();
    actor->RemoveExtraArrows3D();
}
}   // namespace ns_AIProcess_UpdateMiddleHigh_Actor_float

// @f4 0x140e81200
namespace ns_AIProcess_ProcessAcquire_MiddleHigh {
// src: PC_PDB_2019 0x140e81200

struct ObjectstoAcquire;
template<> class BSSimpleList<ObjectstoAcquire*>
{
public:
    typedef void (*DeallocateFunction)(BSSimpleList* apNode, void* apArgument);
    void Remove(ObjectstoAcquire* const& arItem, DeallocateFunction apDeallocateFunction = nullptr, void* apArgument = nullptr);
    bool IsEmpty() const { return !m_pkNext && !m_item; }
    ObjectstoAcquire* m_item;
    BSSimpleList* m_pkNext;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum PACKAGE_OBJECT_TYPE
{
    PACKAGE_OBJECT_WORN_ITEMS = 17
};
enum ACQUIRE_OBJECT_TYPE
{
    ACQUIRE_TYPE_PICKPOCKET = 5
};
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
};

class Actor : public TESObjectREFR
{
public:
    int GetCurrentProcessType();
    int GetDesiredProcessLevel();
};

class PackageTarget
{
public:
    int GetTargObjectType();
    ObjectRefHandle* GetTargReference(ObjectRefHandle* apResult);
};

class TESPackage : public TESForm
{
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool abCheckRadius, float afRadius, bool abUnknown);
    int GetInitialTargetCount();
    PACKAGE_DATA PackData;
    unsigned char pad_0028[0x18];
    PackageTarget* pPackTarg;
    unsigned char pad_0048[0x78];
    int ePROCEDURE_TYPE;
};

struct ObjectstoAcquire
{
    ObjectRefHandle hRef;
    unsigned char pad_0004[0x1c];
    ACQUIRE_OBJECT_TYPE eType;
};

struct MiddleHighProcessData
{
    unsigned char pad_0000[0x60];
    ActorPackage RunOncePackage;
};

class BGSListForm;
class CachedValues;
class TESBoundObject;
struct MiddleLowProcessData;
struct HighProcessData;

class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    ObjectRefHandle hFollowTarget;
    ObjectRefHandle hTarget;
    ObjectRefHandle hGenericLocation;
    ObjectRefHandle hGenericSecondLocation;
    BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    ObjectRefHandle hPatrolLocation;
    ObjectRefHandle hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;

    TESPackage* GetPackageThatIsRunning();
    bool ProcessActivate_MiddleHigh(Actor* apActor, bool abActivate);
    int GetProcedureIndexRunning();
    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);
    void SetTarget(Actor* apActor, ObjectRefHandle* apTarget);
    bool CheckIfHasObject_LowOrMiddleHigh(Actor* apActor, int aiCount);
    void SetTargetForPackage(Actor* apActor);
    void ProcessBuyObject_MiddleHigh(Actor* apActor);
    void SetProcedureIndexRunning(int aiIndex);
private:
    void ProcessAcquire_MiddleHigh(Actor* apActor);
};

template <unsigned Bit>
inline bool TestFlag(unsigned int auiFlags)
{
    return ((auiFlags >> Bit) & 1) != 0;
}

extern const float real_bf800000;
void *TESObjectREFR_InitDefaultWorn(TESObjectREFR* apRef, bool abA, bool abB);

struct BSHandleEntry {
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager {};
template<class T0, class T1> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T0>& arPointer);
    static bool GetSmartPointer(const BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T0>& arPointer);
};
template<class T0, class T1>
bool BSPointerHandleManagerInterface<T0, T1>::GetSmartPointer(
    BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T0>& arPointer)
{
    uint32_t uiHandle = arHandle.iBits;
    if (uiHandle != 0)
    {
        uint32_t uiIndex = uiHandle & 0x1FFFFF;
        uint32_t uiAge = uiHandle & 0x3E00000;
        BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        BSHandleRefObject* pObj = rEntry.pObject;
        arPointer = pObj ? static_cast<T0*>(pObj) : 0;
        uint32_t uiEntryFlags = rEntry.uiFlags;
        if (!(uiEntryFlags & 0x04000000) || (uiEntryFlags & 0x3E00000) != uiAge
            || (arPointer->BSHandleRefObject::GetRefCount() >> 11) != uiIndex)
        {
            arHandle.iBits = 0;
            arPointer = 0;
        }
    }
    else
    {
        arPointer = 0;
    }
    return arPointer != 0;
}
template<class T0, class T1>
bool BSPointerHandleManagerInterface<T0, T1>::GetSmartPointer(
    const BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T0>& arPointer)
{
    uint32_t uiHandle = arHandle.iBits;
    if (uiHandle != 0)
    {
        uint32_t uiIndex = uiHandle & 0x1FFFFF;
        uint32_t uiAge = uiHandle & 0x3E00000;
        BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        BSHandleRefObject* pObj = rEntry.pObject;
        arPointer = pObj ? static_cast<T0*>(pObj) : 0;
        uint32_t uiEntryFlags = rEntry.uiFlags;
        if (!(uiEntryFlags & 0x04000000) || (uiEntryFlags & 0x3E00000) != uiAge
            || (arPointer->BSHandleRefObject::GetRefCount() >> 11) != uiIndex)
        {
            arPointer = 0;
        }
    }
    else
    {
        arPointer = 0;
    }
    return arPointer != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

inline Actor* AsActor(TESForm* apForm)
{
    return apForm->cFormType == 0x41 ? static_cast<Actor*>(apForm) : nullptr;
}

void AIProcess::ProcessAcquire_MiddleHigh(Actor* apActor)
{
    TESPackage* pPackage = GetPackageThatIsRunning();
    if (pPackage != nullptr)
    {
        int iTargetCount = 1;
        if (pPackage->pPackTarg != nullptr)
            iTargetCount = pPackage->GetInitialTargetCount();
        PackageTarget* pPackTarg = pPackage->pPackTarg;
        NiPointer<TESObjectREFR> spTarget;
        ObjectRefHandleManager::GetSmartPointer(this->hTarget, spTarget);
        if (pPackage->PackData.cPackType == 0 && pPackTarg != nullptr
            && pPackTarg->GetTargObjectType() == PACKAGE_OBJECT_WORN_ITEMS)
        {
            ProcessActivate_MiddleHigh(apActor, true);
            if (GetProcedureIndexRunning() > 1)
            {
                if (!this->ObjectList.IsEmpty())
                {
                    AddToProcedureIndexRunning(apActor, -1);
                    this->pAcquireObject = this->ObjectList.m_item;
                    this->ObjectList.Remove(this->pAcquireObject);
                    ObjectRefHandle ahRef = this->pAcquireObject->hRef;
                    SetTarget(apActor, &ahRef);
                }
                else
                {
                    TESObjectREFR_InitDefaultWorn(apActor, true, true);
                }
            }
            return;
        }
        if (CheckIfHasObject_LowOrMiddleHigh(apActor, iTargetCount))
        {
            MiddleHighProcessData* pMiddleHigh = this->pMiddleHigh;
            if (pMiddleHigh != nullptr && pMiddleHigh->RunOncePackage.pPackage != nullptr)
            {
                if (pPackage->ePROCEDURE_TYPE == 0x18)
                    AddToProcedureIndexRunning(apActor, 2);
                else
                    AddToProcedureIndexRunning(apActor, 1);
            }
            else if (pPackage->IsActorAtLocation(apActor, false, real_bf800000, false)
                || pPackage->PackData.cPackType == 2)
            {
                if (pPackage->ePROCEDURE_TYPE == 0x18)
                    AddToProcedureIndexRunning(apActor, 2);
                else
                    AddToProcedureIndexRunning(apActor, 1);
            }
            else
            {
                SetProcedureIndexRunning(0);
            }
        }
        else
        {
            if (spTarget == nullptr || TestFlag<5>(spTarget->iFormFlags) || TestFlag<11>(spTarget->iFormFlags))
            {
                SetTargetForPackage(apActor);
                ObjectRefHandleManager::GetSmartPointer(this->hTarget, spTarget);
            }
            if (spTarget == nullptr)
            {
                AddToProcedureIndexRunning(apActor, 1);
                return;
            }
            Actor* pTargetActor = AsActor(spTarget);
            if (pTargetActor != nullptr)
            {
                if (this->pAcquireObject != nullptr)
                {
                    if (this->pAcquireObject->eType == ACQUIRE_TYPE_PICKPOCKET)
                        ProcessActivate_MiddleHigh(apActor, false);
                    else
                        ProcessBuyObject_MiddleHigh(apActor);
                }
            }
            else if (this->pAcquireObject != nullptr)
            {
                ProcessActivate_MiddleHigh(apActor, false);
            }
            else
            {
                PackageTarget* pTarget = pPackage->pPackTarg;
                ObjectRefHandle result;
                const ObjectRefHandle& hPackTarget = *pTarget->GetTargReference(&result);
                NiPointer<TESObjectREFR> spPackTarget;
                ObjectRefHandleManager::GetSmartPointer(hPackTarget, spPackTarget);
                if (pTarget && spPackTarget && spPackTarget == spTarget)
                    ProcessActivate_MiddleHigh(apActor, true);
                else
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    // Q14: this path leaves through the shared release of sptarget at the end of the block; a return
                    // here gets a release of its own.
                    goto Done;
                }
            }
            if (apActor->GetCurrentProcessType() != 1 || apActor->GetDesiredProcessLevel() != 1)
                return;
            if (CheckIfHasObject_LowOrMiddleHigh(apActor, iTargetCount))
            {
                MiddleHighProcessData* pMiddleHigh = this->pMiddleHigh;
                if (pMiddleHigh != nullptr && pMiddleHigh->RunOncePackage.pPackage != nullptr)
                {
                    if (pPackage->ePROCEDURE_TYPE == 0x18)
                        AddToProcedureIndexRunning(apActor, 2);
                    else
                        AddToProcedureIndexRunning(apActor, 1);
                }
                else if (pPackage->IsActorAtLocation(apActor, false, real_bf800000, false)
                    || pPackage->PackData.cPackType == 2)
                {
                    if (pPackage->ePROCEDURE_TYPE == 0x18)
                        AddToProcedureIndexRunning(apActor, 2);
                    else
                        AddToProcedureIndexRunning(apActor, 1);
                }
                else
                {
                    SetProcedureIndexRunning(0);
                }
            }
        Done:
            ;
        }
    }
}
}   // namespace ns_AIProcess_ProcessAcquire_MiddleHigh

// @f4 0x140e83600
namespace ns_AIProcess_CheckIfHasObject_LowOrMiddleHigh {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiMoveCount = (size - auiIndex - auiCount) < auiCount ? (size - auiIndex - auiCount) : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};


// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESBoundObject;

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, its base object at 0xe0)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char cData030[0xb0];
    TESBoundObject* pObjectReference;   // 0xe0
};

enum PACKAGE_OBJECT_TYPE
{
    PACKAGE_OBJECT_TYPE_NONE = 0,
};

enum PACK_TARG_TYPE
{
    PACK_TARG_TYPE_REF = 0,
    PACK_TARG_TYPE_OBJECT = 1,
    PACK_TARG_TYPE_OBJECT_TYPE = 2,
    PACK_TARG_TYPE_ALIAS = 3,
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool HasObjects(TESBoundObject* apObject, PACKAGE_OBJECT_TYPE aeObjectType, int aiCount, unsigned int auiRefID, PACKAGE_OBJECT_TYPE& areFoundType) const;
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
};

TESBoundObject* PackageTarget_GetTargObject(const PackageTarget* apTarget);   // PackageTarget::GetTargObject

// src: PC_PDB_2019 (TESPackage: its target at 0x40)
class TESPackage
{
public:
    char cData00[0x40];
    PackageTarget* pPackTarg;   // 0x40
};

// src: PC_PDB_2019 (MiddleHighProcessData: the object type found at 0x490)
struct MiddleHighProcessData
{
    char cData000[0x490];
    PACKAGE_OBJECT_TYPE eFoundObjectType;   // 0x490
};

// src: PC_PDB_2019 (AIProcess: middleHigh at 0x08, the current package at 0x20, its target reference at 0x30)
class AIProcess
{
public:
    char cData00[0x08];
    MiddleHighProcessData* middleHigh;   // 0x08
    char cData10[0x10];
    TESPackage* pCurrentPackage;         // 0x20
    char cData28[0x08];
    BSPointerHandle<TESObjectREFR> hTarget;   // 0x30

private:
    bool CheckIfHasObject_LowOrMiddleHigh(Actor* apActor, int aiCount);
};

// Whether the actor has what its package targets (aiCount of an object or of an object type, or the target reference).
// src: PC_PDB_2019 0x140e83600
bool AIProcess::CheckIfHasObject_LowOrMiddleHigh(Actor* apActor, int aiCount)
{
    bool bResult = false;
    PackageTarget* pTarget = pCurrentPackage->pPackTarg;
    if (pTarget)
    {
        const PACK_TARG_TYPE eType = pTarget->GetTargType();
        PACKAGE_OBJECT_TYPE eLocalType = PACKAGE_OBJECT_TYPE_NONE;
        PACKAGE_OBJECT_TYPE& reFoundType = middleHigh ? middleHigh->eFoundObjectType : eLocalType;
        switch (eType)
        {
        case PACK_TARG_TYPE_REF:
        case PACK_TARG_TYPE_ALIAS:
        {
            BSPointerHandle<TESObjectREFR> hRef = hTarget;
            NiPointer<TESObjectREFR> spTarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spTarget);
            if (spTarget)
                bResult = apActor->HasObjects(spTarget->pObjectReference, PACKAGE_OBJECT_TYPE_NONE, 1, spTarget->iFormID, reFoundType);
            break;
        }
        case PACK_TARG_TYPE_OBJECT:
            bResult = apActor->HasObjects(PackageTarget_GetTargObject(pTarget), PACKAGE_OBJECT_TYPE_NONE, aiCount, 0, reFoundType);
            break;
        case PACK_TARG_TYPE_OBJECT_TYPE:
            bResult = apActor->HasObjects(0, pTarget->GetTargObjectType(), aiCount, 0, reFoundType);
            break;
        }
    }
    return bResult;
}
}   // namespace ns_AIProcess_CheckIfHasObject_LowOrMiddleHigh

// @f4 0x140e863f0
namespace ns_lambda_e7e5ec99_operator_call {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount() {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class Actor {
public:
    uint8_t _pad[0x20];
    BSHandleRefObject refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        T* p = rhs.m_pObject;
        if (p) {
            p->refCount.IncRefCount();
        }
        m_pObject = p;
    }

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->refCount.DecRefCount();
        }
    }

    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* p) {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }

    template <class T>
    static void Release(T* p) {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : m_pObject(rhs.m_pObject) {
        RefCount::Acquire(m_pObject);
    }

    ~BSTSmartPointer() {
        RefCount::Release(m_pObject);
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class RefrInteraction {
public:
    virtual ~RefrInteraction();
    volatile long uiRefCount;

    bool GetActor(NiPointer<Actor>& outActor) const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int idx = AddUninitialized(functor, capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu) {
            ::new (static_cast<T*>(data) + idx) T(item);
        }
        return idx;
    }
};

extern "C" {
extern Actor* TESObjectREFR_pPlayerRefr;
}

struct CollectRidersFunctor {
    BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>* riders;

    uint32_t operator()(BSTSmartPointer<RefrInteraction> arspInteraction) const;
};

// src: PC_PDB_2019 0x140e863f0
uint32_t CollectRidersFunctor::operator()(BSTSmartPointer<RefrInteraction> arspInteraction) const {
    NiPointer<Actor> sprider;
    arspInteraction->GetActor(sprider);
    if (sprider.m_pObject && sprider.m_pObject != TESObjectREFR_pPlayerRefr) {
        riders->Add(sprider);
    }
    return 1;
}
}   // namespace ns_lambda_e7e5ec99_operator_call

// @f4 0x140e87120
namespace ns_lambda_026f3c46_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class TESBoundObject;

class TESForm;
class BGSEquipSlot;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;   // BSIntrusiveRefCounted
};

// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arRhs);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// src: PC_PDB_2019 (BGSEquipType::GetEquipSlotIndex)
class BGSEquipType
{
public:
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance& arObject, const BGSEquipSlot* apSlot);
};

// src: PC_PDB_2019 (EquippedItem: the object instance, then its slot)
class EquippedItem : public BGSObjectInstance
{
public:
    const BGSEquipSlot* pEquipSlot;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    // Finds whether the object in the given slot can be unequipped.
    struct CanUnequipObjectFunctor
    {
        CanUnequipObjectFunctor(const BGSObjectInstance& arObject, unsigned int auiSlotIndex)
            : kObject(arObject), uiSlotIndex(auiSlotIndex), bCanUnequip(true)
        {
        }
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        BGSObjectInstance kObject;
        unsigned int uiSlotIndex;
        bool bCanUnequip;
    };

    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

class TESContainer;

// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class Actor
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* pInventoryList;
};

TESContainer* TESObjectREFR_HasContainer(Actor* apRef);   // TESObjectREFR::HasContainer

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    BGSInventoryList::CanUnequipObjectFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_07aa5aec(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiNumber, const BGSEquipSlot* apSlot, unsigned int auiStackID,
                       bool abPreventEquip, bool abForceUnequip, bool abPlaySound, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;   // ActorEquipManager::pinstanceS

// A lambda in AIProcess_MiddleHigh.cpp that unequips an equipped item when the inventory allows it: what it captures.
class UnequipEquippedItemFunctor
{
public:
    BSContainer::ForEachResult lambda_026f3c46_operator_call(const EquippedItem& arEquippedItem) const;

    Actor*& rpActor;
};

// Unequips one equipped item of the actor, unless something in the inventory keeps it equipped.
BSContainer::ForEachResult UnequipEquippedItemFunctor::lambda_026f3c46_operator_call(const EquippedItem& arEquippedItem) const
{
    BGSInventoryList::CanUnequipObjectFunctor checkCanUnequip(arEquippedItem, BGSEquipType::GetEquipSlotIndex(arEquippedItem, arEquippedItem.pEquipSlot));
    BGSInventoryList* pList = rpActor->pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        pList->data.ForEach(checkCanUnequip);
    }
    else
    {
        TESContainer* pContainer = TESObjectREFR_HasContainer(rpActor);
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), checkCanUnequip };
            TESContainer_ForEachContainerObject_lambda_07aa5aec(pContainer, kVisitor);
        }
    }
    if (checkCanUnequip.bCanUnequip)
        BSTSingletonSDMBase_pinstanceS_71->UnequipObject(rpActor, arEquippedItem, 1, 0, 0xffffffff, false, false, true, false, 0);
    return BSContainer::Continue;
}
}   // namespace ns_lambda_026f3c46_operator_call

// @f4 0x140e872e0
namespace ns_lambda_e232aac2_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

class TESForm;
class BGSEquipSlot;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;   // BSIntrusiveRefCounted
};

// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arRhs);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// src: PC_PDB_2019 (BGSEquipType::GetEquipSlotIndex)
class BGSEquipType
{
public:
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance& arObject, const BGSEquipSlot* apSlot);
};

// src: PC_PDB_2019 (EquippedItem: the object instance, then its slot)
class EquippedItem : public BGSObjectInstance
{
public:
    const BGSEquipSlot* pEquipSlot;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    // Finds whether the object in the given slot can be unequipped.
    struct CanUnequipObjectFunctor
    {
        CanUnequipObjectFunctor(const BGSObjectInstance& arObject, unsigned int auiSlotIndex)
            : kObject(arObject), uiSlotIndex(auiSlotIndex), bCanUnequip(true)
        {
        }
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        BGSObjectInstance kObject;
        unsigned int uiSlotIndex;
        bool bCanUnequip;
    };

    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

class TESContainer;

// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class Actor
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* pInventoryList;
};

TESContainer* TESObjectREFR_HasContainer(Actor* apRef);   // TESObjectREFR::HasContainer

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    BGSInventoryList::CanUnequipObjectFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_07aa5aec(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// The lambda in AIProcess_MiddleHigh.cpp that checks an equipped item can be unequipped: what it captures, in order.
class lambda_e232aac21399607187c788e62a77e6da
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem) const;

    Actor*& rpActor;
};

// src: PC_PDB_2019 0x140e872e0
BSContainer::ForEachResult lambda_e232aac21399607187c788e62a77e6da::operator()(const EquippedItem& arEquippedItem) const
{
    BGSInventoryList::CanUnequipObjectFunctor checkCanUnequip(arEquippedItem, BGSEquipType::GetEquipSlotIndex(arEquippedItem, arEquippedItem.pEquipSlot));
    Actor* pActor = rpActor;
    BGSInventoryList* pList = pActor->pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (checkCanUnequip(*it) != BSContainer::Continue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = TESObjectREFR_HasContainer(pActor);
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), checkCanUnequip };
            TESContainer_ForEachContainerObject_lambda_07aa5aec(pContainer, kVisitor);
        }
    }
    return checkCanUnequip.bCanUnequip ? BSContainer::Continue : BSContainer::Stop;
}
}   // namespace ns_lambda_e232aac2_operator_call

// @f4 0x140e87450
namespace ns_lambda_fe7b3b38_operator_call {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

struct Counted {
    virtual void v0() = 0;
    virtual void Release() = 0;
    volatile long refCount;
};

struct Ref {
    Ref() throw() : ptr(0) {}
    ~Ref() throw() {
        Counted* p = ptr;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->Release();
    }
    Counted* ptr;
};

struct Provider {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* Get();
};

struct Target {
    char pad[0x78];
    Provider provider;
};

struct Owner {
    char pad[0x10];
    void* key;
    char pad2[0x40];
    void* source;
    char pad3[8];
    void* slot;
};

struct Args {
    void* first;
    void* second;
    char pad[0x10];
    Owner* owner;
};

void* ResolveOverrideWithFallbacks(const void*, const void*, const void*) throw();
void* AllocateDefaultAlignedBytes(uint64_t size) throw();
bool QueuedFile_GetAllChildrenFinished(void*) throw();
uint32_t BGSProjectile_GetPreCloneCount(void*, Args*) throw();
bool BSModelDB_FindModel(void*, Ref*) throw();
void* BSCloneReserver_ctor(void*, Counted*, uint32_t) throw();
void NiPointer_BSCloneReserver_operator_assign_BSCloneReserver(void** slot, void* value) throw();

int lambda_fe7b3b38_operator_call(void* unused, Args* args)
{
    Owner* owner = args->owner;
    if (args->first) {
        void* r = ResolveOverrideWithFallbacks(args->first, owner->key, args->second);
        if (r) {
            if (!owner->slot && owner->source && QueuedFile_GetAllChildrenFinished(owner->source)) {
                uint32_t n = BGSProjectile_GetPreCloneCount(r, args);
                if (n) {
                    Ref tmp;
                    Target* t = (Target*)r;
                    void* p = t->provider.Get();
                    if (BSModelDB_FindModel(p, &tmp) && tmp.ptr) {
                        void* obj = 0;
                        void* mem = AllocateDefaultAlignedBytes(0x20);
                        if (mem)
                            obj = BSCloneReserver_ctor(mem, tmp.ptr, n);
                        NiPointer_BSCloneReserver_operator_assign_BSCloneReserver(&owner->slot, obj);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_fe7b3b38_operator_call

// @f4 0x140e885b0
namespace ns_BSTArray_Add_SubgraphIdentifier_BSFixedString_bool {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// Names one animation subgraph.  src: PC_PDB_2019 SubgraphIdentifier
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

// src: PC_PDB_2019 SubGraphIdleRootData
struct SubGraphIdleRootData {
    SubGraphIdleRootData(const SubgraphIdentifier& aSubGraphID, const BSFixedString& aIdleRootName, bool abForFirstPerson)
        : SubGraphID(aSubGraphID), IdleRootName(aIdleRootName), cCount(0), cActiveCount(0), bForFirstPerson(abForFirstPerson)
    {
    }

    SubgraphIdentifier SubGraphID;
    BSFixedString IdleRootName;
    uint8_t cCount;
    uint8_t cActiveCount;
    bool bForFirstPerson;
};

// A BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140e885b0
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Builds a SubGraphIdleRootData at the end; returns its index.  src: PC_PDB_2019 0x140e885b0
    uint32_t BSTArray_Add_SubgraphIdentifier_BSFixedString_bool(const SubgraphIdentifier& aP0, const BSFixedString& aP1, bool aP2);
};

uint32_t Unknown_Array::BSTArray_Add_SubgraphIdentifier_BSFixedString_bool(const SubgraphIdentifier& aP0, const BSFixedString& aP1, bool aP2)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(SubGraphIdleRootData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<SubGraphIdleRootData*>(data) + index) SubGraphIdleRootData(aP0, aP1, aP2);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_SubgraphIdentifier_BSFixedString_bool

// @f4 0x140e88660
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BSFixedString {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1>
    uint32_t Add(A1 first);
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString(const BSFixedString& other);

    uint64_t unk00;
};

// src: PC_PDB_2019 0x140e88660
template <>
template <>
uint32_t BSTArray<BSFixedString, BSScrapArrayAllocator>::Add<const BSFixedString&>(const BSFixedString& first)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(data) + index) BSFixedString(first);
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BSFixedString

// @f4 0x140e88790
namespace ns_BSTArray_ConditionalRemove_lambda_405b5eaf_bool {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString, 8 bytes; its destructor and pointer comparison)
class BSFixedString
{
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 (SubGraphIdleRootData, 24 bytes: the root's name at 0x8, two flags at 0x10 and 0x11; names assumed)
struct SubGraphIdleRootData
{
    void* pRoot;
    BSFixedString strName;              // 0x08
    unsigned char ucLoading;            // 0x10
    unsigned char ucReferenceCount;     // 0x11
};

// The lambda in AIProcess_MiddleHigh.cpp that marks the roots that are referenced and no longer loading.
class lambda_405b5eaf775c73550d65684c6abb5d81
{
public:
    BSContainer::ForEachResult operator()(const SubGraphIdleRootData& arData, bool& rbRemove) const
    {
        if (arData.ucReferenceCount > 0 && !arData.ucLoading)
            rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140e88790
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<SubGraphIdleRootData>::ConditionalRemove<lambda_405b5eaf775c73550d65684c6abb5d81>(
    const lambda_405b5eaf775c73550d65684c6abb5d81& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_405b5eaf_bool

// @f4 0x140e89ee0
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_ResetRagdollFunctor {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t etMemContextS_2;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_ResetRagdollFunctor_operator_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS_2; etMemContextS_2 = value; }
    ~TagScope() { etMemContextS_2 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_ResetRagdollFunctor(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = RagdollSystemUtils_ResetRagdollFunctor_operator_call(context, &container->list.begin()[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_ResetRagdollFunctor

// @f4 0x140e8a010
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t etMemContextS_2;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor_operator_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS_2; etMemContextS_2 = value; }
    ~TagScope() { etMemContextS_2 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor_operator_call(context, &container->list.begin()[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor

// @f4 0x140e8a3a0
namespace ns_AIProcess_ForEachEquippedItem_lambda_0d0b60ed {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    char Unknown00[0x1a];
    unsigned char cFormType;   // +0x1a
};

// An equipped item: the object, its instance data, the slot and the equip index.  src: PC_PDB_2019 (struct name).
// Reasoned layout.
struct EquippedItem {
    TESForm* pObject;
    void* pInstanceData;
    const void* pEquipSlot;
    unsigned int uiEquipIndex;   // +0x18
    void* pData;
};


struct MiddleHighProcessData {
    unsigned char pad00[0x280];
    BSSpinLock equippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> equippedItems;
};

struct lambda_fe7b3b3829f707ab73188aed2d03b59b;
BSContainer::ForEachResult lambda_fe7b3b38_operator_call(const lambda_fe7b3b3829f707ab73188aed2d03b59b*, const EquippedItem&);

struct lambda_0d0b60ed39e666b5abc2ea85ed77d604 {
    const lambda_fe7b3b3829f707ab73188aed2d03b59b& visitor;
    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        return lambda_fe7b3b38_operator_call(&visitor, item);
    }
};

class MiddleLowProcessData;
class AIProcess {
public:
    template<class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e8a3a0
template<>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<lambda_0d0b60ed39e666b5abc2ea85ed77d604>(unsigned char aeFormType, const lambda_0d0b60ed39e666b5abc2ea85ed77d604& arFunctor) const
{
    BSAutoLock<BSSpinLock> locker(pMiddleHigh ? &pMiddleHigh->equippedItemsLock : 0);
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* items = pMiddleHigh ? &pMiddleHigh->equippedItems : 0;
    if (items) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (auto iter = items->begin(), last = items->end(); iter != last; ++iter) {
            const EquippedItem& item = *iter;
            result = item.pObject->cFormType == aeFormType ? arFunctor(item) : BSContainer::Continue;
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_0d0b60ed

// @f4 0x140e8a590
namespace ns_AIProcess_ForEachEquippedItem_lambda_813b97e1 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    char Unknown00[0x1a];
    unsigned char cFormType;   // +0x1a
};

// An equipped item: the object, its instance data, the slot and the equip index.  src: PC_PDB_2019 (struct name).
// Reasoned layout.
struct EquippedItem {
    TESForm* pObject;
    void* pInstanceData;
    const void* pEquipSlot;
    unsigned int uiEquipIndex;   // +0x18
    void* pData;
};


struct MiddleHighProcessData {
    unsigned char pad00[0x280];
    BSSpinLock equippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> equippedItems;
};

struct lambda_de09f20b3a8c66d354a03e02ae7fb9c6;
BSContainer::ForEachResult lambda_de09f20b_operator_call(const lambda_de09f20b3a8c66d354a03e02ae7fb9c6*, const EquippedItem&);

struct lambda_39f31f38ffbfe5e9c158b3603e0842b4 {
    const lambda_de09f20b3a8c66d354a03e02ae7fb9c6& visitor;
    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        return lambda_de09f20b_operator_call(&visitor, item);
    }
};

class MiddleLowProcessData;
class AIProcess {
public:
    template<class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e8a590
template<>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<lambda_39f31f38ffbfe5e9c158b3603e0842b4>(unsigned char aeFormType, const lambda_39f31f38ffbfe5e9c158b3603e0842b4& arFunctor) const
{
    BSAutoLock<BSSpinLock> locker(pMiddleHigh ? &pMiddleHigh->equippedItemsLock : 0);
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* items = pMiddleHigh ? &pMiddleHigh->equippedItems : 0;
    if (items) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (auto iter = items->begin(), last = items->end(); iter != last; ++iter) {
            const EquippedItem& item = *iter;
            result = item.pObject->cFormType == aeFormType ? arFunctor(item) : BSContainer::Continue;
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_813b97e1

// @f4 0x140e8a790
namespace ns_AIProcess_ForEachEquippedItem_lambda_8f8fe562 {
// src: PC_PDB_2019 0x140e8a790

class MuzzleFlash;

namespace DeferredDeleter
{
    void Add(const MuzzleFlash* apMuzzleFlash);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The base object of an equipped item; only the form type byte is read here.
struct EquippedObject
{
    uint8_t pad00[0x1a];
    uint8_t formType;               // 1a
};

// The per-item equip data; only the muzzle flash is touched here.
struct EquippedItemData
{
    uint8_t pad00[0x28];
    MuzzleFlash* pMuzzleFlash;      // 28
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    EquippedObject* pObject;        // 00
    uint8_t pad08[0x18];
    EquippedItemData* pData;        // 20
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const T& item : *this)
        {
            eResult = arFunctor(item);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

struct MiddleHighProcessData
{
    uint8_t pad000[0x280];
    BSSpinLock EquippedItemsLock;                                   // 280
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;    // 288
};

// Releases the muzzle flash of every equipped weapon.
struct ReleaseMuzzleFlashFunctor
{
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        EquippedItemData* pData = arItem.pData;
        DeferredDeleter::Add(pData->pMuzzleFlash);
        pData->pMuzzleFlash = 0;
        return BSContainer::kContinue;
    }
};

class AIProcess
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;

    void* pMiddleLow;                       // 00
    MiddleHighProcessData* pMiddleHigh;     // 08
};

template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<ReleaseMuzzleFlashFunctor>(unsigned char aeFormType, const ReleaseMuzzleFlashFunctor& arFunctor) const
{
    BSAutoLock<BSSpinLock> kLock(pMiddleHigh ? &pMiddleHigh->EquippedItemsLock : 0);
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* pItems = pMiddleHigh ? &pMiddleHigh->EquippedItems : 0;
    if (!pItems)
        return BSContainer::kContinue;

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BSTArray<EquippedItem, BSTArrayHeapAllocator>::const_iterator it = pItems->begin(), end = pItems->end(); it != end; ++it)
    {
        if ((*it).pObject->formType == aeFormType)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
    }
    return eResult;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_8f8fe562

// @f4 0x140e8a880
namespace ns_AIProcess_ForEachEquippedItem_lambda_92ca0823 {
struct S_140e8a880 {
    uint64_t m_o0;
    void* m_o8;
};

struct Pair16 {
    bool* m_o0;
    void* m_o8;
};

struct BSSpinLockGuard {
    BSSpinLock* m_target;
    BSSpinLockGuard(BSSpinLock* target) : m_target(target) {
        if (m_target) {
            m_target->Lock(0);
        }
    }
    ~BSSpinLockGuard() {
        if (m_target) {
            m_target->Unlock();
        }
    }
};

extern uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3b6c30c(void* a1, Pair16* a2);

uint32_t AIProcess_ForEachEquippedItem_lambda_92ca0823(S_140e8a880* a1, bool a2, void* a3) {
    BSSpinLock* lock = a1->m_o8 ? reinterpret_cast<BSSpinLock*>(reinterpret_cast<uint8_t*>(a1->m_o8) + 0x280) : NULL;
    BSSpinLockGuard guard(lock);
    void* inner = a1->m_o8 ? (reinterpret_cast<uint8_t*>(a1->m_o8) + 0x288) : NULL;
    uint32_t res;
    if (inner) {
        Pair16 pair;
        pair.m_o0 = &a2;
        pair.m_o8 = a3;
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3b6c30c(inner, &pair);
    } else {
        res = 1;
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_92ca0823

// @f4 0x140e8a9d0
namespace ns_AIProcess_ForEachEquippedItem_lambda_39f31f38 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    char Unknown00[0x1a];
    unsigned char cFormType;   // +0x1a
};

// An equipped item: the object, its instance data, the slot and the equip index.  src: PC_PDB_2019 (struct name).
// Reasoned layout.
struct EquippedItem {
    TESForm* pObject;
    void* pInstanceData;
    const void* pEquipSlot;
    unsigned int uiEquipIndex;   // +0x18
    void* pData;
};


struct MiddleHighProcessData {
    unsigned char pad00[0x280];
    BSSpinLock equippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> equippedItems;
};

struct lambda_98c64b435ef062dc6877ba5f1b28b06c;
BSContainer::ForEachResult lambda_98c64b43_operator_call(const lambda_98c64b435ef062dc6877ba5f1b28b06c*, const EquippedItem&);

// The closure that filters by form type (its compiler name is not in the symbols; reasoned stand-in).
struct EquippedItemFormTypeFilter {
    const lambda_98c64b435ef062dc6877ba5f1b28b06c& visitor;
    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        return lambda_98c64b43_operator_call(&visitor, item);
    }
};

class MiddleLowProcessData;
class AIProcess {
public:
    template<class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e8a9d0
template<>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<EquippedItemFormTypeFilter>(unsigned char aeFormType, const EquippedItemFormTypeFilter& arFunctor) const
{
    BSAutoLock<BSSpinLock> locker(pMiddleHigh ? &pMiddleHigh->equippedItemsLock : 0);
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* items = pMiddleHigh ? &pMiddleHigh->equippedItems : 0;
    if (items) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (auto iter = items->begin(), last = items->end(); iter != last; ++iter) {
            const EquippedItem& item = *iter;
            result = item.pObject->cFormType == aeFormType ? arFunctor(item) : BSContainer::Continue;
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_39f31f38

// @f4 0x140e8ac30
namespace ns_TESObjectREFR_ForEachInventoryItem_BGSInventoryList_CanUnequipObjectFunctor_bool {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_BGSInventoryList_CanUnequipObjectFunctor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_07aa5aec(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_BGSInventoryList_CanUnequipObjectFunctor_bool(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_BGSInventoryList_CanUnequipObjectFunctor(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_07aa5aec(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_BGSInventoryList_CanUnequipObjectFunctor_bool

// @f4 0x140e8acc0
namespace ns_TESObjectREFR_ForEachInventoryItem_SetAmmoItemInfoFunctor {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_SetAmmoItemInfoFunctor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_b0ccfa3f(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_SetAmmoItemInfoFunctor(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_SetAmmoItemInfoFunctor(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_b0ccfa3f(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_SetAmmoItemInfoFunctor

// @f4 0x140e8d8b0
namespace ns_AIProcess_GetEquippedWeaponData {
namespace BSCRC32
{
enum ForceCaseMode
{
    FORCE_NONE = 0
};
unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apData, ForceCaseMode aeMode, unsigned int auiLength);   // the map spells the pointer __restrict
}

class TESForm;

// src: PC_PDB_2019 (TBO_InstanceData: intrusively counted, count at +8, virtual destructor in slot 0)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data; the constructor is bound in the map)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 0x08
};

// src: PC_PDB_2019 (BGSEquipIndex: one index, -1 when unset)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0xFFFFFFFF) {}

    unsigned int uiIndex;
};

class BGSEquipSlot;

// src: modding community, intrusive reference ownership
template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (EquippedItemData: NiRefObject-counted, its type CRC in slot 4 (+0x20); slots 2-3 not used here)
class EquippedItemData : public NiRefObject
{
public:
    virtual void unknown_2();
    virtual void unknown_3();
    virtual unsigned int GetTypeCRC() const;
};

extern unsigned int EquippedWeaponData_GetClassType_uitype;   // the EquippedWeaponData type CRC (function-local static, no map name)
extern unsigned int EquippedWeaponData_GetClassType_local_static_guard;   // its guard

// src: PC_PDB_2019 (EquippedWeaponData)
class EquippedWeaponData : public EquippedItemData
{
public:
    // src: the body of the kept copy 0x140e6f8b0 (?GetTypeCRC@EquippedWeaponData_140e6f8b0@@QEBAIXZ: the class's type
    // CRC of "EquippedWeaponData", computed once); reasoned name for the static form; its function-local static and guard
    // are written with the game's addresses
    static unsigned int GetStaticTypeCRC()
    {
        if (!(EquippedWeaponData_GetClassType_local_static_guard & 1)) {
            EquippedWeaponData_GetClassType_local_static_guard |= 1;
            unsigned int uiCRC;
            BSCRC32::GenerateCRC(uiCRC, "EquippedWeaponData", BSCRC32::FORCE_NONE, 0);
            EquippedWeaponData_GetClassType_uitype = uiCRC;
        }
        return EquippedWeaponData_GetClassType_uitype;
    }
};

// src: PC_PDB_2019 (EquippedItem: the instance, its slot, the equip index, the item data)
class EquippedItem
{
public:
    EquippedItem() : kItem(0, 0), pEquipSlot(0) {}

    BGSObjectInstance kItem;            // 0x00
    const BGSEquipSlot* pEquipSlot;     // 0x10
    BGSEquipIndex kEquipIndex;          // 0x18
    NiPointer<EquippedItemData> spData; // 0x20
};

// src: PC_PDB_2019 (AIProcess; only the equipped-item query is used here)
class AIProcess
{
public:
    bool GetEquippedItem(BGSEquipIndex aEquipIndex, EquippedItem& arItem) const;
    bool GetEquippedWeaponData(BGSEquipIndex aEquipIndex, NiPointer<EquippedWeaponData>& aspData) const;
};

// src: PC_PDB_2019 0x140e8d8b0
bool AIProcess::GetEquippedWeaponData(BGSEquipIndex aEquipIndex, NiPointer<EquippedWeaponData>& aspData) const
{
    EquippedItem item;
    // Q14: the result written as one conditional assignment (an if/else pair is 58 rows, a pData local 43)
    aspData = (GetEquippedItem(aEquipIndex, item) && item.spData && item.spData->GetTypeCRC() == EquippedWeaponData::GetStaticTypeCRC())
        ? static_cast<EquippedWeaponData*>(static_cast<EquippedItemData*>(item.spData)) : 0;
    return aspData != 0;
}
}   // namespace ns_AIProcess_GetEquippedWeaponData

// @f4 0x142aa8c90
namespace ns_init_fAimChaseLookingMult {
// src: PC_PDB_2019 0x142aa8c90: fAimChaseLookingMult. One definition, two functions: its dynamic initializer 0x142aa8c90 and its atexit
// destructor 0x142bdfbd0.
SettingT<INISettingCollection> fAimChaseLookingMult("fAimChaseLookingMult:Combat", 3.0f);
}   // namespace ns_init_fAimChaseLookingMult

// @f4 0x142aa8d70
namespace ns_init_fAimUpDegrees {
// src: PC_PDB_2019 0x142aa8d70: fAimUpDegrees. One definition, two functions: its dynamic initializer 0x142aa8d70 and its atexit
// destructor 0x142bdfc50.
SettingT<INISettingCollection> fAimUpDegrees("fAimUpDegrees:Combat", 90.0f);
}   // namespace ns_init_fAimUpDegrees

// @f4 0x142aa8de0
namespace ns_init_fApproximateDistanceToWalkSpeedFromStanding {
// src: PC_PDB_2019 0x142aa8de0: fApproximateDistanceToWalkSpeedFromStanding. One definition, two functions: its dynamic initializer 0x142aa8de0 and its atexit
// destructor 0x142bdfc90.
SettingT<INISettingCollection> fApproximateDistanceToWalkSpeedFromStanding("fApproximateDistanceToWalkSpeedFromStanding:Animation", 25.0f);
}   // namespace ns_init_fApproximateDistanceToWalkSpeedFromStanding

// @f4 0x142aa8e70
namespace ns_init_fBetaDeferredKillTimer {
// src: PC_PDB_2019 0x142aa8e70: fBetaDeferredKillTimer. One definition, two functions: its dynamic initializer 0x142aa8e70 and its atexit
// destructor 0x142bdfcd0.
SettingT<INISettingCollection> fBetaDeferredKillTimer("fBetaDeferredKillTimer:General", 15.0f);
}   // namespace ns_init_fBetaDeferredKillTimer

// @f4 0x142aa8ee0
namespace ns_init_fFurnitureAnimationStartTimeout {
// src: PC_PDB_2019 0x142aa8ee0: fFurnitureAnimationStartTimeout. One definition, two functions: its dynamic initializer 0x142aa8ee0 and its atexit
// destructor 0x142bdfd10.
SettingT<INISettingCollection> fFurnitureAnimationStartTimeout("fFurnitureAnimationStartTimeout:Animation", 10.0f);
}   // namespace ns_init_fFurnitureAnimationStartTimeout

// @f4 0x142bdfbd0
namespace ns_atexit_fAimChaseLookingMult {
// src: PC_PDB_2019 0x142aa8c90: fAimChaseLookingMult. One definition, two functions: its dynamic initializer 0x142aa8c90 and its atexit
// destructor 0x142bdfbd0.
SettingT<INISettingCollection> fAimChaseLookingMult("fAimChaseLookingMult:Combat", 3.0f);
}   // namespace ns_atexit_fAimChaseLookingMult

// @f4 0x142bdfc10
namespace ns_atexit_fAimDownDegrees {
// src: PC_PDB_2019 0x142aa8d00: fAimDownDegrees. One definition, two functions: its dynamic initializer 0x142aa8d00 and its atexit
// destructor 0x142bdfc10.
SettingT<INISettingCollection> fAimDownDegrees("fAimDownDegrees:Combat", 90.0f);
}   // namespace ns_atexit_fAimDownDegrees

// @f4 0x142bdfc50
namespace ns_atexit_fAimUpDegrees {
// src: PC_PDB_2019 0x142aa8d70: fAimUpDegrees. One definition, two functions: its dynamic initializer 0x142aa8d70 and its atexit
// destructor 0x142bdfc50.
SettingT<INISettingCollection> fAimUpDegrees("fAimUpDegrees:Combat", 90.0f);
}   // namespace ns_atexit_fAimUpDegrees

// @f4 0x142bdfc90
namespace ns_atexit_fApproximateDistanceToWalkSpeedFromStanding {
// src: PC_PDB_2019 0x142aa8de0: fApproximateDistanceToWalkSpeedFromStanding. One definition, two functions: its dynamic initializer 0x142aa8de0 and its atexit
// destructor 0x142bdfc90.
SettingT<INISettingCollection> fApproximateDistanceToWalkSpeedFromStanding("fApproximateDistanceToWalkSpeedFromStanding:Animation", 25.0f);
}   // namespace ns_atexit_fApproximateDistanceToWalkSpeedFromStanding

// @f4 0x142bdfcd0
namespace ns_atexit_fBetaDeferredKillTimer {
// src: PC_PDB_2019 0x142aa8e70: fBetaDeferredKillTimer. One definition, two functions: its dynamic initializer 0x142aa8e70 and its atexit
// destructor 0x142bdfcd0.
SettingT<INISettingCollection> fBetaDeferredKillTimer("fBetaDeferredKillTimer:General", 15.0f);
}   // namespace ns_atexit_fBetaDeferredKillTimer

// @f4 0x142bdfd10
namespace ns_atexit_fFurnitureAnimationStartTimeout {
// src: PC_PDB_2019 0x142aa8ee0: fFurnitureAnimationStartTimeout. One definition, two functions: its dynamic initializer 0x142aa8ee0 and its atexit
// destructor 0x142bdfd10.
SettingT<INISettingCollection> fFurnitureAnimationStartTimeout("fFurnitureAnimationStartTimeout:Animation", 10.0f);
}   // namespace ns_atexit_fFurnitureAnimationStartTimeout

// @f4 0x142bdfd50
namespace ns_atexit_fFurnitureAnimationTimeout {
// src: PC_PDB_2019 0x142aa8f50: fFurnitureAnimationTimeout. One definition, two functions: its dynamic initializer 0x142aa8f50 and its atexit
// destructor 0x142bdfd50.
SettingT<INISettingCollection> fFurnitureAnimationTimeout("fFurnitureAnimationTimeout:Animation", 24.0f);
}   // namespace ns_atexit_fFurnitureAnimationTimeout

// @f4 0x142bdfd90
namespace ns_atexit_fFurnitureWalkingEntryMinAcceptableDistance {
// src: PC_PDB_2019 0x142aa8fc0: fFurnitureWalkingEntryMinAcceptableDistance. One definition, two functions: its dynamic initializer 0x142aa8fc0 and its atexit
// destructor 0x142bdfd90.
SettingT<INISettingCollection> fFurnitureWalkingEntryMinAcceptableDistance("fFurnitureWalkingEntryMinAcceptableDistanceSq:Animation", 60.0f);
}   // namespace ns_atexit_fFurnitureWalkingEntryMinAcceptableDistance

// @f4 0x142bdfdd0
namespace ns_atexit_fMountDismountTimeoutG {
// src: PC_PDB_2019 0x142aa9070: fMountDismountTimeoutG. One definition, two functions: its dynamic initializer 0x142aa9070 and its atexit
// destructor 0x142bdfdd0.
SettingT<INISettingCollection> fMountDismountTimeoutG("fMountDismountTimeout:Animation", 8.0f);
}   // namespace ns_atexit_fMountDismountTimeoutG

// @f4 0x142bdfe10
namespace ns_atexit_fMovementBlockedTimer {
// src: PC_PDB_2019 0x142aa90e0: fMovementBlockedTimer. One definition, two functions: its dynamic initializer 0x142aa90e0 and its atexit
// destructor 0x142bdfe10.
SettingT<INISettingCollection> fMovementBlockedTimer("fMovementBlockedTimer:Pathfinding", 0.02f);
}   // namespace ns_atexit_fMovementBlockedTimer
