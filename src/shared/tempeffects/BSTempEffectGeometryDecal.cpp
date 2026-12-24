// Functions of shared/tempeffects/BSTempEffectGeometryDecal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1407332b0
namespace ns_lambda_319744d8_operator_call {
struct Uint16Table {
    uint16_t* entries;
};

struct BufferRef {
    uint8_t* data;
};

struct RecordRef {
    uint8_t* records;
};

struct ModeConfig {
    uint8_t unk00[0xc8];
    uint8_t mode;
};

struct RemapState {
    Uint16Table* volatile sourceTable;
    Uint16Table* destTable;
    uint32_t* outputCount;
    BufferRef* destBuffer;
    uint16_t* nextIndex;
    uint32_t* recordSize;
    BufferRef* srcBuffer;
    uint32_t* elementSize;
    uint32_t* extraOffset;
    ModeConfig* config;
    RecordRef* recordRef;
};

extern "C" const __declspec(align(16)) __m128 subTexMul;
extern "C" const __declspec(align(16)) __m128 subTexAdd1;
extern "C" const __declspec(align(16)) __m128 subTexAdd2;
extern "C" const __declspec(align(16)) __m128 subTexAdd3;

extern "C" uint16_t DirectX_PackedVector_XMConvertFloatToHalf(float value);
// src: PC_PDB_2019 0x1407332b0

// src: PC_PDB_2019 0x1407332b0
void lambda_319744d8_operator_call(RemapState* state, uint16_t index)
{
    size_t byteOffset = (size_t)index * 2;
    uint16_t mapped = *(uint16_t*)((uint8_t*)state->sourceTable->entries + byteOffset);
    if (mapped != 0xffff)
    {
        state->destTable->entries[*state->outputCount] = mapped;
        ++*state->outputCount;
        return;
    }

    memcpy_s(state->destBuffer->data + (*state->nextIndex) * (*state->recordSize),
             *state->recordSize,
             state->srcBuffer->data + (*state->elementSize) * index,
             *state->recordSize);

    uint8_t* output = state->destBuffer->data + *state->extraOffset + (*state->nextIndex) * (*state->recordSize);

    uint8_t mode = state->config->mode;

    if (mode > 3)
    {
        const __m128* first = (const __m128*)(state->recordRef->records + (size_t)index * 16);
        *(uint16_t*)output = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(*first));
        uint16_t result = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(
            _mm_load_ss((const float*)((const uint8_t*)first + 4))));
        *(uint16_t*)(output + 2) = result;
    }
    else
    {
        const uint64_t* recs = (const uint64_t*)state->recordRef->records;
        __m128 values = *(__m128*)(recs + (size_t)index * 2);
        values = _mm_mul_ps(values, subTexMul);
        switch (mode)
        {
        case 1:
            values = _mm_add_ps(values, subTexAdd1);
            break;
        case 2:
            values = _mm_add_ps(values, subTexAdd2);
            break;
        case 3:
            values = _mm_add_ps(values, subTexAdd3);
            break;
        }
        *(uint16_t*)output = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(values));
        values = _mm_shuffle_ps(values, values, 0x55);
        *(uint16_t*)(output + 2) = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(values));
    }

    uint16_t* sourceEntries = state->sourceTable->entries;
    uint16_t current = *state->nextIndex;
    *((uint16_t*)((uintptr_t)sourceEntries + byteOffset)) = current;
    state->destTable->entries[*state->outputCount] = current;
    ++*state->outputCount;
    ++*state->nextIndex;
}
}   // namespace ns_lambda_319744d8_operator_call

// @f4 0x1407334a0
namespace ns_lambda_984cb5f7_operator_call {
extern const __m128 DirectX_g_XMMask3;

struct BSGeometrySegmentData
{
    uint32_t GetStartIndex(uint32_t, uint32_t) const;
    uint32_t GetNumPrimitives(uint32_t, uint32_t) const;
};

struct GeometryDecalSegment
{
    BSGeometrySegmentData* segmentData;
};

struct GeometryDecalLambda
{
    GeometryDecalSegment* segment;
    const uint16_t** indices;
    const __m128** vertices;
    const __m128* normals;
    void* shouldAddContext;
    void* markContext;
    uint32_t** output;
    uint32_t* outputCount;

