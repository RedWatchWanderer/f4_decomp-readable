// Functions of shared/misc/BGSDecalManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <DirectXMath.h>

// @f4 0x140187030
namespace ns_BGSDecalGroup_AddDecalID {
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

struct BSTArray_140187030 {
    uint8_t unk00[8];
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

extern "C" void BGSDecalGroup_AddDecalID(BSTArray_140187030* self, uint32_t value)
{
    uint32_t capacity = self->capacity;
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    uint32_t index;
    {
        struct {
            void* vtable;
            void* allocator;
        } functor;
        functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = base;
        index = BSTArrayBase_AddUninitialized(reinterpret_cast<BSTArrayBase*>(base + 0x10), reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), capacity, 4);
    }
    if (index != 0xFFFFFFFFU) {
        uint32_t* items = *reinterpret_cast<uint32_t**>(base);
        uint32_t* slot = items + index;
        if (slot != nullptr) {
            *slot = value;
        }
    }
}
}   // namespace ns_BGSDecalGroup_AddDecalID

// @f4 0x140187090
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_AddUninitialized {
struct BGSDecalEmitter;  // BGSDecalEmitter

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSDecalEmitterPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSDecalEmitter*));
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1401870d0
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerBGSDecalNode;  // NiPointer<BGSDecalNode>

// BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
struct NiPointerBGSDecalNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBGSDecalNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BGSDecalNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140187110
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerBSTempEffect;  // NiPointer<BSTempEffect>

// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct NiPointerBSTempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTempEffectArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTempEffect>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140187160
namespace ns_BSTempEffect_Attach {
// Does nothing (an empty override or callback).
void BSTempEffect_Attach()
{
}
}   // namespace ns_BSTempEffect_Attach

// @f4 0x140187170
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Clear {
struct BGSDecalEmitter;  // BGSDecalEmitter

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSDecalEmitterPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Clear

// @f4 0x1401871a0
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Clear {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Clear(bool freeMem) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Clear

// @f4 0x140187220
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Clear {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Clear(bool freeMem) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Clear

// @f4 0x1401872a0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDecalManager {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDecalManager: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDecalManager();

    uint64_t         table[0x100];  // 000
    Bucket buckets[4];    // 800
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDecalManager()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDecalManager

// @f4 0x140187310
namespace ns_ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_Create {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, bool aligned, uint32_t extra);
extern "C" void BSTempEffect_ctor_void(void* object);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

// The screen space decal vtable.
// src: RTTI (?7BSTempEffectScreenSpaceDecal)
extern "C" void* BSTempEffectScreenSpaceDecal_vftable[];

// The object this factory builds.
// src: reasoned name
struct ScreenSpaceDecal {
    void* vtable;       // +0x00
    char pad8[0x28];
    uint8_t flag30;     // +0x30
    char pad31[7];
    void* value38;      // +0x38
};

// Allocates and initialises a screen space decal.
// src: reasoned name
ScreenSpaceDecal* CreateScreenSpaceDecal()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScreenSpaceDecal* decal =
        static_cast<ScreenSpaceDecal*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ScreenSpaceDecal), false, 0));
    if (decal != NULL) {
        BSTempEffect_ctor_void(decal);
        decal->flag30 = 0;
        decal->vtable = BSTempEffectScreenSpaceDecal_vftable;
        decal->value38 = NULL;
        return decal;
    }
    return NULL;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_Create

