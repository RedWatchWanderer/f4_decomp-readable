// Functions of game/ai/combat/CombatBehaviorMelee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <new>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <string.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x1411646d0
namespace ns_CombatBehaviorMelee_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorMelee_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_CombatBehaviorMelee_lambda_3763db3e_ctor

// @f4 0x1411646f0
namespace ns_CombatBehaviorMelee_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorMelee_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorMelee_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_CombatBehaviorMelee_lambda_3763db3e_operator_call

// @f4 0x141164730
namespace ns_CombatBehaviorMelee_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorMelee_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_CombatBehaviorMelee_lambda_3917b636_ctor

// @f4 0x141164740
namespace ns_CombatBehaviorMelee_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorMelee_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorMelee_lambda_3917b636_operator_call

// @f4 0x141164790
namespace ns_CombatBehaviorMelee_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorMelee_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorMelee_lambda_4b841932_operator_call

// @f4 0x141164950
namespace ns_CombatBehaviorContextMelee_ctor_CombatBehaviorMelee {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
class ArrayAllocatorConstructor:public BSTArrayHeapAllocator {public:ArrayAllocatorConstructor(){BSTArrayHeapAllocator_ctor(this);}};
class ArrayBaseConstructor:public BSTArrayBase {public:ArrayBaseConstructor(){BSTArrayBase_ctor(this);}};
template<class T> class BSTArray:public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
class CombatBehaviorContextBase;
template<class T,class B> class CombatBehaviorStaticBlackboardBase;
template<class B> class CombatStaticBlackboard {public:CombatStaticBlackboard();};
template<class T,class B> class CombatBehaviorStaticBlackboard:public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T,B> > {};
template<class T> class CombatBehaviorContext:public CombatBehaviorStaticBlackboard<T,CombatBehaviorContextBase> {};
struct SubgraphIdentifier;
extern "C" void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier*);
struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
    SubgraphIdentifier(){SubgraphIdentifier_ctor_BSSubGraphDataTypes(this);}
};
class TESForm;
class TBO_InstanceData;
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy> class BSTSmartPointer {T* ptr;};
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount> spInstanceData;
    BGSObjectInstance(TESForm* object=0,TBO_InstanceData* data=0);
};
class BGSEquipIndex {public:unsigned int uiIndex;BGSEquipIndex():uiIndex(~0u) {}};
template<class T> class NiPointer {T* ptr;public:NiPointer():ptr(0) {}};
class CombatAttackData;
class CombatMeleeAimController;
class CombatBehaviorContextMelee:public CombatBehaviorContext<CombatBehaviorContextMelee> {
public:
    BSTArray<CombatAttackData> AttackDataArray;
    BSTArray<CombatAttackData> ChargeAttackDataArray;
    enum ATTACK_TYPE {DEFAULT_ATTACK=0};
    ATTACK_TYPE eType;
    float fReach,fMinAttackDistance,fMaxAttackDistance,fSpeedMult;
    SubgraphIdentifier CurrentEquipmentSet;
    BGSObjectInstance Item;
    BGSEquipIndex EquipIndex;
    NiPointer<CombatMeleeAimController> spAimController;
    CombatBehaviorContextMelee();
};
// src: PC_PDB_2019 0x141164950
CombatBehaviorContextMelee::CombatBehaviorContextMelee()
    :eType(DEFAULT_ATTACK),fReach(-1.0f),fMinAttackDistance(-FLT_MAX),fMaxAttackDistance(-FLT_MAX),fSpeedMult(1.0f) {}
}   // namespace ns_CombatBehaviorContextMelee_ctor_CombatBehaviorMelee

// @f4 0x141166150
namespace ns_CombatBehaviorContextMelee_GetAttackData {
class BSFixedString
{
public:
    const void* pData;
    bool operator==(const BSFixedString& o) const { return pData == o.pData; }
};

class BGSAttackData
{
public:
    char pad00[0x10];
    BSFixedString event;            // 0x10
};

class CombatAttackData
{
public:
    BGSAttackData* pAttackData;     // 0x00
    char data[0x28];
};

template <class T>
struct SimpleArray
{
    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

class CombatBehaviorContextMelee
{
public:
    const CombatAttackData* GetAttackData(const BSFixedString& arEvent) const;

    SimpleArray<CombatAttackData> AttackDataArray;      // 0x00
};

// src: PC_PDB_2019 0x141166150
const CombatAttackData* CombatBehaviorContextMelee::GetAttackData(const BSFixedString& arEvent) const
{
    unsigned int found = 0xffffffff;
    for (unsigned int i = 0; i < AttackDataArray.size && found == 0xffffffff; ++i)
    {
        if (AttackDataArray.data[i].pAttackData->event == arEvent)
            found = i;
    }
    return found < 0xffffffff ? &AttackDataArray.data[found] : 0;
}
}   // namespace ns_CombatBehaviorContextMelee_GetAttackData

// @f4 0x1411661c0
namespace ns_CombatBehaviorContextMelee_SaveGame {
class BGSSaveGameBuffer;
class BGSSaveFormBuffer;
class BGSLoadGameBuffer;

class BGSSaveGameBuffer {
public:
    void* unk00;
    uint8_t* pBuffer;
    uint32_t uiSize;
    uint32_t uiPosition;

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiUnknown);

    template <class T>
    void SaveData(T aData) {
        uint32_t uiNewPos = uiPosition + static_cast<uint32_t>(sizeof(T));
        if (uiNewPos > uiSize) {
            ExpandBuffer(uiNewPos);
        }
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aData;
        uiPosition = uiNewPos;
    }

    void SaveData(const void* apData, uint32_t auiSize) {
        if (auiSize == 4) {
            SaveData(*reinterpret_cast<const uint32_t*>(apData));
        } else {
            SaveDataEndian(apData, auiSize, auiSize, 0);
        }
    }

protected:
    void ExpandBuffer(uint32_t auiNewSize);
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    uint64_t Header0;
    uint64_t Header1;
    void* pForm;
};

class AITimer {
public:
    float fStartTime;
    float fLength;

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

struct CombatAttackData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    AITimer CooldownTimer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const {
        return size;
    }

    const T& operator[](uint32_t i) const {
        return static_cast<const T*>(data)[i];
    }
};

class BGSObjectInstance {
public:
    void* pObject;
    void* pInstanceData;

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class BGSEquipIndex {
public:
    uint32_t uiIndex;
    uint32_t unk04;

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class CombatObject {
public:
    void* vftable;
};

class CombatMeleeAimController : public CombatObject {
public:
    uint64_t unk08;
};

class CombatObjectSaveLoadManager;

template <class T, class Manager, class SaveBuf, class LoadBuf>
class CombatObjectT {
public:
    static void Save(SaveBuf* apSaveGameBuffer, T* apObject);
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class CombatBehaviorContextBase {};

template <class T, class Base>
class CombatBehaviorStaticBlackboardBase {};

template <class T>
class CombatStaticBlackboard {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

template <class T>
class CombatBehaviorContext : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > {};

class CombatBehaviorContextMelee : public CombatBehaviorContext<CombatBehaviorContextMelee> {
public:
    enum ATTACK_TYPE {
        ATTACK_TYPE_NONE = 0
    };

    BSTArray<CombatAttackData, BSTArrayHeapAllocator> AttackDataArray;
    BSTArray<CombatAttackData, BSTArrayHeapAllocator> ChargeAttackDataArray;
    ATTACK_TYPE eType;
    float fReach;
    float fMinAttackDistance;
    float fMaxAttackDistance;
    float fSpeedMult;
    uint64_t CurrentEquipmentSet;
    BGSObjectInstance Item;
    BGSEquipIndex EquipIndex;
    NiPointer<CombatMeleeAimController> spAimController;

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1411661c0
void CombatBehaviorContextMelee::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase> >::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(fReach);
    apSaveGameBuffer->SaveData(fSpeedMult);
    apSaveGameBuffer->SaveDataEndian(&eType, sizeof(eType), sizeof(eType), 0);
    Item.SaveGame(apSaveGameBuffer);
    EquipIndex.SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(
        apSaveGameBuffer,
        spAimController.m_pObject);

    uint32_t uiattackDataCount = AttackDataArray.GetSize();
    apSaveGameBuffer->SaveData(&uiattackDataCount, sizeof(uiattackDataCount));

    for (uint32_t i = 0; i < AttackDataArray.GetSize(); ++i) {
        AttackDataArray[i].CooldownTimer.SaveGame(apSaveGameBuffer);
    }
}
}   // namespace ns_CombatBehaviorContextMelee_SaveGame

// @f4 0x1411662e0
namespace ns_CombatBehaviorContextMelee_LoadGame {
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

void LoadFourByteField(unsigned int& arField, BGSLoadGameBuffer* apBuffer);

class CombatObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (!uiCount)
            DeleteThis();
    }
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    static T* Load(LoadBuffer* apBuffer);
};

class CombatMeleeAimController : public CombatObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class AITimer
{
public:
    AITimer() : fStart(-3.402823466e+38F), fEnd(-3.402823466e+38F) {}
    void LoadGame(BGSLoadGameBuffer* apBuffer);

    float fStart;
    float fEnd;
};

class BGSAttackData;

class CombatAttackData
{
public:
    BGSAttackData* pAttackData;
    NiPoint3 AttackVector;
    NiPoint3 AttackTranslation;
    float fAttackDistance;
    float fAttackTime;
    AITimer RecoveryTimer;
};

template <class T>
class BSTArray
{
public:
    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }
    unsigned int GetSize() const { return uiSize; }

    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
};

class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
    void LoadGame(BGSLoadFormBuffer* apBuffer);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class CombatBehaviorContextBase
{
};

template <class T, class B>
class CombatBehaviorStaticBlackboardBase : public B
{
};

template <class B>
class CombatStaticBlackboard : public B
{
public:
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};

template <class T>
class CombatBehaviorContext : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >
{
};

class CombatBehaviorContextMelee : public CombatBehaviorContext<CombatBehaviorContextMelee>
{
public:
    enum ATTACK_TYPE
    {
    };

    void LoadGame(BGSLoadFormBuffer* apBuffer);

protected:
    void GatherAttackData();

public:
    BSTArray<CombatAttackData> AttackDataArray;
    BSTArray<CombatAttackData> ChargeAttackDataArray;
    ATTACK_TYPE eType;
    float fReach;
    float fMinAttackDistance;
    float fMaxAttackDistance;
    float fSpeedMult;
    uint64_t CurrentEquipmentSet;
    BGSObjectInstance Item;
    BGSEquipIndex EquipIndex;
    NiPointer<CombatMeleeAimController> spAimController;
};

// src: PC_PDB_2019 0x1411662e0
void CombatBehaviorContextMelee::LoadGame(BGSLoadFormBuffer* apBuffer)
{
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase> >::LoadGame(apBuffer);
    apBuffer->LoadDataEndian(&fReach, 4, 4);
    apBuffer->LoadDataEndian(&fSpeedMult, 4, 4);
    apBuffer->LoadDataEndian(&eType, 4, 4);
    Item.LoadGame(apBuffer);
    LoadFourByteField(EquipIndex.uiIndex, apBuffer);
    spAimController = static_cast<CombatMeleeAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apBuffer));
    GatherAttackData();
    unsigned int uiattackDataCount = 0;
    apBuffer->LoadDataEndian(&uiattackDataCount, 4, 4);
    for (unsigned int i = 0; i < uiattackDataCount; ++i)
    {
        if (AttackDataArray.GetSize() > i)
            AttackDataArray[i].RecoveryTimer.LoadGame(apBuffer);
        else
        {
            CombatAttackData temp;
            temp.RecoveryTimer.LoadGame(apBuffer);
        }
    }
}
}   // namespace ns_CombatBehaviorContextMelee_LoadGame

// @f4 0x141166d60
namespace ns_CombatBehaviorAttack_ctor {
// src: reasoned layout from this function: the initialized object (a part at +1, a pointer at +8, two floats)
struct LowestFloatsObject {
    uint8_t unk00;
    uint8_t part[7];   // 01
    void* unk08;       // 08
    float first;       // 10
    float second;      // 14
};

void CombatBehaviorEventSink_ctor_CombatBehaviorAttack(void* part);   // initializes the +1 part

// src: the function's name is not known. Initializes the object: the +1 part, a null pointer and two floats at
// -FLT_MAX. Returns it.
LowestFloatsObject* CombatBehaviorAttack_ctor(LowestFloatsObject* object)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorAttack(object->part);
    object->unk08 = 0;
    object->first = -3.402823466e+38f;
    object->second = -3.402823466e+38f;
    return object;
}
}   // namespace ns_CombatBehaviorAttack_ctor

// @f4 0x1411675c0
namespace ns_CombatBehaviorAttack_SaveGame {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BGSSaveGameBuffer_SaveString(void*, void*, int);
void AITimer_SaveGame(void*, void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_QString(void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void CombatBehaviorAttack_SaveGame(Object* apArg1, void* apArg2)
{
    void* value3;
    if (apArg1->m8 != 0)
    {
        value3 = &apArg1->m8->m0->m10;
    }
    else
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
            BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        value3 = BSFixedString_QEmptyString_empty;
    }
    void* result3 = BSFixedString_QString(value3);
    BGSSaveGameBuffer_SaveString(apArg2, result3, 0);
    AITimer_SaveGame(&apArg1->m10, apArg2);
}
}   // namespace ns_CombatBehaviorAttack_SaveGame

// @f4 0x141167cb0
namespace ns_CombatMeleeDebugData_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::QString)
    const char* BSFixedString_QString() const;

    const char* m_data;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (CombatMeleeDebugData)
class CombatMeleeDebugData : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    // src: PC_PDB_2019 (CombatMeleeDebugData::AttackData)
    struct AttackData
    {
        // src: reasoned name (the attack's angle and distance limits, saved as one block of floats)
        struct AttackLimits
        {
            float values[6];
        };

        enum RESULT
        {
        };

        BSFixedString sAttack;      // 00 src: reasoned name
        AttackLimits Limits;        // 08 src: reasoned name
        NiPoint3 Location;          // 20 src: reasoned name
        float fScore;               // 2c src: reasoned name
        RESULT eResult;             // 30 src: reasoned name
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    NiPoint3 AttackerLocation;          // 10
    NiPoint3 AttackerRotation;          // 1c
    NiPoint3 TargetLocation;            // 28
    ActorHandle hTarget;                // 34
    BSTArray<AttackData> ResultArray;   // 38
};

