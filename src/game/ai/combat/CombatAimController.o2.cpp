// Functions of game/ai/combat/CombatAimController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <DirectXMath.h>

// @f4 0x140ff9030
namespace ns_CombatAimController_GetClassType {
extern const char string_868[];  // "CombatAimController"
extern unsigned CombatAimController_GetClassType_uiclassType;      // cached class type
extern unsigned CombatAimController_GetClassType_local_static_guard;      // one-time initialization guard

unsigned CombatObjectBase_GenerateClassType(const char* className);  // CombatObjectBase::GenerateClassType

// CombatAimController::GetClassType // src: PDB 1.10.155
// Computes and caches the class type on first use.
unsigned CombatAimController_GetClassType()
{
    unsigned guard = CombatAimController_GetClassType_local_static_guard;
    if ((guard & 1) == 0)
    {
        CombatAimController_GetClassType_local_static_guard = guard | 1;
        CombatAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_868);
        return CombatAimController_GetClassType_uiclassType;
    }
    return CombatAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatAimController_GetClassType

// @f4 0x140ff9070
namespace ns_CombatDisableAimController_GetClassType {
extern uint32_t CombatDisableAimController_GetClassType_local_static_guard;
extern const char string_872[];
extern uint32_t CombatDisableAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatDisableAimController_GetClassType()
{
    if ((CombatDisableAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatDisableAimController_GetClassType_local_static_guard |= 1;
        CombatDisableAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_872);
    }
    return CombatDisableAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatDisableAimController_GetClassType

// @f4 0x140ff90b0
namespace ns_CombatMatchTargetAimController_GetClassType {
extern uint32_t CombatMatchTargetAimController_GetClassType_local_static_guard;
extern const char string_873[];
extern uint32_t CombatMatchTargetAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMatchTargetAimController_GetClassType()
{
    if ((CombatMatchTargetAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatMatchTargetAimController_GetClassType_local_static_guard |= 1;
        CombatMatchTargetAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_873);
    }
    return CombatMatchTargetAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatMatchTargetAimController_GetClassType

// @f4 0x140ff90f0
namespace ns_CombatMeleeAimController_GetClassType {
extern uint32_t CombatMeleeAimController_GetClassType_local_static_guard;
extern const char string_870[];
extern uint32_t CombatMeleeAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMeleeAimController_GetClassType()
{
    if ((CombatMeleeAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatMeleeAimController_GetClassType_local_static_guard |= 1;
        CombatMeleeAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_870);
    }
    return CombatMeleeAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatMeleeAimController_GetClassType

// @f4 0x140ff9130
namespace ns_CombatProjectileAimController_GetClassType {
extern uint32_t CombatProjectileAimController_GetClassType_local_static_guard;
extern const char string_871[];
extern uint32_t CombatProjectileAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatProjectileAimController_GetClassType()
{
    if ((CombatProjectileAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatProjectileAimController_GetClassType_local_static_guard |= 1;
        CombatProjectileAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_871);
    }
    return CombatProjectileAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatProjectileAimController_GetClassType

// @f4 0x140ff9170
namespace ns_CombatProjectileDebugData_GetClassType {
extern uint32_t CombatProjectileDebugData_GetClassType_local_static_guard;
extern const char string_874[];
extern uint32_t CombatProjectileDebugData_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatProjectileDebugData_GetClassType()
{
    if ((CombatProjectileDebugData_GetClassType_local_static_guard & 1) == 0) {
        CombatProjectileDebugData_GetClassType_local_static_guard |= 1;
        CombatProjectileDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_874);
    }
    return CombatProjectileDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatProjectileDebugData_GetClassType

// @f4 0x140ff91b0
namespace ns_CombatTrackTargetAimController_GetClassType {
extern uint32_t CombatTrackTargetAimController_GetClassType_local_static_guard;
extern const char string_869[];
extern uint32_t CombatTrackTargetAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatTrackTargetAimController_GetClassType()
{
    if ((CombatTrackTargetAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatTrackTargetAimController_GetClassType_local_static_guard |= 1;
        CombatTrackTargetAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_869);
    }
    return CombatTrackTargetAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatTrackTargetAimController_GetClassType

// @f4 0x140ff91f0
namespace ns_CombatProjectileDebugData_GetObjectType {
extern uint32_t CombatProjectileDebugData_GetClassType_local_static_guard;
extern const char string_874[];
extern uint32_t CombatProjectileDebugData_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatProjectileDebugData_GetObjectType()
{
    if ((CombatProjectileDebugData_GetClassType_local_static_guard & 1) == 0) {
        CombatProjectileDebugData_GetClassType_local_static_guard |= 1;
        CombatProjectileDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_874);
    }
    return CombatProjectileDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatProjectileDebugData_GetObjectType

// @f4 0x140ff9230
namespace ns_CombatAimController_GetTargetLocation {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* CombatAimController_GetTargetLocation(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_CombatAimController_GetTargetLocation

// @f4 0x140ff9240
namespace ns_CombatProjectileAimController_GetTargetLocation {
// CombatProjectileAimController_GetTargetLocation: returns address of the sub-object at offset 0x80.
// src: reasoned â€” field-address return via a named trailing member.
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28; void* f30; void* f38;
    void* f40; void* f48; void* f50; void* f58; void* f60; void* f68; void* f70; void* f78;
    char value80;
};
void* CombatProjectileAimController_GetTargetLocation(Self* self) { return &self->value80; }
}   // namespace ns_CombatProjectileAimController_GetTargetLocation

// @f4 0x140ff9250
namespace ns_BGSLoadGameBuffer_LoadData_NiPoint2_u_int {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_NiPoint2_u_int(void* apArg1, void* apArg2, void* apArg3)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apArg2, apArg3, 4);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_NiPoint2_u_int

// @f4 0x140ff9260
namespace ns_CombatTargetPtr_QActor {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* CombatTargetPtr_QActor(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_CombatTargetPtr_QActor

// @f4 0x140ff9270
namespace ns_CombatInventory_QActorExtents {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; int f1b8;
    float value;
};

// src: reasoned - field accessor at offset 0x1bc
float CombatInventory_QActorExtents(Self* self)
{
    return self->value;
}
}   // namespace ns_CombatInventory_QActorExtents

// @f4 0x140ff9280
namespace ns_CombatAimController_QEquipIndex {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned char u30;
};

struct Arg1
{
	unsigned int u0;
};

Arg1* CombatAimController_QEquipIndex(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u30;
	return apArg1;
}
}   // namespace ns_CombatAimController_QEquipIndex

// @f4 0x140ff9290
namespace ns_CombatAimController_QFlags {
struct FlagHolder
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t flags;

    bool CombatAimController_QFlags(uint32_t mask) const;
};

bool FlagHolder::CombatAimController_QFlags(uint32_t mask) const
{
    return (flags & mask) == mask;
}
}   // namespace ns_CombatAimController_QFlags

// @f4 0x140ff92a0
namespace ns_CombatState_QTargetInvestigated {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

unsigned int CombatState_QTargetInvestigated(UnkObject* self) {
    return self->unk24;
}
}   // namespace ns_CombatState_QTargetInvestigated

// @f4 0x140ff92b0
namespace ns_CombatState_QTargetLOSLocation {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
};
int CombatState_QTargetLOSLocation(const UnknownRecord* record)
{
    return record->unk2c;
}
}   // namespace ns_CombatState_QTargetLOSLocation

// @f4 0x140ff92c0
namespace ns_CombatState_QTargetLastSeenLocation {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* CombatState_QTargetLastSeenLocation(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_CombatState_QTargetLastSeenLocation

// @f4 0x140ff92d0
namespace ns_CombatState_QTargetLastVisibleLocation {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3C;
};

void* CombatState_QTargetLastVisibleLocation(UnkObject* self) {
    return &self->unk3C;
}
}   // namespace ns_CombatState_QTargetLastVisibleLocation

// @f4 0x140ff92e0
namespace ns_CombatState_QTargetSuspected {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
    uint8_t unk22;
    uint8_t unk23;
};

unsigned int CombatState_QTargetSuspected(UnkObject* self) {
    return self->unk23;
}
}   // namespace ns_CombatState_QTargetSuspected

// @f4 0x140ff92f0
namespace ns_BGSSaveGameBuffer_SaveData_NiPoint2_u_int_u_int {
class NiPoint2
{
public:
    float x;
    float y;
};

// src: PC_PDB_2019 0x140ff92f0
class BGSSaveGameBuffer
{
public:
    void SaveData(const NiPoint2* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);

    void* vtable;                     // 0x00
    char* pBuffer;                    // 0x08
    unsigned int uiBufferSize;        // 0x10
    unsigned int uiBufferPosition;    // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int newSize);  // ExpandBuffer
void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer* buffer, const void* data, unsigned int size, unsigned int elementSize, unsigned int metaData);  // SaveDataEndian

// Writes the point directly when the caller passes its exact size, otherwise saves it element by element.
void BGSSaveGameBuffer::SaveData(const NiPoint2* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
{
    if (auiSize == sizeof(NiPoint2))
    {
        NiPoint2 point = *apData;
        unsigned int newPosition = uiBufferPosition + auiSize;
        if (newPosition > uiBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, newPosition);
        *(NiPoint2*)(pBuffer + uiBufferPosition) = point;
        uiBufferPosition = newPosition;
    }
    else
    {
        BGSSaveGameBuffer_SaveDataEndian(this, apData, auiSize, 4, aiUnusuedMetaDataArg);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_NiPoint2_u_int_u_int

// @f4 0x140ff9380
namespace ns_BSTArray_SetSize_CombatAimController {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_CombatAimController(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_CombatAimController

// @f4 0x140ff9410
namespace ns_BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_SetSize {
struct BSTTupleNiPoint3NiPoint3;  // BSTTuple<NiPoint3,NiPoint3>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<NiPoint3,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPoint3NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleNiPoint3NiPoint3Array::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 24  /* sizeof(BSTTuple<NiPoint3,NiPoint3>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 24  /* sizeof(BSTTuple<NiPoint3,NiPoint3>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_SetSize
