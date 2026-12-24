// Functions of bsanimation/BShkbSaveLoadUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x14172d000
namespace ns_BShkbUtils_SavedStateMachineData_ctor_char_SubgraphIdentifier_int_u_int_u_int_u_int_u_int {
struct TextureRegion
{
    const char* name;
    void* texture;
    uint32_t flags;
    uint16_t left;
    uint16_t top;
    uint16_t right;
    uint16_t bottom;
};

void BSFixedString_ctor_char(const char** name, const char* text);

TextureRegion* BShkbUtils_SavedStateMachineData_ctor_char_SubgraphIdentifier_int_u_int_u_int_u_int_u_int(TextureRegion* region, const char* name, void* const* texture,
                             uint32_t flags, uint16_t left, uint16_t top,
                             uint16_t right, uint16_t bottom)
{
    BSFixedString_ctor_char(&region->name, name);
    region->texture = *texture;
    region->flags = flags;
    region->left = left;
    region->top = top;
    region->right = right;
    region->bottom = bottom;
    return region;
}
}   // namespace ns_BShkbUtils_SavedStateMachineData_ctor_char_SubgraphIdentifier_int_u_int_u_int_u_int_u_int

// @f4 0x141731020
namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_u_int {
// BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_u_int: initialises an empty scrap-heap array and reserves room for a_count
// 252-byte elements.

void BSTArrayBase_ctor(BSTArrayBase* a_base);
void BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count,
                   uint32_t a_itemSize);

struct ScrapEntryArray
{
    ScrapEntryArray* BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_u_int(uint32_t a_count);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

ScrapEntryArray* ScrapEntryArray::BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_u_int(uint32_t a_count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 0xfc);
    return this;
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_u_int

// @f4 0x141731090
namespace ns_BSTArray_ctor_BShkbSaveLoadUtils {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>
class BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray* BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 252  /* sizeof(BShkbUtils::SavedLookAtModifierBoneData) */);
    return this;
}
}   // namespace ns_BSTArray_ctor_BShkbSaveLoadUtils

// @f4 0x141731100
namespace ns_BSTTuple_BSFixedString_short_ctor {
void BSFixedString_ctor_BSFixedString(void* object, void* source);

struct Object {
    void* unk00;          // 00
    unsigned short value; // 08
};

// src: reasoned; copies the base part (BSFixedString_ctor_BSFixedString), then the 16-bit value; returns the object. Name unknown.
Object* BSTTuple_BSFixedString_short_ctor(Object* object, void* source, const unsigned short* value)
{
    BSFixedString_ctor_BSFixedString(object, source);
    object->value = *value;
    return object;
}
}   // namespace ns_BSTTuple_BSFixedString_short_ctor

// @f4 0x141731130
namespace ns_BSTTuple_BSFixedString_float_ctor_BSTTuple_BSFixedString_float {
void BSFixedString_ctor_BSFixedString(void*, void*);

void* BSTTuple_BSFixedString_float_ctor(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_float_ctor_BSTTuple_BSFixedString_float

// @f4 0x141731160
namespace ns_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData {
// The engine's fixed-size string handle; only its copy constructor matters here.
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);

    unsigned char m_pad_0000[8];            // +0x00
};

namespace BShkbUtils
{
struct ClipGeneratorSaveData
{
    BSFixedString m_name;                   // +0x00
    int m_value;                            // +0x08
};
}

template <class A, class B>
struct BSTTuple
{
    A First;                                // +0x00
    B Second;                               // +0x08

    BSTTuple(const BSTTuple& arOtherPair)
        : First(arOtherPair.First), Second(arOtherPair.Second)
    {
    }
};

template struct BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>;
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData

// @f4 0x1417311a0
namespace ns_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor_BSFixedString_BShkbUtils_ClipGeneratorSaveData {
// Initializes a name/value entry: copies a_name into +0x00, and a_source's string and 32-bit value into +0x08/+0x10.

struct BSFixedString
{
	void BSFixedString_ctor_BSFixedString(const BSFixedString& a_source);

	const char* data;  // 00
};

struct NamedValue
{
	void Copy(const NamedValue& a_source)
	{
		name.BSFixedString_ctor_BSFixedString(a_source.name);
		value = a_source.value;
	}

	BSFixedString name;  // 00
	uint32_t value;      // 08
};

struct NamedEntry
{
	NamedEntry* BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor(const BSFixedString& a_name, const NamedValue& a_source);

	BSFixedString name;  // 00
	NamedValue value;    // 08
};

NamedEntry* NamedEntry::BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor(const BSFixedString& a_name, const NamedValue& a_source)
{
	name.BSFixedString_ctor_BSFixedString(a_name);
	value.Copy(a_source);
	return this;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor_BSFixedString_BShkbUtils_ClipGeneratorSaveData

// @f4 0x1417311e0
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);

    const char* pData;
};

struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

namespace BShkbUtils
{
// Saved direct-at modifier state, copied as a plain 0x88-byte value.
struct SavedDirectAtModifierData
{
    NiPoint4 kTargetPosition;
    NiPoint4 kSourcePosition;
    NiPoint4 kUpAxis;
    NiPoint4 kForwardAxis;
    NiPoint4 kRightAxis;
    NiPoint4 kCurrentHeadDirection;
    NiPoint4 kCurrentEyeDirection;
    NiPoint4 kSmoothedTarget;
    uint32_t uiTargetHandle;
    float fGain;
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;

    BSTTuple(const BSTTuple& arOtherPair);
};

// src: PC_PDB_2019 0x1417311e0
template <>
BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>::BSTTuple(const BSTTuple& arOtherPair)
    : First(arOtherPair.First), Second(arOtherPair.Second)
{
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData

// @f4 0x141731290
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& arString);
	~BSFixedString();

	void* pData;
};

namespace BShkbUtils
{
	struct SavedHavokVectorData
	{
		float fData[4];
	};