// src: PC_PDB_2019 0x141167cb0
void CombatMeleeDebugData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(AttackerLocation);
    apSaveGameBuffer->Write(AttackerRotation);
    apSaveGameBuffer->Write(TargetLocation);
    SaveActor(apSaveGameBuffer, hTarget);
    const BSTArray<AttackData>* results = &ResultArray;
    const uint32_t count = results ? ResultArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        const AttackData& data = (*results)[i];
        apSaveGameBuffer->SaveString(data.sAttack.BSFixedString_QString(), 0);
        apSaveGameBuffer->SaveDataEndian(&data.Limits, sizeof(data.Limits), sizeof(float), 0);
        apSaveGameBuffer->Write(data.Location);
        apSaveGameBuffer->Write(data.fScore);
        apSaveGameBuffer->SaveDataEndian(&data.eResult, 4, 4, 0);
    }
}
}   // namespace ns_CombatMeleeDebugData_SaveGame

// @f4 0x141167f60
namespace ns_CombatMeleeDebugData_LoadGame {
// src: checked FO4 Buffer serialization reference; nested 56-byte record stride and all read widths independently reconstructed.
struct Point{float x,y,z;};struct Bounds{Point minimum,maximum;};struct String{const char* value;};struct Handle{unsigned value;};struct Buffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(Handle*);unsigned BGSLoadGameBuffer_LoadVariableSizedValue();void BGSLoadGameBuffer_LoadStringA_BSFixedString(String*);};struct Record{String name;Bounds bounds;Point field20;unsigned field2c,field30,field34;};struct Array{Record* data;unsigned count,capacity;void BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_SetSize(unsigned);};
struct Object{void* unk0;void* unk8;Point field10,field1c,field28;Handle field34;Array records;void CombatObjectT_LoadGame_CombatObject(Buffer*);void CombatMeleeDebugData_LoadGame(Buffer*);};
void Object::CombatMeleeDebugData_LoadGame(Buffer* b){CombatObjectT_LoadGame_CombatObject(b);b->BGSLoadGameBuffer_LoadDataEndian(&field10,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field1c,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field28,12,4);b->BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(&field34);unsigned count=b->BGSLoadGameBuffer_LoadVariableSizedValue();records.BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_SetSize(count);for(unsigned i=0;i<count;++i){Record& r=records.data[i];b->BGSLoadGameBuffer_LoadStringA_BSFixedString(&r.name);b->BGSLoadGameBuffer_LoadDataEndian(&r.bounds,24,4);b->BGSLoadGameBuffer_LoadDataEndian(&r.field20,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&r.field2c,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&r.field30,4,4);}}
}   // namespace ns_CombatMeleeDebugData_LoadGame

// @f4 0x1411680f0
namespace ns_CombatBehaviorTreeMelee_Initialize {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_comma(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_index(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}

struct ActorReference { virtual ~ActorReference(); };
struct ActorState { virtual ~ActorState(); };
struct Actor : ActorReference, ActorState { bool CanMeleeAttack() const; };
struct ActorCondition { bool (Actor::*test)() const; };
struct IdleNode : TreeNode { float duration; };
struct ConditionalNode : TreeNode { ActorCondition condition; bool enabled; };
struct Attacker {};
struct Target {};
struct ActorChance { float (*evaluate)(Actor*); Attacker attacker; };
struct PairChance { float (*evaluate)(Actor*,Actor*); Attacker attacker; Target target; };
template <class Chance> struct RandomExpression { bool (*test)(float); Chance chance; };
template <class Chance> struct RandomNode : TreeNode { RandomExpression<Chance> condition; bool enabled; };
struct EquipContext;
struct InventoryItem;
struct MeleeContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); int attackType; };
const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);
float CombatAIFormulas_CalcMeleeAttackChance(Actor*,Actor*);
float CombatAIFormulas_CalcMeleeRetargetAttackChance(Actor*);
float CombatAIFormulas_CalcSpecialAttackChance(Actor*);
bool RandomBoolChance(float);
extern float fCombatMeleeIdleQuickTime_uValue_str, fCombatMeleeIdleTime_uValue_str;
extern const char CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorMemberFunc_Actor;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorRetargetAttack_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorAttack_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc2_CombatBehaviorTarget;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorSpecialAttack_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
extern const char CombatBehaviorTreeCreateContextNode2_vftable;

void CombatBehaviorTreeMelee_Initialize(BehaviorTree* tree)
{
    float quickDuration = fCombatMeleeIdleQuickTime_uValue_str;
    float idleDuration = fCombatMeleeIdleTime_uValue_str;
    ActorCondition condition = { &Actor::CanMeleeAttack };
    IdleNode* quickIdle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
        storage->duration = quickDuration;
        quickIdle = storage;
    } else {
        quickIdle = 0;
    }
    IdleNode* idle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
        storage->duration = idleDuration;
        idle = storage;
    } else {
        idle = 0;
    }
    ConditionalNode* idleCondition;
    if (ConditionalNode* storage = AllocateNode<ConditionalNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorMemberFunc_Actor;
        storage->condition = condition;
        storage->enabled = true;
        idleCondition = storage;
    } else {
        idleCondition = 0;
    }
    char idleConditionLabel[260];
    FormatTextBuffer(idleConditionLabel, sizeof(idleConditionLabel), "ConditionalNode - %s", "Attack Idle");
    FixedString idleConditionText;
    BSFixedString_operator_assign_2(&idleCondition->name, BSFixedString_ctor_char(&idleConditionText, idleConditionLabel));
    BSFixedString_dtor(&idleConditionText);
    CombatBehaviorTreeNode_AddChild(idleCondition, idle);
    TreeBranch idleBranch;
    CombatBehaviorTree_AddNode(&idleBranch, "Attack Idle", idle);
    TreeNode* retarget;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorRetargetAttack_vftable;
        retarget = storage;
    } else {
        retarget = 0;
    }
    ActorChance retargetChanceInput;
    retargetChanceInput.evaluate = CombatAIFormulas_CalcMeleeRetargetAttackChance;
    RandomExpression<ActorChance> retargetChanceTest = { RandomBoolChance, retargetChanceInput };
    RandomNode<ActorChance>* retargetChance;
    if (RandomNode<ActorChance>* storage = AllocateNode<RandomNode<ActorChance>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
        storage->condition = retargetChanceTest;
        storage->enabled = true;
        retargetChance = storage;
    } else {
        retargetChance = 0;
    }
    char retargetChanceLabel[260];
    FormatTextBuffer(retargetChanceLabel, sizeof(retargetChanceLabel), "RandomNode - %s", "RetargetAttack");
    FixedString retargetChanceText;
    BSFixedString_operator_assign_2(&retargetChance->name, BSFixedString_ctor_char(&retargetChanceText, retargetChanceLabel));
    BSFixedString_dtor(&retargetChanceText);
    CombatBehaviorTreeNode_AddChild(retargetChance, retarget);
    TreeBranch retargetBranch;
    CombatBehaviorTree_AddNode(&retargetBranch, "RetargetAttack", retarget);
    TreeNode* attack;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorAttack_vftable;
        attack = storage;
    } else {
        attack = 0;
    }
    PairChance attackChanceInput;
    attackChanceInput.evaluate = CombatAIFormulas_CalcMeleeAttackChance;
    RandomExpression<PairChance> attackChanceTest = { RandomBoolChance, attackChanceInput };
    RandomNode<PairChance>* attackChance;
    if (RandomNode<PairChance>* storage = AllocateNode<RandomNode<PairChance>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc2_CombatBehaviorTarget;
        storage->condition = attackChanceTest;
        storage->enabled = true;
        attackChance = storage;
    } else {
        attackChance = 0;
    }
    char attackChanceLabel[260];
    FormatTextBuffer(attackChanceLabel, sizeof(attackChanceLabel), "RandomNode - %s", "Attack");
    FixedString attackChanceText;
    BSFixedString_operator_assign_2(&attackChance->name, BSFixedString_ctor_char(&attackChanceText, attackChanceLabel));
    BSFixedString_dtor(&attackChanceText);
    CombatBehaviorTreeNode_AddChild(attackChance, attack);
    TreeBranch attackBranch;
    CombatBehaviorTree_AddNode(&attackBranch, "Attack", attack);
    TreeNode* special;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorSpecialAttack_vftable;
        special = storage;
    } else {
        special = 0;
    }
    ActorChance specialChanceInput;
    specialChanceInput.evaluate = CombatAIFormulas_CalcSpecialAttackChance;
    RandomExpression<ActorChance> specialChanceTest = { RandomBoolChance, specialChanceInput };
    RandomNode<ActorChance>* specialChance;
    if (RandomNode<ActorChance>* storage = AllocateNode<RandomNode<ActorChance>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
        storage->condition = specialChanceTest;
        storage->enabled = true;
        specialChance = storage;
    } else {
        specialChance = 0;
    }
    char specialChanceLabel[260];
    FormatTextBuffer(specialChanceLabel, sizeof(specialChanceLabel), "RandomNode - %s", "Special Attack");
    {
        FixedString specialChanceText;
        BSFixedString_operator_assign_2(&specialChance->name, BSFixedString_ctor_char(&specialChanceText, specialChanceLabel));
        BSFixedString_dtor(&specialChanceText);
    }
    CombatBehaviorTreeNode_AddChild(specialChance, special);
    TreeBranch specialBranch;
    CombatBehaviorTree_AddNode(&specialBranch, "Special Attack", special);
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* repeat;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
        repeat = storage;
    } else {
        repeat = 0;
    }
    MeleeContextNode* context;
    if (MeleeContextNode* storage = AllocateNode<MeleeContextNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeCreateContextNode2_vftable;
        storage->item = CombatBehaviorEquipContext_QEquippedItem;
        storage->attackType = 0;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch quickIdleBranch;
    TreeBranch* quickIdleBranchResult = CombatBehaviorTree_AddNode(&quickIdleBranch, "Attack Idle Quick", quickIdle);
    TreeBranch* specialBranchChildren = CombatBehaviorTree_TreeBuilder_operator_comma(&specialBranch, &attackBranch);
    specialBranchChildren = CombatBehaviorTree_TreeBuilder_operator_comma(specialBranchChildren, &retargetBranch);
    specialBranchChildren = CombatBehaviorTree_TreeBuilder_operator_comma(specialBranchChildren, &idleBranch);
    specialBranchChildren = CombatBehaviorTree_TreeBuilder_operator_comma(specialBranchChildren, quickIdleBranchResult);
    TreeBranch selectorBranch;
    TreeBranch* selectorBranchResult = CombatBehaviorTree_AddNode(&selectorBranch, "Attack Selector", selector);
    TreeBranch* selectorBranchChildren = CombatBehaviorTree_TreeBuilder_operator_index(selectorBranchResult, specialBranchChildren);
    TreeBranch repeatBranch;
    TreeBranch* repeatBranchResult = CombatBehaviorTree_AddNode(&repeatBranch, "Attack Repeat", repeat);
    TreeBranch* repeatBranchChildren = CombatBehaviorTree_TreeBuilder_operator_index(repeatBranchResult, selectorBranchChildren);
    TreeBranch contextBranch;
    TreeBranch* contextBranchResult = CombatBehaviorTree_AddNode(&contextBranch, "Melee Context", context);
    TreeBranch* contextBranchChildren = CombatBehaviorTree_TreeBuilder_operator_index(contextBranchResult, repeatBranchChildren);
    TreeNode* root = CombatBehaviorTree_TreeBuilder_GetNode(contextBranchChildren);
    CombatBehaviorTree_CreateTree(tree, root);
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    specialBranch.Release();
    attackBranch.Release();
    retargetBranch.Release();
    idleBranch.Release();
    quickIdleBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeMelee_Initialize

// @f4 0x1411689a0
namespace ns_CheckEquipSlotCrippled {
struct Node
{
    char pad00[0x20];
    Node** children;        // 0x20
    char pad28[8];
    uint32_t count;                   // 0x30
    char pad34[4];
    uint8_t flags;                    // 0x38
    char pad39[7];
    void* leaf;                       // 0x40

    Node* const* Items() const { return children; }
    Node* At(uint32_t i) const { Node** d = children; return d[i]; }
};

struct Evaluator
{
    bool CheckEquipSlotCrippled(Node* node);
};

bool Actor_IsCrippled(Evaluator* self, void* leaf);

bool Evaluator::CheckEquipSlotCrippled(Node* node)
{
    bool result = false;
    if (node->count != 0)
    {
        if (node->flags & 1)
        {
            for (uint32_t i = 0; i < node->count && !result; ++i)
                result = CheckEquipSlotCrippled(node->At(i));
        }
        else
        {
            result = true;
            for (uint32_t i = 0; i < node->count && result; ++i)
                result = CheckEquipSlotCrippled(node->At(i));
        }
    }
    else if (node->leaf)
    {
        return Actor_IsCrippled(this, node->leaf);
    }
    return result;
}
}   // namespace ns_CheckEquipSlotCrippled

// @f4 0x141168a70
namespace ns_CombatBehaviorMelee_lambda_c9021b2b_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x1c];
    unsigned int m28; // +0x28
    int8_t pad2c[0x24];
    void* m50; // +0x50
};

struct Object3
{
    Object4* m0; // +0x0
    Object5* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    uint32_t m30; // +0x30
    uint8_t pad34[0x2c];
    int m60; // +0x60
};

struct Object5
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object6
{
    int m0; // +0x0
};


Object6* TESObjectREFR_GetEquipIndex(void*, void*, void*);
void BSTArray_Add_CombatAttackData_BGSAttackData(void*, void*);

int CombatBehaviorMelee_lambda_c9021b2b_operator_call(Object3* apArg1, void* apArg2, Object* apArg3)
{
    int8_t tmp;
    void* tmp2;
    void* tmp3;
    if ((((unsigned int)apArg3->m0->m28 >> 1) & 1) == (apArg1->m0->m30 == 1))
    {
        if (apArg3->m0->m50)
        {
            int value = apArg1->m0->m60;
            auto t1 = apArg3->m0->m50;
            auto t2 = apArg1->m8->m8;
            Object6* result = (Object6*)(TESObjectREFR_GetEquipIndex(t2, &tmp, t1));
            if (result->m0 != value)
            {
                return 1;
            }
        }
        void* value4;
        value4 = apArg3->m0;
        if (apArg3->m0 != 0)
        {
            void* __restrict value3 = apArg3->m0;
            _InterlockedIncrement((long*)&apArg3->m0->m8);
            value4 = value3;
        }
        void* value5 = apArg1->m0;
        tmp2 = value4;
        BSTArray_Add_CombatAttackData_BGSAttackData(value5, &tmp2);
        if (((1 & (uint8_t)(apArg3->m0->m28 >> 3))) != 0)
        {
            void* value9 = apArg3->m0;
            if (apArg3->m0 != 0)
            {
                void* value8 = apArg3->m0;
                _InterlockedIncrement((long*)&apArg3->m0->m8);
                value9 = value8;
            }
            tmp3 = value9;
            BSTArray_Add_CombatAttackData_BGSAttackData(&apArg1->m0->m18, &tmp3);
        }
    }
    return 1;
}
}   // namespace ns_CombatBehaviorMelee_lambda_c9021b2b_operator_call

