// Functions of shared/ai/PackageDataPatrol in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x1407238d0
namespace ns_TESPatrolPackageData_ctor_PackageDataPatrol {
// src: RTTI
struct TESPatrolPackageData { virtual ~TESPatrolPackageData(); unsigned char m8; unsigned char m9; TESPatrolPackageData(); };
// src: RTTI
TESPatrolPackageData::TESPatrolPackageData() : m8(1), m9(0) {}
}   // namespace ns_TESPatrolPackageData_ctor_PackageDataPatrol

// @f4 0x1407238f0
namespace ns_TESPatrolPackageData_ctor_PACK_PATROL_DATA {
extern unsigned char TESPatrolPackageData_vftable[];

uint64_t TESPatrolPackageData_ctor_PACK_PATROL_DATA(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(TESPatrolPackageData_vftable);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9) = static_cast<uint8_t>((static_cast<uint16_t>(arg2) >> 8));
    return arg1;
}
}   // namespace ns_TESPatrolPackageData_ctor_PACK_PATROL_DATA

// @f4 0x140723910
namespace ns_TESPatrolPackageData_dtor {
// src: RTTI
class TESPackageData
{
public:
    TESPackageData() {}
    virtual ~TESPackageData();

    void TESPatrolPackageData_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void TESPackageData::TESPatrolPackageData_dtor()
{
    this->TESPackageData::TESPackageData();
}
}   // namespace ns_TESPatrolPackageData_dtor

// @f4 0x140723930
namespace ns_TESPatrolPackageData_Copy {
// Copies the patrol data's two flags from another package data, when that is patrol data too.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESForm;

// src: RTTI (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: RTTI (TESPatrolPackageData); its two flags are named by their offset
class TESPatrolPackageData : public TESPackageData
{
public:
    void Copy(TESPackageData* source, TESForm* owner);

    bool unknown008;   // 008
    bool unknown009;   // 009
};

void TESPatrolPackageData::Copy(TESPackageData* source, TESForm* owner)
{
    TESPatrolPackageData* patrol = dynamic_cast<TESPatrolPackageData*>(source);
    if (patrol)
    {
        unknown008 = patrol->unknown008;
        unknown009 = patrol->unknown009;
    }
}
}   // namespace ns_TESPatrolPackageData_Copy

// @f4 0x140723980
namespace ns_TESPatrolPackageData_Compare {
// src: PC_PDB_2019 0x140723980

class TESPackageData {
public:
    virtual void Dummy();
};

class TESPatrolPackageData : public TESPackageData {
public:
    bool bRepeatable;
    bool bStartAtNearestPoint;

    virtual bool Compare(TESPackageData* apCompare);
};

bool TESPatrolPackageData::Compare(TESPackageData* apCompare) {
    TESPatrolPackageData* pOther = dynamic_cast<TESPatrolPackageData*>(apCompare);
    if (!pOther)
        return true;
    if (bRepeatable != pOther->bRepeatable)
        return true;
    return bool(bStartAtNearestPoint != pOther->bStartAtNearestPoint);
}
}   // namespace ns_TESPatrolPackageData_Compare

// @f4 0x1407239e0
namespace ns_TESPatrolPackageData_InitItem {
// src: RTTI .?AVTESPatrolPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESPatrolPackageData {
public:
    virtual void InitItem();  // vtable slot 3
};

// Does nothing in this class.
void TESPatrolPackageData::InitItem()
{
}
}   // namespace ns_TESPatrolPackageData_InitItem

// @f4 0x1407239f0
namespace ns_TESPatrolPackageData_SaveGame {
// A growable byte buffer.
struct ByteBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t capacity);

inline void WriteByte(ByteBuffer* buffer, uint8_t value) {
    uint32_t newSize = buffer->size + 1;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    buffer->data[buffer->size] = value;
    buffer->size = newSize;
}

struct BytePair {
    uint64_t unk00;
    uint8_t first;
    uint8_t second;
};

// Appends both bytes to the buffer.
void TESPatrolPackageData_SaveGame(const BytePair* pair, ByteBuffer* buffer) {
    WriteByte(buffer, pair->first);
    WriteByte(buffer, pair->second);
}
}   // namespace ns_TESPatrolPackageData_SaveGame

// @f4 0x140723a70
namespace ns_TESPatrolPackageData_LoadGame {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* ptr, uint32_t size, uint32_t count);

extern "C" void TESPatrolPackageData_LoadGame(void* self, void* arg)
{
    BGSLoadGameBuffer_LoadDataEndian(arg, reinterpret_cast<uint8_t*>(self) + 8, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(arg, reinterpret_cast<uint8_t*>(self) + 9, 1, 1);
}
}   // namespace ns_TESPatrolPackageData_LoadGame

// @f4 0x140723ac0
namespace ns_PatrolRefData_ctor_PackageDataPatrol {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x8.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x4];
    Member member;

    Holder* PatrolRefData_ctor_PackageDataPatrol();
};

void PackageEventAction_ctor(Member* member);

// Starts the count at 0 and constructs the member.
Holder* Holder::PatrolRefData_ctor_PackageDataPatrol()
{
    count = 0;
    PackageEventAction_ctor(&member);
    return this;
}
}   // namespace ns_PatrolRefData_ctor_PackageDataPatrol

// @f4 0x140723af0
namespace ns_PatrolRefData_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void PackageEventAction_dtor(void*);

void PatrolRefData_dtor(Object* apArg1)
{
    PackageEventAction_dtor(&apArg1->m8);
}
}   // namespace ns_PatrolRefData_dtor

// @f4 0x140723b00
namespace ns_PatrolRefData_ctor_REF_PATROL_DATA {
struct Inner
{
    void PackageEventAction_ctor() throw();
    char data[8];
};

struct Pair
{
    uint32_t value;                 // 0x00
    char pad04[4];
    Inner inner;          // 0x08
};

Pair* PatrolRefData_ctor_REF_PATROL_DATA(Pair* self, const uint32_t* source) throw()
{
    self->value = *source;
    self->inner.PackageEventAction_ctor();
    return self;
}
}   // namespace ns_PatrolRefData_ctor_REF_PATROL_DATA

// @f4 0x140723b30
namespace ns_PatrolRefData_Copy {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
};

void PackageEventAction_Copy(void*, void*);

void PatrolRefData_Copy(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	PackageEventAction_Copy(&apThis->k8, &apArg1->k8);
}
}   // namespace ns_PatrolRefData_Copy

// @f4 0x140723ba0
namespace ns_PatrolRefData_InitItem {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned int u10;
};

void PackageEventAction_InitItem(void*);

void PatrolRefData_InitItem(Object* apThis)
{
	apThis->u10 = 3;
	PackageEventAction_InitItem(&apThis->k8);
}
}   // namespace ns_PatrolRefData_InitItem

// @f4 0x140723bc0
namespace ns_PatrolRefData_GetOnPatrolTopicInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void PackageEventAction_GetTopicInfo(void*);

void PatrolRefData_GetOnPatrolTopicInfo(Object* apArg1)
{
    PackageEventAction_GetTopicInfo(&apArg1->m8);
}
}   // namespace ns_PatrolRefData_GetOnPatrolTopicInfo

// @f4 0x140723bd0
namespace ns_TESPatrolPackageData_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESPackageData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESPatrolPackageData_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESPackageData_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_TESPatrolPackageData_scalar_deleting_dtor