	struct SavedHavokQsTransformData
	{
		SavedHavokVectorData Translation;
		SavedHavokVectorData Rotation;
		SavedHavokVectorData Scale;
	};

	struct SavedDirectAtModifierData
	{
		bool bFirstModify;
		float fHeadingOffset;
		float fPitchOffset;
		bool bUseSourceBonePoseCapture;
		float fSourceBonePoseGain;
		SavedHavokQsTransformData SourceBonePoseCapture;
		SavedHavokQsTransformData SourceBonePose;
		SavedHavokVectorData SourceBoneDirWS;
		bool SnapToTarget;
	};
}

template <class T1, class T2>
class BSTTuple
{
public:
	BSTTuple(const T1& arFirst, const T2& arSecond);

	T1 First;
	T2 Second;
};

// src: PC_PDB_2019 0x141731290
template <class T1, class T2>
BSTTuple<T1, T2>::BSTTuple(const T1& arFirst, const T2& arSecond) :
	First(arFirst),
	Second(arSecond)
{
}

template class BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>;
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData

// @f4 0x141731350
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLayerGeneratorData_ctor {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTTuple_BSFixedString_BShkbUtils_SavedLayerGeneratorData_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLayerGeneratorData_ctor

// @f4 0x141731380
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData {
uint64_t BSFixedString_ctor_BSFixedString();
uint64_t BSTArray_ctor_BShkbAnimationGraph_6(uint64_t, uint64_t);

uint64_t BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData(uint64_t arg1, uint64_t arg2)
{
    BSFixedString_ctor_BSFixedString();
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x9);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg2 + 0xa);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value8;
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value10));
    BSTArray_ctor_BShkbAnimationGraph_6(arg1 + 0x18, arg2 + 0x18);
    BSTArray_ctor_BShkbAnimationGraph_6(arg1 + 0x38, arg2 + 0x38);
    return arg1;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData

// @f4 0x1417313e0
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor_BSFixedString_BShkbUtils_SavedLookAtModifierData {
extern "C" void BSFixedString_ctor_BSFixedString(void* self);
extern "C" void BSTArray_ctor_BShkbAnimationGraph_6(void* dst, void* src);

struct Cls {
    uint8_t unk00[8];
    uint8_t b08;
    uint8_t b09;
    uint8_t b0a;
    uint8_t pad0b;
    uint32_t d0c;
    uint8_t b10;
    uint8_t unk_field_1[7];
    uint8_t unk18[0x20];
    uint8_t unk38[0x20];
};

struct Src {
    uint8_t b00;
    uint8_t b01;
    uint8_t b02;
    uint8_t pad03;
    uint32_t d04;
    uint8_t b08;
    uint8_t unk_field_2[7];
    uint8_t unk10[0x20];
    uint8_t unk30[0x20];
};

extern "C" Cls* BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor_BSFixedString_BShkbUtils_SavedLookAtModifierData(Cls* self, void* a2, Src* src)
{
    BSFixedString_ctor_BSFixedString(self);
    self->b08 = src->b00;
    self->b09 = src->b01;
    self->b0a = src->b02;
    self->d0c = src->d04;
    self->b10 = src->b08;
    BSTArray_ctor_BShkbAnimationGraph_6(self->unk18, src->unk10);
    BSTArray_ctor_BShkbAnimationGraph_6(self->unk38, src->unk30);
    return self;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor_BSFixedString_BShkbUtils_SavedLookAtModifierData

// @f4 0x141731440
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData_ctor {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    void* pData;
};

namespace BShkbUtils {
struct SavedManualSelectorGeneratorData
{
    BSFixedString CurrentGeneratorName;
    short CurrentGeneratorIndex;
    uint16_t ActiveTransitionInfoArrayIndex;
    uint16_t NumActiveTransitions;
};
}

template <class T, class U>
struct BSTTuple
{
    BSTTuple(const T& arFirst, const U& arSecond);
    T First;
    U Second;
};

// src: PC_PDB_2019 0x141731440
BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>::BSTTuple(
    const BSFixedString& arFirst,
    const BShkbUtils::SavedManualSelectorGeneratorData& arSecond)
    : First(arFirst), Second(arSecond)
{
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData_ctor

// @f4 0x1417314a0
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData {
// src: PDB 1.10.155
struct SavedPoseMatchingGenData
{
    int iCurrentMatch;
    int iBestMatch;
    float fTimeSinceBetterMatch;
    float fError;
    __int16 sMode;
    bool bResetCurrentMatchLocalTime;
};

// src: PDB 1.10.155
struct BSTTuple_BSFixedString_SavedPoseMatchingGenData
{
    BSFixedString First;
    SavedPoseMatchingGenData Second;
};

// src: PDB 1.10.155 (BSFixedString::BSFixedString(const BSFixedString&))
void BSFixedString_ctor_BSFixedString(BSFixedString* apThis, const BSFixedString* apOther);

typedef BSTTuple_BSFixedString_SavedPoseMatchingGenData Tuple;

Tuple* BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData(Tuple* apThis, const Tuple* apOtherPair)
{
    BSFixedString_ctor_BSFixedString(&apThis->First, &apOtherPair->First);
    apThis->Second = apOtherPair->Second;
    return apThis;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData

// @f4 0x1417314f0
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor_BSFixedString_BShkbUtils_SavedPoseMatchingGenData {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString_141631770 {
    void* data;
};

struct Struct {
    BSFixedString_141631770 name;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" Struct* BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor_BSFixedString_BShkbUtils_SavedPoseMatchingGenData(Struct* self, const BSFixedString_141631770* name, const uint32_t* src)
{
    BSFixedString_ctor_BSFixedString(&self->name, name);
    self->unk08 = src[0];
    self->unk0c = src[1];
    self->unk10 = src[2];
    self->unk14 = src[3];
    self->unk18 = src[4];
    return self;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor_BSFixedString_BShkbUtils_SavedPoseMatchingGenData

// @f4 0x141731530
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    const char* data;
};

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString Name;
    void* pData;
    uint32_t uiValue;
    uint16_t usA;
    uint16_t usB;
    uint16_t usC;
    uint16_t usD;
};
}

template <class A, class B>
struct BSTTuple {
    A First;
    B Second;
    BSTTuple(const BSTTuple& arOtherPair);
};

// src: PC_PDB_2019 0x141731530
template <class A, class B>
BSTTuple<A, B>::BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

template BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTTuple(const BSTTuple&);
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData

// @f4 0x1417315a0
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_ctor_BSFixedString_BShkbUtils_SavedStateMachineData {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    const char* data;
};

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString Name;
    void* pData;
    uint32_t uiValue;
    uint16_t usA;
    uint16_t usB;
    uint16_t usC;
    uint16_t usD;
};
}

template <class A, class B>
struct BSTTuple {
    A First;
    B Second;
    BSTTuple(const A& arFirst, const B& arSecond);
};

// src: PC_PDB_2019 0x1417315a0
template <class A, class B>
BSTTuple<A, B>::BSTTuple(const A& arFirst, const B& arSecond) : First(arFirst), Second(arSecond) {}

template BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTTuple(const BSFixedString&, const BShkbUtils::SavedStateMachineData&);
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_ctor_BSFixedString_BShkbUtils_SavedStateMachineData

// @f4 0x141731610
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData {
struct Object {
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    void BSFixedString_ctor_BSFixedString(Object*);
    Object* BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData(Object*);
};
Object* Object::BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData(Object* other) {
    BSFixedString_ctor_BSFixedString(other);
    unk08 = other->unk08;
    unk0c = other->unk0c;
    unk10 = other->unk10;
    unk14 = other->unk14;
    unk18 = other->unk18;
    unk1c = other->unk1c;
    unk20 = other->unk20;
    unk24 = other->unk24;
    unk28 = other->unk28;
    unk2c = other->unk2c;
    unk30 = other->unk30;
    unk34 = other->unk34;
    unk38 = other->unk38;
    unk3c = other->unk3c;
    unk40 = other->unk40;
    unk44 = other->unk44;
    unk48 = other->unk48;
    unk4c = other->unk4c;
    unk50 = other->unk50;
    unk54 = other->unk54;
    unk58 = other->unk58;
    unk5c = other->unk5c;
    unk60 = other->unk60;
    unk64 = other->unk64;
    unk68 = other->unk68;
    unk6c = other->unk6c;
    return this;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData

// @f4 0x1417316d0
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BSFixedString_BShkbUtils_SavedTweenerModifierData {
struct Source {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
};
struct Object {
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    void BSFixedString_ctor_BSFixedString(void*);
    Object* BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BSFixedString_BShkbUtils_SavedTweenerModifierData(void*, Source*);
};
Object* Object::BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BSFixedString_BShkbUtils_SavedTweenerModifierData(void* base, Source* source) {
    BSFixedString_ctor_BSFixedString(base);
    unk08 = source->unk00;
    unk0c = source->unk04;
    unk10 = source->unk08;
    unk14 = source->unk0c;
    unk18 = source->unk10;
    unk1c = source->unk14;
    unk20 = source->unk18;
    unk24 = source->unk1c;
    unk28 = source->unk20;
    unk2c = source->unk24;
    unk30 = source->unk28;
    unk34 = source->unk2c;
    unk38 = source->unk30;
    unk3c = source->unk34;
    unk40 = source->unk38;
    unk44 = source->unk3c;
    unk48 = source->unk40;
    unk4c = source->unk44;
    unk50 = source->unk48;
    unk54 = source->unk4c;
    unk58 = source->unk50;
    unk5c = source->unk54;
    unk60 = source->unk58;
    unk64 = source->unk5c;
    unk68 = source->unk60;
    unk6c = source->unk64;
    return this;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BSFixedString_BShkbUtils_SavedTweenerModifierData

// @f4 0x141731810
namespace ns_BShkbUtils_ClipGeneratorSaveData_ctor_BSFixedString_float {
uint64_t BSFixedString_ctor_BSFixedString();

uint64_t BShkbUtils_ClipGeneratorSaveData_ctor_BSFixedString_float(uint64_t arg1, uint64_t arg2, float arg3)
{
    BSFixedString_ctor_BSFixedString();
    *reinterpret_cast<float*>(arg1 + 0x8) = arg3;
    return arg1;
}
}   // namespace ns_BShkbUtils_ClipGeneratorSaveData_ctor_BSFixedString_float

// @f4 0x141731a30
namespace ns_BShkbUtils_SavedActiveTransitionInfo_ctor_BShkbUtils_SavedActiveTransitionInfo {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint64_t BShkbUtils_SavedActiveTransitionInfo_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    BSFixedString_ctor_BSFixedString((arg1 + 8), (arg2 + 8));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value4;
    BSFixedString_ctor_BSFixedString(arg1 + 0x18, arg2 + 0x18);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value7;
    BSFixedString_ctor_BSFixedString(arg1 + 0x28, arg2 + 0x28);
    BSFixedString_ctor_BSFixedString(arg1 + 0x30, arg2 + 0x30);
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value13;
    const uint16_t value15 = *reinterpret_cast<const uint16_t*>(arg2 + 0x40);
    *reinterpret_cast<uint16_t*>(arg1 + 0x40) = static_cast<uint16_t>(static_cast<uint32_t>(value15));
    const uint16_t value17 = *reinterpret_cast<const uint16_t*>(arg2 + 0x42);
    *reinterpret_cast<uint16_t*>(arg1 + 0x42) = static_cast<uint16_t>(static_cast<uint32_t>(value17));
    const uint16_t value19 = *reinterpret_cast<const uint16_t*>(arg2 + 0x44);
    *reinterpret_cast<uint16_t*>(arg1 + 0x44) = static_cast<uint16_t>(static_cast<uint32_t>(value19));
    const uint8_t value21 = *reinterpret_cast<const uint8_t*>(arg2 + 0x46);
    *reinterpret_cast<uint8_t*>(arg1 + 0x46) = static_cast<uint8_t>(static_cast<uint32_t>(value21));
    const uint8_t value23 = *reinterpret_cast<const uint8_t*>(arg2 + 0x47);
    *reinterpret_cast<uint8_t*>(arg1 + 0x47) = static_cast<uint8_t>(static_cast<uint32_t>(value23));
    return arg1;
}
}   // namespace ns_BShkbUtils_SavedActiveTransitionInfo_ctor_BShkbUtils_SavedActiveTransitionInfo

// @f4 0x141731ad0
namespace ns_BShkbUtils_SavedDirectAtModifierData_ctor {
// BShkbUtils_SavedDirectAtModifierData_ctor: constructor-style initializer that copies nine arguments into
// a fixed object layout. The three array blocks are copied with memcpy_s.
struct BShkbUtils_SavedDirectAtModifierData_ctor {
    char flag;
    float first;
    float second;
    char mode;
    float third;
    char blockA[0x30];
    char blockB[0x30];
    char blockC[0x10];
    char tail;

    BShkbUtils_SavedDirectAtModifierData_ctor(char aFlag, float aFirst, float aSecond,
                  char aMode, float aThird,
                  const void* aBlockA, const void* aBlockB,
                  const void* aBlockC, char aTail);
};

BShkbUtils_SavedDirectAtModifierData_ctor::BShkbUtils_SavedDirectAtModifierData_ctor(char aFlag, float aFirst, float aSecond,
                             char aMode, float aThird,
                             const void* aBlockA, const void* aBlockB,
                             const void* aBlockC, char aTail)
{
    flag = aFlag;
    first = aFirst;
    second = aSecond;
    mode = aMode;
    third = aThird;
    memcpy_s(blockA, 0x30, aBlockA, 0x30);
    memcpy_s(blockB, 0x30, aBlockB, 0x30);
    memcpy_s(blockC, 0x10, aBlockC, 0x10);
    tail = aTail;
}
}   // namespace ns_BShkbUtils_SavedDirectAtModifierData_ctor

// @f4 0x141731b60
namespace ns_BShkbUtils_SavedHavokQsTransformData_ctor {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 48-byte value block
struct Block {
    char data[48];
};

// src: CRT import (memcpy_s); copies the block (a copy constructor) and returns the destination. Name unknown.
Block* BShkbUtils_SavedHavokQsTransformData_ctor(Block* destination, const Block* source)
{
    memcpy_s(destination, 48, source, 48);
    return destination;
}
}   // namespace ns_BShkbUtils_SavedHavokQsTransformData_ctor

// @f4 0x141731b90
namespace ns_BShkbUtils_SavedHavokQuaternionData_ctor {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block {
    char data[16];
};

// src: CRT import (memcpy_s); copies the block (a copy constructor) and returns the destination. Name unknown.
Block* BShkbUtils_SavedHavokQuaternionData_ctor(Block* destination, const Block* source)
{
    memcpy_s(destination, 16, source, 16);
    return destination;
}
}   // namespace ns_BShkbUtils_SavedHavokQuaternionData_ctor

// @f4 0x141731bc0
namespace ns_BShkbUtils_SavedHavokVectorData_ctor {
// A 16-byte value copied byte for byte (a copy assignment written through memcpy_s).
struct Block16
{
	unsigned int m_word00;
	unsigned int m_word04;
	unsigned int m_word08;
	unsigned int m_word0C;

	Block16* BShkbUtils_SavedHavokVectorData_ctor(const Block16* a_source);
};

Block16* Block16::BShkbUtils_SavedHavokVectorData_ctor(const Block16* a_source)
{
	memcpy_s(this, sizeof(Block16), a_source, sizeof(Block16));
	return this;
}
}   // namespace ns_BShkbUtils_SavedHavokVectorData_ctor

// @f4 0x141731bf0
namespace ns_BShkbUtils_SavedIntervalTransitionInfo_ctor_BShkbUtils_SavedIntervalTransitionInfo {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint64_t BShkbUtils_SavedIntervalTransitionInfo_ctor_BShkbUtils_SavedIntervalTransitionInfo(uint64_t arg1, uint64_t arg2)
{
    BSFixedString_ctor_BSFixedString(arg1, arg2);
    BSFixedString_ctor_BSFixedString(arg1 + 0x8, arg2 + 0x8);
    const uint8_t value341 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value341));
    const uint8_t value411 = *reinterpret_cast<const uint8_t*>(arg2 + 0x11);
    *reinterpret_cast<uint8_t*>(arg1 + 0x11) = static_cast<uint8_t>(static_cast<uint32_t>(value411));
    const uint8_t value481 = *reinterpret_cast<const uint8_t*>(arg2 + 0x12);
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = static_cast<uint8_t>(static_cast<uint32_t>(value481));
    return arg1;
}
}   // namespace ns_BShkbUtils_SavedIntervalTransitionInfo_ctor_BShkbUtils_SavedIntervalTransitionInfo

// @f4 0x141731c40
namespace ns_BShkbUtils_SavedLayerData_ctor_BSFixedString_float_u_char {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct Cls {
    void* unk00;
    float unk08;
    uint8_t unk0c;
};

extern "C" Cls* BShkbUtils_SavedLayerData_ctor_BSFixedString_float_u_char(Cls* self, const void* src, float value, uint8_t flag)
{
    BSFixedString_ctor_BSFixedString(self, src);
    self->unk0c = flag;
    self->unk08 = value;
    return self;
}
}   // namespace ns_BShkbUtils_SavedLayerData_ctor_BSFixedString_float_u_char

// @f4 0x141731c90
namespace ns_BShkbUtils_SavedLookAtModifierBoneData_ctor_BShkbSaveLoadUtils {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member2c_Object
{
	char data[0x30];
};

struct Member5c_Object
{
	char data[0x30];
};

struct Member94_Object
{
	char data[0x30];
};

struct Memberc4_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	float f20;
	float f24;
	float f28;
	Member2c_Object k2c;
	Member5c_Object k5c;
	float f8c;
	float f90;
	Member94_Object k94;
	Memberc4_Object kc4;
	float ff4;
	float ff8;
};

extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

Object* BShkbUtils_SavedLookAtModifierBoneData_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, float afArg3, float afArg4, float afArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7, float afArg8, float afArg9, unsigned __int64 auiArg10, unsigned __int64 auiArg11, float afArg12, float afArg13)
{
	memcpy_s(apThis, 0x10, (const void*)auiArg1, 0x10);
	memcpy_s(&apThis->k10, 0x10, (const void*)auiArg2, 0x10);
	apThis->f20 = afArg3;
	apThis->f24 = afArg4;
	apThis->f28 = afArg5;
	memcpy_s(&apThis->k2c, 0x30, (const void*)auiArg6, 0x30);
	memcpy_s(&apThis->k5c, 0x30, (const void*)auiArg7, 0x30);
	apThis->f8c = afArg8;
	apThis->f90 = afArg9;
	memcpy_s(&apThis->k94, 0x30, (const void*)auiArg10, 0x30);
	memcpy_s(&apThis->kc4, 0x30, (const void*)auiArg11, 0x30);
	apThis->ff4 = afArg12;
	apThis->ff8 = afArg13;
	return apThis;
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierBoneData_ctor_BShkbSaveLoadUtils

// @f4 0x141731db0
namespace ns_BShkbUtils_SavedLookAtModifierData_ctor_BShkbSaveLoadUtils {
struct Sub { char data[0x20]; };

struct Obj
{
    uint8_t a;          // 0x00
    uint8_t b;          // 0x01
    uint8_t c;          // 0x02
    char pad03;
    float f;            // 0x04
    uint8_t d;          // 0x08
    char pad09[7];
    Sub s1;   // 0x10
    Sub s2;   // 0x30
};

void BSTArray_ctor_BShkbAnimationGraph_6(Sub* self, void* arg) throw();

Obj* BShkbUtils_SavedLookAtModifierData_ctor_BShkbSaveLoadUtils(Obj* self, uint8_t a, uint8_t b, uint8_t c, float f, uint8_t d, void* p1, void* p2)
{
    self->a = a;
    self->b = b;
    self->f = f;
    self->d = d;
    self->c = c;
    BSTArray_ctor_BShkbAnimationGraph_6(&self->s1, p1);
    BSTArray_ctor_BShkbAnimationGraph_6(&self->s2, p2);
    return self;
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierData_ctor_BShkbSaveLoadUtils

// @f4 0x141731e00
namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_ctor_BSFixedString_short_u_int_u_int {
// src: PC_PDB_2019 0x141731e00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BSFixedString
{
public:
    BSFixedString(BSFixedString const&);
    ~BSFixedString();

    uint8_t data[0x8];
};

namespace BShkbUtils {
class SavedManualSelectorGeneratorData
{
public:
    SavedManualSelectorGeneratorData(BSFixedString const&, short, unsigned int, unsigned int);

    BSFixedString CurrentGeneratorName;   // 00
    short CurrentGeneratorIndex;   // 08
    unsigned short ActiveTransitionInfoArrayIndex;   // 0A
    unsigned short NumActiveTransitions;   // 0C
};
}


BShkbUtils::SavedManualSelectorGeneratorData::SavedManualSelectorGeneratorData(BSFixedString const& arCurrentGeneratorName, short aCurrentGeneratorIndex, unsigned int aActiveTransitionInfoArrayIndex, unsigned int aNumActiveTransitions)
    : CurrentGeneratorName(arCurrentGeneratorName), CurrentGeneratorIndex((short)aCurrentGeneratorIndex), ActiveTransitionInfoArrayIndex((unsigned short)aActiveTransitionInfoArrayIndex), NumActiveTransitions((unsigned short)aNumActiveTransitions)
{
}
}   // namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_ctor_BSFixedString_short_u_int_u_int

// @f4 0x141731ec0
namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_dtor_BShkbSaveLoadUtils {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_dtor_BShkbSaveLoadUtils

// @f4 0x141731f40
namespace ns_hkbStateMachine_ActiveTransitionInfo_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkbStateMachine_ActiveTransitionInfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hkbStateMachine_ActiveTransitionInfo_operator_delete

// @f4 0x141731f80
namespace ns_hkbPoseMatchingGeneratorInternalState_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbPoseMatchingGeneratorInternalState_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbPoseMatchingGeneratorInternalState_operator_delete

// @f4 0x141733750
namespace ns_hkbStateMachine_ActiveTransitionInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbStateMachine_ActiveTransitionInfo_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hkbStateMachine_ActiveTransitionInfo_scalar_deleting_dtor(void* p, uint32_t flags) {
    hkbStateMachine_ActiveTransitionInfo_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x28);
    }
    return p;
}
}   // namespace ns_hkbStateMachine_ActiveTransitionInfo_scalar_deleting_dtor

// @f4 0x1417337a0
namespace ns_SaveDataRestoreFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVSaveDataRestoreFunctor@?A0x0be10260@@; in an anonymous namespace in the original)
class SaveDataRestoreFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~SaveDataRestoreFunctor() {}
};

// src: RTTI (slot 0 of SaveDataRestoreFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SaveDataRestoreFunctor* object, unsigned int flags)
{
    object->SaveDataRestoreFunctor::~SaveDataRestoreFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_SaveDataRestoreFunctor_scalar_deleting_dtor

// @f4 0x1417337f0
namespace ns_hkbPoseMatchingGeneratorInternalState_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbPoseMatchingGeneratorInternalState_scalar_deleting_dtor

// @f4 0x141733900
namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData {
extern void BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor(uint64_t, uint64_t);
extern uint64_t BSTObjectArena_Reserve_BShkbSaveLoadUtils_2(void);

int BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = BSTObjectArena_Reserve_BShkbSaveLoadUtils_2();
  if (value1 != 0) {
    BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData

// @f4 0x141733a30
namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData {
extern void BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_ctor(uint64_t, uint64_t);
extern uint64_t BSTObjectArena_Reserve_BShkbSaveLoadUtils_7(void);

int BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = BSTObjectArena_Reserve_BShkbSaveLoadUtils_7();
  if (value1 != 0) {
    BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData

// @f4 0x141733a70
namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData {
extern void BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData(uint64_t, uint64_t);
extern uint64_t BSTObjectArena_Reserve_BShkbSaveLoadUtils_8(void);

int BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = BSTObjectArena_Reserve_BShkbSaveLoadUtils_8();
  if (value1 != 0) {
    BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData

// @f4 0x141733b00
namespace ns_BSTObjectArena_Add_BShkbUtils_SavedActiveTransitionInfo {
extern void BShkbUtils_SavedActiveTransitionInfo_ctor(uint64_t, uint64_t);
extern uint64_t BSTObjectArena_Reserve_BShkbSaveLoadUtils_10(void);

int BSTObjectArena_Add_BShkbUtils_SavedActiveTransitionInfo(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = BSTObjectArena_Reserve_BShkbSaveLoadUtils_10();
  if (value1 != 0) {
    BShkbUtils_SavedActiveTransitionInfo_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace ns_BSTObjectArena_Add_BShkbUtils_SavedActiveTransitionInfo

// @f4 0x141733b40
namespace ns_BSTObjectArena_Add_BShkbUtils_SavedIntervalTransitionInfo {
class BSFixedString {
public:
    const char* pData;
    BSFixedString(const BSFixedString& other);
};

namespace BShkbUtils {
struct SavedIntervalTransitionInfo {
    BSFixedString ToStateName;
    BSFixedString EventName;
    bool bWildcardTransition;
    bool bInsideInitiateInterval;
    bool bInsideTriggerInterval;
};
}  // namespace BShkbUtils

struct BSTObjectArena {
    char pad0[0x38];
    unsigned int Size;
};

extern "C" void* BSTObjectArena_Reserve_BShkbSaveLoadUtils_11(BSTObjectArena* arena);

extern "C" unsigned int BSTObjectArena_Add_BShkbUtils_SavedIntervalTransitionInfo(BSTObjectArena* arena,
                                      const BShkbUtils::SavedIntervalTransitionInfo& arElem) {
    BShkbUtils::SavedIntervalTransitionInfo* slot =
        (BShkbUtils::SavedIntervalTransitionInfo*)BSTObjectArena_Reserve_BShkbSaveLoadUtils_11(arena);
    if (slot) {
        slot->ToStateName.BSFixedString::BSFixedString(arElem.ToStateName);
        slot->EventName.BSFixedString::BSFixedString(arElem.EventName);
        slot->bWildcardTransition = arElem.bWildcardTransition;
        slot->bInsideInitiateInterval = arElem.bInsideInitiateInterval;
        slot->bInsideTriggerInterval = arElem.bInsideTriggerInterval;
    }
    return arena->Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_BShkbUtils_SavedIntervalTransitionInfo

// @f4 0x141733bb0
namespace ns_IAnimationClipLoaderSingleton_CheckLoadingClip {
struct QueryResult
{
    QueryResult() {}
    uint8_t flag;
};

struct Manager
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual QueryResult unk20(void* arg2, void* arg3);
};

extern Manager* IAnimationClipLoaderSingleton_pInstance;

QueryResult IAnimationClipLoaderSingleton_CheckLoadingClip(void* arg2, void* arg3)
{
    QueryResult result;
    Manager* manager = IAnimationClipLoaderSingleton_pInstance;
    if (manager != 0 && manager->unk20(arg2, arg3).flag == 0)
        result.flag = 0;
    else
        result.flag = 1;
    return result;
}
}   // namespace ns_IAnimationClipLoaderSingleton_CheckLoadingClip

// @f4 0x141733c10
namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void BSTScatterTableKernel_GetAt_BShkbSaveLoadUtils_2(Object3*, void*, int, void*, void*);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(void*, void*, int);

void BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData(Object2* apArg1, Object* apArg2, void* apArg3)
{
    int tmp;
    Object3* sub = (Object3*)&apArg1->m8;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&tmp, apArg2->m0, 0);
    BSTScatterTableKernel_GetAt_BShkbSaveLoadUtils_2(sub, sub->m20, tmp, apArg2, apArg3);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData

// @f4 0x141733c70
namespace ns_BSTScatterTableKernel_GetAt_BShkbSaveLoadUtils_3 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_BShkbSaveLoadUtils_3(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbSaveLoadUtils_3

// @f4 0x141733d20
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedLayerGeneratorData {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedLayerGeneratorData(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedLayerGeneratorData

// @f4 0x141733dc0
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData {
extern void BSTScatterTableKernel_GetAt_BShkbSaveLoadUtils_2(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData(int64_t argument1,uint64_t *argument2,uint64_t argument3)
{
  uint32_t buffer8 [2];

  BSCRC32_GenerateCRC_u_int_u_int64_u_int((uint64_t)(buffer8), (uint64_t)(*argument2), (uint64_t)(0));
  BSTScatterTableKernel_GetAt_BShkbSaveLoadUtils_2((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData

// @f4 0x141733f00
namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils {
// src: PC_PDB_2019 0x141733f00

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_BShkbSaveLoadUtils(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x200;
    const uint32_t elem = 0x10;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils

// @f4 0x141733f90
namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_2 {
class BSFixedString
{
public:
    const char* pString;
};

namespace BShkbUtils {
struct ClipGeneratorSaveData
{
    char data[0x10];
};
}

template <class K, class V>
struct BSTTuple
{
    K first;
    V second;
};

class BSTObjectArenaScrapAlloc
{
public:
    void* pHeap;
    void* Allocate(unsigned int aSize) const;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x141733f90
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32>;
}   // namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_2

// @f4 0x141734020
namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_3 {
struct PoolBlock {
    uint8_t unk0000[0x90];
};

struct PoolChunk {
    uint8_t unk0000[0x1200];
    PoolChunk* next;
};

struct Pool {
    uint8_t unk00[0x10];
    PoolChunk** tailSlot;
    PoolChunk* currentChunk;
    PoolChunk* freeChunk;
    PoolChunk* nextBlock;
    PoolChunk* lastChunk;
    uint32_t unk38;
};

void* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);

PoolBlock* BSTObjectArena_Reserve_BShkbSaveLoadUtils_2(Pool* pool)
{
    PoolChunk* chunk = pool->currentChunk;
    if (chunk != 0 && pool->nextBlock != (PoolChunk*)((uint8_t*)chunk + 0x1200))
    {
    }
    else
    {
        PoolChunk* freeChunk = pool->freeChunk;
        if (freeChunk != 0)
        {
            pool->freeChunk = freeChunk->next;
            chunk = freeChunk;
        }
        else
        {
            chunk = (PoolChunk*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x1208);
        }

        if (chunk != 0)
        {
            PoolChunk** link = &chunk->next;
            *link = 0;
            *pool->tailSlot = chunk;
            pool->tailSlot = link;
        }

        pool->currentChunk = chunk;
        pool->nextBlock = chunk;
        if (pool->lastChunk == 0)
            pool->lastChunk = chunk;
    }

    PoolBlock* block = (PoolBlock*)pool->nextBlock;
    ++pool->unk38;
    pool->nextBlock = (PoolChunk*)((uint8_t*)block + 0x90);
    return block;
}
}   // namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_3

// @f4 0x1417340b0
namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_4 {
// src: PC_PDB_2019 0x1417340b0

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_BShkbSaveLoadUtils_3(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x200;
    const uint32_t elem = 0x10;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_4

// @f4 0x141734140
namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_5 {
// src: PC_PDB_2019 0x141734140

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_BShkbSaveLoadUtils_4(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0xb00;
    const uint32_t elem = 0x58;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_5

// @f4 0x1417341d0
namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_6 {
class BSFixedString
{
public:
    const char* data;
};

namespace BShkbUtils
{
    struct SavedManualSelectorGeneratorData
    {
        char data[0x10];
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int aSize) const throw();

    void* pHeap;
};

template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x1417341d0
template <class T, class Allocator, int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>, BSTObjectArenaScrapAlloc, 32>;
}   // namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_6

// @f4 0x141734260
namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_7 {
// src: PC_PDB_2019 0x141734260

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_BShkbSaveLoadUtils_6(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x400;
    const uint32_t elem = 0x20;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_7

// @f4 0x1417342f0
namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_8 {
// src: PC_PDB_2019 0x1417342f0

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_BShkbSaveLoadUtils_7(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x500;
    const uint32_t elem = 0x28;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_8

// @f4 0x141734380
namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_9 {
// src: PC_PDB_2019 0x141734380

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_BShkbSaveLoadUtils_8(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0xe00;
    const uint32_t elem = 0x70;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_9

// @f4 0x141734410
namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_10 {
struct ArenaItem {
    BSFixedString first;
    bool second;
};

struct ArenaPage {
    ArenaItem items[32];
    ArenaPage* next;
};

struct BSTObjectArenaScrapAlloc {
    uint8_t allocData[0x10];
};

extern void* BSTObjectArenaScrapAlloc_Allocate(const BSTObjectArenaScrapAlloc* alloc, uint32_t size);

struct ObjectArena : BSTObjectArenaScrapAlloc {
    ArenaPage** tailNext;
    ArenaPage* currentPage;
    ArenaPage* freePages;
    ArenaItem* nextItem;
    ArenaPage* headPage;
    uint32_t count;

    void* BSTObjectArena_Reserve_BShkbSaveLoadUtils_9();
};

void* ObjectArena::BSTObjectArena_Reserve_BShkbSaveLoadUtils_9()
{
    if (!currentPage || nextItem == currentPage->items + 32) {
        ArenaPage* page = freePages;
        if (page) {
            freePages = page->next;
        } else {
            page = static_cast<ArenaPage*>(BSTObjectArenaScrapAlloc_Allocate(this, sizeof(ArenaPage)));
        }
        if (page) {
            page->next = 0;
            *tailNext = page;
            tailNext = &page->next;
        }
        currentPage = page;
        nextItem = page->items;
        if (!headPage) {
            headPage = page;
        }
    }
    ArenaItem* result = nextItem;
    ++count;
    nextItem = result + 1;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_10

// @f4 0x1417344a0
namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_11 {
namespace BShkbUtils
{
    struct SavedActiveTransitionInfo
    {
        char data[0x48];
    };
}

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(unsigned int aSize) const;

    void* pHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x1417344a0
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32>;
}   // namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_11

// @f4 0x141734530
namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_12 {
namespace BShkbUtils
{
    struct SavedIntervalTransitionInfo
    {
        char data[0x18];
    };
}

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(unsigned int auiSize) const;
    void* pHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x141734530
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo, BSTObjectArenaScrapAlloc, 32>;
}   // namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_12

// @f4 0x1417345c0
namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_13 {
class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(unsigned int aSize) const;

    void* pHeap;
};

namespace BShkbUtils
{
struct SavedLayerData
{
    char data[16];
};
}

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x1417345c0
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BShkbUtils::SavedLayerData, BSTObjectArenaScrapAlloc, 32>;
}   // namespace ns_BSTObjectArena_Reserve_BShkbSaveLoadUtils_13

// @f4 0x1417346a0
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_expandOne {
class hkMemoryAllocator;
class hkbTransitionEffect;
class hkbNodeInternalStateInfo;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

class hkbStateMachine {
public:
    struct TransitionInfoReference {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        int16_t m_fromStateIndex;   // 0
        int16_t m_transitionIndex;  // 2
        int16_t m_stateMachineId;   // 4
    };

    struct ActiveTransitionInfo {
        ActiveTransitionInfo() : m_transitionEffectInternalStateInfo(0) {}

        hkbTransitionEffect* m_transitionEffect;                            // 00
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;      // 08
        TransitionInfoReference m_transitionInfoReference;                  // 10
        TransitionInfoReference m_transitionInfoReferenceForTE;             // 16
        int m_fromStateId;                                                  // 1C
        int m_toStateId;                                                    // 20
        bool m_isReturnToPreviousState;                                     // 24
    };
};

template <class T>
class hkArrayBase {
public:
    T& _expandOne(hkMemoryAllocator& alloc);

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: PC_PDB_2019 0x1417346a0
template <>
hkbStateMachine::ActiveTransitionInfo& hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkbStateMachine::ActiveTransitionInfo));
    }
    new (m_data + m_size) hkbStateMachine::ActiveTransitionInfo();
    return m_data[m_size++];
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_expandOne

// @f4 0x141734780
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_clear {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl, Common/Base/Types/Traits/hkTraitIsPod.h
// src: PC_PDB_2019 0x141734780 (hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::clear), 0x14189a230
// (ActiveTransitionInfo's destructor)
// src: PDB 1.10.155 (the size of ActiveTransitionInfo)
class hkbStateMachine
{
public:
    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        uint8_t unknown000[0x28];
    };
};

namespace hkTrait
{
    template <bool B>
    struct TraitBool
    {
    };

    typedef TraitBool<false> TypeIsClass;
}

struct hkArrayUtil
{
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, hkTrait::TypeIsClass());
        m_size = 0;
    }

    T* m_data;
    int m_size;
};

template void hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::clear();
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_clear

// @f4 0x1417347e0
namespace ns_hkArray_expandOne_BShkbSaveLoadUtils {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbTransitionEffect;
class hkbNodeInternalStateInfo;

struct hkBool
{
    char m_bool;
};

class hkbStateMachine
{
public:
    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        short m_fromStateIndex;
        short m_transitionIndex;
        short m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ActiveTransitionInfo() : m_transitionEffectInternalStateInfo(0) {}

        hkbTransitionEffect*      m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference   m_transitionInfoReference;
        TransitionInfoReference   m_transitionInfoReferenceForTE;
        int                       m_fromStateId;
        int                       m_toStateId;
        hkBool                    m_isReturnToPreviousState;
    };
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417347e0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkbStateMachine::ActiveTransitionInfo& hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_BShkbSaveLoadUtils

// @f4 0x1417348c0
namespace ns_hkbStateMachine_getStateInfoById_BShkbSaveLoadUtils {
extern uint64_t hkbStateMachine_getStateIndex(void);

uint64_t hkbStateMachine_getStateInfoById_BShkbSaveLoadUtils(int64_t argument1)
{
  int value1;

  value1 = (int)hkbStateMachine_getStateIndex();
  return *(uint64_t *)(*(int64_t *)(argument1 + 0xd0) + (int64_t)value1 * 8);
}
}   // namespace ns_hkbStateMachine_getStateInfoById_BShkbSaveLoadUtils

// @f4 0x141734920
namespace ns_hkbStateMachine_publicBeginTransition {
// src: PC_PDB_2019 0x141734920

class hkbContext;

class hkbStateMachine
{
public:
    struct ProspectiveTransitionInfo;

    void publicBeginTransition(const hkbContext& context, ProspectiveTransitionInfo& info, int something);

private:
    void beginTransition(const hkbContext& context, ProspectiveTransitionInfo& info, bool a, bool b);
};

void hkbStateMachine::publicBeginTransition(const hkbContext& context, ProspectiveTransitionInfo& info,
                                            int something)
{
    beginTransition(context, info, false, false);
}
}   // namespace ns_hkbStateMachine_publicBeginTransition

// @f4 0x141734970
namespace ns_hkbClipGenerator_resetInternalStateAfterLoad {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd0];
    Object2* __restrict m_animationControl;
    uint8_t pad_d8[0x68];
    unsigned int m_localTime;
    uint8_t pad144[0xc];
    uint8_t m_atEnd;
    uint8_t m_ignoreStartTime;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned int m10;
};

extern "C" void hkbClipGenerator_computeBeginAndEndLocalTime(void*, float, void*, void*, void*, void*, void*);

void hkbClipGenerator_resetInternalStateAfterLoad(Object* apArg1)
{
    uint8_t btemp;
    int32_t iloops;
    float ftemp;
    if (0 != apArg1->m_animationControl)
    {
        apArg1->m_animationControl->m10 = apArg1->m_localTime;
        apArg1->m_atEnd = 0;
        apArg1->m_ignoreStartTime = 1;
        ftemp = 0.0f;
        iloops = 0;
        btemp = 0;
        hkbClipGenerator_computeBeginAndEndLocalTime(apArg1, 0.0f, &ftemp, &ftemp, &ftemp, &iloops, &btemp);
        apArg1->m_atEnd = btemp;
    }
}
}   // namespace ns_hkbClipGenerator_resetInternalStateAfterLoad