    void operator()(uint32_t aSegment, uint32_t aSubSegment) const;
};

bool ShouldAddTriangle(const float*, const float*, const float*);
void lambda_319744d8_operator_call(void*, uint16_t);

inline __m128 Dot3(__m128 a, __m128 b)
{
    __m128 mul = _mm_mul_ps(a, b);
    __m128 shuf = _mm_shuffle_ps(mul, mul, 0x99);
    mul = _mm_add_ss(mul, shuf);
    shuf = _mm_shuffle_ps(shuf, shuf, 0x55);
    mul = _mm_add_ss(mul, shuf);
    return _mm_shuffle_ps(mul, mul, 0);
}

// src: PC_PDB_2019 0x1407334a0
void GeometryDecalLambda::operator()(uint32_t aSegment, uint32_t aSubSegment) const
{
    uint32_t start = segment->segmentData->GetStartIndex(aSegment, aSubSegment);
    uint32_t count = segment->segmentData->GetNumPrimitives(aSegment, aSubSegment);
    if (count != 0)
    {
        uint64_t remaining = count;
        __m128 zero = _mm_setzero_ps();
        uint32_t cursor = start;

        do
        {
            uint32_t first = (*indices)[cursor++];
            uint32_t second = (*indices)[cursor++];
            uint32_t third = (*indices)[cursor++];

            __m128 ab = _mm_sub_ps((*vertices)[second], (*vertices)[first]);
            __m128 ac = _mm_sub_ps((*vertices)[third], (*vertices)[first]);

            __m128 ab1 = _mm_shuffle_ps(ab, ab, 0xc9);
            __m128 ac1 = _mm_shuffle_ps(ac, ac, 0xd2);
            __m128 ab2 = _mm_shuffle_ps(ab1, ab1, 0xc9);
            __m128 ac2 = _mm_shuffle_ps(ac1, ac1, 0xd2);

            __m128 cross = _mm_mul_ps(ac1, ab1);
            cross = _mm_sub_ps(cross, _mm_mul_ps(ac2, ab2));
            cross = _mm_and_ps(cross, DirectX_g_XMMask3);
            __m128 dot = Dot3(cross, *normals);
            __m128 mask = _mm_cmplt_ps(dot, zero);

            if ((_mm_movemask_ps(mask) & 7) == 7)
            {
                const __m128* triVerts = *(const __m128**)shouldAddContext;
                if (ShouldAddTriangle((const float*)&triVerts[first],
                                  (const float*)&triVerts[second],
                                  (const float*)&triVerts[third]))
                {
                    lambda_319744d8_operator_call(markContext, (uint16_t)first);
                    lambda_319744d8_operator_call(markContext, (uint16_t)second);
                    lambda_319744d8_operator_call(markContext, (uint16_t)third);

                    uint32_t packed = (uint32_t)(uint8_t)aSubSegment;
                    packed |= (uint32_t)(uint8_t)aSegment << 8;
                    packed <<= 8;

                    uint32_t* out = *output;
                    out[*outputCount] = packed;
                    ++*outputCount;
                }
            }
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace ns_lambda_984cb5f7_operator_call

// @f4 0x140733650
namespace ns_lambda_b2683a3f_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b2683a3f_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_b2683a3f_operator_call

// @f4 0x1407336d0
namespace ns_lambda_9af16878_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_9af16878_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_9af16878_operator_call

// @f4 0x140733760
namespace ns_lambda_34b05dac_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_34b05dac_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_34b05dac_operator_call

// @f4 0x1407337b0
namespace ns_lambda_34b05dac_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_34b05dac_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_34b05dac_helper_func_cdecl

// @f4 0x140733830
namespace ns_lambda_b932c568_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_b932c568_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_b932c568_operator_call

// @f4 0x140733850
namespace ns_lambda_b932c568_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_b932c568_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_b932c568_helper_func_cdecl

// @f4 0x1407338c0
namespace ns_BSLoadGameAVObject_BSTriShape_BGSLoadGameBuffer_BSTriShape_bool_bool {
class NiAVObject
{
public:
    virtual ~NiAVObject();
};

class BSGeometry : public NiAVObject
{
public:
    virtual ~BSGeometry();
};

class BSTriShape : public BSGeometry
{
public:
    virtual ~BSTriShape();
};

bool BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject_bool_bool(void* source, NiAVObject** object);

// Looks up an object and returns it as a BSTriShape when it is one.
bool BSLoadGameAVObject_BSTriShape(void* source, BSTriShape** shape)
{
    NiAVObject* object = 0;
    bool result = BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject_bool_bool(source, &object);
    *shape = dynamic_cast<BSTriShape*>(object);
    return result;
}
}   // namespace ns_BSLoadGameAVObject_BSTriShape_BGSLoadGameBuffer_BSTriShape_bool_bool

// @f4 0x140733920
namespace ns_BSLoadGameAVObject_BSTriShape_BGSLoadGameBuffer_NiPointer_BSTriShape_bool_bool {
// Loads a scene object from a save-game buffer through the untyped loader and keeps it in the caller's smart pointer
// only when it is a BSTriShape (an object of another type leaves the pointer empty); answers the loader's result.
// Names from the PDB (src: PDB 1.10.155): BSLoadGameAVObject (the template and the untyped overload, in a comment),
// BGSLoadGameBuffer, NiPointer with m_pObject, NiRefObject with m_uiRefCount and DeleteThis; class names also from
// RTTI. The Ni types are private stand-ins until include/ has them.

class BGSLoadGameBuffer;   // src: RTTI

// src: RTTI; members and slots from PDB 1.10.155
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;
};

class NiObject : public NiRefObject {};      // src: RTTI
class NiObjectNET : public NiObject {};      // src: RTTI
class NiAVObject : public NiObjectNET {};    // src: RTTI
class BSGeometry : public NiAVObject {};     // src: RTTI
class BSTriShape : public BSGeometry {};     // src: RTTI

// src: PDB 1.10.155 (member name)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object)
        {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// BSLoadGameAVObject, the untyped loader (src: PDB 1.10.155)
bool BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject_bool_bool(BGSLoadGameBuffer* buffer, NiAVObject*& object, bool ignoreDecal, bool ignoreSkinnedDecal);

// src: PDB 1.10.155 (function template name)
template <class T>
bool BSLoadGameAVObject(BGSLoadGameBuffer* buffer, NiPointer<T>& object, bool ignoreDecal, bool ignoreSkinnedDecal)
{
    NiAVObject* loaded = 0;
    bool result = BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject_bool_bool(buffer, loaded, ignoreDecal, ignoreSkinnedDecal);
    object = dynamic_cast<T*>(loaded);
    return result;
}

template bool BSLoadGameAVObject<BSTriShape>(BGSLoadGameBuffer* buffer, NiPointer<BSTriShape>& object, bool ignoreDecal,
                                             bool ignoreSkinnedDecal);
}   // namespace ns_BSLoadGameAVObject_BSTriShape_BGSLoadGameBuffer_NiPointer_BSTriShape_bool_bool

// @f4 0x1407339a0
namespace ns_BSLoadGameAVObject_NiNode_BGSLoadGameBuffer_NiNode_bool_bool {
extern "C" void* NiNode_RTTI_Type_Descriptor;
extern "C" void* NiAVObject_RTTI_Type_Descriptor;
extern "C" void* RTDynamicCast(void* obj, void* typeSrc, void* typeDst, void* typeNiNode, int flags);
extern "C" bool BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject_bool_bool(void* self, void** out);

extern "C" bool BSLoadGameAVObject_NiNode_BGSLoadGameBuffer_NiNode_bool_bool(void* self, void** out)
{
    void* obj = nullptr;
    bool result = BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject_bool_bool(self, &obj);
    void* casted = RTDynamicCast(obj, nullptr, &NiAVObject_RTTI_Type_Descriptor, &NiNode_RTTI_Type_Descriptor, 0);
    *out = casted;
    return result;
}
}   // namespace ns_BSLoadGameAVObject_NiNode_BGSLoadGameBuffer_NiNode_bool_bool

// @f4 0x140733a00
namespace ns_BSLoadGameAVObject_NiNode_BGSLoadGameBuffer_NiPointer_NiNode_bool_bool {
// Reference-counted engine object.  src: RTTI
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;  // 0x08
};

class NiObject : public NiRefObject
{
};

// Scene graph object.  src: RTTI
class NiAVObject : public NiObject
{
};

// Scene graph node.  src: RTTI
class NiNode : public NiAVObject
{
};

// Counted pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other)
        {
            if (other)
                other->IncRefCount();
            object = other;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* object;
};

struct ModelSource;

bool BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject_bool_bool(ModelSource* source, NiAVObject** object);

// Loads the source's 3D and keeps it when it is a node; returns whether loading worked.
bool BSLoadGameAVObject_NiNode_BGSLoadGameBuffer_NiPointer_NiNode_bool_bool(ModelSource* source, NiPointer<NiNode>* node)
{
    NiAVObject* object = 0;
    bool loaded = BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject_bool_bool(source, &object);
    *node = dynamic_cast<NiNode*>(object);
    return loaded;
}
}   // namespace ns_BSLoadGameAVObject_NiNode_BGSLoadGameBuffer_NiPointer_NiNode_bool_bool

// @f4 0x140733a80
namespace ns_BSTEAutoScrapPtr_unsigned_char_ctor {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct Holder
{
    void* block;
};

Holder* BSTEAutoScrapPtr_unsigned_char_ctor(Holder* self, uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    self->block = ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), size, 0x10);
    return self;
}
}   // namespace ns_BSTEAutoScrapPtr_unsigned_char_ctor

// @f4 0x140733ae0
namespace ns_BSTEAutoScrapPtr_unsigned_short_ctor {
class MemoryManager;
class ScrapHeap;
uint8_t * BSTEAutoScrapPtr_unsigned_short_ctor(uint8_t *self,uint32_t a1);
class MemoryManager {
    friend uint8_t * BSTEAutoScrapPtr_unsigned_short_ctor(uint8_t *self,uint32_t a1);
public:
    ScrapHeap * GetThreadScrapHeap();
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class ScrapHeap {
public:
    void * Allocate(unsigned __int64, unsigned __int64);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

uint8_t * BSTEAutoScrapPtr_unsigned_short_ctor(uint8_t *self,uint32_t a1)
{
    uint8_t *v1;

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v1 = ((uint8_t *)(((ScrapHeap *)((((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->GetThreadScrapHeap())))))->Allocate((uint64_t)a1 * 2, 0x10)));
    *(uint8_t **)self = v1;
    return self;
}
}   // namespace ns_BSTEAutoScrapPtr_unsigned_short_ctor

// @f4 0x140733b40
namespace ns_BSTEAutoScrapPtr_unsigned_int_ctor {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t alignment);

struct Holder
{
    void* block;
};

Holder* BSTEAutoScrapPtr_unsigned_int_ctor(Holder* self, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    self->block = ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), (uint64_t)count << 2, 0x10);
    return self;
}
}   // namespace ns_BSTEAutoScrapPtr_unsigned_int_ctor

