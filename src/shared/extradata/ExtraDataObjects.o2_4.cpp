// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <xmmintrin.h>

// @f4 0x1400c3780
namespace ns_ExtraRefrPath_LoadGame {
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(void* apLoadGameBuffer, void* apData, unsigned int auiDataSize, unsigned int auiElementSize);

enum PATH_TYPE  // src: PDB 1.10.155
{
    PATH_TYPE_Path = 0,
    PATH_TYPE_Rotate = 1
};

struct ExtraRefrPath  // src: PDB 1.10.155
{
    unsigned char base[0x18];  // BSExtraData
    NiPoint3 StartPos;         // src: PDB 1.10.155
    NiPoint3 StartTangent;     // src: PDB 1.10.155
    NiPoint3 StartEuler;       // src: PDB 1.10.155
    NiPoint3 GoalPos;          // src: PDB 1.10.155
    NiPoint3 GoalTangent;      // src: PDB 1.10.155
    NiPoint3 GoalEuler;        // src: PDB 1.10.155
    float fSpeed;              // src: PDB 1.10.155
    float fMaxRotSpeed;        // src: PDB 1.10.155
    float fCurrentParameter;   // src: PDB 1.10.155
    PATH_TYPE eType;           // src: PDB 1.10.155

    void LoadGame(void* apLoadGameBuffer);
};

// ExtraRefrPath::LoadGame  // src: PDB 1.10.155
// Restores the reference path from a save-game buffer.
void ExtraRefrPath::LoadGame(void* apLoadGameBuffer)
{
    ExtraRefrPath* apThis = this;
    unsigned int itype;

    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartPos, sizeof(apThis->StartPos), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartTangent, sizeof(apThis->StartTangent), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartEuler, sizeof(apThis->StartEuler), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalPos, sizeof(apThis->GoalPos), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalTangent, sizeof(apThis->GoalTangent), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalEuler, sizeof(apThis->GoalEuler), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fSpeed, sizeof(apThis->fSpeed), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fMaxRotSpeed, sizeof(apThis->fMaxRotSpeed), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fCurrentParameter, sizeof(apThis->fCurrentParameter), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &itype, sizeof(itype), sizeof(float));
    apThis->eType = (PATH_TYPE)itype;
}
}   // namespace ns_ExtraRefrPath_LoadGame

// @f4 0x1400c3890
namespace ns_ExtraRefrPath_SaveGame {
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

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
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


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: RTTI (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;     // 08
    uint8_t ucType;         // 10
    uint8_t pad11[0x18 - 0x11];
};

// src: PC_PDB_2019 (ExtraRefrPath)
class ExtraRefrPath : public BSExtraData
{
public:
    // src: PC_PDB_2019 (ExtraRefrPath::PATH_TYPE)
    enum PATH_TYPE
    {
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    NiPoint3 StartPos;          // 18
    NiPoint3 StartTangent;      // 24
    NiPoint3 StartEuler;        // 30
    NiPoint3 GoalPos;           // 3c
    NiPoint3 GoalTangent;       // 48
    NiPoint3 GoalEuler;         // 54
    float fSpeed;               // 60
    float fMaxRotSpeed;         // 64
    float fCurrentParameter;    // 68
    PATH_TYPE eType;            // 6c
};

// src: PC_PDB_2019 0x1400c3890
void ExtraRefrPath::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->Write(StartPos);
    apSaveGameBuffer->Write(StartTangent);
    apSaveGameBuffer->Write(StartEuler);
    apSaveGameBuffer->Write(GoalPos);
    apSaveGameBuffer->Write(GoalTangent);
    apSaveGameBuffer->Write(GoalEuler);
    apSaveGameBuffer->Write(fSpeed);
    apSaveGameBuffer->Write(fMaxRotSpeed);
    apSaveGameBuffer->Write(fCurrentParameter);
    int32_t itype = eType;
    apSaveGameBuffer->Write(itype);
}
}   // namespace ns_ExtraRefrPath_SaveGame

// @f4 0x1400c3ae0
namespace ns_ExtraDecalGroup_ctor {
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraDecalGroup : BSExtraData { void* group; ExtraDecalGroup(); virtual ~ExtraDecalGroup(); };
ExtraDecalGroup::ExtraDecalGroup() : BSExtraData(0xa2), group(0) {}
}   // namespace ns_ExtraDecalGroup_ctor

// @f4 0x1400c3ba0
namespace ns_ExtraCellWaterEnvMap_CompareImpl {
// src: reasoned name

void* TESTexture_CompareComponent(void*, void*);

void* ExtraCellWaterEnvMap_CompareImpl(char* rcx, char* rdx)
{
    return TESTexture_CompareComponent(rcx + 24, rdx + 24);
}
}   // namespace ns_ExtraCellWaterEnvMap_CompareImpl

