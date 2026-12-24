// Functions of shared/water/TESWater in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1407db450
namespace ns_lambda_3763db3e_ctor_TESWater {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_TESWater(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_TESWater

// @f4 0x1407db470
namespace ns_lambda_3763db3e_operator_call_TESWater {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_TESWater(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_TESWater(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_TESWater

// @f4 0x1407db4b0
namespace ns_hkMath_quadReciprocal_TESWater {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_TESWater(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_TESWater

// @f4 0x1407db4d0
namespace ns_hkMath_quadReciprocalSquareRoot_TESWater {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_TESWater(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_TESWater

// @f4 0x1407db500
namespace ns_hkMath_quadFabs_TESWater {
// Reasoned: the absolute value of four floats (clears the sign bits).
__m128i hkMath_quadFabs_TESWater(const __m128i& value)
{
    return _mm_srli_epi32(_mm_slli_epi32(value, 1), 1);
}
}   // namespace ns_hkMath_quadFabs_TESWater

// @f4 0x1407db520
namespace ns_lambda_3917b636_ctor_TESWater {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_TESWater(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_TESWater

// @f4 0x1407db530
namespace ns_lambda_3917b636_operator_call_TESWater {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_TESWater(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_TESWater

// @f4 0x1407db580
namespace ns_lambda_4b841932_operator_call_TESWater {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_TESWater(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_TESWater

// @f4 0x1407db5d0
namespace ns_TESWaterObject_ctor {
extern uint32_t NiRefObject_ms_uiObjects;
void NiPlane_ctor_void(void*) throw();
void BSTArrayHeapAllocator_ctor(void*) throw();
void BSTArrayBase_ctor(void*) throw();

class NiRefObject {
public:
    NiRefObject() throw() : m_uiRefCount(0) {
        _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject() throw() {}
    virtual void DeleteThis() throw() {}

    uint32_t m_uiRefCount;
};

struct Member10 {
    Member10() throw() {
        NiPlane_ctor_void(this);
    }
    uint64_t a;
    uint64_t b;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : ptr(0) {}
    NiPointer& operator=(T* p) throw() {
        T* old = ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement((long*)&p->m_uiRefCount);
            }
            ptr = p;
            if (old) {
                long fc_t1 = _InterlockedDecrement ( ( long * ) & old -> m_uiRefCount ) ;
                if ( fc_t1 == 0 ) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
    T* ptr;
};

class ObjArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ObjArray() throw() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor((uint8_t*)this + 0x10);
    }
};

class TESWaterObject : public NiRefObject {
public:
    TESWaterObject(NiRefObject* param) throw();

    Member10 m10;
    NiPointer<NiRefObject> m20;
    NiPointer<NiRefObject> m28;
    uint64_t m30;
    NiPointer<NiRefObject> m38;
    NiPointer<NiRefObject> m40;
    NiPointer<NiRefObject> m48;
    ObjArray m50;
    uint8_t m68;
};

TESWaterObject::TESWaterObject(NiRefObject* param) throw()
{
    m20 = param;
    m68 = 0;
    m30 = 0;
}
}   // namespace ns_TESWaterObject_ctor

// @f4 0x1407db690
namespace ns_TESWaterObject_dtor {
// addr: 0x1407db690
// src: PC_PDB_2019 0x1407db690 (TESWaterObject::~TESWaterObject)
// src: reasoned from the member layout and the destructor order

// TESWaterObject vftable
extern void* TESWaterObject_vftable[];
// NiRefObject vftable
extern void* NiRefObject_vftable[];
// NiRefObject::ms_uiObjects
extern long NiRefObject_ms_uiObjects;

struct NiRefObject1407db690
{
    virtual ~NiRefObject1407db690();
    virtual void DeleteThis();

    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    long m_uiRefCount;
};

struct NiPointer1407db690
{
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiRefObject1407db690* m_pObject;
};

struct ShaderMaterial
{
    void* vtable;
    int iType;
};

struct BSWaterShaderMaterial;

struct TESWaterForm1407db690
{
    // TESWaterForm::SetWaterMaterial
    void TESWaterForm_SetWaterMaterial(BSWaterShaderMaterial* apMaterial);

    uint8_t unk000[0x1f8];
    ShaderMaterial* pMaterial;
};

struct BSTArray1407db690
{
    // BSTArray<NiPointer<BSMultiBoundAABB>>::~BSTArray
    void BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_dtor();

    void* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

struct TESWaterObject1407db690
{
    void TESWaterObject_dtor();

    void* vtable;
    long m_uiRefCount;
    float kWaterPlane[4];
    NiPointer1407db690 spWaterObject;
    NiPointer1407db690 spWaterRipples;
    TESWaterForm1407db690* pWaterType;
    NiPointer1407db690 spWaterReflections;
    NiPointer1407db690 spWaterNormals;
    NiPointer1407db690 spWaterDisplacement;
    BSTArray1407db690 kMultiBounds;
};

// Destructor: drops the water material, then releases the members in reverse order.
void TESWaterObject1407db690::TESWaterObject_dtor()
{
    vtable = TESWaterObject_vftable;
    if (pWaterType && pWaterType->pMaterial && pWaterType->pMaterial->iType == 2)
        pWaterType->TESWaterForm_SetWaterMaterial(0);

    kMultiBounds.BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_dtor();

    spWaterDisplacement.Release();
    spWaterNormals.Release();
    spWaterReflections.Release();
    spWaterRipples.Release();
    spWaterObject.Release();

    vtable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_TESWaterObject_dtor

// @f4 0x1407db760
namespace ns_TESWaterObject_SetPosition {
uint64_t TESWaterDisplacement_SetPosition(uint64_t, uint64_t, uint64_t, uint64_t);

void TESWaterObject_SetPosition(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value101;
    const uint64_t value221 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value221 == 0)) {
        TESWaterDisplacement_SetPosition(value221, arg2, arg3, arg4);
    }
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (!(value361 == 0)) {
        const uint32_t value451 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(value361 + 0x20) = value451;
    }
}
}   // namespace ns_TESWaterObject_SetPosition

// @f4 0x1407db9b0
namespace ns_TESWaterReflections_dtor {
// src: PC_PDB_2019 0x1407db9b0 (declaration types; members are read and written at byte offsets)

extern uint8_t NiRefObject_vftable[];
extern uint8_t TESWaterReflections_vftable[];
extern uint8_t NiRefObject_ms_uiObjects[];

uint64_t TESWaterReflections_dtor(uint8_t* a0)
{
    uint64_t t0;
    int32_t r1;
    uint64_t t2;
    int32_t r3;
    uint64_t t4;
    int32_t r5;
    *(uint64_t*)(a0) = (uint64_t)TESWaterReflections_vftable;
    if ((*(uint64_t*)(a0 + 0x38) != (uint64_t)0)) {
        ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x38)) + 0xc0))(*(uint64_t*)(a0 + 0x38), 1);
        *(uint64_t*)(a0 + 0x38) = (uint64_t)0;
    }
    t0 = *(uint64_t*)(a0 + 0x40);
    if ((t0 != (uint64_t)0)) {
        r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((r1 == 0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0)))(t0, 1);
        }
    }
    t2 = *(uint64_t*)(a0 + 0x30);
    if ((t2 != (uint64_t)0)) {
        r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
        if ((r3 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))(t2);
        }
    }
    t4 = *(uint64_t*)(a0 + 0x28);
    if ((t4 != (uint64_t)0)) {
        r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
        if ((r5 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))(t4);
        }
    }
    *(uint64_t*)(a0) = (uint64_t)NiRefObject_vftable;
    _InterlockedDecrement((long*)NiRefObject_ms_uiObjects);
    return (uint64_t)NiRefObject_vftable;
}
}   // namespace ns_TESWaterReflections_dtor

// @f4 0x1407e17e0
namespace ns_hknpClosestPointFuncs_externMeshVsShape_TESWater {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context
{
    Context(const Context& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape* shape,
                         unsigned int key, ChildShape* child, void** queryData);
};

struct Walker
{
    void* dispatcher;                       // 0x00
    ChildListener* listener;      // 0x08
    ChildShape* childShape;       // 0x10
};

struct ChildData
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds
{
    ChildData lower;
    ChildData upper;
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, Query* query, Context* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_TESWater(Walker* walker, const Query* query, const Context* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape* shape = (Shape*)query->shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData data;
        children->GetChild(i, &data);
        ChildShape* child = walker->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_TESWater

// @f4 0x1407e1a20
namespace ns_hknpClosestPointFuncs_compoundVsShape_TESWater {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_TESWater(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_TESWater

// @f4 0x1407e1d60
namespace ns_hknpClosestPointFuncs_compoundVsCompound_TESWater {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped_TESWater(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_TESWater(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_TESWater(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_TESWater(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_TESWater(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_TESWater