// @f4 0x140733ba0
namespace ns_BSTEAutoScrapPtr_m128_ctor {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t alignment);

struct Holder
{
    void* block;
};

Holder* BSTEAutoScrapPtr_m128_ctor(Holder* self, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    self->block = ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), (uint64_t)count << 4, 0x10);
    return self;
}
}   // namespace ns_BSTEAutoScrapPtr_m128_ctor

// @f4 0x140733c00
namespace ns_ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_ctor {
uint64_t ITempEffectFactory_RegisterFactory(uint8_t, uint64_t);

extern unsigned char ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable[];

uint64_t ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable);
    ITempEffectFactory_RegisterFactory(3, arg1);
    return arg1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_ctor

// @f4 0x140733c30
namespace ns_BSTEAutoScrapPtr_unsigned_char_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTEAutoScrapPtr_unsigned_char_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BSTEAutoScrapPtr_unsigned_char_dtor

// @f4 0x140733c80
namespace ns_BSTEAutoScrapPtr_unsigned_short_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTEAutoScrapPtr_unsigned_short_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BSTEAutoScrapPtr_unsigned_short_dtor

// @f4 0x140733cd0
namespace ns_BSTEAutoScrapPtr_unsigned_int_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTEAutoScrapPtr_unsigned_int_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BSTEAutoScrapPtr_unsigned_int_dtor