// @f4 0x1400c3c20
namespace ns_ExtraInteraction_ctor {
extern "C" {
extern unsigned char ExtraInteraction_vftable[];
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void* BSTArrayHeapAllocator_ctor(void*, const void*);
void* BSTArrayBase_ctor(void*);
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
}

struct BSTSmartPointerIntrusiveRefCount {};

struct RefrInteraction {
    uint8_t pad0[8];
    volatile long refCount;
};

template <class T, class Policy>
struct BSTSmartPointer {
    T* ptr;

    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        ptr = other.ptr;
        if (other.ptr != nullptr)
            _InterlockedIncrement(&other.ptr->refCount);
        return *this;
    }
};

struct InteractionArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

struct Functor {
    void* vtable;
    void* allocator;
};

struct ExtraInteraction {
    void* vtable;
    void* field8;
    uint16_t field10;
    uint8_t field12;
    uint8_t pad13[5];
    InteractionArray InteractionsA;
};

ExtraInteraction* ExtraInteraction_ctor(ExtraInteraction* thisPtr, const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction)
{
    InteractionArray* interactions = (InteractionArray*)((uint8_t*)thisPtr + 0x18);
    thisPtr->field8 = nullptr;
    thisPtr->field10 = 0;
    thisPtr->field12 = 0xa9;
    thisPtr->vtable = ExtraInteraction_vftable;

    BSTArrayHeapAllocator_ctor(interactions, &arspInteraction);
    BSTArrayBase_ctor(&interactions->size);

    uint32_t capacity = interactions->capacity;
    Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = interactions;

    uint32_t index = BSTArrayBase_AddUninitialized(&interactions->size, &functor, capacity, (uint32_t)sizeof(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>));
    if (index != 0xffffffffu)
    {
        BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>* slot =
            ((BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>*)interactions->data) + index;
        if (slot != nullptr)
        {
            *slot = arspInteraction;
        }
    }
    return thisPtr;
}
}   // namespace ns_ExtraInteraction_ctor

// @f4 0x1400c3ce0
namespace ns_ExtraInteraction_ShouldSave {
struct Localm18;
struct Object;
struct Local18;

struct Localm18
{
	void* p0;
	void* p8;
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

struct Local18
{
	unsigned char u0;
};

void BSTArray_ForEach_lambda_4842ca24(void*, void*);

unsigned char ExtraInteraction_ShouldSave(Object* apThis, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	Local18 kLocal18;
	if (auiArg1)
	{
	kLocalm18.p0 = &auiArg1;
	kLocal18.u0 = 1;
	kLocalm18.p8 = &kLocal18;
	BSTArray_ForEach_lambda_4842ca24(&apThis->k18, &kLocalm18);
	return (unsigned char)kLocal18.u0;
	}
	return 0;
}
}   // namespace ns_ExtraInteraction_ShouldSave

// @f4 0x1400c3d30
namespace ns_ExtraInteraction_SaveGame {
uint64_t RefrInteraction_SaveGame(uint64_t);

void ExtraInteraction_SaveGame(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
    if (!(value1 <= 0)) {
        const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        const uint64_t value101 = *reinterpret_cast<const uint64_t*>(value61);
        RefrInteraction_SaveGame(value101);
    }
}
}   // namespace ns_ExtraInteraction_SaveGame

// @f4 0x1400c3d50
namespace ns_ExtraInteraction_LoadGame {
extern "C" void RefrInteraction_LoadGame(void* buffer);
// src: PC_PDB_2019 0x1400c3d50
void ExtraInteraction_LoadGame(void* buffer) { RefrInteraction_LoadGame(buffer); }
}   // namespace ns_ExtraInteraction_LoadGame

// @f4 0x1400c3d60
namespace ns_ExtraInteraction_FinishLoadGame {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Context;

struct Item
{
    virtual void DeleteThis(int flags);
    volatile long refCount;     // 0x08
    uint32_t pad;
    uint32_t id;                // 0x10
};

uint32_t* Actor_GetActorHandle(Context* context, uint32_t* out);
void RefrInteraction_FinishLoadGame(Item* item);

struct List
{
    char pad00[0x18];
    Item** items;     // 0x18
    char pad20[8];
    uint32_t count;             // 0x28