// @f4 0x141168b30
namespace ns_FindAttackAnimation {
// An object that holds a handle-like value at +0x18 (its earlier fields are not known here).
struct HandleOwner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* m_handle;  // 18

	bool FindAttackAnimation(void* const& a_handle) const;
};

// Whether the value held at +0x18 equals the one passed by reference.
bool HandleOwner::FindAttackAnimation(void* const& a_handle) const
{
	return m_handle == a_handle;
}
}   // namespace ns_FindAttackAnimation

// @f4 0x141168b50
namespace ns_CombatBehaviorMelee_lambda_5835962d_operator_call {
// Compares the 64-bit value at the given address with a candidate value.
bool CombatBehaviorMelee_lambda_5835962d_operator_call(const void* unused, const uint64_t* value, uint64_t candidate)
{
    return *value == candidate;
}
}   // namespace ns_CombatBehaviorMelee_lambda_5835962d_operator_call

// @f4 0x141168b60
namespace ns_CombatBehaviorMelee_lambda_5835962d_helper_func_cdecl {
struct UnkObject {
    uint64_t unk00;
};

// Compares the object's 64-bit value with a candidate.
bool CombatBehaviorMelee_lambda_5835962d_helper_func_cdecl(UnkObject* obj, uint64_t candidate)
{
    return obj->unk00 == candidate;
}
}   // namespace ns_CombatBehaviorMelee_lambda_5835962d_helper_func_cdecl

// @f4 0x141168b70
namespace ns_CombatBehaviorMelee_lambda_5835962d_operator_cast_bool_cdecl_CombatAttackData_BGSAttackData {
void CombatBehaviorMelee_lambda_5835962d_helper_func_cdecl();

// Returns the callback.
void (*CombatBehaviorMelee_lambda_5835962d_operator_cast_bool_cdecl_CombatAttackData_BGSAttackData())()
{
    return CombatBehaviorMelee_lambda_5835962d_helper_func_cdecl;
}
}   // namespace ns_CombatBehaviorMelee_lambda_5835962d_operator_cast_bool_cdecl_CombatAttackData_BGSAttackData

// @f4 0x141168b80
namespace ns_CombatBehaviorMelee_lambda_5f3b6869_operator_call {
struct CombatBehaviorMelee_lambda_5f3b6869_operator_call_Node
{
    uint8_t unk00[0x10];
    void*   key; // 0x10
};

// Reasoned: a predicate: whether the node has the key (the predicate object is not used).
struct CombatBehaviorMelee_lambda_5f3b6869_operator_call_Match
{
    bool CombatBehaviorMelee_lambda_5f3b6869_operator_call(CombatBehaviorMelee_lambda_5f3b6869_operator_call_Node* const* node, void* const* key) const;
};

bool CombatBehaviorMelee_lambda_5f3b6869_operator_call_Match::CombatBehaviorMelee_lambda_5f3b6869_operator_call(CombatBehaviorMelee_lambda_5f3b6869_operator_call_Node* const* node, void* const* key) const
{
    return (*node)->key == *key;
}
}   // namespace ns_CombatBehaviorMelee_lambda_5f3b6869_operator_call

// @f4 0x141168ba0
namespace ns_CombatBehaviorMelee_lambda_5f3b6869_helper_func_cdecl {
struct CombatBehaviorMelee_lambda_5f3b6869_helper_func_cdecl_Node
{
    uint8_t unk00[0x10];
    void*   key; // 0x10
};

// Reasoned: whether the node held here has the key.
struct CombatBehaviorMelee_lambda_5f3b6869_helper_func_cdecl_Ref
{
    CombatBehaviorMelee_lambda_5f3b6869_helper_func_cdecl_Node* node;
    bool CombatBehaviorMelee_lambda_5f3b6869_helper_func_cdecl(void* const* key) const;
};

bool CombatBehaviorMelee_lambda_5f3b6869_helper_func_cdecl_Ref::CombatBehaviorMelee_lambda_5f3b6869_helper_func_cdecl(void* const* key) const
{
    return node->key == *key;
}
}   // namespace ns_CombatBehaviorMelee_lambda_5f3b6869_helper_func_cdecl

// @f4 0x141168bc0
namespace ns_CombatBehaviorMelee_lambda_5f3b6869_operator_cast_bool_cdecl_CombatAttackData_BSFixedString {
// A global singleton instance.
extern char CombatBehaviorMelee_lambda_5f3b6869_helper_func_cdecl_address[];

// Returns the global instance at CombatBehaviorMelee_lambda_5f3b6869_helper_func_cdecl_address.
void* CombatBehaviorMelee_lambda_5f3b6869_operator_cast_bool_cdecl_CombatAttackData_BSFixedString()
{
    return CombatBehaviorMelee_lambda_5f3b6869_helper_func_cdecl_address;
}
}   // namespace ns_CombatBehaviorMelee_lambda_5f3b6869_operator_cast_bool_cdecl_CombatAttackData_BSFixedString