// @f4 0x140733d20
namespace ns_BSTEAutoScrapPtr_m128_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTEAutoScrapPtr_m128_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BSTEAutoScrapPtr_m128_dtor

// @f4 0x140733d70
namespace ns_ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_dtor {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable[];
extern unsigned char ITempEffectFactory_vftable[];

uint64_t ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable);
    ITempEffectFactory_UnregisterFactory(3);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
    return reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_dtor

// @f4 0x140733e10
namespace ns_ConcreteTempEffectFactory_scalar_deleting_dtor_BSTempEffectGeometryDecal {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_scalar_deleting_dtor_BSTempEffectGeometryDecal(Object* apArg1, int apArg2)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable;
    ITempEffectFactory_UnregisterFactory(3, apArg2);
    apArg1->m0 = ITempEffectFactory_vftable;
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
}   // namespace ns_ConcreteTempEffectFactory_scalar_deleting_dtor_BSTempEffectGeometryDecal

// @f4 0x140733e80
namespace ns_BSTempEffectGeometryDecal_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTempEffectGeometryDecal_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffectGeometryDecal_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTempEffectGeometryDecal_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTempEffectGeometryDecal_scalar_deleting_dtor

// @f4 0x140733ee0
namespace ns_ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_Create {
class MemoryManager;
class BSTempEffectGeometryDecal;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSTempEffectGeometryDecal* BSTempEffectGeometryDecal_ctor_void(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<BSTempEffectGeometryDecal, static_cast<TEMP_EFFECT_TYPE>(3)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual BSTempEffectGeometryDecal* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
BSTempEffectGeometryDecal* ConcreteTempEffectFactory<BSTempEffectGeometryDecal, static_cast<TEMP_EFFECT_TYPE>(3)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0xd0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSTempEffectGeometryDecal_ctor_void(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_Create

// @f4 0x140733f40
namespace ns_BSTempEffectGeometryDecal_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSTempEffectGeometryDecal_ms_RTTI;

class BSTempEffectGeometryDecal {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectGeometryDecal::GetRTTI() const
{
    return &BSTempEffectGeometryDecal_ms_RTTI;
}
}   // namespace ns_BSTempEffectGeometryDecal_GetRTTI

// @f4 0x140733f50
namespace ns_BSTempEffectGeometryDecal_GetType {
// src: RTTI .?AVBSTempEffectGeometryDecal@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectGeometryDecal {
public:
    virtual uint32_t GetType();  // vtable slot 47
};

// Returns the constant 3 for this class.
uint32_t BSTempEffectGeometryDecal::GetType()
{
    return 3;
}
}   // namespace ns_BSTempEffectGeometryDecal_GetType

// @f4 0x140733f60
namespace ns_FixedStrings_QDecal {
// src: reasoned name

extern unsigned char FixedStrings_strDecal[];

void* FixedStrings_QDecal()
{
    return FixedStrings_strDecal;
}
}   // namespace ns_FixedStrings_QDecal

// @f4 0x140733f70
namespace ns_BSEffectShaderProperty_SetClampMode {
struct Inner {
    char pad[0xb4];
    uint8_t value;
};

struct Obj {
    char pad[0x58];
    Inner* inner;
    void BSEffectShaderProperty_SetClampMode(uint8_t v);
};

void Obj::BSEffectShaderProperty_SetClampMode(uint8_t v) {
    inner->value = v;
}
}   // namespace ns_BSEffectShaderProperty_SetClampMode

// @f4 0x140733f80
namespace ns_NiAVObject_SetWorldScale {
void NiAVObject_SetWorldScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xac) = value;
}
}   // namespace ns_NiAVObject_SetWorldScale