    void ExtraInteraction_FinishLoadGame(Context* context);
};

void List::ExtraInteraction_FinishLoadGame(Context* context)
{
    if (count > 0) {
        Item* item = items[0];
        if (item)
            _InterlockedIncrement(&item->refCount);
        if (context && item) {
            uint32_t tmp;
            uint32_t id = item->id;
            if (*Actor_GetActorHandle(context, &tmp) == id)
                RefrInteraction_FinishLoadGame(item);
        }
        if (item && AtomicDecrement(&item->refCount) == 0)
            item->DeleteThis(1);
    }
}
}   // namespace ns_ExtraInteraction_FinishLoadGame

// @f4 0x1400c3df0
namespace ns_ExtraInteraction_CompareImpl {
// src: reasoned name
bool CompareArrayEntryMismatches(const uint8_t* left, const uint8_t* right)
{
    const BSTArrayBase* leftArray = reinterpret_cast<const BSTArrayBase*>(left + 0x28);
    const BSTArrayBase* rightArray = reinterpret_cast<const BSTArrayBase*>(right + 0x28);
    const uint32_t count = leftArray->size;

    if (count == rightArray->size) {
        const BSTArrayHeapAllocator* leftAllocator =
            reinterpret_cast<const BSTArrayHeapAllocator*>(left + 0x18);
        const BSTArrayHeapAllocator* rightAllocator =
            reinterpret_cast<const BSTArrayHeapAllocator*>(right + 0x18);

        bool different = true;
        for (uint32_t i = 0; i < count; ++i) {
            if (!different)
                break;

            const uint64_t* rightItems = static_cast<const uint64_t*>(rightAllocator->data);
            const uint64_t* leftItems = static_cast<const uint64_t*>(leftAllocator->data);
            different = leftItems[i] != rightItems[i];
        }
        return different;
    }

    return false;
}
}   // namespace ns_ExtraInteraction_CompareImpl

// @f4 0x1400c3e40
namespace ns_ExtraWaterData_ctor {
class RefTarget
{
public:
    virtual ~RefTarget() throw();
    volatile long refCount;
};

class Block;

template <class T>
class NiPointer
{
public:
    NiPointer(T* p) throw() : object(p) { if (object) _InterlockedIncrement((long*)&object->refCount); }
    ~NiPointer() throw();
    T* object;
};

class BSExtraData
{
public:
    BSExtraData(uint8_t t) throw() : next(0), flags(0), type(t) {}
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;      // 0x08
    uint16_t flags;         // 0x10
    uint8_t type;           // 0x12
};

// src: RTTI (class name)
class ExtraWaterData : public BSExtraData
{
public:
    ExtraWaterData(RefTarget* water) throw();
    virtual ~ExtraWaterData() throw();

    NiPointer<RefTarget> ref;      // 0x18
    Block* block;        // 0x20
};

ExtraWaterData::ExtraWaterData(RefTarget* water) throw()
    : BSExtraData(0xaa), ref(water), block(0)
{
}
}   // namespace ns_ExtraWaterData_ctor

// @f4 0x1400c3e80
namespace ns_ExtraWaterData_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

class RefTarget
{
public:
	virtual ~RefTarget() throw();
	volatile long refCount;
};

// Stand-in for the owned block; its destructor is BSCurrent_ActionArray_dtor.
class Block_BSCurrent_ActionArray_dtor
{
public:
	~Block_BSCurrent_ActionArray_dtor() throw();

	static void operator delete(void* memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
	}

	char data[16];
};

class BSExtraData
{
public:
	virtual ~BSExtraData() throw() {}
	char pad08[0x18 - 8];
};

// src: RTTI (class name)
class ExtraWaterData : public BSExtraData
{
public:
	virtual ~ExtraWaterData() throw();

	RefTarget* ref;      // 0x18
	Block_BSCurrent_ActionArray_dtor* block;    // 0x20
};

ExtraWaterData::~ExtraWaterData() throw()
{
	delete block;
	RefTarget* r = ref;
	if (r && _InterlockedDecrement((long*)&r->refCount) == 0)
		delete r;
}
}   // namespace ns_ExtraWaterData_dtor

// @f4 0x1400c3f10
namespace ns_ExtraWaterData_CompareImpl {
// src: PC_PDB_2019 0x1400c3f10

// The water-current actions of a cell: a block of 16-byte vectors, the block's capacity and its element count.
struct WaterActionArray {
    __m128* pData;         // 0x00
    uint32_t uiCapacity;   // 0x08
    uint32_t uiSize;       // 0x0c
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
    BSExtraData* pNext;        // 0x08
    uint16_t usFlags;          // 0x10
    uint8_t cEtype;            // 0x12
};

class ExtraWaterData : public BSExtraData {
private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
public:
    void* spWater;                        // 0x18 (BSTSmartPointer<BGSWaterUpdateI>)
    WaterActionArray* pCurrentArray;      // 0x20
};

// True when the two components hold different water currents: no array on one side only, a different element
// count, or any action vector whose bytes differ.
bool ExtraWaterData::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraWaterData& other = (const ExtraWaterData&)arCompare;
    bool bDiff = false;
    if (!pCurrentArray || !other.pCurrentArray) {
        if (pCurrentArray || other.pCurrentArray)
            bDiff = true;
    } else if (pCurrentArray->uiSize != other.pCurrentArray->uiSize) {
        bDiff = true;
    } else {
        for (uint32_t i = 0; !bDiff && i < pCurrentArray->uiSize; ++i) {
            __m128 vcomp = pCurrentArray->pData[i];
            __m128 vec = other.pCurrentArray->pData[i];
            bDiff = memcmp(&vcomp, &vec, sizeof(vcomp)) ? 1 : bDiff;
        }
    }
    return bDiff;
}
}   // namespace ns_ExtraWaterData_CompareImpl
