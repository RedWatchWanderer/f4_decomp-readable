// Functions of shared/ai/BGSAIWorldLocationPrimitive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1400089f0
namespace ns_BGSAIWorldLocationPrimitive_ctor_void {
extern "C" float NiPoint3_INFINITY_POINT3;  // src: global data, FLT_MAX
extern "C" float NiPoint3_INFINITY_POINT3_y;  // src: global data, FLT_MAX
extern "C" float NiPoint3_INFINITY_POINT3_z;  // src: global data, FLT_MAX
extern "C" __m128 NiTransform_IDENTITY;  // src: zero-filled global data
extern "C" __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x;  // src: zero-filled global data
extern "C" __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x;  // src: zero-filled global data
extern "C" __m128 NiTransform_IDENTITY_m_Translate_x;  // src: zero-filled global data

class BGSAIWorldLocationPrimitive  // src: RTTI ??_7BGSAIWorldLocationPrimitive@@6B@
{
public:
    BGSAIWorldLocationPrimitive();
    virtual ~BGSAIWorldLocationPrimitive() {}

    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    float radiusInner;
    float radiusOuter;
    float radiusFallback;
    uint8_t pad24[0x0c];
    __m128 m30;
    __m128 m40;
    __m128 m50;
    union
    {
        __m128 m60;
        struct
        {
            uint8_t pad60[0x0c];
            float unit;
        } split;
    } u60;
    uint8_t flag70;
};

BGSAIWorldLocationPrimitive::BGSAIWorldLocationPrimitive()
{
    unk08 = 0;
    unk10 = 0;
    radiusInner = NiPoint3_INFINITY_POINT3;
    radiusOuter = NiPoint3_INFINITY_POINT3_y;
    radiusFallback = NiPoint3_INFINITY_POINT3_z;
    _mm_store_ps((float*)&m30, NiTransform_IDENTITY);
    _mm_store_ps((float*)&m40, NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x);
    _mm_store_ps((float*)&m50, NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x);
    u60.split.unit = 1.0f;
    _mm_store_ps((float*)&u60.m60, NiTransform_IDENTITY_m_Translate_x);
    flag70 = 0;
}

// BGSAIWorldLocationPrimitive_ctor: construct a world-location primitive.
BGSAIWorldLocationPrimitive* BGSAIWorldLocationPrimitive_ctor(BGSAIWorldLocationPrimitive* self)
{
    self->BGSAIWorldLocationPrimitive::BGSAIWorldLocationPrimitive();
    return self;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_ctor_void

// @f4 0x140008a70
namespace ns_BGSAIWorldLocationPrimitive_ctor_NiPointer_TESObjectREFR {
struct BGSAIWorldLocationPrimitive;

extern "C" {
    extern const uintptr_t BGSAIWorldLocationPrimitive_vftable[];
    extern const float NiPoint3_INFINITY_POINT3;
    extern const float NiPoint3_INFINITY_POINT3_y;
    extern const float NiPoint3_INFINITY_POINT3_z;
    extern const __m128 NiTransform_IDENTITY;
    extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x;
    extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x;
    extern const __m128 NiTransform_IDENTITY_m_Translate_x;

    void TESObjectREFR_GetHandle(void* source, void* destination);
    void BGSAIWorldLocationPrimitive_Setup(BGSAIWorldLocationPrimitive* self);
}

struct BGSAIWorldLocationPrimitive {
    const uintptr_t* vtable;
    void* reference;
    void* primitive;
    float x;
    float y;
    float z;
    __m128 transform[4];
    uint8_t flags;
};

// src: BGSAIWorldLocationPrimitive vtable
BGSAIWorldLocationPrimitive* ConstructBGSAIWorldLocationPrimitive(
    BGSAIWorldLocationPrimitive* self, void* const* source)
{
    self->vtable = BGSAIWorldLocationPrimitive_vftable;
    TESObjectREFR_GetHandle(*source, &self->reference);
    self->primitive = 0;
    self->x = NiPoint3_INFINITY_POINT3;
    self->y = NiPoint3_INFINITY_POINT3_y;
    self->z = NiPoint3_INFINITY_POINT3_z;
    self->transform[0] = NiTransform_IDENTITY;
    self->transform[1] = NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x;
    self->transform[2] = NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x;
    self->transform[3].m128_f32[3] = 1.0f;
    self->transform[3] = NiTransform_IDENTITY_m_Translate_x;
    self->flags = 0;
    BGSAIWorldLocationPrimitive_Setup(self);
    return self;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_ctor_NiPointer_TESObjectREFR

// @f4 0x140008e70
namespace ns_BGSAIWorldLocationPrimitive_GetOrientation {
extern "C" {
    void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
}

struct Ref {
    virtual void f0() {}
    virtual void f1() {}
    long refs;    // 0x08
};

struct PObj {
    char pad[0x20];
    Ref ref;                 // 0x20
    char pad2[0xc8 - 0x30];
    float value;             // 0xc8
};

float BGSAIWorldLocationPrimitive_GetOrientation(void* self)
{
    PObj* p = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2((char*)self + 8, &p);
    float v = 0.0f;
    if (p) {
        Ref* r = &p->ref;
        v = p->value;
        long old = _InterlockedExchangeAdd(&r->refs, -1);
        if (((old - 1) & 0x3ff) == 0)
            r->f1();
    }
    return v;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_GetOrientation

// @f4 0x140008ee0
namespace ns_BGSAIWorldLocationPrimitive_GetLocationCoord {
extern "C" {
    void BGSAIWorldLocationPrimitive_Resolve(void*);
}

struct Self {
    char pad0[0x18];
    float value;      // 0x18
    char pad1[0x70 - 0x1c];
    uint8_t flag;     // 0x70
};

float* BGSAIWorldLocationPrimitive_GetLocationCoord(Self* self)
{
    if (self->flag == 0)
        BGSAIWorldLocationPrimitive_Resolve(self);
    return &self->value;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_GetLocationCoord

// @f4 0x140008f10
namespace ns_BGSAIWorldLocationPrimitive_GetParentCell {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, void** out);

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[0xb0];
    void* unk_b8;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void* BGSAIWorldLocationPrimitive_GetParentCell(Cls* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(self->unk08, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0xb8);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return rbx;
    }
    return nullptr;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_GetParentCell

// @f4 0x14000a030
namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockWriteLockPolicy_ctor {
extern "C" {
    void BSReadWriteLock_LockForWrite(void*);
}

struct Holder {
    void* ptr;
};

Holder* BSAutoLock_BSReadWriteLock_BSAutoLockWriteLockPolicy_ctor(Holder* self, void* p)
{
    self->ptr = p;
    BSReadWriteLock_LockForWrite(p);
    return self;
}
}   // namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockWriteLockPolicy_ctor

// @f4 0x14000a080
namespace ns_BSPointerHandleSmartPointer_ctor_BGSAIWorldLocationPrimitive {
extern "C" {
    void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
}

struct Holder {
    void* ptr;
};

Holder* BSPointerHandleSmartPointer_ctor_BGSAIWorldLocationPrimitive(Holder* self, void* arg)
{
    self->ptr = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arg, self);
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_ctor_BGSAIWorldLocationPrimitive

// @f4 0x14000a0b0
namespace ns_BSPointerHandleSmartPointer_ctor_BGSAIWorldLocationPrimitive_2 {
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* obj, void* out);

struct Holder0b0 {
    void* ptr;
};

Holder0b0* BSPointerHandleSmartPointer_ctor_BGSAIWorldLocationPrimitive_2(Holder0b0* self, void* obj)
{
    self->ptr = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(obj, self);
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_ctor_BGSAIWorldLocationPrimitive_2

// @f4 0x14000a2c0
namespace ns_NiPointer_TESObjectREFR_dtor {
struct HandleReference
{
    virtual void Destroy();
    virtual void DeleteThis();
    long referenceState;
};

struct ObjectReference
{
    HandleReference* GetHandleReference()
    {
        const size_t handleReferenceOffset = 0x20;
        return reinterpret_cast<HandleReference*>(
            reinterpret_cast<char*>(this) + handleReferenceOffset);
    }
};

void NiPointer_TESObjectREFR_dtor(ObjectReference* const* reference)
{
    ObjectReference* object = *reference;
    if (object)
    {
        HandleReference* handle = object->GetHandleReference();
        const long countMask = 0x3ff;
        long state = _InterlockedExchangeAdd(&handle->referenceState, -1) - 1;
        if ((state & countMask) == 0)
            return handle->DeleteThis();
    }
}
}   // namespace ns_NiPointer_TESObjectREFR_dtor

// @f4 0x14000a2f0
namespace ns_BGSAIWorldLocationPrimitive_dtor {
extern "C" void BGSAIWorldLocation_dtor(void* self);

// src: PC_PDB_2019 0x14000a2f0
void BGSAIWorldLocationPrimitive_dtor(void* self)
{
    BGSAIWorldLocation_dtor(self);
}
}   // namespace ns_BGSAIWorldLocationPrimitive_dtor

// @f4 0x14000a300
namespace ns_BSPointerHandleManager_Entry_dtor {
struct RefObj_a300 {
    virtual void vfunc0();
    virtual void vfunc1();
    volatile long refCount;
};

struct Holder_a300 {
    void* pad;
    RefObj_a300* obj;
};

void BSPointerHandleManager_Entry_dtor(Holder_a300* self)
{
    RefObj_a300* ref = self->obj;
    if (!ref)
        return;
    long n = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
    if ((n & 0x3ff) != 0)
        return;
    ref->vfunc1();
}
}   // namespace ns_BSPointerHandleManager_Entry_dtor

// @f4 0x14000a330
namespace ns_FindTriangleForLocationFilter_dtor {
// The destructor of FindTriangleForLocationFilter: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class FindTriangleForLocationFilter {
public:
    virtual ~FindTriangleForLocationFilter();
};

FindTriangleForLocationFilter::~FindTriangleForLocationFilter()
{
}
}   // namespace ns_FindTriangleForLocationFilter_dtor

// @f4 0x14000a340
namespace ns_FindTriangleForLocationFilterCheckDeltaZ_dtor {
// Object whose vtable is installed here (src: RTTI FindTriangleForLocationFilter).
struct FindTriangleForLocationFilter {
    const void* const* vtable;
};

// vtable of FindTriangleForLocationFilter (src: RTTI .?AUFindTriangleForLocationFilter@@)
extern const void* const FindTriangleForLocationFilter_vftable[];

// src: RTTI (constructor of FindTriangleForLocationFilter with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructFindTriangleForLocationFilter(FindTriangleForLocationFilter* object)
{
    object->vtable = FindTriangleForLocationFilter_vftable;
}
}   // namespace ns_FindTriangleForLocationFilterCheckDeltaZ_dtor

// @f4 0x14000a350
namespace ns_BSPointerHandle_operator_assign {
// Copies a 32-bit value from source to destination and returns the destination.
uint32_t* BSPointerHandle_operator_assign(uint32_t* destination, const uint32_t* source)
{
    *destination = *source;
    return destination;
}
}   // namespace ns_BSPointerHandle_operator_assign

// @f4 0x14000a360
namespace ns_NiPointer_BSHandleRefObject_operator_assign {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

class BSHandleRefObjectPtr
{
public:
    BSHandleRefObjectPtr& operator=(BSHandleRefObject* object);

    BSHandleRefObject* object;
};

// src: reasoned name (smart-pointer assignment; the handle count lives in the low 10 bits of the reference count)
BSHandleRefObjectPtr& BSHandleRefObjectPtr::operator=(BSHandleRefObject* newObject)
{
    BSHandleRefObject* oldObject = object;
    if (oldObject != newObject) {
        if (newObject) {
            newObject->IncRefCount();
        }
        object = newObject;
        if (oldObject) {
            oldObject->DecRefCount();
        }
    }
    return *this;
}
}   // namespace ns_NiPointer_BSHandleRefObject_operator_assign

// @f4 0x14000a3b0
namespace ns_NiPointer_TESObjectREFR_operator_assign_TESObjectREFR {
struct Ref3b0 {
    virtual void f0() {}
    virtual void f1() {}
    long refcount;
};

struct Big3b0 {
    char pad[0x20];
    Ref3b0 ref;
};

struct Holder3b0 {
    Big3b0* ptr;
};

Holder3b0* NiPointer_TESObjectREFR_operator_assign_TESObjectREFR(Holder3b0* self, Big3b0* obj)
{
    Big3b0* old = self->ptr;
    if (old == obj)
        return self;
    if (obj)
        _InterlockedIncrement(&obj->ref.refcount);
    self->ptr = obj;
    if (!old)
        return self;
    Ref3b0* r = &old->ref;
    long n = _InterlockedDecrement(&r->refcount);
    if ((n & 0x3ff) == 0)
        r->f1();
    return self;
}
}   // namespace ns_NiPointer_TESObjectREFR_operator_assign_TESObjectREFR

// @f4 0x14000a490
namespace ns_NiMatrix3_operator_mul_NiPoint3 {
// src: RTTI (NiMatrix3Array allocates 0x30-byte elements); three rows of
// four floats, the fourth lane padding each row to a 16-byte stride.
struct NiMatrix3
{
    float row0[4];
    float row1[4];
    float row2[4];

    NiPoint3 operator*(const NiPoint3& v) const;
};

// Matrix times column vector.
NiPoint3 NiMatrix3::operator*(const NiPoint3& v) const
{
    NiPoint3 out;
    out.x = row0[0] * v.x + row1[0] * v.y + row2[0] * v.z;
    out.y = row0[1] * v.x + row1[1] * v.y + row2[1] * v.z;
    out.z = row0[2] * v.x + row1[2] * v.y + row2[2] * v.z;
    return out;
}
}   // namespace ns_NiMatrix3_operator_mul_NiPoint3

// @f4 0x14000a540
namespace ns_NiTransform_operator_mul_NiPoint3 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x;
    float y;
    float z;
};

// A point padded and aligned for packed arithmetic.
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& akPoint) : NiPoint3(akPoint.x, akPoint.y, akPoint.z) {}
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) {}
    NiPoint3A(const __m128& akQuad) { _mm_store_ps(&x, akQuad); }

    __m128 Quad() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& akOther) const { return NiPoint3A(_mm_add_ps(Quad(), akOther.Quad())); }
    NiPoint3A operator*(float afScale) const { return NiPoint3A(_mm_mul_ps(_mm_set1_ps(afScale), Quad())); }
};

class NiMatrix3 {
public:
    NiPoint3A operator*(const NiPoint3& akPoint) const
    {
        NiPoint3A kResult;
        kResult.x = akPoint.x * m_pEntry[0][0] + akPoint.y * m_pEntry[1][0] + akPoint.z * m_pEntry[2][0];
        kResult.y = akPoint.x * m_pEntry[0][1] + akPoint.y * m_pEntry[1][1] + akPoint.z * m_pEntry[2][1];
        kResult.z = akPoint.x * m_pEntry[0][2] + akPoint.y * m_pEntry[1][2] + akPoint.z * m_pEntry[2][2];
        return kResult;
    }

    __declspec(align(16)) float m_pEntry[3][4];
};

class NiTransform {
public:
    NiPoint3A operator*(const NiPoint3& arPoint) const;

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 0x14000a540
NiPoint3A NiTransform::operator*(const NiPoint3& arPoint) const
{
    return NiPoint3A(m_Rotate * arPoint) * m_fScale + NiPoint3A(m_Translate);
}
}   // namespace ns_NiTransform_operator_mul_NiPoint3

// @f4 0x14000a6a0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationPrimitive {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationPrimitive(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationPrimitive

// @f4 0x14000a700
namespace ns_BGSAIWorldLocationPrimitive_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAIWorldLocationPrimitive_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_scalar_deleting_dtor

// @f4 0x14000a760
namespace ns_FindTriangleForLocationFilter_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char FindTriangleForLocationFilter_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FindTriangleForLocationFilter_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &FindTriangleForLocationFilter_vftable;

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
}   // namespace ns_FindTriangleForLocationFilter_scalar_deleting_dtor

// @f4 0x14000a7b0
namespace ns_FindTriangleForLocationFilterCheckDeltaZ_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char FindTriangleForLocationFilter_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FindTriangleForLocationFilterCheckDeltaZ_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &FindTriangleForLocationFilter_vftable;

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
}   // namespace ns_FindTriangleForLocationFilterCheckDeltaZ_scalar_deleting_dtor

// @f4 0x14000a800
namespace ns_vector_constructor_iterator {
typedef void (*ElementConstructor)(void* element);

void vector_constructor_iterator(void* storage, size_t elementSize, int32_t count,
                   ElementConstructor construct)
{
    char* current = static_cast<char*>(storage);
    while (--count >= 0)
    {
        construct(current);
        current += elementSize;
    }
}
}   // namespace ns_vector_constructor_iterator

// @f4 0x14000a8a0
namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle {
struct VolU32 {
    volatile uint32_t v;
};

struct HandleEntry {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Object {
    uint8_t pad00[0x20];
    BSHandleRefObject kRefObj;
};

struct BSPointerHandle {
    uint32_t uiHandle;
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32 BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead;
extern uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail;
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern BSPointerHandle BSUntypedPointerHandle_21_5_hNull;
void __fastcall BSReadWriteLock_LockForWrite(void* lock);
void __fastcall BSReadWriteLock_UnlockWrite(void* lock);
void __fastcall NiPointer_BSHandleRefObject_operator_assign(void** dst, BSHandleRefObject* obj);
}

__forceinline BSPointerHandle GetHandle(Object* apObject) {
    BSPointerHandle h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x14000a8a0
BSPointerHandle __fastcall CreateHandle(Object* apObject) {
    BSPointerHandle outHandle;
    if (apObject) {
        outHandle = GetHandle(apObject);
        if (outHandle == BSUntypedPointerHandle_21_5_hNull) {
            BSReadWriteLock_LockForWrite(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);

            outHandle = GetHandle(apObject);
            if (outHandle == BSUntypedPointerHandle_21_5_hNull) {
                if (BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v | age;
                    NiPointer_BSHandleRefObject_operator_assign(&entry.pObject, &apObject->kRefObj);
                    apObject->kRefObj.SetHandleEntryIndex(BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v);
                    uint32_t nextFree = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v].GetNextFree();
                    if (nextFree == BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v) {
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v = 0xFFFFFFFFu;
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail = 0xFFFFFFFFu;
                    } else {
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v = nextFree;
                    }
                }
            }

            BSReadWriteLock_UnlockWrite(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
        }
    }
    return outHandle;
}
}   // namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle

// @f4 0x14000aac0
namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull_address;

struct RefObjAac0 {
    char pad[0x28];
    uint32_t ref;
};

struct SelfAac0 {
    uint32_t field;
};

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(SelfAac0* self);

SelfAac0* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(SelfAac0* self, RefObjAac0* obj)
{
    if (!obj || (obj->ref & 0x3ff)) {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(self);
        return self;
    }
    self->field = BSUntypedPointerHandle_21_5_hNull_address;
    return self;
}
}   // namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle

// @f4 0x14000ab60
namespace ns_BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive {
// src: PC_PDB_2019 0x14000ab60

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[];

// Owns the slot table BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace ns_BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive

// @f4 0x14000ac90
namespace ns_BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2 {
struct RefBase {
    virtual ~RefBase();
    virtual void DeleteThis();
    volatile long refCount;

    void IncRef() {
        _InterlockedIncrement(&refCount);
    }

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj {
    uint8_t pad[0x20];
    RefBase ref;
};

struct HandleEntry {
    uint32_t flags;
    uint32_t pad;
    RefBase* objRef;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[];

struct SmartPtr {
    TargetObj* ptr;

    void Assign(TargetObj* p) {
        TargetObj* old = ptr;
        if (old != p) {
            if (p) {
                p->ref.IncRef();
            }
            ptr = p;
            if (old) {
                old->ref.DecRef();
            }
        }
    }

    void Clear() {
        TargetObj* old = ptr;
        ptr = NULL;
        if (old) {
            old->ref.DecRef();
        }
    }
};

// Resolves a handle into a ref-counted smart pointer and clears stale entries.
// src: reasoned name
bool __fastcall ResolveHandle(const uint32_t* handle, SmartPtr& out) {
    uint32_t id = *handle;
    if (id != 0) {
        uint32_t index = id & 0x1FFFFF;
        uint32_t age = id & 0x3E00000;
        HandleEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[index];
        RefBase* r = entry->objRef;
        TargetObj* target = r ? reinterpret_cast<TargetObj*>(reinterpret_cast<uintptr_t>(r) - 0x20) : NULL;
        out.Assign(target);
        uint32_t flags = entry->flags;
        if ((flags & 0x4000000) == 0 || (flags & 0x3E00000) != age || (static_cast<uint32_t>(out.ptr->ref.refCount) >> 11) != index) {
            out.Assign(NULL);
        }
    } else {
        if (out.ptr) {
            out.Clear();
        }
    }
    return out.ptr != NULL;
}
}   // namespace ns_BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2

// @f4 0x14000aef0
namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_IsValid {
extern "C" char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[];

struct HandleEntry_aef0 {
    uint32_t flags;
    uint32_t pad;
    void* ptr;
};

bool BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_IsValid(uint32_t* handlePtr)
{
    uint32_t h = *handlePtr;
    uint32_t idx = h & 0x1fffff;
    HandleEntry_aef0* entry = (HandleEntry_aef0*)(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address + (uint64_t)idx * 16);
    uint32_t flags = entry->flags;
    if ((flags & (1u << 26)) == 0 || ((flags ^ h) & 0x3e00000) != 0)
        return false;
    uint32_t v = *(uint32_t*)((char*)entry->ptr + 8);
    return (v >> 11) == idx ? true : false;
}
}   // namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_IsValid

// @f4 0x14000af40
namespace ns_BSPointerHandleManager_Entry_IsValid {
bool BSPointerHandleManager_Entry_IsValid(uint32_t* handlePtr, uint32_t idx)
{
    uint32_t v = *handlePtr;
    if ((v & (1u << 26)) == 0 || (v & 0x3e00000) != idx)
        return false;
    return true;
}
}   // namespace ns_BSPointerHandleManager_Entry_IsValid

// @f4 0x14000af90
namespace ns_BSAutoLockWriteLockPolicy_BSReadWriteLock_Lock {
class BSReadWriteLock
{
public:
    void LockForWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy;

template <>
struct BSAutoLockWriteLockPolicy<BSReadWriteLock>
{
    static void Lock(BSReadWriteLock& aLock);
};

// src: PC_PDB_2019 0x14000af90
void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Lock(BSReadWriteLock& aLock)
{
    aLock.LockForWrite();
}
}   // namespace ns_BSAutoLockWriteLockPolicy_BSReadWriteLock_Lock

// @f4 0x14000afb0
namespace ns_BSUntypedPointerHandle_21_5_QAge {
// A 32-bit flags word.
struct Flags {
    uint32_t flags;

    uint32_t BSUntypedPointerHandle_21_5_QAge() const;
};

// Returns bits 21-25 of the flags word, left in place.
uint32_t Flags::BSUntypedPointerHandle_21_5_QAge() const
{
    return flags & 0x3E00000;
}
}   // namespace ns_BSUntypedPointerHandle_21_5_QAge

// @f4 0x14000afc0
namespace ns_BSPointerHandleManager_Entry_QAge {
// Returns bits 21-25 of a 32-bit flags word, left in place.
uint32_t BSPointerHandleManager_Entry_QAge(const uint32_t* flags)
{
    return *flags & 0x3E00000;
}
}   // namespace ns_BSPointerHandleManager_Entry_QAge

// @f4 0x14000afd0
namespace ns_TESObjectREFR_QExtra_BGSAIWorldLocationPrimitive {
// Returns the pointer stored at offset 0x100 of an object.
void* TESObjectREFR_QExtra_BGSAIWorldLocationPrimitive(void* const* object)
{
    return object[0x100 / sizeof(void*)];
}
}   // namespace ns_TESObjectREFR_QExtra_BGSAIWorldLocationPrimitive

// @f4 0x14000afe0
namespace ns_BSHandleRefObject_QHandleEntryIndex {
struct Self {
    void* f000;
    unsigned int value;
};

// src: reasoned - shift of the dword at 0x8
unsigned int BSHandleRefObject_QHandleEntryIndex(Self* self)
{
    return self->value >> 0xb;
}
}   // namespace ns_BSHandleRefObject_QHandleEntryIndex

// @f4 0x14000aff0
namespace ns_BSUntypedPointerHandle_21_5_QIndex {
// Returns the low 21 bits of a 32-bit flags word.
uint32_t BSUntypedPointerHandle_21_5_QIndex(const uint32_t* flags)
{
    return *flags & 0x1FFFFF;
}
}   // namespace ns_BSUntypedPointerHandle_21_5_QIndex

// @f4 0x14000b000
namespace ns_BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_3;

// Returns the global pointer stored at BSTSingletonSDMBase_pinstanceS_3.
void* BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_3;
}
}   // namespace ns_BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x14000b010
namespace ns_BSTSingletonSDMBase_QInstance_BGSAIWorldLocationPrimitive {
extern void* BSTSingletonSDMBase_pinstanceS_3;

// Returns the global pointer stored at BSTSingletonSDMBase_pinstanceS_3.
void* BSTSingletonSDMBase_QInstance_BGSAIWorldLocationPrimitive()
{
    return BSTSingletonSDMBase_pinstanceS_3;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BGSAIWorldLocationPrimitive

// @f4 0x14000b020
namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSAIWorldLocationPrimitive {
extern void* BSTSingletonSDMBase_pinstanceS_3;

// Returns the address of the global slot BSTSingletonSDMBase_pinstanceS_3.
void** BSTSingletonSDMBase_QInstancePtr_BGSAIWorldLocationPrimitive()
{
    return &BSTSingletonSDMBase_pinstanceS_3;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSAIWorldLocationPrimitive

// @f4 0x14000b030
namespace ns_BSPointerHandleManager_Entry_QNextFreeEntry {
// Returns the low 21 bits of a 32-bit flags word.
uint32_t BSPointerHandleManager_Entry_QNextFreeEntry(const uint32_t* flags)
{
    return *flags & 0x1FFFFF;
}
}   // namespace ns_BSPointerHandleManager_Entry_QNextFreeEntry

// @f4 0x14000b040
namespace ns_BGSPrimitive_QRadii {
struct Object
{
    uint8_t unk00[0xC];
    uint8_t value; // 0x0C
};

// Returns the address of the member at offset 0xC.
uint8_t* BGSPrimitive_QRadii(Object* object)
{
    return &object->value;
}
}   // namespace ns_BGSPrimitive_QRadii

// @f4 0x14000b050
namespace ns_BSHandleRefObject_QRefCount {
// Returns the low 10 bits of the word stored at offset 8.
struct Unk {
    void* unk00;
    unsigned int unk08;
};

unsigned int BSHandleRefObject_QRefCount(Unk* obj) {
    return obj->unk08 & 0x3ff;
}
}   // namespace ns_BSHandleRefObject_QRefCount

// @f4 0x14000b060
namespace ns_NiTransform_QTranslateScale {
struct Record
{
    __m128 field00, field10, field20;
    __m128 value;
};

// src: reasoned - copies the record's aligned vector to the destination.
__m128* CopyRecordVector(const Record* record, __m128* destination)
{
    *destination = record->value;
    return destination;
}
}   // namespace ns_NiTransform_QTranslateScale

// @f4 0x14000b070
namespace ns_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_QType {
struct StaticTypeIdentity;
extern const StaticTypeIdentity BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;

class BGSAIWorldLocationPrimitive;
class BGSAIWorldLocation;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation> {
public:
    virtual const void* QType() const;
};

const void* BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation>::QType() const
{
    return &BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_QType

// @f4 0x14000b080
namespace ns_NiMatrix3_QXMCol {
void* NiMatrix3_QXMCol(__m128* src, void* dest, uint32_t idx)
{
    __m128 v = src[idx];
    _mm_store_ps((float*)dest, v);
    return dest;
}
}   // namespace ns_NiMatrix3_QXMCol

// @f4 0x14000b0a0
namespace ns_NiPoint4_QXMVector {
void* NiPoint4_QXMVector(const float* source, float* destination)
{
    _mm_store_ps(destination, _mm_load_ps(source));
    return destination;
}
}   // namespace ns_NiPoint4_QXMVector

// @f4 0x14000b0b0
namespace ns_NiPointer_BSHandleRefObject_Release {
struct RefObj_b0b0 {
    virtual void vfunc0();
    virtual void vfunc1();
    volatile long refCount;
};

void NiPointer_BSHandleRefObject_Release(void* unused, RefObj_b0b0* obj)
{
    if (!obj)
        return;
    long n = _InterlockedExchangeAdd(&obj->refCount, -1) - 1;
    if ((n & 0x3ff) != 0)
        return;
    obj->vfunc1();
}
}   // namespace ns_NiPointer_BSHandleRefObject_Release

// @f4 0x14000b0e0
namespace ns_NiPointer_TESObjectREFR_Release {
struct RefObj_b0e0 {
    virtual void vfunc0();
    virtual void vfunc1();
    volatile long refCount;
};

struct Holder_b0e0 {
    char pad[0x20];
    RefObj_b0e0 ref;
};

void NiPointer_TESObjectREFR_Release(void* unused, Holder_b0e0* holder)
{
    if (!holder)
        return;
    RefObj_b0e0* ref = &holder->ref;
    long n = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
    if ((n & 0x3ff) != 0)
        return;
    ref->vfunc1();
}
}   // namespace ns_NiPointer_TESObjectREFR_Release

// @f4 0x14000b110
namespace ns_BSUntypedPointerHandle_21_5_Set {
// BSUntypedPointerHandle_21_5_Set: OR two masks and store to the out dword.
// src: reasoned â€” register operands show a plain int-or combine.
void BSUntypedPointerHandle_21_5_Set(int* out, int a, int b) { *out = a | b; }
}   // namespace ns_BSUntypedPointerHandle_21_5_Set

// @f4 0x14000b120
namespace ns_BSUntypedPointerHandle_21_5_SetBitwiseNull {
struct Obj {
    int m_value;
};

void BSUntypedPointerHandle_21_5_SetBitwiseNull(Obj* self) { self->m_value = 0; }
}   // namespace ns_BSUntypedPointerHandle_21_5_SetBitwiseNull

// @f4 0x14000b130
namespace ns_BSHandleRefObject_SetHandleEntryIndex {
struct Holder130a { void* ptr; uint32_t raw; };

void BSHandleRefObject_SetHandleEntryIndex(Holder130a* self, uint32_t value)
{
    self->raw &= 0x3ff;
    self->raw |= (value << 11) | (1u << 10);
}
}   // namespace ns_BSHandleRefObject_SetHandleEntryIndex

// @f4 0x14000b150
namespace ns_BSPointerHandleManager_Entry_SetInUse {
struct Self {

    unsigned int value;
};

// src: reasoned - sets flag bits in the dword at 0x0
void BSPointerHandleManager_Entry_SetInUse(Self* self)
{
    self->value |= 0x4000000;
}
}   // namespace ns_BSPointerHandleManager_Entry_SetInUse

// @f4 0x14000b160
namespace ns_NiTransform_SetTranslateScale {
struct VectorHolder
{
    uint8_t header[0x30];
    __m128 value;   // 0x30
};

// Stores a 16-byte aligned vector into the member at offset 0x30.
void NiTransform_SetTranslateScale(VectorHolder* holder, const __m128* value)
{
    holder->value = *value;
}
}   // namespace ns_NiTransform_SetTranslateScale

// @f4 0x14000b170
namespace ns_NiMatrix3_SetXMCol {
// Stores the vector at index.
void NiMatrix3_SetXMCol(__m128* vectors, uint32_t index, const __m128& value)
{
    vectors[index] = value;
}
}   // namespace ns_NiMatrix3_SetXMCol

// @f4 0x14000b180
namespace ns_NiPoint4_SetXMVector {
// NiPoint4_SetXMVector: copy one aligned 16-byte SSE vector from src to dst.
void NiPoint4_SetXMVector(__m128* dst, const __m128* src) {
    *dst = *src;
}
}   // namespace ns_NiPoint4_SetXMVector

// @f4 0x14000b190
namespace ns_BSAutoLockWriteLockPolicy_BSReadWriteLock_Unlock {
class BSReadWriteLock
{
public:
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy;

template <>
struct BSAutoLockWriteLockPolicy<BSReadWriteLock>
{
    static void Unlock(BSReadWriteLock& aLock);
};

// src: PC_PDB_2019 0x14000b190
void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Unlock(BSReadWriteLock& aLock)
{
    aLock.UnlockWrite();
}
}   // namespace ns_BSAutoLockWriteLockPolicy_BSReadWriteLock_Unlock

// @f4 0x14000b1a0
namespace ns_NiMatrix3_Verify {
// Does nothing (an empty override or callback).
void NiMatrix3_Verify()
{
}
}   // namespace ns_NiMatrix3_Verify

// @f4 0x14000b1b0
namespace ns_DirectX_XMLoadFloat4A {
// Returns the 128-bit vector stored at the argument.
__m128 DirectX_XMLoadFloat4A(__m128* p)
{
    return *p;
}
}   // namespace ns_DirectX_XMLoadFloat4A

// @f4 0x14000b1c0
namespace ns_DirectX_XMStoreFloat4A {
void DirectX_XMStoreFloat4A(__m128* destination, const __m128* source)
{
    *destination = *source;
}
}   // namespace ns_DirectX_XMStoreFloat4A

// @f4 0x14000b1d0
namespace ns_DirectX_XMVectorAdd {
__m128 DirectX_XMVectorAdd(const __m128* left, const __m128* right)
{
    return _mm_add_ps(*left, *right);
}
}   // namespace ns_DirectX_XMVectorAdd

// @f4 0x14000b1e0
namespace ns_DirectX_XMVectorMultiply {
__m128 DirectX_XMVectorMultiply(const __m128* left, const __m128* right)
{
    return _mm_mul_ps(*left, *right);
}
}   // namespace ns_DirectX_XMVectorMultiply

// @f4 0x14000b1f0
namespace ns_DirectX_XMVectorReplicate {
// Broadcast a scalar float across all four lanes of the vector.
__m128 DirectX_XMVectorReplicate(float f)
{
    return _mm_set1_ps(f);
}
}   // namespace ns_DirectX_XMVectorReplicate

// @f4 0x14000b200
namespace ns_NiPointer_BSHandleRefObject_getPtr {
// Holds one pointer as its first member.
struct FirstPointer
{
    void* unk00;   // 00
};

void* NiPointer_BSHandleRefObject_getPtr(FirstPointer* self)
{
    return self->unk00;
}
}   // namespace ns_NiPointer_BSHandleRefObject_getPtr