// @f4 0x140187390
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_DestructItems {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_DestructItems

// @f4 0x1401873e0
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_DestructItems {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_DestructItems

// @f4 0x140187430
namespace ns_BSTempEffect_Detach {
class BSTempEffect;

// src: RTTI and CommonLibF4 declaration order, BSTempEffect::Detach, slot 0x2A.
extern "C" void BSTempEffect_Detach(BSTempEffect*)
{
}
}   // namespace ns_BSTempEffect_Detach

// @f4 0x140187440
namespace ns_BSTLocklessQueue_ObjQueueBase_FreeObject_BGSDecalManager_PendingSkinnedDecal {
struct Object;

struct Object
{
    uint8_t pad0[0x1600];
    unsigned char m8; // +0x8
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager_PendingSkinnedDecal(void*);

void BSTLocklessQueue_ObjQueueBase_FreeObject_BGSDecalManager_PendingSkinnedDecal(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager_PendingSkinnedDecal(&apArg1->m8);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_FreeObject_BGSDecalManager_PendingSkinnedDecal

// @f4 0x140187450
namespace ns_BSTempEffect_GetAge {
// src: reasoned name (reads a float member). A small object that keeps a float
// at offset 0x20.
struct FloatValueAt20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    float value20;
};

// Returns the float at offset 0x20.
float BSTempEffect_GetAge(FloatValueAt20* self)
{
    return self->value20;
}
}   // namespace ns_BSTempEffect_GetAge

// @f4 0x140187460
namespace ns_BGSImpactData_GetAlphaBlending {
struct Flags
{
	char pad00[0xb5];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool BGSImpactData_GetAlphaBlending(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_BGSImpactData_GetAlphaBlending

// @f4 0x140187470
namespace ns_DecalData_GetAlphaBlending {
struct Flags
{
	char pad00[0x1d];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool DecalData_GetAlphaBlending(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_DecalData_GetAlphaBlending

// @f4 0x140187480
namespace ns_NiAlphaProperty_GetAlphaBlending {
struct Object
{
    bool NiAlphaProperty_GetAlphaBlending() const;

    uint8_t unk00[0x28];
    uint16_t flags; // 0x28
};

// Whether flag bit 0 is set.
bool Object::NiAlphaProperty_GetAlphaBlending() const
{
    return (flags & 1) != 0;
}
}   // namespace ns_NiAlphaProperty_GetAlphaBlending

// @f4 0x140187490
namespace ns_BGSImpactData_GetAlphaTesting {
struct Flags
{
	char pad00[0xb5];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool BGSImpactData_GetAlphaTesting(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_BGSImpactData_GetAlphaTesting

// @f4 0x1401874a0
namespace ns_DecalData_GetAlphaTesting {
struct Flags
{
	char pad00[0x1d];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool DecalData_GetAlphaTesting(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_DecalData_GetAlphaTesting

// @f4 0x1401874b0
namespace ns_NiAlphaProperty_GetAlphaTesting {
// An object with packed flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    uint32_t NiAlphaProperty_GetAlphaTesting() const;
};

// The 1-bit field at bit 9.
uint32_t Flags::NiAlphaProperty_GetAlphaTesting() const
{
    return (bits >> 9) & 1;
}
}   // namespace ns_NiAlphaProperty_GetAlphaTesting

// @f4 0x1401874c0
namespace ns_NiAVObject_GetAppCulled {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt108By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[66]) & 0x1;
}
}   // namespace ns_NiAVObject_GetAppCulled

// @f4 0x1401874d0
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_GetAt {
struct Object
{
    uint32_t* BSTArray_unsigned_int_BSTArrayHeapAllocator_GetAt(uint32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object::BSTArray_unsigned_int_BSTArrayHeapAllocator_GetAt(uint32_t index) const
{
    return &items[index];
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_GetAt

// @f4 0x1401874e0
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_GetAt {
// BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_GetAt(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_GetAt

// @f4 0x1401874f0
namespace ns_NiTFlags_unsigned_short_NiProperty_GetBit {
bool NiTFlags_unsigned_short_NiProperty_GetBit(const unsigned short* flags, unsigned short mask)
{
    return (*flags & mask) != 0;
}
}   // namespace ns_NiTFlags_unsigned_short_NiProperty_GetBit

// @f4 0x140187500
namespace ns_NiAlphaProperty_GetBit {
// src: REASONED tests whether any selected bits of the field are set.
bool WordAt28HasMaskBits(const uint16_t* fields, uint16_t mask) {
    return (fields[20] & mask) != 0;
}
}   // namespace ns_NiAlphaProperty_GetBit

// @f4 0x140187510
namespace ns_BSTempEffect_GetCell {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BSTempEffect_GetCell(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_BSTempEffect_GetCell

// @f4 0x140187520
namespace ns_BSTempEffect_GetClearWhenCellIsUnloaded {
class BSTempEffect;

// src: RTTI and CommonLibF4 declaration order, BSTempEffect::GetClearWhenCellIsUnloaded, slot 0x2E.
extern "C" bool BSTempEffect_GetClearWhenCellIsUnloaded(const BSTempEffect*)
{
    return true;
}
}   // namespace ns_BSTempEffect_GetClearWhenCellIsUnloaded

// @f4 0x140187530
namespace ns_NiMatrix3_GetCol {
// src: Havok hkVector4
struct hkVector4_140187530
{
    __m128 quad;
};

// Reasoned: an array of vectors; copies vector i out.
struct NiMatrix3_GetCol_Vectors
{
    void NiMatrix3_GetCol(uint32_t index, hkVector4_140187530& out) const;

    hkVector4_140187530 items[1];
};

void NiMatrix3_GetCol_Vectors::NiMatrix3_GetCol(uint32_t index, hkVector4_140187530& out) const
{
    out.quad = items[index].quad;
}
}   // namespace ns_NiMatrix3_GetCol

// @f4 0x140187540
namespace ns_BGSImpactData_GetDecalAngleThreshold {
// src: reasoned name (reads a float member). A small object that keeps a float
// at offset 0x58.
struct FloatValueAt58 {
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
    float value58;
};

// Returns the float at offset 0x58.
float BGSImpactData_GetDecalAngleThreshold(FloatValueAt58* self)
{
    return self->value58;
}
}   // namespace ns_BGSImpactData_GetDecalAngleThreshold

// @f4 0x140187550
namespace ns_BGSImpactData_GetDecalColor {
struct Obj {
    char m_pad[0xb8];
    int m_value;
};

int BGSImpactData_GetDecalColor(Obj* self) { return self->m_value; }
}   // namespace ns_BGSImpactData_GetDecalColor

// @f4 0x140187560
namespace ns_DecalData_GetDecalColor {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[32];
    int value;
};

// Reads the value through argument 1.
int DecalData_GetDecalColor(Owner* p) { return p->value; }
}   // namespace ns_DecalData_GetDecalColor

// @f4 0x140187570
namespace ns_BGSImpactData_GetDecalMaxWidth {
float BGSImpactData_GetDecalMaxWidth(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}
}   // namespace ns_BGSImpactData_GetDecalMaxWidth

// @f4 0x140187580
namespace ns_DecalData_GetDecalMaxWidth {
// The object this getter reads: a float at +0x04.
struct FloatValueAt04
{
    uint32_t unk00; // 00
    float value;    // 04
};

float DecalData_GetDecalMaxWidth(FloatValueAt04* object)
{
    return object->value;
}
}   // namespace ns_DecalData_GetDecalMaxWidth

// @f4 0x140187590
namespace ns_BGSImpactData_GetDecalMinWidth {
struct Obj {
    char m_pad_0x0[0x98];
    float m_value;
};

float BGSImpactData_GetDecalMinWidth(Obj* self) { return self->m_value; }
}   // namespace ns_BGSImpactData_GetDecalMinWidth

// @f4 0x1401875a0
namespace ns_DecalData_GetDecalMinWidth {
struct UnkObject {
    float unk00;
};

float DecalData_GetDecalMinWidth(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_DecalData_GetDecalMinWidth

// @f4 0x1401875b0
namespace ns_BGSImpactData_GetDecalParallaxPasses {
// movzx eax, byte ptr [rcx + 0xb4]. // src: reasoned name

unsigned char BGSImpactData_GetDecalParallaxPasses(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xb4);
}
}   // namespace ns_BGSImpactData_GetDecalParallaxPasses

// @f4 0x1401875c0
namespace ns_DecalData_GetDecalParallaxPasses {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1C;
};

unsigned int DecalData_GetDecalParallaxPasses(UnkObject* self) {
    return self->unk1C;
}
}   // namespace ns_DecalData_GetDecalParallaxPasses

// @f4 0x1401875d0
namespace ns_BGSImpactData_GetDecalParallaxScale {
struct GetterSelf {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    long long unkA0, unkA8;
    float value; // 0xB0
};

// src: reasoned â€” reads the float member at +0xB0.
float BGSImpactData_GetDecalParallaxScale(GetterSelf* self)
{
    return self->value;
}
}   // namespace ns_BGSImpactData_GetDecalParallaxScale

// @f4 0x1401875e0
namespace ns_DecalData_GetDecalParallaxScale {
// Returns the float stored at offset 0x18 of the object.
float DecalData_GetDecalParallaxScale(float* self)
{
    return self[6];
}
}   // namespace ns_DecalData_GetDecalParallaxScale

// @f4 0x1401875f0
namespace ns_BGSImpactData_GetDecalShininess {
struct Obj {
    char m_pad_0x0[0xac];
    float m_value;
};

float BGSImpactData_GetDecalShininess(Obj* self) { return self->m_value; }
}   // namespace ns_BGSImpactData_GetDecalShininess

// @f4 0x140187600
namespace ns_DecalData_GetDecalShininess {
// Returns the float stored at offset 0x14 of the object.
float DecalData_GetDecalShininess(float* self)
{
    return self[5];
}
}   // namespace ns_DecalData_GetDecalShininess

// @f4 0x140187610
namespace ns_BGSImpactData_GetDecalTextureSet {
struct UnkObject {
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
    void* unk68;
};

void* BGSImpactData_GetDecalTextureSet(UnkObject* self) {
    return self->unk68;
}
}   // namespace ns_BGSImpactData_GetDecalTextureSet

// @f4 0x140187620
namespace ns_DecalData_GetDoNotSubdivide {
struct Flags
{
	char pad00[0x1d];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool DecalData_GetDoNotSubdivide(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_DecalData_GetDoNotSubdivide

// @f4 0x140187630
namespace ns_BGSDecalEmitter_GetFinished {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int BGSDecalEmitter_GetFinished(UnkObject* self) {
    return self->unk04;
}
}   // namespace ns_BGSDecalEmitter_GetFinished

// @f4 0x140187640
namespace ns_BSPointerHandleSmartPointer_GetHandle {
uint64_t BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint64_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint64_t BSPointerHandleSmartPointer_GetHandle(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x28);
        if (!((value2 & 0x3ff) != 0)) {
            const uint32_t value3 = BSUntypedPointerHandle_21_5_hNull;
            *reinterpret_cast<uint32_t*>(arg2) = value3;
            return arg2;
        }
        const uint64_t callResult1 = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(arg2, value1);
        return arg2;
    }
    const uint64_t callResult1 = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(arg2, value1);
    return arg2;
}
}   // namespace ns_BSPointerHandleSmartPointer_GetHandle

// @f4 0x1401876d0
namespace ns_BSTempEffect_GetManagerHandlesSaveLoad {
class BSTempEffect;

// src: RTTI and CommonLibF4 declaration order, BSTempEffect::GetManagerHandlesSaveLoad, slot 0x2D.
extern "C" bool BSTempEffect_GetManagerHandlesSaveLoad(const BSTempEffect*)
{
    return true;
}
}   // namespace ns_BSTempEffect_GetManagerHandlesSaveLoad

// @f4 0x1401876e0
namespace ns_BGSImpactData_GetMultiplicativeBlending {
struct Flags
{
	char pad00[0xb5];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool BGSImpactData_GetMultiplicativeBlending(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_BGSImpactData_GetMultiplicativeBlending

// @f4 0x1401876f0
namespace ns_NiAVObject_GetNoDecals {
// Stand-in for the object whose flags word is examined (src: offset 0x108 field, bit 10).
struct FlagHolder {
    char pad[0x108];
    uint64_t flags;
};

bool NiAVObject_GetNoDecals(FlagHolder* holder) {
    return ((holder->flags >> 10) & 1) != 0;
}
}   // namespace ns_NiAVObject_GetNoDecals

// @f4 0x140187700
namespace ns_BSTempEffectScreenSpaceDecal_GetOrigin {
// BSTempEffectScreenSpaceDecal_GetOrigin: returns the address of the part at +0xA0 of the object held at +0x38.
// src: reasoned (name unknown)
struct Part {
    uint64_t unk00;  // 00
};

struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    Part part;  // A0
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner* inner;  // 38

    Part* BSTempEffectScreenSpaceDecal_GetOrigin();
};

Part* Object::BSTempEffectScreenSpaceDecal_GetOrigin()
{
    return &inner->part;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_GetOrigin

// @f4 0x140187710
namespace ns_BSTempEffectParticle_GetParticleObject {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BSTempEffectParticle_GetParticleObject(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_BSTempEffectParticle_GetParticleObject

// @f4 0x140187720
namespace ns_BGSImpactData_GetPlacementRadius {
// Returns the float stored at offset 0x5c of the object.
float BGSImpactData_GetPlacementRadius(float* self)
{
    return self[23];
}
}   // namespace ns_BGSImpactData_GetPlacementRadius

// @f4 0x140187730
namespace ns_BSMultiBoundAABB_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSMultiBoundAABB_ms_RTTI;

class BSMultiBoundAABB {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundAABB::GetRTTI() const
{
    return &BSMultiBoundAABB_ms_RTTI;
}
}   // namespace ns_BSMultiBoundAABB_GetRTTI

// @f4 0x140187740
namespace ns_BSMultiBoundOBB_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSMultiBoundOBB_ms_RTTI;

class BSMultiBoundOBB {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundOBB::GetRTTI() const
{
    return &BSMultiBoundOBB_ms_RTTI;
}
}   // namespace ns_BSMultiBoundOBB_GetRTTI

// @f4 0x140187750
namespace ns_BSTempEffectScreenSpaceDecal_GetRTTI {
extern void* BSTempEffectScreenSpaceDecal_ms_RTTI;

// Returns the address of the global slot BSTempEffectScreenSpaceDecal_ms_RTTI.
void** BSTempEffectScreenSpaceDecal_GetRTTI()
{
    return &BSTempEffectScreenSpaceDecal_ms_RTTI;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_GetRTTI

// @f4 0x140187760
namespace ns_BGSImpactData_GetSecondaryDecalTextureSet {
struct UnkObject {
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
    void* unk70;
};

void* BGSImpactData_GetSecondaryDecalTextureSet(UnkObject* self) {
    return self->unk70;
}
}   // namespace ns_BGSImpactData_GetSecondaryDecalTextureSet

// @f4 0x140187770
namespace ns_BSTempEffectScreenSpaceDecal_GetType {
class BSTempEffect;
enum class TEMP_EFFECT_TYPE : int;

// src: RTTI and CommonLibF4, BSTempEffectScreenSpaceDecal::GetType, slot 0x2F.
extern "C" TEMP_EFFECT_TYPE BSTempEffectScreenSpaceDecal_GetType(const BSTempEffect*)
{
    return static_cast<TEMP_EFFECT_TYPE>(2);  // kDecal
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_GetType

// @f4 0x140187780
namespace ns_BSTempEffectScreenSpaceDecal_GetWidth {
struct Inner
{
    uint8_t unk00[0xB0];
    float value; // 0xB0
};

struct Object
{
    float BSTempEffectScreenSpaceDecal_GetWidth() const;

    uint8_t unk00[0x38];
    Inner* inner; // 0x38
};

// Returns the inner object's value.
float Object::BSTempEffectScreenSpaceDecal_GetWidth() const
{
    return inner->value;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_GetWidth

// @f4 0x140187790
namespace ns_NiAVObject_GetWorldBound {
struct Obj { char m_pad[1]; };
Obj* NiAVObject_GetWorldBound(Obj* self) { return (Obj*)((char*)self + 0xb0); }
}   // namespace ns_NiAVObject_GetWorldBound

// @f4 0x1401877a0
namespace ns_HK2NI_m128 {
// A vector scale applied to a four-float value.  src: reasoned name
extern "C" __m128 vHk2BSScaleSC_BGSDecalManager;

extern "C" __m128 HK2NI_m128(const __m128* value)
{
    return _mm_mul_ps(*value, vHk2BSScaleSC_BGSDecalManager);
}
}   // namespace ns_HK2NI_m128

// @f4 0x1401877b0
namespace ns_HK2NI_NiPoint3A_hkVector4f {
// src: Havok hkVector4 (returned through memory)
struct hkVector4_1401877b0
{
    __m128 quad;
};

extern const __m128 vHk2BSScaleSC_BGSDecalManager; // a global scale vector

// Reasoned: a vector scaled by the global scale.
hkVector4_1401877b0 HK2NI_NiPoint3A_hkVector4f(const hkVector4_1401877b0& v)
{
    hkVector4_1401877b0 result;
    result.quad = _mm_mul_ps(v.quad, vHk2BSScaleSC_BGSDecalManager);
    return result;
}
}   // namespace ns_HK2NI_NiPoint3A_hkVector4f

// @f4 0x1401877d0
namespace ns_HK2NINS_NiPoint3A_hkVector4f {
// Four floats held as one 16-byte vector.
struct Quad
{
	__m128 m_value;  // 00

	Quad* HK2NINS_NiPoint3A_hkVector4f(const Quad& a_other);
};

// Copies the other vector and returns this.
Quad* Quad::HK2NINS_NiPoint3A_hkVector4f(const Quad& a_other)
{
	m_value = a_other.m_value;
	return this;
}
}   // namespace ns_HK2NINS_NiPoint3A_hkVector4f

// @f4 0x1401877e0
namespace ns_BSTempEffect_HandleDeferredDeleteImpl {
// Does nothing (an empty override or callback).
void BSTempEffect_HandleDeferredDeleteImpl()
{
}
}   // namespace ns_BSTempEffect_HandleDeferredDeleteImpl

// @f4 0x1401877f0
namespace ns_BGSImpactData_HasParallaxShadows {
// BGSImpactData_HasParallaxShadows: returns bit 0 of the flag byte at +0xB5.

struct FlaggedRecord
{
    bool BGSImpactData_HasParallaxShadows() const;

    unsigned char pad00[0xb5];
    bool flag0 : 1;
};

bool FlaggedRecord::BGSImpactData_HasParallaxShadows() const
{
    return flag0;
}
}   // namespace ns_BGSImpactData_HasParallaxShadows

// @f4 0x140187800
namespace ns_DecalData_HasParallaxShadows {
struct Self {
    void* f000; void* f008; void* f010; int f018; char f01c;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x1d
bool DecalData_HasParallaxShadows(Self* self)
{
    if (self->value & 1)
        return true;
    return false;
}
}   // namespace ns_DecalData_HasParallaxShadows

// @f4 0x140187810
namespace ns_BSTempEffect_Initialize {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

void BSTempEffect_Initialize(UnkObject* self) {
    self->unk24 = 1;
}
}   // namespace ns_BSTempEffect_Initialize

// @f4 0x140187820
namespace ns_BSTempEffect_IsBhkBlendCollisionObject {
int BSTempEffect_IsBhkBlendCollisionObject()
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsBhkBlendCollisionObject

// @f4 0x140187830
namespace ns_BSTempEffect_IsBhkLimitedHingeConstraint {
// src: RTTI - virtual function slot 24 of BSTempEffectScreenSpaceDecal; returns zero.
int BSTempEffect_IsBhkLimitedHingeConstraint()
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsBhkLimitedHingeConstraint

// @f4 0x140187840
namespace ns_BSTempEffect_IsBhkNiCollisionObject {
// Screen-space decal temporary effect (src: RTTI). Only the virtual this
// function needs is declared here.
class BSTempEffectScreenSpaceDecal
{
public:
	virtual int BSTempEffect_IsBhkNiCollisionObject();
};

// Stub override: returns zero.
int BSTempEffectScreenSpaceDecal::BSTempEffect_IsBhkNiCollisionObject()
{
	return 0;
}
}   // namespace ns_BSTempEffect_IsBhkNiCollisionObject

// @f4 0x140187850
namespace ns_BSTempEffect_IsBhkRigidBody {
// A temporary screen-space decal effect.  src: RTTI (class key)
class BSTempEffectScreenSpaceDecal {
public:
    // Virtual slot 23, not yet modelled with the rest of the vtable.  src: RTTI (vtable)
    virtual int BSTempEffect_IsBhkRigidBody();
};

int BSTempEffectScreenSpaceDecal::BSTempEffect_IsBhkRigidBody() {
    return 0;
}
}   // namespace ns_BSTempEffect_IsBhkRigidBody

// @f4 0x140187860
namespace ns_BSTempEffect_IsDynamicTriShape {
// Reports that the feature is unavailable.
int BSTempEffect_IsDynamicTriShape()
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsDynamicTriShape

// @f4 0x140187870
namespace ns_BSTempEffect_IsExactKindOf_NiRTTI {
struct TypeInfo; struct Object { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* GetType(); bool BSTempEffect_IsExactKindOf_NiRTTI(const TypeInfo* type); };
bool Object::BSTempEffect_IsExactKindOf_NiRTTI(const TypeInfo* type) { return GetType()==type; }
}   // namespace ns_BSTempEffect_IsExactKindOf_NiRTTI

// @f4 0x140187890
namespace ns_BSTempEffect_IsExactKindOf_NiRTTI_BSTempEffect {
struct TypeInfo; struct Object { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* GetType() const; };
bool BSTempEffect_IsExactKindOf_NiRTTI_BSTempEffect(const TypeInfo* type,const Object* object) { if(!object) return false; return object->GetType()==type; }
}   // namespace ns_BSTempEffect_IsExactKindOf_NiRTTI_BSTempEffect

// @f4 0x1401878c0
namespace ns_BSTempEffect_IsFadeNode {
class BSTempEffect;

int BSTempEffect_IsFadeNode(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsFadeNode

// @f4 0x1401878d0
namespace ns_BSTempEffect_IsGeometry {
class BSTempEffect;

int BSTempEffect_IsGeometry(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsGeometry

// @f4 0x1401878e0
namespace ns_BSTempEffect_IsLight {
class BSTempEffect;

int BSTempEffect_IsLight(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsLight

// @f4 0x1401878f0
namespace ns_BSTempEffect_IsLinesGeom {
class BSTempEffect;

int BSTempEffect_IsLinesGeom(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsLinesGeom

// @f4 0x140187900
namespace ns_BSTempEffect_IsMultiBoundNode {
class BSTempEffect;

int BSTempEffect_IsMultiBoundNode(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsMultiBoundNode

// @f4 0x140187910
namespace ns_BSTempEffect_IsNiGeometry {
class BSTempEffect;

int BSTempEffect_IsNiGeometry(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsNiGeometry

// @f4 0x140187920
namespace ns_BSTempEffect_IsNiTriBasedGeom {
class BSTempEffect;

int BSTempEffect_IsNiTriBasedGeom(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsNiTriBasedGeom

// @f4 0x140187930
namespace ns_BSTempEffect_IsNiTriShape {
class BSTempEffect;

int BSTempEffect_IsNiTriShape(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsNiTriShape

// @f4 0x140187940
namespace ns_BSTempEffect_IsNode_BGSDecalManager {
class BSTempEffect;

int BSTempEffect_IsNode_BGSDecalManager(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsNode_BGSDecalManager

// @f4 0x140187950
namespace ns_BSTempEffect_IsNode_BGSDecalManager_2 {
class BSTempEffect;

int BSTempEffect_IsNode_BGSDecalManager_2(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsNode_BGSDecalManager_2

// @f4 0x140187960
namespace ns_BSTempEffect_IsParticleSystem {
class BSTempEffect;

int BSTempEffect_IsParticleSystem(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsParticleSystem

// @f4 0x140187970
namespace ns_BSTempEffect_IsParticlesGeom {
class BSTempEffect;

int BSTempEffect_IsParticlesGeom(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsParticlesGeom

// @f4 0x140187980
namespace ns_BSTempEffect_IsSegmentedTriShape {
class BSTempEffect;

int BSTempEffect_IsSegmentedTriShape(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsSegmentedTriShape

// @f4 0x140187990
namespace ns_BGSDecalNode_IsSkinnedDecalNode {
// movzx eax, byte ptr [rcx + 0x170]. // src: reasoned name

unsigned char BGSDecalNode_IsSkinnedDecalNode(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x170);
}
}   // namespace ns_BGSDecalNode_IsSkinnedDecalNode

// @f4 0x1401879a0
namespace ns_BSTempEffect_IsSubIndexTriShape {
class BSTempEffect;

int BSTempEffect_IsSubIndexTriShape(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsSubIndexTriShape

// @f4 0x1401879b0
namespace ns_BSTempEffect_IsSwitchNode {
class BSTempEffect;

int BSTempEffect_IsSwitchNode(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsSwitchNode

// @f4 0x1401879c0
namespace ns_BSTempEffect_IsTriShape {
class BSTempEffect;

int BSTempEffect_IsTriShape(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsTriShape

// @f4 0x1401879d0
namespace ns_BSTempEffect_IsTriStrips {
class BSTempEffect;

int BSTempEffect_IsTriStrips(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsTriStrips

// @f4 0x1401879e0
namespace ns_BSTempEffectScreenSpaceDecal_IsValidDecal {
// BSTempEffectScreenSpaceDecal_IsValidDecal: whether the pointer at +0x38 is set.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    void*    value;  // 38

    bool BSTempEffectScreenSpaceDecal_IsValidDecal();
};

bool Object::BSTempEffectScreenSpaceDecal_IsValidDecal()
{
    return value != 0;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_IsValidDecal

// @f4 0x1401879f0
namespace ns_BSTempEffect_IsbhkNPCollisionObject {
class BSTempEffect;

int BSTempEffect_IsbhkNPCollisionObject(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsbhkNPCollisionObject

// @f4 0x140187f70
namespace ns_NiMatrix3_MakeZRotation {
struct NiPoint4 {
    DirectX::XMVECTOR value;
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
    void MakeZRotation(float fAngle);
};
static_assert(sizeof(NiMatrix3) == 48, "NiMatrix3 layout");

extern const __m128 DirectX_g_XMIdentityR2; // Unit Z
extern const __m128 DirectX_g_XMNegateX; // Negate X

// src: PC_PDB_2019 0x140187f70
void NiMatrix3::MakeZRotation(float fAngle)
{
    float sine, cosine;
    DirectX::XMScalarSinCos(&sine, &cosine, -fAngle);
    const __m128 x = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    const __m128 y = _mm_mul_ps(_mm_shuffle_ps(x, x, _MM_SHUFFLE(3, 2, 0, 1)), DirectX_g_XMNegateX);
    const NiMatrix3 result = { x, y, DirectX_g_XMIdentityR2 };
    *this = result;
}
}   // namespace ns_NiMatrix3_MakeZRotation

// @f4 0x140187fe0
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_MoveItems {
struct BGSDecalEmitter;  // BGSDecalEmitter

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSDecalEmitterPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSDecalEmitter*));
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_MoveItems