// @f4 0x140733f90
namespace ns_DirectX_XMConvertVectorUIntToFloat {
// src: PC_PDB_2019 0x140733f90, DirectXMath (DirectXMathConvert.inl), XMConvertVectorUIntToFloat

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

extern const __m128 DirectX_g_XMNegativeZero;   // g_XMNegativeZero
extern const __m128 DirectX_g_XMFixUnsigned;   // g_XMFixUnsigned

namespace DirectX
{
    XMVECTOR XMConvertVectorUIntToFloat(FXMVECTOR VUInt, unsigned int DivExponent)
    {
        // For the values that are higher than 0x7FFFFFFF, a fixup is needed
        XMVECTOR vMask = _mm_and_ps(VUInt, DirectX_g_XMNegativeZero);
        // Force all values positive
        XMVECTOR vResult = _mm_xor_ps(VUInt, vMask);
        // Convert to floats
        vResult = _mm_cvtepi32_ps(_mm_castps_si128(vResult));
        // Convert 0x80000000 -> 0xFFFFFFFF
        __m128i iMask = _mm_srai_epi32(_mm_castps_si128(vMask), 31);
        // For only the ones that are too big, add the fixup
        vMask = _mm_and_ps(_mm_castsi128_ps(iMask), DirectX_g_XMFixUnsigned);
        vResult = _mm_add_ps(vResult, vMask);
        // Apply the divisor 2^-DivExponent
        unsigned int uScale = 0x3F800000U - (DivExponent << 23);
        // Splat
        iMask = _mm_set1_epi32(uScale);
        vResult = _mm_mul_ps(vResult, _mm_castsi128_ps(iMask));
        return vResult;
    }
}
}   // namespace ns_DirectX_XMConvertVectorUIntToFloat

// @f4 0x140733fd0
namespace ns_DirectX_XMLoadFloat3 {
// src: Gamebryo NiPoint3
struct NiPoint3_140733fd0
{
    float x, y, z;
};

// Reasoned: a point loaded into a vector (x, y, z, 0).
__m128 DirectX_XMLoadFloat3(const NiPoint3_140733fd0& p)
{
    __m128 xy = _mm_unpacklo_ps(_mm_load_ss(&p.x), _mm_load_ss(&p.y));
    return _mm_movelh_ps(xy, _mm_load_ss(&p.z));
}
}   // namespace ns_DirectX_XMLoadFloat3