// @f4 0x141168bd0
namespace ns_CombatBehaviorMelee_lambda_6c9e92a3_ctor {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* CombatBehaviorMelee_lambda_6c9e92a3_ctor(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace ns_CombatBehaviorMelee_lambda_6c9e92a3_ctor

// @f4 0x141168bf0
namespace ns_CombatBehaviorMelee_lambda_6c9e92a3_operator_call {
// src: PC_PDB_2019 0x141168bf0

class Actor {
public:
    bool CanMeleeAttack() const;
};
class CombatGroup {
public:
    bool GetTargetKnown(Actor* apTarget) const;
};
class CombatController {
public:
    void SetTarget(Actor* apTarget);
};
class CombatDialogueManager {
public:
    bool StartDialogue(CombatController* controller, int a3, int a4, bool a5, float a6) const;
};
class AttackFlags {
public:
    uint8_t pad28[0x28];
    uint32_t uiFlags;
    bool QB2() const { return (uiFlags >> 2) & 1; }
    bool QB3() const { return (uiFlags >> 3) & 1; }
};
class CombatAttackData {
public:
    AttackFlags* pData;
};
class CombatBehaviorContextMelee {
public:
    const CombatAttackData* StartAttack(Actor& a, Actor& b);
};

extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
extern float real_bf800000;
extern float real_ff7fffff;
extern float fCombatChargeAttackInitialUpdateTime_uValue_str;
extern float AITimer_fTimer;

struct AttackerHolder {
    uint8_t pad8[8];
    Actor* attacker;
};
struct AttackHolder {
    uint8_t pad8[8];
    const CombatAttackData* attackData;
    float field10;
    float field14;
};
struct ControllerHolder {
    uint8_t pad68[0x68];
    CombatController* controller;
};
struct PoolEntry {
    uint64_t pad0;
    uint32_t id;
    uint32_t pad12;
};
struct Pool {
    uint64_t base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    union {
        PoolEntry* ptr;
        PoolEntry inlineBuf[1];
    };
};
struct BigObject {
    uint8_t pad128[0x128];
    Pool* pool;
    uint32_t index130;
    uint32_t pad134;
    uint8_t pad138[0x20];
    ControllerHolder* holder158;
};


extern __declspec(thread) BigObject* CombatBehaviorController_pCurrentThread;

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct Lambda_6c9e92a3ac8059111caa1eac5ddce15f {
    BSContainer::ForEachResult operator()(Actor* apTarget) const;
    AttackerHolder* field0;
    CombatGroup** field8;
    AttackHolder* field10;
};

BSContainer::ForEachResult Lambda_6c9e92a3ac8059111caa1eac5ddce15f::operator()(Actor* apTarget) const {
    bool result = false;
    Actor* pactor = field0->attacker;
    if (pactor->CanMeleeAttack()) {
        if ((*field8)->GetTargetKnown(apTarget)) {
            Actor* attacker = field0->attacker;
            Pool* pool = CombatBehaviorController_pCurrentThread->pool;
            PoolEntry* data = (pool->flags & 0x80000000) ? pool->inlineBuf : pool->ptr;
            uint32_t id = data[CombatBehaviorController_pCurrentThread->index130].id;
            CombatBehaviorContextMelee* ctx = reinterpret_cast<CombatBehaviorContextMelee*>(pool->base + id);
            field10->attackData = ctx->StartAttack(*attacker, *apTarget);
            if (field10->attackData != nullptr) {
                CombatBehaviorController_pCurrentThread->holder158->controller->SetTarget(apTarget);
                BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->StartDialogue(
                    CombatBehaviorController_pCurrentThread->holder158->controller,
                    3,
                    field10->attackData->pData->QB2() ? 26 : 25,
                    result,
                    real_bf800000);
                AttackHolder* pholder = field10;
                const float fdelay = pholder->attackData->pData->QB3() ? fCombatChargeAttackInitialUpdateTime_uValue_str : real_ff7fffff;
                const float fvalue = AITimer_fTimer;
                pholder->field14 = fdelay;
                pholder->field10 = fvalue;
            }
        }
    }
    return field10->attackData == nullptr ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_CombatBehaviorMelee_lambda_6c9e92a3_operator_call

// @f4 0x141168d90
namespace ns_CombatBehaviorMelee_lambda_53f9bf6d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorMelee_lambda_53f9bf6d_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorMelee_lambda_53f9bf6d_operator_call

// @f4 0x141168e10
namespace ns_CombatBehaviorMelee_lambda_c6b3653f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorMelee_lambda_c6b3653f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorMelee_lambda_c6b3653f_operator_call

// @f4 0x141168ea0
namespace ns_CombatBehaviorMelee_lambda_e1abca71_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorMelee_lambda_e1abca71_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatBehaviorMelee_lambda_e1abca71_operator_call

// @f4 0x141168ec0
namespace ns_CombatBehaviorMelee_lambda_e1abca71_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorMelee_lambda_e1abca71_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatBehaviorMelee_lambda_e1abca71_helper_func_cdecl

// @f4 0x141168f10
namespace ns_CombatBehaviorMelee_lambda_6f5396b8_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorMelee_lambda_6f5396b8_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorMelee_lambda_6f5396b8_operator_call

// @f4 0x141168f60
namespace ns_CombatBehaviorMelee_lambda_6f5396b8_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorMelee_lambda_6f5396b8_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorMelee_lambda_6f5396b8_helper_func_cdecl

// @f4 0x141169060
namespace ns_BSTArray_Add_CombatBehaviorContextMelee {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_CombatBehaviorContextMelee(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_Add_CombatBehaviorContextMelee

// @f4 0x1411690c0
namespace ns_BSTArray_Add_BSTTuple_CombatAttackData {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte entry: an object pointer and a float weight.
struct WeightedEntry {
    void* m_object;
    float m_weight;

    WeightedEntry(void* a_object, float a_weight) :
        m_object(a_object),
        m_weight(a_weight)
    {}
};

// A scrap array of such entries.
struct WeightedEntryArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_BSTTuple_CombatAttackData(void* a_object, float a_weight);
};

// Appends an entry built from a_object and a_weight (the array grows through the scrap allocator's functor) and
// returns its index; nothing is built when the array could not grow (index -1).
uint32_t WeightedEntryArray::BSTArray_Add_BSTTuple_CombatAttackData(void* a_object, float a_weight)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(WeightedEntry));
    if (index != 0xFFFFFFFF)
        new (&static_cast<WeightedEntry*>(data)[index]) WeightedEntry(a_object, a_weight);
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_CombatAttackData

// @f4 0x1411691d0
namespace ns_CombatBehaviorStaticBlackboardBase_AddMember_CombatBehaviorContextMelee {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(void*);
void CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextMelee(void*, void*, uint32_t);

void CombatBehaviorStaticBlackboardBase_AddMember_CombatBehaviorContextMelee(void* object)
{
    CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextMelee(BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(object), object, 112);
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_AddMember_CombatBehaviorContextMelee

// @f4 0x141169200
namespace ns_CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextMelee {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
	char pad14[0x4];
	unsigned int u18;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

struct Elem2_0
{
	Arg1* p0;
};

void CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextMelee(Object* apThis, Arg1* apArg1, unsigned int auiArg2)
{
	unsigned int v0 = apThis->u18 + (unsigned int)auiArg2;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	apArg1->u10 = (v0 + 3) & 0xfffffffc;
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, apThis->k0.capacity, 8);
	Elem2_0* v3;
	v3 = (Elem2_0*)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)((Elem2_0*)apThis->k0.data);
	Elem2_0* v2 = (Elem2_0*)&v1[(unsigned __int64)((unsigned int)r0)];
	if (v2)
	{
	v2->p0 = apArg1;
	}
	v3 = (Elem2_0*)v1;
	}
	apThis->u18 = apThis->u18 + ((((v0 + 3) & 0xfffffffc) - v0) + 8);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextMelee

// @f4 0x141169290
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAttack {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor_CombatBehaviorAttack(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorAttack(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x18));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor_CombatBehaviorAttack((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x14) = 0xff7fffffu;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAttack

// @f4 0x141169370
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextMelee_ATTACK_TYPE {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct Buffer {
    uint8_t* data;
    uint32_t pad8;
    uint32_t used;

    Ret CombatBehaviorStack_Allocate_CombatBehaviorContextMelee_ATTACK_TYPE(Callback* cb, uint32_t* arg);
};

Info* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(Buffer* b) throw();
void CombatBehaviorStack_CheckBuffer(Buffer* b, uint32_t size) throw();
void CombatBehaviorContextMelee_ctor_CombatInventoryItem(void* p, void* val, uint32_t type) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::CombatBehaviorStack_Allocate_CombatBehaviorContextMelee_ATTACK_TYPE(Callback* cb, uint32_t* arg)
{
    Info* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x70) + this->used;
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    uint32_t oldUsed = this->used;
    this->used = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->data + oldUsed;
    if (ptr) {
        ThreadData* td = CombatBehaviorController_pCurrentThread;
        Table* table = td->table;
        uint64_t idx64 = td->index;
        uint32_t idx = (uint32_t)idx64;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        CombatBehaviorContextMelee_ctor_CombatInventoryItem(ptr, *res, *arg);
    }
    return r;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextMelee_ATTACK_TYPE

// @f4 0x141169440
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorRetargetAttack {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor_CombatBehaviorAttack(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorRetargetAttack(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x18));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor_CombatBehaviorAttack((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x14) = 0xff7fffffu;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorRetargetAttack

// @f4 0x1411694b0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSpecialAttack {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorSpecialAttack(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSpecialAttack

// @f4 0x141169560
namespace ns_BSTArray_ConstructItems_CombatAttackData {
struct ReferencedObject {
    virtual ~ReferencedObject();
    virtual void deleteThis();
    long references;

    void release() {
        if (_InterlockedDecrement(&references) == 0)
            deleteThis();
    }
};

struct ObjectRef {
    ReferencedObject* object;
    ObjectRef(const ObjectRef& other);
    ~ObjectRef() {
        if (object)
            object->release();
    }
};

struct Point3 {
    float x, y, z;
    Point3(const Point3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern Point3 NiPoint3_ZERO;

struct SampleRecord {
    ReferencedObject* object;
    Point3 start, end;
    void* context;
    float startTime, endTime;
    SampleRecord(ReferencedObject* source)
        : object(source), start(NiPoint3_ZERO), end(NiPoint3_ZERO), context(0),
          startTime(-FLT_MAX), endTime(-FLT_MAX) {}
};

struct SampleArray {
    SampleRecord* records;
};

void BSTArray_ConstructItems_CombatAttackData(SampleArray* array, unsigned first, unsigned count, ObjectRef source) {
    SampleRecord* record = array->records + first;
    for (unsigned i = 0; i < count; ++i, ++record)
        new (record) SampleRecord(source.object);
}
}   // namespace ns_BSTArray_ConstructItems_CombatAttackData

// @f4 0x141169820
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextMelee_ATTACK_TYPE {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char CombatBehaviorTreeCreateContextNode2_vftable[];
void CombatBehaviorTreeNode_ctor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, size_t, int, bool);

void* CombatBehaviorTree_CreateContext_CombatBehaviorContextMelee_ATTACK_TYPE(void* apArg1, void* apArg2, int apArg3)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* rbx = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (rbx)
    {
        CombatBehaviorTreeNode_ctor(rbx);
        *(void**)rbx = (void*)CombatBehaviorTreeCreateContextNode2_vftable;
        *(void**)((char*)rbx + 0x28) = *(void**)apArg1;
        *(int*)((char*)rbx + 0x30) = *(int*)apArg2;
        return rbx;
    }
    return rbx;
}
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextMelee_ATTACK_TYPE

// @f4 0x1411698b0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAttack {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAttack>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAttack

// @f4 0x141169920
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorRetargetAttack {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorRetargetAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorRetargetAttack

// @f4 0x141169990
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSpecialAttack {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorSpecialAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSpecialAttack

// @f4 0x141169a00
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAttack {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void CombatBehaviorAttack_scalar_deleting_dtor(uint8_t* data, uint8_t flag);

void CombatBehaviorStack_Deallocate_CombatBehaviorAttack(Object* object)
{
    CombatBehaviorAttack_scalar_deleting_dtor(object->data + (object->count - 0x18), 0);
    object->count += -0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAttack

// @f4 0x141169a30
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextMelee {
extern "C" void* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(void* self);
extern "C" void CombatBehaviorContextMelee_dtor(void* ptr);

extern "C" void CombatBehaviorStack_Deallocate_CombatBehaviorContextMelee(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(self);
    uint32_t size = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(info) + 0x18);
    uint32_t aligned = (size + 3) & 0xFFFFFFFC;
    uint32_t total = aligned + 0x70;
    uint32_t offset = *reinterpret_cast<uint32_t*>(p + 0xC) - total;
    CombatBehaviorContextMelee_dtor(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(p)) + offset);
    *reinterpret_cast<uint32_t*>(p + 0xC) -= (total + 3) & 0xFFFFFFFC;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextMelee

// @f4 0x141169a70
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorRetargetAttack {
// Byte-addressed stack of 0x18-byte records.
struct RecordStack
{
    char* data;
    uint32_t capacity;
    uint32_t used;

    void CombatBehaviorStack_Deallocate_CombatBehaviorRetargetAttack();
};

void CombatBehaviorRetargetAttack_scalar_deleting_dtor(void* record, int flags);

// Destroys the top record and pops it off the stack.
void RecordStack::CombatBehaviorStack_Deallocate_CombatBehaviorRetargetAttack()
{
    CombatBehaviorRetargetAttack_scalar_deleting_dtor(data + (used - 0x18), 0);
    used -= 0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorRetargetAttack

// @f4 0x141169ab0
namespace ns_Find_InteractionUtils_InteractionCombatData {
struct Entry
{
    uint8_t unknown000[0x28];
};

struct Object
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t Find_InteractionUtils_InteractionCombatData(Object* object, void* source, uint32_t start, bool (*predicate)(Entry*, void*))
{
    uint32_t count = object->count;
    uint32_t result = -1;
    if (start < count)
    {
        for (uint32_t index = start; index < count && result == -1; ++index)
        {
            Entry* entries = object->entries;
            if (predicate(&entries[index], source))
                result = index;
        }
    }
    return result;
}
}   // namespace ns_Find_InteractionUtils_InteractionCombatData

// @f4 0x141169b20
namespace ns_Find_BGSAttackData {
struct Item
{
    uint64_t value;
    uint8_t unknown008[0x28];
};

struct Object
{
    Item* items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_BGSAttackData(Object* object, uint64_t* key, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->items[startIndex].value == *key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace ns_Find_BGSAttackData

// @f4 0x141169b70
namespace ns_Find_lambda_5f3b6869 {
// src: PDB 1.10.155 (NiRefObject base: vtable pointer, refcount; Event at 0x10)
struct BGSAttackData {
    void* __vftable;
    uint32_t m_uiRefCount;
    BSFixedString Event;
};

// src: PDB 1.10.155
struct AITimer {
    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155
struct CombatAttackData {
    BGSAttackData* pAttackData;
    NiPoint3 AttackVector;
    NiPoint3 AttackTranslation;
    float fAttackDistance;
    float fAttackTime;
    AITimer RecoveryTimer;
};

// src: PDB 1.10.155
struct CombatAttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<CombatAttackData, lambda, BSTArrayHeapAllocator, BSFixedString>: returns the index of
// the first attack whose event name matches the given string, starting at aiStartIndex.
// src: PDB 1.10.155
uint32_t Find_lambda_5f3b6869(const CombatAttackDataArray* arArray, const BSFixedString* arValue,
                       uint32_t aiStartIndex, const void*)
{
    uint32_t iSize = arArray->size;
    uint32_t result = -1;
    unsigned int i = aiStartIndex;

    while (i < iSize) {
        if (result != -1)
            break;

        const CombatAttackData* pItem =
            (const CombatAttackData*)((const char*)arArray->data + sizeof(CombatAttackData) * i);
        if (pItem->pAttackData->Event.pData == arValue->pData)
            result = i;

        ++i;
    }
    return result;
}
}   // namespace ns_Find_lambda_5f3b6869

// @f4 0x141169bc0
namespace ns_Find_lambda_81da6fc1 {
struct BSStringPoolEntry;

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    BSStringPoolEntry* pData;
};

class BGSAttackData
{
public:
    char pad00[0x10];
    BSFixedString strEventName;     // 0x10
};

class CombatAttackData
{
public:
    BGSAttackData* pAttackData;     // 0x00
    char pad08[0x28];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }
};

// The lambda passed in by CombatBehaviorMelee: matches an attack by its event name.
struct AttackEventMatch
{
    bool operator()(const CombatAttackData& arData, const BSFixedString& arValue) const
    {
        return arData.pAttackData->strEventName == arValue;
    }
};

// src: PC_PDB_2019 0x141169bc0 (Find<CombatAttackData,<lambda>,BSTArrayHeapAllocator,BSFixedString>)
uint32_t Find_lambda_81da6fc1(const BSTArray<CombatAttackData, BSTArrayHeapAllocator>& arArray, const BSFixedString& arValue,
    uint32_t aiStartIndex, const AttackEventMatch& arFunctor)
{
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.GetSize() && uiIndex == (uint32_t)-1; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            uiIndex = i;
    }
    return uiIndex;
}
}   // namespace ns_Find_lambda_81da6fc1

// @f4 0x141169c10
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_c6af1097 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_82cba00a_lambda_e3f12d5f(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_c6af1097(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_82cba00a_lambda_e3f12d5f(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_c6af1097

// @f4 0x141169cb0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_82cba00a_lambda_e3f12d5f {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_82cba00a_lambda_e3f12d5f(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_82cba00a_lambda_e3f12d5f(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_82cba00a_lambda_e3f12d5f

// @f4 0x141169d80
namespace ns_BSTScatterTableBase_ForEachImpl_BGSAttackData {
int CombatBehaviorMelee_lambda_c9021b2b_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_BGSAttackData(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = CombatBehaviorMelee_lambda_c9021b2b_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSAttackData

// @f4 0x141169e30
namespace ns_CombatGroup_ForEachTargetT_lambda_6c9e92a3 {
// A reference-counted object whose second virtual slot runs when the count
// lands on a multiple of 0x400.  Layout: vtable at +0, count at +8.
// src: reasoned from the interlocked decrement and the virtual call
struct CountedLock {
    virtual void firstSlot() {}
    virtual void onCountReached() {}
    long count;                 // +8
};

// The object returned by the lookup carries the lock at offset 0x20.
struct FoundObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CountedLock lock;           // +0x20
};

// One 0xd0-byte record in the owner's array.
struct Record {
    uint32_t key;               // +0
    uint32_t unk04;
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
};

struct OwnerArray {
    void* unk00;                // +0
    Record* data;               // +8
    uint32_t unk10;             // +0x10
    uint32_t unk14;             // +0x14
    uint32_t size;              // +0x18
};

// Scratch result of one lookup: the raw out-pointer and the typed object.
struct LookupResult {
    void* ptr;
    FoundObject* found;
};

extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* key, void** out);
extern "C" uint32_t CombatBehaviorMelee_lambda_6c9e92a3_operator_call(void* context, FoundObject* found);

uint32_t CombatGroup_ForEachTargetT_lambda_6c9e92a3(OwnerArray* owner, void* context, void* skip)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < owner->size; ++i)
    {
        if (result != 1)
            break;

        uint32_t key = owner->data[i].key;
        LookupResult r;
        r.ptr = nullptr;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&key, &r.ptr);
        FoundObject* found = (FoundObject*)r.ptr;
        r.found = found;
        if (found)
        {
            if ((void*)found != skip)
                result = CombatBehaviorMelee_lambda_6c9e92a3_operator_call(context, found);

            CountedLock* lock = &found->lock;
            if ((_InterlockedDecrement(&lock->count) & 0x3ff) == 0)
                lock->onCountReached();
        }
    }
    return result;
}
}   // namespace ns_CombatGroup_ForEachTargetT_lambda_6c9e92a3

// @f4 0x141169fa0
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMelee {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMelee()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMelee

// @f4 0x141169fc0
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextMelee {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextMelee()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextMelee

// @f4 0x14116a020
namespace ns_CombatObjectT_Load_CombatMeleeAimController {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* apThis);

void CombatObjectT_Load_CombatMeleeAimController(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace ns_CombatObjectT_Load_CombatMeleeAimController

// @f4 0x14116a0b0
namespace ns_AutoRegisterCombatObject_CombatMeleeDebugData_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatMeleeDebugData;
extern char AutoRegisterCombatObject_CombatMeleeDebugData_vftable;
extern unsigned int CombatMeleeDebugData_GetClassType_uiclassType;
extern unsigned int CombatMeleeDebugData_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMeleeDebugData_ctor(Registrant* object)
{
    if ((CombatMeleeDebugData_GetClassType_local_static_guard & 1) == 0) {
        CombatMeleeDebugData_GetClassType_local_static_guard |= 1;
        CombatMeleeDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMeleeDebugData");
    }
    unsigned int handle;
    unsigned int id = CombatMeleeDebugData_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMeleeDebugData;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMeleeDebugData_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMeleeDebugData_ctor

// @f4 0x14116a1a0
namespace ns_AutoRegisterCreator_ctor_CombatMeleeDebugData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMeleeDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMeleeDebugData

// @f4 0x14116a1f0
namespace ns_AutoRegisterFactory_ctor_CombatMeleeDebugData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMeleeDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMeleeDebugData

// @f4 0x14116a240
namespace ns_BSScrapArray_BSTTuple_CombatAttackData_float_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<CombatAttackData*,float>>: a BSTArray<BSTTuple<CombatAttackData*,float>, BSScrapArrayAllocator>.
class BSTTupleCombatAttackDataFloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleCombatAttackDataFloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleCombatAttackDataFloatScrapArray* BSTTupleCombatAttackDataFloatScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<CombatAttackData*,float>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_CombatAttackData_float_ctor

// @f4 0x14116a2b0
namespace ns_BSTArray_BSTTuple_CombatAttackData_float_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<CombatAttackData*,float>, BSScrapArrayAllocator>
class BSTTupleCombatAttackDataFloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleCombatAttackDataFloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleCombatAttackDataFloatScrapBSTArray* BSTTupleCombatAttackDataFloatScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<CombatAttackData*,float>) */);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_CombatAttackData_float_BSScrapArrayAllocator_ctor

// @f4 0x14116a320
namespace ns_BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_ctor

// @f4 0x14116a340
namespace ns_BSTArray_CombatAttackData_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatAttackData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatAttackData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_CombatAttackData_BSTArrayHeapAllocator_ctor

// @f4 0x14116a3a0
namespace ns_CombatBehaviorContext_CombatBehaviorContextMelee_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextMelee(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextMelee_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextMelee(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMelee_ctor

// @f4 0x14116a3c0
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorAttack {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatMotionStateChangeEvent_uiEventID;

void CombatPtr_ctor_CombatBehaviorThread(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorAttack();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor_CombatBehaviorAttack(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request request;
    CombatPtr_ctor_CombatBehaviorThread(&request, context, object ? object - 1 : 0);
    request.callback = CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorAttack;
    CombatEventSource_Register(context->manager->target, CombatEventT_CombatMotionStateChangeEvent_uiEventID, &request);
    return object;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorAttack

// @f4 0x14116a440
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextMelee {
void CombatStaticBlackboard_ctor_CombatBehaviorContextMelee(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextMelee(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextMelee(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextMelee

// @f4 0x14116a460
namespace ns_CombatBehaviorTreeCreateContextNode2_ctor_CombatBehaviorMelee {
// The vftable of the melee context-node specialization (src: RTTI).
extern "C" char CombatBehaviorTreeCreateContextNode2_vftable[];

// Base constructor of CombatBehaviorTreeNode (src: RTTI); it ignores the two context arguments.
void CombatBehaviorTreeNode_ctor(void* self, void* source, void* context);

// CombatBehaviorTreeCreateContextNode2<...> layout (src: RTTI).
struct ContextNode {
    void* vtable;                    // +0x00
    unsigned char inherited[0x20];   // +0x08
    uint64_t sourceValue;            // +0x28
    uint32_t contextValue;           // +0x30
};

// Constructor of the melee context-node: install its vftable and copy the two context fields.
ContextNode* CombatBehaviorTreeCreateContextNode2_ctor_CombatBehaviorMelee(ContextNode* self, void* source, void* context) {
    CombatBehaviorTreeNode_ctor(self, source, context);
    self->vtable = CombatBehaviorTreeCreateContextNode2_vftable;
    self->sourceValue = *(uint64_t*)source;
    self->contextValue = *(uint32_t*)context;
    return self;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode2_ctor_CombatBehaviorMelee

// @f4 0x14116a4b0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_ctor

// @f4 0x14116a4e0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttack_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorAttack_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorAttack_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorAttack_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttack_ctor

// @f4 0x14116a510
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorRetargetAttack_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorRetargetAttack_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorRetargetAttack_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorRetargetAttack_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorRetargetAttack_ctor

// @f4 0x14116a540
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSpecialAttack_ctor {
// Constructor of CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>: runs the base constructor, installs the
// derived vtable in the object and returns the object.

extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeNodeObject_CombatBehaviorSpecialAttack_vftable;

void* CombatBehaviorTreeNodeObject_CombatBehaviorSpecialAttack_ctor(void* self)
{
    CombatBehaviorTreeNode_ctor(self);
    *static_cast<void**>(self) = &CombatBehaviorTreeNodeObject_CombatBehaviorSpecialAttack_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSpecialAttack_ctor

// @f4 0x14116a570
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_ctor

// @f4 0x14116a5a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_ctor

// @f4 0x14116a5d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_ctor

// @f4 0x14116a600
namespace ns_CombatBlackboardMember_CombatStaticBlackboardMemberBase_AITimer_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int uiValue;
};
extern void* CombatBlackboardMember_CombatStaticBlackboardMemberBase_AITimer_vftable[];
void CombatBlackboardMemberBase_ctor(Object* apThis);

Object* CombatBlackboardMember_CombatStaticBlackboardMemberBase_AITimer_ctor(Object* apThis)
{
	CombatBlackboardMemberBase_ctor(apThis);
	apThis->pVtable = CombatBlackboardMember_CombatStaticBlackboardMemberBase_AITimer_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_CombatBlackboardMember_CombatStaticBlackboardMemberBase_AITimer_ctor

// @f4 0x14116a630
namespace ns_CombatDelegate_void_cdecl_CombatMotionStateChangeEvent_ctor {
extern "C" {
    void CombatPtr_ctor_CombatBehaviorThread(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* CombatDelegate_void_cdecl_CombatMotionStateChangeEvent_ctor(TargetObject* self, void* unk_arg1, void* unk_arg2, void* unk_arg3) {
    void* arg_r9 = unk_arg3;

    CombatPtr_ctor_CombatBehaviorThread(self);

    self->unk_field_2 = arg_r9;

    return self;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatMotionStateChangeEvent_ctor

// @f4 0x14116a660
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextMelee {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x70 is described by a layout.
struct LayoutData40 {
    char unk00[0x70];
    char block[1];  // 70
};

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData40* CombatStaticBlackboard_ctor_CombatBehaviorContextMelee(LayoutData40* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextMelee

// @f4 0x14116a6e0
namespace ns_CombatStaticBlackboardMember_ctor_CombatBehaviorContextMelee {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
};

extern void* CombatStaticBlackboardMember_vftable_CombatBehaviorContextMelee[];
void CombatBlackboardMemberBase_ctor();
unsigned __int64 BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();
void CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextMelee(unsigned __int64, Object*, unsigned int);

Object* CombatStaticBlackboardMember_ctor_CombatBehaviorContextMelee(Object* apThis)
{
	CombatBlackboardMemberBase_ctor();
	apThis->pVtable = CombatStaticBlackboardMember_vftable_CombatBehaviorContextMelee;
	apThis->u10 = 0;
	unsigned __int64 r1 = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();
	CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextMelee(r1, apThis, 0x70);
	return apThis;
}
}   // namespace ns_CombatStaticBlackboardMember_ctor_CombatBehaviorContextMelee

// @f4 0x14116a730
namespace ns_CombatMeleeDebugData_AttackData_ctor {
void BSFixedString_ctor(void* apThis);

void* CombatMeleeDebugData_AttackData_ctor(void* apThis)
{
	BSFixedString_ctor(apThis);
	return apThis;
}
}   // namespace ns_CombatMeleeDebugData_AttackData_ctor

// @f4 0x14116a750
namespace ns_CombatBehaviorRetargetAttack_ctor {
// src: reasoned layout from this function: the initialized object (a part at +1, a pointer at +8, two floats)
struct LowestFloatsObject {
    uint8_t unk00;
    uint8_t part[7];   // 01
    void* unk08;       // 08
    float first;       // 10
    float second;      // 14
};

void CombatBehaviorEventSink_ctor_CombatBehaviorAttack(void* part);   // initializes the +1 part

// src: the function's name is not known. Initializes the object: the +1 part, a null pointer and two floats at
// -FLT_MAX. Returns it.
LowestFloatsObject* CombatBehaviorRetargetAttack_ctor(LowestFloatsObject* object)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorAttack(object->part);
    object->unk08 = 0;
    object->first = -3.402823466e+38f;
    object->second = -3.402823466e+38f;
    return object;
}
}   // namespace ns_CombatBehaviorRetargetAttack_ctor

// @f4 0x14116a780
namespace ns_CombatBehaviorTreeMelee_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMelee {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMelee (src: RTTI)
extern const void* const CombatBehaviorTreeMelee_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Melee": constructor of CombatBehaviorTreeMelee
CombatBehaviorTreeMelee* ConstructCombatBehaviorTreeMelee(CombatBehaviorTreeMelee* tree)
{
    CombatBehaviorTree_ctor(tree, "Melee");
    tree->vtable = CombatBehaviorTreeMelee_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeMelee_ctor

// @f4 0x14116a7b0
namespace ns_CombatMeleeDebugData_ctor {
// src: RTTI (CombatMeleeDebugData : NiRefObject). Constructor: the NiRefObject part counts the new object, then the
// melee debug data clears its counter (+0x34) and constructs its empty array (+0x38: allocator BSTArrayHeapAllocator_ctor, base
// BSTArrayBase_ctor).

extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject live object count

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase::BSTArrayBase

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;   // 08
};

struct EntryArray
{
    EntryArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Counter
{
    Counter() : value(0) {}

    uint32_t value;
};

// src: RTTI (CombatMeleeDebugData)
class CombatMeleeDebugData : public NiRefObject
{
public:
    CombatMeleeDebugData();
    virtual ~CombatMeleeDebugData();

    char unk10[0x34 - 0x10];
    Counter count;       // 34
    EntryArray entries;  // 38
};

CombatMeleeDebugData::CombatMeleeDebugData()
{
}
}   // namespace ns_CombatMeleeDebugData_ctor

// @f4 0x14116a800
namespace ns_CombatStaticBlackboardMemberBase_ctor {
// The constructor of CombatStaticBlackboardMemberBase: builds the base part, sets its own vtable and clears the 32-bit value at +0x10.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141001360, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { CombatBlackboardMemberBase_ctor(); }
    virtual ~Base();

    void CombatBlackboardMemberBase_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
};

// src: RTTI
class CombatStaticBlackboardMemberBase : public Base {
public:
    CombatStaticBlackboardMemberBase();
    virtual ~CombatStaticBlackboardMemberBase();

    uint32_t value;  // 10
};

CombatStaticBlackboardMemberBase::CombatStaticBlackboardMemberBase() : value(0)
{
}
}   // namespace ns_CombatStaticBlackboardMemberBase_ctor

// @f4 0x14116a860
namespace ns_BSScrapArray_BSTTuple_CombatAttackData_float_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_CombatAttackData_float_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_CombatAttackData_float_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_CombatAttackData_float_dtor

// @f4 0x14116a890
namespace ns_BSTArray_BSTTuple_CombatAttackData_float_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_CombatAttackData_float_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_CombatAttackData_float_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_CombatAttackData_float_BSScrapArrayAllocator_dtor

// @f4 0x14116a8c0
namespace ns_BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_dtor {
struct FixedString
{
    const char* value;
};

struct NamedEntry
{
    FixedString name;
    uint8_t entryData[0x30];
};

struct NamedEntryArray
{
    NamedEntry* entries;
    uint32_t capacity;
    uint32_t allocator;
    uint32_t size;
};

void BSFixedString_dtor(FixedString* name);
void BSTArrayHeapAllocator_Deallocate(NamedEntryArray* array);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(NamedEntryArray* array);

void BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_dtor(NamedEntryArray* array)
{
    NamedEntry* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->size;
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSFixedString_dtor(&entry->name);
                ++entry;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_dtor

// @f4 0x14116a930
namespace ns_BSTArray_CombatAttackData_BSTArrayHeapAllocator_dtor {
struct CombatAttackData;  // CombatAttackData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatAttackData, BSTArrayHeapAllocator>
struct CombatAttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatAttackData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatAttackDataArray::BSTArray_CombatAttackData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatAttackData_BSTArrayHeapAllocator_dtor

// @f4 0x14116a9a0
namespace ns_CombatBehaviorContext_CombatBehaviorContextMelee_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(void* object);

void CombatBehaviorContext_CombatBehaviorContextMelee_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMelee_dtor

// @f4 0x14116aa00
namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorAttack {
struct CombatState
{
    char pad00[0x68];
    void* dispatcher;               // 0x68
};

struct BehaviorContext
{
    char pad000[0x158];
    CombatState* state;   // 0x158
};

extern __declspec(thread) BehaviorContext* CombatBehaviorController_pCurrentThread;
extern uint32_t CombatEventT_CombatMotionStateChangeEvent_uiEventID;      // the event id

// The waiter's tag byte and its event sink (the sink sits at +1, so converting back subtracts 1).
struct WaiterTag
{
    char tag;
};

class EventSink
{
public:
    char sinkData;
};

class EventWaiter : public WaiterTag, public EventSink
{
};

// A two-pointer handle (non-trivial, so it is returned through a hidden pointer).
class EventHandle
{
public:
    EventHandle(const EventHandle& other) : data(other.data), extra(other.extra) {}

    void* data;
    void* extra;
};

EventHandle CombatPtr_ctor_CombatBehaviorThread(BehaviorContext* context, EventWaiter* waiter);
void CombatEventSource_Unregister(void* dispatcher, uint32_t eventID, const EventHandle& handle);

// Registers the sink's waiter for the event with the thread's combat dispatcher.
void CombatBehaviorEventSink_dtor_CombatBehaviorAttack(EventSink* sink)
{
    BehaviorContext* context = CombatBehaviorController_pCurrentThread;
    EventWaiter* waiter = static_cast<EventWaiter*>(sink);
    void* dispatcher = context->state->dispatcher;
    CombatEventSource_Unregister(dispatcher, CombatEventT_CombatMotionStateChangeEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(context, waiter));
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorAttack

// @f4 0x14116aa60
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextMelee {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextMelee(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextMelee

// @f4 0x14116ab50
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextMelee {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorContextMelee(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextMelee

// @f4 0x14116abf0
namespace ns_CombatBehaviorAttack_dtor {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatMotionStateChangeEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorAttack_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatMotionStateChangeEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorAttack_dtor

// @f4 0x14116ac50
namespace ns_CombatBehaviorRetargetAttack_dtor {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatMotionStateChangeEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorRetargetAttack_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatMotionStateChangeEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorRetargetAttack_dtor

// @f4 0x14116acc0
namespace ns_CombatMeleeDebugData_dtor {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct AttackData {
    BSFixedString name;
    uint64_t other[6];
};

class AttackDataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            if (size) {
                size_t count = size;
                AttackData* e = static_cast<AttackData*>(data);
                for (size_t i = 0; i < count; ++i) {
                    e[i].~AttackData();
                }
            }
            Deallocate();
            size = 0;
        }
    }
};

struct Holder {
    uint8_t base[0x38];
    AttackDataArray entries;
};

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void CombatObjectBase_dtor(void*);

void CombatMeleeDebugData_dtor(Holder* self)
{
    self->entries.Clear();
    BSTArrayBase_dtor(&self->entries.size);
    BSTArrayHeapAllocator_dtor(&self->entries);
    CombatObjectBase_dtor(self);
}
}   // namespace ns_CombatMeleeDebugData_dtor

// @f4 0x14116ad50
namespace ns_NiPointer_CombatMeleeAimController_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_CombatMeleeAimController_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_CombatMeleeAimController_operator_assign

// @f4 0x14116ae90
namespace ns_AutoRegisterCombatObject_CombatMeleeDebugData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMeleeDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMeleeDebugData@@@@)
template <>
class AutoRegisterCombatObject<CombatMeleeDebugData> : public AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMeleeDebugData>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMeleeDebugData>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMeleeDebugData>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMeleeDebugData_scalar_deleting_dtor

// @f4 0x14116aee0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMeleeDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMeleeDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMeleeDebugData

// @f4 0x14116af30
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMeleeDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMeleeDebugData

// @f4 0x14116af80
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMeleeDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMeleeDebugData

// @f4 0x14116afd0
namespace ns_CombatBehaviorTreeCreateContextNode2_scalar_deleting_dtor_CombatBehaviorMelee {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode2_scalar_deleting_dtor_CombatBehaviorMelee(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode2_scalar_deleting_dtor_CombatBehaviorMelee

// @f4 0x14116b030
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextMelee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextMelee;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextMelee@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextMelee

// @f4 0x14116b090
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttack_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttack_scalar_deleting_dtor

// @f4 0x14116b0f0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorRetargetAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorRetargetAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorRetargetAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorRetargetAttack

// @f4 0x14116b150
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorSpecialAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSpecialAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorSpecialAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorSpecialAttack

// @f4 0x14116b1b0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAttack

// @f4 0x14116b210
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorRetargetAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorRetargetAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorRetargetAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorRetargetAttack

// @f4 0x14116b270
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSpecialAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSpecialAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSpecialAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSpecialAttack

// @f4 0x14116b2d0
namespace ns_CombatBlackboardMember_scalar_deleting_dtor_CombatStaticBlackboardMemberBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class AITimer;

class CombatStaticBlackboardMemberBase;

template <class T0, class T1> class CombatBlackboardMember;

void CombatBlackboardMemberBase_dtor(CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>* object);  // CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>'s destructor

// src: RTTI (slot 0 of CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>'s vtable, .?AV?$CombatBlackboardMember@VCombatStaticBlackboardMemberBase@@VAITimer@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBlackboardMember_scalar_deleting_dtor_CombatStaticBlackboardMemberBase

// @f4 0x14116b330
namespace ns_CombatStaticBlackboardMember_scalar_deleting_dtor_CombatBehaviorContextMelee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class AITimer;

class CombatBehaviorContextBase;

class CombatBehaviorContextMelee;

template <class T0, class T1> class CombatBehaviorStaticBlackboardBase;

template <class T0, class T1> class CombatStaticBlackboardMember;

void CombatBlackboardMemberBase_dtor(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>* object);  // CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>'s destructor

// src: RTTI (slot 0 of CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>'s vtable, .?AV?$CombatStaticBlackboardMember@V?$CombatBehaviorStaticBlackboardBase@VCombatBehaviorContextMelee@@VCombatBehaviorContextBase@@@@VAITimer@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboardMember_scalar_deleting_dtor_CombatBehaviorContextMelee

// @f4 0x14116b390
namespace ns_CombatMeleeDebugData_AttackData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* CombatMeleeDebugData_AttackData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatMeleeDebugData_AttackData_scalar_deleting_dtor

// @f4 0x14116b3f0
namespace ns_CombatAttackData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatAttackData_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatAttackData_scalar_deleting_dtor

// @f4 0x14116b440
namespace ns_CombatBehaviorAttack_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned int CombatEventT_CombatMotionStateChangeEvent_uiEventID;

class MemoryManager
{
public:
    friend class CombatBehaviorAttack;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct AttackListener;

class CombatPtr
{
public:
    void* thread;
    void* behavior;
};

class CombatEventSource
{
protected:
    friend struct AttackListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatEventState
{
    unsigned char state[0x68];
    CombatEventSource* source;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatEventState* events;
};

struct AttackContext {};
struct AttackListener
{
    ~AttackListener();
};

class CombatBehaviorAttack : public AttackContext, public AttackListener
{
public:
    void* CombatBehaviorAttack_scalar_deleting_dtor(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
const CombatPtr& CombatPtr_ctor_CombatBehaviorThread(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorAttack* behavior);

inline AttackListener::~AttackListener()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorAttack* behavior = static_cast<CombatBehaviorAttack*>(this);
    CombatEventSource* source = thread->events->source;
    CombatPtr listener;
    const CombatPtr& listenerPtr = CombatPtr_ctor_CombatBehaviorThread(&listener, thread, behavior);
    source->Unregister(CombatEventT_CombatMotionStateChangeEvent_uiEventID, listenerPtr);
}

// src: PC_PDB_2019 0x14116b440 (scalar deleting destructor)
void* CombatBehaviorAttack::CombatBehaviorAttack_scalar_deleting_dtor(unsigned int flags)
{
    this->~CombatBehaviorAttack();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_CombatBehaviorAttack_scalar_deleting_dtor

// @f4 0x14116b4f0
namespace ns_CombatBehaviorContextMelee_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextMelee_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextMelee_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextMelee_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorContextMelee_scalar_deleting_dtor

// @f4 0x14116b550
namespace ns_CombatBehaviorRetargetAttack_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned int CombatEventT_CombatMotionStateChangeEvent_uiEventID;

class MemoryManager
{
public:
    friend class CombatBehaviorRetargetAttack;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct RetargetAttackListener;

class CombatPtr
{
public:
    void* thread;
    void* behavior;
};

class CombatEventSource
{
protected:
    friend struct RetargetAttackListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatEventState
{
    unsigned char state[0x68];
    CombatEventSource* source;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatEventState* events;
};

struct RetargetAttackContext {};
struct RetargetAttackListener
{
    ~RetargetAttackListener();
};

class CombatBehaviorRetargetAttack : public RetargetAttackContext, public RetargetAttackListener
{
public:
    void* CombatBehaviorRetargetAttack_scalar_deleting_dtor(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
const CombatPtr& CombatPtr_ctor_CombatBehaviorThread(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorRetargetAttack* behavior);

inline RetargetAttackListener::~RetargetAttackListener()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorRetargetAttack* behavior = static_cast<CombatBehaviorRetargetAttack*>(this);
    CombatEventSource* source = thread->events->source;
    CombatPtr listener;
    const CombatPtr& listenerPtr = CombatPtr_ctor_CombatBehaviorThread(&listener, thread, behavior);
    source->Unregister(CombatEventT_CombatMotionStateChangeEvent_uiEventID, listenerPtr);
}

// src: PC_PDB_2019 0x14116b550 (scalar deleting destructor)
void* CombatBehaviorRetargetAttack::CombatBehaviorRetargetAttack_scalar_deleting_dtor(unsigned int flags)
{
    this->~CombatBehaviorRetargetAttack();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_CombatBehaviorRetargetAttack_scalar_deleting_dtor

// @f4 0x14116b600
namespace ns_CombatMeleeDebugData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

void CombatMeleeDebugData_dtor(CombatMeleeDebugData* object);  // CombatMeleeDebugData's destructor

// src: RTTI (slot 0 of CombatMeleeDebugData's vtable, .?AVCombatMeleeDebugData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMeleeDebugData* object, unsigned int flags)
{
    CombatMeleeDebugData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMeleeDebugData_scalar_deleting_dtor

// @f4 0x14116b660
namespace ns_CombatStaticBlackboardMemberBase_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatStaticBlackboardMemberBase;

void CombatBlackboardMemberBase_dtor(CombatStaticBlackboardMemberBase* object);  // CombatStaticBlackboardMemberBase's destructor

// src: RTTI (slot 0 of CombatStaticBlackboardMemberBase's vtable, .?AVCombatStaticBlackboardMemberBase@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatStaticBlackboardMemberBase* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboardMemberBase_scalar_deleting_dtor

// @f4 0x14116b6c0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_Abort {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextMelee_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_Abort(BehaviorThread* thread)
{
    CombatBehaviorContext_CombatBehaviorContextMelee_Abort(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_Abort

// @f4 0x14116b6d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_Abort

// @f4 0x14116b700
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorRetargetAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_Abort

// @f4 0x14116b730
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSpecialAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_Abort

// @f4 0x14116b760
namespace ns_NiPointer_CombatMeleeAimController_Acquire {
extern "C" long _InterlockedIncrement(long* addend);

struct Counted
{
    uint8_t unknown000[8];
    long unknown008;
};

Counted* NiPointer_CombatMeleeAimController_Acquire(void* context, Counted* object)
{
    if (object != NULL)
        _InterlockedIncrement(&object->unknown008);
    return object;
}
}   // namespace ns_NiPointer_CombatMeleeAimController_Acquire

// @f4 0x14116b770
namespace ns_BSTArray_AddUninitialized_CombatStaticBlackboardMemberBase {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_CombatStaticBlackboardMemberBase(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_AddUninitialized_CombatStaticBlackboardMemberBase

// @f4 0x14116b7b0
namespace ns_BSTArray_AddUninitialized_CombatAttackData {
struct BSTTupleCombatAttackDataFloat;  // BSTTuple<CombatAttackData*,float>
class ScrapHeap;

// BSTArray<BSTTuple<CombatAttackData*,float>, BSScrapArrayAllocator>
struct BSTTupleCombatAttackDataFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleCombatAttackDataFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<CombatAttackData*,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatAttackData

// @f4 0x14116b7f0
namespace ns_BSTArray_CombatAttackData_BSTArrayHeapAllocator_AddUninitialized {
struct CombatAttackData;  // CombatAttackData

// BSTArray<CombatAttackData, BSTArrayHeapAllocator>
struct CombatAttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatAttackDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(CombatAttackData) */);
}
}   // namespace ns_BSTArray_CombatAttackData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14116b880
namespace ns_BSTArray_BSTTuple_CombatAttackData_float_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_CombatAttackData_float_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_CombatAttackData_float_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_CombatAttackData_float_BSScrapArrayAllocator_Clear

// @f4 0x14116b8b0
namespace ns_BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedString_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_Clear

// @f4 0x14116b920
namespace ns_BSTArray_CombatAttackData_BSTArrayHeapAllocator_Clear {
struct CombatAttackData;  // CombatAttackData

// BSTArray<CombatAttackData, BSTArrayHeapAllocator>
struct CombatAttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatAttackDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatAttackData_BSTArrayHeapAllocator_Clear

// @f4 0x14116b960
namespace ns_BSTArray_ConstructDefaultItems_CombatMeleeDebugData {
// CombatMeleeDebugData::AttackData (56 bytes)
struct CombatMeleeDebugData_AttackData {
    // CombatMeleeDebugData::AttackData::AttackData  // src: modding community (Buffout 4 PDB)
    void BSFixedString_ctor();

    uint8_t bytes[56];
};

// BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>
struct CombatMeleeDebugData_AttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void CombatMeleeDebugData_AttackDataArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    CombatMeleeDebugData_AttackData* item = &static_cast<CombatMeleeDebugData_AttackData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->BSFixedString_ctor();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_CombatMeleeDebugData

// @f4 0x14116ba50
namespace ns_CombatBlackboardMember_CreateObject_CombatStaticBlackboardMemberBase_AITimer_CombatBehaviorMelee {
// Reasoned: an allocator's construct for pointers (the storage may be NULL).
struct CombatBlackboardMember_CreateObject_CombatStaticBlackboardMemberBase_AITimer_CombatBehaviorMelee_Allocator
{
    void CombatBlackboardMember_CreateObject_CombatStaticBlackboardMemberBase_AITimer_CombatBehaviorMelee(void** storage, void* const* value);
};

void CombatBlackboardMember_CreateObject_CombatStaticBlackboardMemberBase_AITimer_CombatBehaviorMelee_Allocator::CombatBlackboardMember_CreateObject_CombatStaticBlackboardMemberBase_AITimer_CombatBehaviorMelee(void** storage, void* const* value)
{
    if (storage)
        *storage = *value;
}
}   // namespace ns_CombatBlackboardMember_CreateObject_CombatStaticBlackboardMemberBase_AITimer_CombatBehaviorMelee

// @f4 0x14116ba60
namespace ns_CombatBlackboardMember_CreateObject_CombatStaticBlackboardMemberBase_AITimer_CombatBehaviorMelee_2 {
struct FloatPair
{
    float unknown000;
    float unknown004;
};

void CombatBlackboardMember_CreateObject_CombatStaticBlackboardMemberBase_AITimer_CombatBehaviorMelee_2(void* object, FloatPair* result)
{
    if (result != nullptr)
    {
        result->unknown000 = -3.402823466e+38f;
        result->unknown004 = -3.402823466e+38f;
    }
}
}   // namespace ns_CombatBlackboardMember_CreateObject_CombatStaticBlackboardMemberBase_AITimer_CombatBehaviorMelee_2

// @f4 0x14116ba80
namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextMelee {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextMelee()
{
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextMelee

// @f4 0x14116ba90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMeleeDebugData_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMeleeDebugData_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMeleeDebugData_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14116bab0
namespace ns_CombatBlackboardMember_DestroyObject_CombatStaticBlackboardMemberBase {
// Does nothing (an empty override or callback).
void CombatBlackboardMember_DestroyObject_CombatStaticBlackboardMemberBase()
{
}
}   // namespace ns_CombatBlackboardMember_DestroyObject_CombatStaticBlackboardMemberBase

// @f4 0x14116bac0
namespace ns_BSTArray_DestructItems_CombatAttackData {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatAttackData()
{
}
}   // namespace ns_BSTArray_DestructItems_CombatAttackData

// @f4 0x14116bad0
namespace ns_BSTArray_DestructItems_CombatMeleeDebugData {
// CombatMeleeDebugData::AttackData (56 bytes)
struct CombatMeleeDebugData_AttackData {
    // CombatMeleeDebugData::AttackData::~AttackData  // src: modding community (Buffout 4 PDB)
    void BSFixedString_dtor();

    uint8_t bytes[56];
};

// BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>
struct CombatMeleeDebugData_AttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void CombatMeleeDebugData_AttackDataArray::DestructItems(uint32_t start, uint32_t count)
{
    CombatMeleeDebugData_AttackData* item = &static_cast<CombatMeleeDebugData_AttackData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSFixedString_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_CombatMeleeDebugData

// @f4 0x14116bb20
namespace ns_CombatBehaviorTreeCreateContextNode2_Enter_CombatBehaviorMelee {
// Context block built on the context's stack buffer.  src: RTTI (CombatBehaviorContextBlock)
struct ContextBlock {
    void CombatBehaviorContextMelee_GatherAttackData();
};

struct StackRef;

// Growable byte stack holding context blocks.
struct StackBuffer {
    uint8_t* data;       // 0x00
    uint32_t capacity;   // 0x08
    uint32_t size;       // 0x0C

    void CombatBehaviorStack_CheckBuffer(uint32_t required);   // Reserve
    inline StackRef Allocate(uint32_t bytes);
};

// Reference into a stack buffer by offset.
struct StackRef {
    StackBuffer* buffer;   // 0x00
    uint32_t offset;       // 0x08

    StackRef() {}
    StackRef(StackBuffer* b, uint32_t o) : buffer(b), offset(o) {}
    void* Get() const { return buffer ? buffer->data + offset : 0; }
};

inline StackRef StackBuffer::Allocate(uint32_t bytes)
{
    uint32_t required = size + bytes;
    CombatBehaviorStack_CheckBuffer(required);
    uint32_t start = size;
    size = required;
    return StackRef(this, start);
}

struct CombatBehaviorExpression {
    void* function;   // 0x00
};

struct BehaviorTreeNode;

// Behavior tree execution context.
struct BehaviorTreeContext {
    StackBuffer stack;            // 0x000
    void* unk010;         // 0x010
    void* unk018;         // 0x018
    void* unk020;         // 0x020
    void* unk028;         // 0x028
    void* unk030;         // 0x030
    void* unk038;         // 0x038
    void* unk040;         // 0x040
    void* unk048;         // 0x048
    void* unk050;         // 0x050
    void* unk058;         // 0x058
    void* unk060;         // 0x060
    void* unk068;         // 0x068
    void* unk070;         // 0x070
    void* unk078;         // 0x078
    void* unk080;         // 0x080
    void* unk088;         // 0x088
    void* unk090;         // 0x090
    void* unk098;         // 0x098
    void* unk0A0;         // 0x0A0
    void* unk0A8;         // 0x0A8
    void* unk0B0;         // 0x0B0
    void* unk0B8;         // 0x0B8
    void* unk0C0;         // 0x0C0
    void* unk0C8;         // 0x0C8
    void* unk0D0;         // 0x0D0
    void* unk0D8;         // 0x0D8
    void* unk0E0;         // 0x0E0
    void* unk0E8;         // 0x0E8
    void* unk0F0;         // 0x0F0
    void* unk0F8;         // 0x0F8
    void* unk100;         // 0x100
    void* unk108;         // 0x108
    void* unk110;         // 0x110
    uint32_t frameCount;          // 0x118
    uint32_t unk11C;              // 0x11C
    void* unk120;                 // 0x120
    StackRef frame;               // 0x128
    BehaviorTreeNode* node;       // 0x138
    BehaviorTreeNode* unk140;     // 0x140
    uint32_t state;               // 0x148
    uint32_t unk14C;              // 0x14C

    StackRef CombatBehaviorStack_Allocate_CombatBehaviorContextMelee_ATTACK_TYPE(const CombatBehaviorExpression& expression, const int32_t& value);
    void CombatBehaviorThread_Descend_uint(uint32_t child);
};

// Behavior tree node creating a context block from an expression and a value.
struct CreateContextNode {
    const void* const* vtable;              // 0x00
    void* unk08;                            // 0x08
    void* unk10;                            // 0x10
    void* unk18;                            // 0x18
    void* unk20;                            // 0x20
    CombatBehaviorExpression expression;    // 0x28
    int32_t attackType;                     // 0x30

    void CombatBehaviorTreeCreateContextNode2_Enter_CombatBehaviorMelee(BehaviorTreeContext& context);
};

// Creates the node's context block, saves the current frame on the context stack and enters the block.
void CreateContextNode::CombatBehaviorTreeCreateContextNode2_Enter_CombatBehaviorMelee(BehaviorTreeContext& context)
{
    StackRef block = context.CombatBehaviorStack_Allocate_CombatBehaviorContextMelee_ATTACK_TYPE(expression, attackType);
    StackRef slot = context.stack.Allocate(sizeof(StackRef));
    StackRef* saved = static_cast<StackRef*>(slot.Get());
    *saved = context.frame;
    BehaviorTreeNode* current = context.node;
    context.frame = StackRef(&context.stack, context.frameCount - 1);
    static_cast<ContextBlock*>(block.Get())->CombatBehaviorContextMelee_GatherAttackData();
    if (current == context.node && context.state != 1)
        context.CombatBehaviorThread_Descend_uint(0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode2_Enter_CombatBehaviorMelee

// @f4 0x14116bcc0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttack_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor_CombatBehaviorAttack(void* self);
extern "C" void CombatBehaviorAttack_Enter(void* self);

struct Cls {
    uint8_t* data;
    uint8_t unk08[0x4];
    uint32_t count;
    uint8_t unk10[0x110];
    uint32_t field120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorAttack_Enter(Cls* self, Cls* other)
{
    uint32_t newCount = other->count + 0x18;
    CombatBehaviorStack_CheckBuffer(other, newCount);
    uint32_t oldCount = other->count;
    other->count = newCount;
    uint8_t* p = other->data + oldCount;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor_CombatBehaviorAttack(p + 1);
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xFF7FFFFF;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xFF7FFFFF;
    }
    CombatBehaviorAttack_Enter(other->data + other->field120);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttack_Enter

// @f4 0x14116bd30
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorRetargetAttack_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor_CombatBehaviorAttack(void* self);
extern "C" void CombatBehaviorRetargetAttack_Enter(void* self);

struct Cls {
    uint8_t* data;
    uint8_t unk08[0x4];
    uint32_t count;
    uint8_t unk10[0x110];
    uint32_t field120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorRetargetAttack_Enter(Cls* self, Cls* other)
{
    uint32_t newCount = other->count + 0x18;
    CombatBehaviorStack_CheckBuffer(other, newCount);
    uint32_t oldCount = other->count;
    other->count = newCount;
    uint8_t* p = other->data + oldCount;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor_CombatBehaviorAttack(p + 1);
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xFF7FFFFF;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xFF7FFFFF;
    }
    CombatBehaviorRetargetAttack_Enter(other->data + other->field120);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorRetargetAttack_Enter

// @f4 0x14116bda0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSpecialAttack_Enter {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120;
// both volatile: the size is stored before the frame offset is read)
struct GrowStack4 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    volatile uint32_t size;    // 0C
    uint8_t unk10[0x110];
    volatile uint32_t frame;   // 120
};

void CombatBehaviorStack_CheckBuffer(GrowStack4* stack, uint32_t size);   // makes room for the new size
void CombatBehaviorSpecialAttack_Enter(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs CombatBehaviorSpecialAttack_Enter on the current
// frame.
void CombatBehaviorTreeNodeObject_CombatBehaviorSpecialAttack_Enter(void* owner, GrowStack4* stack)
{
    uint32_t size = stack->size + 4;
    CombatBehaviorStack_CheckBuffer(stack, size);
    stack->size = size;
    CombatBehaviorSpecialAttack_Enter(stack->data + stack->frame);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSpecialAttack_Enter

// @f4 0x14116bde0
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextMelee {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextMelee behaviors run in.  src: RTTI
class CombatBehaviorContextMelee {
public:
    // CombatBehaviorContextMelee::GatherAttackData(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextMelee_GatherAttackData();
    void Enter() { CombatBehaviorContextMelee_GatherAttackData(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextMelee* context = object.Get<CombatBehaviorContextMelee>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextMelee

// @f4 0x14116be90
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorAttack {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorAttack_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorAttack(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorAttack_ProcessEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorAttack

// @f4 0x14116bee0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_Exit {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1410f63c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Exit(CombatBehaviorThread* apThread)

extern "C" void* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();
extern "C" void CombatBehaviorContextMelee_dtor(void* apObject);

struct ObjectPtr {
    void* p0;
    void* p1;
};

struct CombatBehaviorStackLayout {
    char*    pBase;     // +0
    char     gap08[4];  // +8
    uint32_t uiPos;     // +0xC
};

struct CombatBehaviorThreadLayout {
    CombatBehaviorStackLayout Stack;   // +0  (16 bytes)
    char  gap10[0x128 - 0x10];
    ObjectPtr ContextPtr;              // +0x128
};

// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::Exit in the 2019 PC symbols; placeholder name kept (template: CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::Exit)
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_Exit(void* /*aThis*/, CombatBehaviorThreadLayout* apThread)
{
    CombatBehaviorStackLayout* stack = &apThread->Stack;

    uint32_t uiPos = stack->uiPos;
    uint32_t uiNewPos = uiPos - 0x10u;
    char* pEntry = stack->pBase + (uiPos - 0x10u);
    void* pFirst = *reinterpret_cast<void**>(pEntry);
    void* pSecond = *reinterpret_cast<void**>(pEntry + 8);
    stack->uiPos = uiNewPos;

    void* pMembers = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();
    uint32_t uiCount = *reinterpret_cast<uint32_t*>(static_cast<char*>(pMembers) + 0x18);
    uint32_t uiObjectSize = ((uiCount + 3u) & ~3u) + 0x70u;

    uint32_t uiTargetPos = stack->uiPos - uiObjectSize;
    void* pObject = stack->pBase + uiTargetPos;
    CombatBehaviorContextMelee_dtor(pObject);

    uint32_t uiAlign = (uiObjectSize + 3u) & ~3u;
    stack->uiPos -= uiAlign;

    ObjectPtr ctx;
    ctx.p0 = pFirst;
    ctx.p1 = pSecond;
    apThread->ContextPtr = ctx;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_Exit

// @f4 0x14116bf60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_Exit {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePopStack24 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    uint32_t size;        // 0C
    uint8_t unk10[0x110];
    uint32_t frame;       // 120
};

void CombatBehaviorAttack_Exit(void* frame);                  // handles the current frame
void CombatBehaviorAttack_scalar_deleting_dtor(void* element, uint32_t flags);   // destroys a 24-byte element

// src: the function's name is not known. Runs CombatBehaviorAttack_Exit on the current frame, then pops the stack's last 24-byte
// element.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_Exit(void* owner, FramePopStack24* stack)
{
    CombatBehaviorAttack_Exit(stack->data + stack->frame);
    CombatBehaviorAttack_scalar_deleting_dtor(stack->data + static_cast<uint32_t>(stack->size - 0x18), 0);
    stack->size -= 0x18;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_Exit

// @f4 0x14116bfa0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_Exit {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePopStack24 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    uint32_t size;        // 0C
    uint8_t unk10[0x110];
    uint32_t frame;       // 120
};

void CombatBehaviorAttack_Exit(void* frame);                  // handles the current frame
void CombatBehaviorRetargetAttack_scalar_deleting_dtor(void* element, uint32_t flags);   // destroys a 24-byte element

// src: the function's name is not known. Runs CombatBehaviorAttack_Exit on the current frame, then pops the stack's last 24-byte
// element.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_Exit(void* owner, FramePopStack24* stack)
{
    CombatBehaviorAttack_Exit(stack->data + stack->frame);
    CombatBehaviorRetargetAttack_scalar_deleting_dtor(stack->data + static_cast<uint32_t>(stack->size - 0x18), 0);
    stack->size -= 0x18;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_Exit

// @f4 0x14116bfe0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_Exit {
// src: RTTI - virtual function slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>.
// The class is not in include/ yet, so this unit declares only what this slot needs.

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();

    // Shrinks the node's 32-bit child counter (offset +0x0C) by four.
    virtual void Exit(void* node);
};

void CombatBehaviorTreeNodeObjectBase::Exit(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_Exit

// @f4 0x14116bff0
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextMelee {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextMelee(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextMelee

// @f4 0x14116c090
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetClassType {
extern const char str_CombatBehaviorTreeNodeObject[];  // "CombatBehaviorTreeNodeObject"
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetClassType_type[];
extern unsigned CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttack;

extern void BSFixedString_ctor_char(void* aString, const void* aSource);
extern void atexit_atonexit(void (*aFunc)());
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttack();  // dynamic atexit destructor for type  // src: PDB 1.10.155

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::GetClassType  // src: PDB 1.10.155
void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetClassType()
{
    unsigned guard = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttack;
    if ((guard & 1) == 0) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttack = guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetClassType_type, str_CombatBehaviorTreeNodeObject);
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetClassType

// @f4 0x14116c0f0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorRetargetAttack {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRetargetAttack;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorRetargetAttack()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRetargetAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRetargetAttack = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRetargetAttack | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorRetargetAttack

// @f4 0x14116c150
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSpecialAttack {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpecialAttack;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSpecialAttack()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpecialAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpecialAttack = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpecialAttack | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSpecialAttack

// @f4 0x14116c1b0
namespace ns_CombatMeleeDebugData_GetClassType {
extern uint32_t CombatMeleeDebugData_GetClassType_local_static_guard, CombatMeleeDebugData_GetClassType_uiclassType;
extern const char str_CombatMeleeDebugData[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMeleeDebugData; caches the registered type ID.
uint32_t CombatMeleeDebugData_GetClassType() {
    if (!(CombatMeleeDebugData_GetClassType_local_static_guard & 1)) {
        CombatMeleeDebugData_GetClassType_local_static_guard |= 1;
        return CombatMeleeDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMeleeDebugData);
    }
    return CombatMeleeDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatMeleeDebugData_GetClassType

// @f4 0x14116c270
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextMelee {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextMelee

// @f4 0x14116c2c0
namespace ns_CombatBlackboardMember_GetObjectSize_CombatStaticBlackboardMemberBase {
// Returns the fixed value 0x8; what the value means is not known yet.
int CombatBlackboardMember_GetObjectSize_CombatStaticBlackboardMemberBase()
{
    return 0x8;
}
}   // namespace ns_CombatBlackboardMember_GetObjectSize_CombatStaticBlackboardMemberBase

// @f4 0x14116c2d0
namespace ns_CombatMeleeDebugData_GetObjectType {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

// Lazily registered type id for CombatMeleeDebugData (bit 0 of the guard marks it initialized).
extern uint32_t CombatMeleeDebugData_GetClassType_local_static_guard;
extern uint32_t CombatMeleeDebugData_GetClassType_uiclassType;

// Stand-in for CombatMeleeDebugData; only the virtual at slot 2 is defined here.
struct LocalCombatMeleeDebugData
{
    uint32_t CombatMeleeDebugData_GetObjectType();
};

// src: reasoned name unknown; kept as the placeholder.
// Returns the combat object type id, registered by class name on first use.
uint32_t LocalCombatMeleeDebugData::CombatMeleeDebugData_GetObjectType()
{
    if (!(CombatMeleeDebugData_GetClassType_local_static_guard & 1)) {
        CombatMeleeDebugData_GetClassType_local_static_guard |= 1;
        CombatMeleeDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMeleeDebugData");
        return CombatMeleeDebugData_GetClassType_uiclassType;
    }
    return CombatMeleeDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatMeleeDebugData_GetObjectType

// @f4 0x14116c310
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetType {
struct FixedString
{
    const char* text;
};

extern FixedString CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetClassType_type;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttack;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttack();

const FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttack |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttack);
    }
    return &CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetType

// @f4 0x14116c370
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRetargetAttack;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRetargetAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRetargetAttack = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRetargetAttack | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_GetType

// @f4 0x14116c3d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpecialAttack;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpecialAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpecialAttack = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpecialAttack | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_GetType

// @f4 0x14116c430
namespace ns_BSTArray_InitialReserve_CombatAttackData {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_CombatAttackData(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_CombatAttackData(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace ns_BSTArray_InitialReserve_CombatAttackData

// @f4 0x14116c540
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor_CombatBehaviorAttack(void* self);
extern "C" void CombatBehaviorAttack_LoadGame(void* self, void* param);

struct Buffer {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_LoadGame(Buffer* self, Buffer* other, void* param)
{
    uint32_t oldSize = other->size;
    uint32_t newSize = oldSize + 0x18;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t prevSize = other->size;
    other->size = newSize;
    uint8_t* p = other->data + prevSize;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor_CombatBehaviorAttack(p + 1);
        *(uint64_t*)(p + 8) = 0;
        *(uint32_t*)(p + 0x10) = 0xff7fffff;
        *(uint32_t*)(p + 0x14) = 0xff7fffff;
    }
    void* target = other->data + other->unk120;
    CombatBehaviorAttack_LoadGame(target, param);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_LoadGame

// @f4 0x14116c5c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor_CombatBehaviorAttack(void* self);
extern "C" void CombatBehaviorAttack_LoadGame(void* self, void* param);

struct Buffer {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_LoadGame(Buffer* self, Buffer* other, void* param)
{
    uint32_t oldSize = other->size;
    uint32_t newSize = oldSize + 0x18;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t prevSize = other->size;
    other->size = newSize;
    uint8_t* p = other->data + prevSize;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor_CombatBehaviorAttack(p + 1);
        *(uint64_t*)(p + 8) = 0;
        *(uint32_t*)(p + 0x10) = 0xff7fffff;
        *(uint32_t*)(p + 0x14) = 0xff7fffff;
    }
    void* target = other->data + other->unk120;
    CombatBehaviorAttack_LoadGame(target, param);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_LoadGame

// @f4 0x14116c640
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_LoadGame

// @f4 0x14116c670
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextMelee {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextMelee(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextMelee(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&local);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)arg2)->value < total)
            ((ShapeOwner*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextMelee

// @f4 0x14116c780
namespace ns_CombatBlackboardMember_LoadObject_CombatStaticBlackboardMemberBase {
void AITimer_LoadGame(void*, void*, void*);

void CombatBlackboardMember_LoadObject_CombatStaticBlackboardMemberBase(void* apArg1, void* apArg2, void* apArg3)
{
    AITimer_LoadGame(apArg3, apArg2, apArg3);
}
}   // namespace ns_CombatBlackboardMember_LoadObject_CombatStaticBlackboardMemberBase

// @f4 0x14116c790
namespace ns_CombatBlackboardMember_MergeObjects_CombatStaticBlackboardMemberBase {
// src: reasoned name. Two floats compared by their sum.
struct FloatPair {
    float first;   // 00
    float second;  // 04
};

// src: reasoned name (one instance of a min-by-sum template; the first parameter is unused). Keeps in the first
// pair whichever of the two has the smaller sum.
void CombatBlackboardMember_MergeObjects_CombatStaticBlackboardMemberBase(void* owner, FloatPair* pair, const FloatPair* other)
{
    const FloatPair* smaller = (pair->second + pair->first > other->second + other->first) ? other : pair;
    *pair = *smaller;
}
}   // namespace ns_CombatBlackboardMember_MergeObjects_CombatStaticBlackboardMemberBase

// @f4 0x14116c7c0
namespace ns_BSTArray_BSTTuple_CombatAttackData_float_BSScrapArrayAllocator_MoveItems {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_BSTTuple_CombatAttackData_float_BSScrapArrayAllocator_MoveItems(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace ns_BSTArray_BSTTuple_CombatAttackData_float_BSScrapArrayAllocator_MoveItems

// @f4 0x14116c8d0
namespace ns_BSTArray_RemoveFast_CombatAttackData {
void BSTArray_RemoveFast_CombatAttackData(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x10);
    base->size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_CombatAttackData

// @f4 0x14116c940
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorContextMelee_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorContextMelee_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_SaveGame

// @f4 0x14116c960
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorAttack_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorAttack_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_SaveGame

// @f4 0x14116c980
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorAttack_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorAttack_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_SaveGame

// @f4 0x14116c9a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_SaveGame

// @f4 0x14116c9b0
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextMelee {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextMelee(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(stream, stream->position - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextMelee

// @f4 0x14116ca70
namespace ns_CombatBlackboardMember_SaveObject_CombatStaticBlackboardMemberBase {
void AITimer_SaveGame(void*, void*, void*);

void CombatBlackboardMember_SaveObject_CombatStaticBlackboardMemberBase(void* apArg1, void* apArg2, void* apArg3)
{
    AITimer_SaveGame(apArg3, apArg2, apArg3);
}
}   // namespace ns_CombatBlackboardMember_SaveObject_CombatStaticBlackboardMemberBase

// @f4 0x14116ca80
namespace ns_CombatStaticBlackboardMemberBase_SetOffset {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
void CombatStaticBlackboardMemberBase_SetOffset(UnknownRecord* record, int value)
{
    record->unk10 = value;
}
}   // namespace ns_CombatStaticBlackboardMemberBase_SetOffset

// @f4 0x14116ca90
namespace ns_BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ConstructDefaultItems_CombatMeleeDebugData(void*, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_CombatMeleeDebugData(void*, uint32_t, uint32_t);
void __fastcall BSFixedString_dtor(void*);
}

struct ArrElem {
    uint8_t data[0x38];
    __forceinline ~ArrElem() {
        BSFixedString_dtor(this);
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x14116ca90
    bool BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

bool DynArray::BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(ArrElem));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems_CombatMeleeDebugData(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_CombatMeleeDebugData(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems_CombatMeleeDebugData(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_CombatMeleeDebugData_AttackData_BSTArrayHeapAllocator_SetSize

// @f4 0x14116cb80
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_Update(BehaviorThread* thread)
{
    CombatBehaviorAttack_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_Update

// @f4 0x14116cb90
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_Update(BehaviorThread* thread)
{
    CombatBehaviorAttack_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_Update

// @f4 0x14116cba0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSpecialAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_Update(BehaviorThread* thread)
{
    CombatBehaviorSpecialAttack_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_Update

// @f4 0x14116cbb0
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextMelee {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Melee_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextMelee

// @f4 0x14116cbe0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_Validate {
// CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_Validate(const Other* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_Validate(const Other* a_other)
{
    return a_other->value == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMelee_Validate

// @f4 0x14116cbf0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_Validate {
class CombatBehaviorAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_Validate

// @f4 0x14116cc00
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_Validate {
class CombatBehaviorRetargetAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRetargetAttack_Validate

// @f4 0x14116cc10
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_Validate {
class CombatBehaviorSpecialAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpecialAttack_Validate

// @f4 0x14116cc20
namespace ns_BSTArray_CombatAttackData_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_CombatAttackData_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_CombatAttackData_BSTArrayHeapAllocator_begin

// @f4 0x14116cc40
namespace ns_BSTArray_CombatAttackData_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_CombatAttackData_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) * 3;
        uint64_t base = self->unk_0x00;
        *dest = base + (offset << 4);
    }

    return dest;
}
}   // namespace ns_BSTArray_CombatAttackData_BSTArrayHeapAllocator_end

// @f4 0x142abe430
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMelee {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMelee();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMelee() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMelee);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMelee

// @f4 0x142abe460
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMelee {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMelee()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMelee

// @f4 0x142abe470
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMelee {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMelee();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMelee()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMelee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMelee

// @f4 0x142abe480
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMelee {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMelee();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMelee()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMelee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMelee

// @f4 0x142abe490
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMelee {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMelee();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMelee()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMelee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMelee

// @f4 0x142abe4a0
namespace ns_init_CombatEventT_CombatMotionStateChangeEvent_uiEventID_CombatBehaviorMelee {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatMotionStateChangeEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatMotionStateChangeEvent_uiEventID_CombatBehaviorMelee()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatMotionStateChangeEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatMotionStateChangeEvent_uiEventID_CombatBehaviorMelee

// @f4 0x142abe4c0
namespace ns_init_CombatLastAnimationDrivenAttackTimeStampKey {
extern char str_LastAnimationDrivenAttackTimeStamp;

struct KeyObject {
    void* vtable;
};

extern KeyObject CombatLastAnimationDrivenAttackTimeStampKey;
extern char CombatBlackboardKey_AITimeStamp_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatLastAnimationDrivenAttackTimeStampKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatLastAnimationDrivenAttackTimeStampKey() {
    CombatBlackboardMemberBase_ctor(&CombatLastAnimationDrivenAttackTimeStampKey, &str_LastAnimationDrivenAttackTimeStamp);
    CombatLastAnimationDrivenAttackTimeStampKey.vtable = &CombatBlackboardKey_AITimeStamp_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatLastAnimationDrivenAttackTimeStampKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatLastAnimationDrivenAttackTimeStampKey);
}
}   // namespace ns_init_CombatLastAnimationDrivenAttackTimeStampKey

// @f4 0x142abe540
namespace ns_init_DEG_15_CombatBehaviorMelee {
extern float DEG_1_CombatBehaviorMelee;
extern float DEG_15_CombatBehaviorMelee;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorMelee()
{
    DEG_15_CombatBehaviorMelee = DEG_1_CombatBehaviorMelee * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorMelee

// @f4 0x142abe560
namespace ns_init_DEG_180_CombatBehaviorMelee {
extern float DEG_1_CombatBehaviorMelee;
extern float DEG_180_CombatBehaviorMelee;

// Derives one global setting from another at startup.
void init_DEG_180_CombatBehaviorMelee()
{
    DEG_180_CombatBehaviorMelee = DEG_1_CombatBehaviorMelee * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatBehaviorMelee

// @f4 0x142abe580
namespace ns_init_DEG_1_CombatBehaviorMelee {
extern float DEG_TO_RAD_CombatBehaviorMelee;
extern float DEG_1_CombatBehaviorMelee;

void init_DEG_1_CombatBehaviorMelee()
{
    DEG_1_CombatBehaviorMelee = DEG_TO_RAD_CombatBehaviorMelee;
}
}   // namespace ns_init_DEG_1_CombatBehaviorMelee

// @f4 0x142abe5a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMelee {
extern unsigned char EmptyIdentifierSC_CombatBehaviorMelee[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMelee()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorMelee, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMelee

// @f4 0x142abe5b0
namespace ns_init_MeleeTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMelee {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMelee MeleeTree;
// vtable of CombatBehaviorTreeMelee (src: RTTI)
extern const void* const CombatBehaviorTreeMelee_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_MeleeTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Melee": dynamic initializer of the global CombatBehaviorTreeMelee
void InitCombatBehaviorTreeMelee()
{
    CombatBehaviorTree_ctor(&MeleeTree, "Melee");
    MeleeTree.vtable = CombatBehaviorTreeMelee_vftable;
    atexit_atonexit(atexit_MeleeTree);
}
}   // namespace ns_init_MeleeTree

// @f4 0x142abe5f0
namespace ns_init_SpecialAttackRestrictionTimer {
extern void* SpecialAttackRestrictionTimer;
extern uint32_t SpecialAttackRestrictionTimer_uiOffset;
extern unsigned char CombatStaticBlackboardMember_vftable_CombatBehaviorContextMelee[];

void CombatBlackboardMemberBase_ctor(void* member, const char* name);
void atexit_SpecialAttackRestrictionTimer();
void atexit_atonexit(void (*destroy)());

struct MeleeBlackboardMembers
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase members;
    uint32_t alignment;
    uint32_t storageSize;
};

MeleeBlackboardMembers* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();

static inline void RegisterBlackboardMember(MeleeBlackboardMembers* owner, void** timer,
                                             uint32_t& offset)
{
    const uint32_t needed = owner->storageSize + 0x70;
    const uint32_t aligned = (needed + 3) & ~3u;
    offset = aligned;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&owner->allocator);
    const uint32_t index = owner->members.AddUninitialized(functor, owner->allocator.capacity, 8);
    if (index != static_cast<uint32_t>(-1))
    {
        void*** entries = static_cast<void***>(owner->allocator.data);
        void*** entry = entries + index;
        if (entry != nullptr)
            *entry = timer;
    }
    owner->storageSize += (aligned - needed) + 8;
}

// src: PC_PDB_2019 0x142abe5f0
void InitSpecialAttackRestrictionTimer()
{
    void** timer = &SpecialAttackRestrictionTimer;
    CombatBlackboardMemberBase_ctor(timer, "SpecialAttackRestrictionTimer");
    SpecialAttackRestrictionTimer_uiOffset = 0;
    SpecialAttackRestrictionTimer = CombatStaticBlackboardMember_vftable_CombatBehaviorContextMelee;

    RegisterBlackboardMember(BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(), timer, SpecialAttackRestrictionTimer_uiOffset);
    atexit_atonexit(atexit_SpecialAttackRestrictionTimer);
}
}   // namespace ns_init_SpecialAttackRestrictionTimer

// @f4 0x142abe6c0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMelee {
extern float fHk2BSScaleSC_CombatBehaviorMelee;
extern float fBS2HkScaleSC_CombatBehaviorMelee;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMelee()
{
    fBS2HkScaleSC_CombatBehaviorMelee = 1.0f / fHk2BSScaleSC_CombatBehaviorMelee;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMelee

// @f4 0x142abe6e0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMelee {
extern float DEG_15_CombatBehaviorMelee;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorMelee;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMelee()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorMelee = DEG_15_CombatBehaviorMelee;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMelee

// @f4 0x142abe700
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorMelee {
extern float DEG_1_CombatBehaviorMelee;
extern float fSmallAngleS_CombatBehaviorMelee;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorMelee()
{
    fSmallAngleS_CombatBehaviorMelee = DEG_1_CombatBehaviorMelee;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorMelee

// @f4 0x142abe720
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMelee {
extern float DEG_1_CombatBehaviorMelee;
extern float fSmallAngleSpeedS_CombatBehaviorMelee;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMelee()
{
    fSmallAngleSpeedS_CombatBehaviorMelee = DEG_1_CombatBehaviorMelee;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMelee

// @f4 0x142abe740
namespace ns_init_registerCombatMeleeDebugData {
struct GlobalObject;
extern GlobalObject registerCombatMeleeDebugData;
void AutoRegisterCombatObject_CombatMeleeDebugData_ctor(GlobalObject* object);
void atexit_registerCombatMeleeDebugData();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMeleeDebugData()
{
    AutoRegisterCombatObject_CombatMeleeDebugData_ctor(&registerCombatMeleeDebugData);
    return atexit_atonexit(atexit_registerCombatMeleeDebugData);
}
}   // namespace ns_init_registerCombatMeleeDebugData

// @f4 0x142abe760
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMelee {
extern float fBS2HkScaleSC_CombatBehaviorMelee;
extern float vBS2HkScaleSC_CombatBehaviorMelee;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorMelee;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorMelee;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMelee()
{
	vBS2HkScaleSC_CombatBehaviorMelee = fBS2HkScaleSC_CombatBehaviorMelee;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorMelee = fBS2HkScaleSC_CombatBehaviorMelee;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorMelee = fBS2HkScaleSC_CombatBehaviorMelee;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMelee

// @f4 0x142abe790
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMelee {
extern float fHk2BSScaleSC_CombatBehaviorMelee;
extern float vHk2BSScaleSC_CombatBehaviorMelee;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorMelee;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorMelee;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMelee()
{
	vHk2BSScaleSC_CombatBehaviorMelee = fHk2BSScaleSC_CombatBehaviorMelee;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorMelee = fHk2BSScaleSC_CombatBehaviorMelee;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorMelee = fHk2BSScaleSC_CombatBehaviorMelee;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMelee

// @f4 0x142beca70
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMelee {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMelee

// @f4 0x142becad0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMelee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMelee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMelee

// @f4 0x142becae0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMelee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMelee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMelee

// @f4 0x142becaf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMelee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMelee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMelee

// @f4 0x142becb00
namespace ns_atexit_CombatLastAnimationDrivenAttackTimeStampKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatLastAnimationDrivenAttackTimeStampKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatLastAnimationDrivenAttackTimeStampKey() { CombatBlackboardMemberBase_dtor(&CombatLastAnimationDrivenAttackTimeStampKey); }
}   // namespace ns_atexit_CombatLastAnimationDrivenAttackTimeStampKey

// @f4 0x142becb10
namespace ns_atexit_MeleeTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MeleeTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_MeleeTree() { CombatBehaviorTree_dtor(&MeleeTree); }
}   // namespace ns_atexit_MeleeTree

// @f4 0x142becb20
namespace ns_atexit_SpecialAttackRestrictionTimer {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SpecialAttackRestrictionTimer;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_SpecialAttackRestrictionTimer() { CombatBlackboardMemberBase_dtor(&SpecialAttackRestrictionTimer); }
}   // namespace ns_atexit_SpecialAttackRestrictionTimer

// @f4 0x142becb30
namespace ns_atexit_registerCombatMeleeDebugData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatMeleeDebugData;

void atexit_registerCombatMeleeDebugData()
{
    registerCombatMeleeDebugData = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMeleeDebugData

// @f4 0x142becb40
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttack() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttack_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttack

// @f4 0x142becb50
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRetargetAttack

// @f4 0x142becb60
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpecialAttack
