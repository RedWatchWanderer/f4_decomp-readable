// Functions of bsgraphics/BSGraphicsUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include "BSSpinLock.h"

// @f4 0x141d2e120
namespace ns_BSGraphics_Utility_SkinVertex {
namespace BSGraphics {
    namespace Utility {
        void SkinVertex(__m128& avOut, const __m128& avIn, unsigned char* apVertBoneData, DirectX::XMMATRIX* apBoneTransforms, bool abInverse);
    }
}

// src: PC_PDB_2019 0x141d2e120
void BSGraphics::Utility::SkinVertex(__m128& avOut, const __m128& avIn, unsigned char* apVertBoneData, DirectX::XMMATRIX* apBoneTransforms, bool abInverse)
{
    using namespace DirectX;
    using namespace DirectX::PackedVector;

    const unsigned char* pIndices = apVertBoneData + 8;
    const XMHALF4* pHalfWeights = reinterpret_cast<const XMHALF4*>(apVertBoneData);
    XMVECTORF32 vWeights = {
        XMConvertHalfToFloat(pHalfWeights->x),
        XMConvertHalfToFloat(pHalfWeights->y),
        XMConvertHalfToFloat(pHalfWeights->z),
        XMConvertHalfToFloat(pHalfWeights->w)
    };
    XMVECTOR weights = vWeights.v;

    XMMATRIX xmskinxform;
    xmskinxform.r[0] = XMVectorZero();
    xmskinxform.r[1] = XMVectorZero();
    xmskinxform.r[2] = XMVectorZero();
    xmskinxform.r[3] = XMVectorSetW(XMVectorZero(), 1.0f);

    float totalWeight = 0.0f;
    for (unsigned int i = 0; i < 4; ++i) {
        unsigned int boneIdx = pIndices[i];
        float w;
        if (i != 3) {
            w = weights.m128_f32[i];
            totalWeight += w;
        } else {
            w = 1.0f - totalWeight;
        }
        if (w > 0.0f) {
            xmskinxform.r[0] = XMVectorAdd(xmskinxform.r[0], XMVectorScale(apBoneTransforms[boneIdx].r[0], w));
            xmskinxform.r[1] = XMVectorAdd(xmskinxform.r[1], XMVectorScale(apBoneTransforms[boneIdx].r[1], w));
            xmskinxform.r[2] = XMVectorAdd(xmskinxform.r[2], XMVectorScale(apBoneTransforms[boneIdx].r[2], w));
        }
    }

    if (abInverse) {
        XMVECTOR determ;
        XMMATRIX xmskininv = XMMatrixInverse(&determ, xmskinxform);
        xmskinxform = xmskininv;
    }

    XMVECTOR x = XMVector4Dot(avIn, xmskinxform.r[0]);
    XMVECTOR y = XMVector4Dot(avIn, xmskinxform.r[1]);
    XMVECTOR z = XMVector4Dot(avIn, xmskinxform.r[2]);
    XMVECTOR yz = XMVectorPermute<0, 1, 6, 3>(y, z);
    avOut = XMVectorPermute<0, 5, 6, 3>(x, yz);
}
}   // namespace ns_BSGraphics_Utility_SkinVertex

// @f4 0x141d2e360
namespace ns_BSGraphics_Utility_ReleaseSkinningData {
extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t BSGraphics_gRenderer;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void* MemoryManager_GetThreadScrapHeap(void* memoryManager);
void ScrapHeap_Deallocate(void* heap, void* data);
void BSDynamicTriShape_UnlockDynamicData(void* ptr);
void BSGraphics_Renderer_ReleaseTriShapeDataAccess(void* dest, void* src);
}

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t unk28;
    uint32_t unk2c;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

void BSGraphics_Utility_ReleaseSkinningData(Object* object)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, object->unk58);

    if (object->unk28 != 0)
        BSDynamicTriShape_UnlockDynamicData(object->unk10);

    if (object->unk08 != 0)
        BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, object->unk08);
}
}   // namespace ns_BSGraphics_Utility_ReleaseSkinningData

// @f4 0x141d2e3f0
namespace ns_lambda_fc0c40fc_operator_call {
class TESObjectREFR {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void* GetLinkedRef();

    uint8_t unk08[0x100];
    uint8_t refFlags;
};

class RefSource {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual TESObjectREFR* GetReference();
};

struct RefCollector;
TESObjectREFR** BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(RefCollector* collector);

struct RefVisitor {
    uint32_t lambda_fc0c40fc_operator_call(RefSource* source);

    RefCollector* collector;
};

// Adds unlinked, enabled references to the collector.
uint32_t RefVisitor::lambda_fc0c40fc_operator_call(RefSource* source) {
    TESObjectREFR* ref = source->GetReference();
    if (ref && !ref->GetLinkedRef() && !(ref->refFlags & 1)) {
        TESObjectREFR** slot = BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(collector);
        if (slot) {
            *slot = ref;
        }
    }
    return 0;
}
}   // namespace ns_lambda_fc0c40fc_operator_call

// @f4 0x141d2e460
namespace ns_lambda_9468df09_operator_call {
struct Item;
struct Sub;

struct Source {
    virtual void a0();  virtual void a1();  virtual void a2();  virtual void a3();
    virtual void a4();  virtual void a5();  virtual void a6();  virtual void a7();
    virtual void a8();  virtual void a9();
    virtual Item* GetItem();
};

struct Sub {
    virtual void s0();  virtual void s1();  virtual void s2();  virtual void s3();
    virtual void s4();  virtual void s5();  virtual void s6();  virtual void s7();
    virtual void s8();  virtual void s9();  virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53();
    virtual int GetKind();
};

struct Item {
    virtual void i0();  virtual void i1();  virtual void i2();  virtual void i3();
    virtual void i4();  virtual void i5();  virtual void i6();  virtual void i7();
    virtual void i8();  virtual void i9();  virtual void i10(); virtual void i11();
    virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15();
    virtual void i16(); virtual void i17(); virtual void i18(); virtual void i19();
    virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23();
    virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27();
    virtual void i28(); virtual void i29(); virtual void i30(); virtual void i31();
    virtual void i32(); virtual void i33(); virtual void i34(); virtual void i35();
    virtual void i36(); virtual void i37(); virtual void i38(); virtual void i39();
    virtual void i40(); virtual void i41(); virtual void i42(); virtual void i43();
    virtual void i44(); virtual void i45(); virtual void i46(); virtual void i47();
    virtual void i48(); virtual void i49(); virtual void i50(); virtual void i51();
    virtual void i52(); virtual void i53(); virtual void i54(); virtual void i55();
    virtual void i56(); virtual void i57(); virtual void i58(); virtual void i59();
    virtual void i60(); virtual void i61();
    virtual Item* GetAttach();
    uint8_t pad8[0x100];
    uint8_t flags;
    uint8_t pad109[0x2f];
    Sub* sub;
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct Frame {
    uintptr_t vt;
    void* alloc;

    __forceinline Frame(void* aAllocator) : vt((uintptr_t)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), alloc(aAllocator) {}
    __forceinline ~Frame() { alloc = 0; }
};

int BSTArrayBase_AddUninitialized(void*, void*, int, int);

static __forceinline uint32_t AddUninitialized(void* arr)
{
    Frame frame(arr);
    return (uint32_t)BSTArrayBase_AddUninitialized((uint8_t*)arr + 0x18, &frame, *(int*)((uint8_t*)arr + 0x10), 8);
}

void* lambda_9468df09_operator_call(void* aArray, Source* aSource)
{
    Item* item = aSource->GetItem();
    if (item == 0 || item->GetAttach() != 0 || (item->flags & 1) != 0)
        return 0;
    Sub* sub = item->sub;
    if (sub == 0 || sub->GetKind() != 8)
        return 0;
    void* arr = *(void**)aArray;
    uint32_t index = AddUninitialized(arr);
    if (index == 0xFFFFFFFF)
        return 0;
    Item** slot = (Item**)((uint8_t*)*(void**)((uint8_t*)arr + 8) + (uint64_t)index * 8);
    if (slot == 0)
        return 0;
    *slot = item;
    return 0;
}
}   // namespace ns_lambda_9468df09_operator_call

// @f4 0x141d2e530
namespace ns_lambda_4716c5ec_operator_call {
class DispatchInterface_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t lambda_4716c5ec_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_f*>(arg2)->Invoke();
    if (callResult1 == 0) {
        return 0;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value3) = (*reinterpret_cast<const uint32_t*>(value3) + 1);
    return 0;
}
}   // namespace ns_lambda_4716c5ec_operator_call

// @f4 0x141d2e560
namespace ns_lambda_18debf14_operator_call {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
    virtual void unknown0b8() = 0;
    virtual void unknown0c0() = 0;
    virtual void unknown0c8() = 0;
    virtual void unknown0d0() = 0;
    virtual void unknown0d8() = 0;
    virtual void unknown0e0() = 0;
    virtual void unknown0e8() = 0;
    virtual void unknown0f0() = 0;
    virtual void unknown0f8() = 0;
    virtual void unknown100() = 0;
    virtual void unknown108() = 0;
    virtual void unknown110() = 0;
    virtual void unknown118() = 0;
    virtual void unknown120() = 0;
    virtual void unknown128() = 0;
    virtual void unknown130() = 0;
    virtual void unknown138() = 0;
    virtual void unknown140() = 0;
    virtual void unknown148() = 0;
    virtual void unknown150() = 0;
    virtual void unknown158() = 0;
    virtual void unknown160() = 0;
    virtual void unknown168(int value) = 0;
};

struct Context
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual Object* unknown050() = 0;
};

int lambda_18debf14_operator_call(uint64_t handle, Context& context)
{
    Object* object = context.unknown050();
    if (object != NULL)
    {
        object->unknown168(0);
    }
    return 0;
}
}   // namespace ns_lambda_18debf14_operator_call

// @f4 0x141d2e590
namespace ns_lambda_18debf14_helper_func_cdecl {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual Object* unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(int value);
};

int lambda_18debf14_helper_func_cdecl(Object* object)
{
    Object* child = object->unknown050();
    if (child != 0)
        child->unknown168(0);
    return 0;
}
}   // namespace ns_lambda_18debf14_helper_func_cdecl

// @f4 0x141d2e5e0
namespace ns_lambda_89f7b3f9_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_89f7b3f9_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper((char*)BSTSingletonSDMBase_pinstanceS_4 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_89f7b3f9_operator_call

// @f4 0x141d2e670
namespace ns_lambda_ce115d5e_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ce115d5e_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_ce115d5e_operator_call

// @f4 0x141d2e6c0
namespace ns_lambda_ce115d5e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ce115d5e_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_ce115d5e_helper_func_cdecl

// @f4 0x141d2e720
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_NiAVObject {
class NiAVObject;

extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];   // BSTArrayBase::IAllocatorFunctor vtable
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];   // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vtable

// The heap allocator's functor as the array code builds it: the destructor puts the base vtable back.
struct HeapAllocatorFunctor {
    HeapAllocatorFunctor(BSTArrayHeapAllocator* apAllocator) : pVTable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(apAllocator) {}
    ~HeapAllocatorFunctor() { pVTable = BSTArrayBase_IAllocatorFunctor_vftable; }

    operator BSTArrayBase::IAllocatorFunctor&() { return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(this); }

    const void* pVTable;
    BSTArrayHeapAllocator* allocator;
};

// A dynamic array.  src: PC_PDB_2019
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    uint32_t Add(U aItem)
    {
        uint32_t index = AddUninitialized(HeapAllocatorFunctor(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (&static_cast<T*>(this->data)[index]) T(aItem);
        return index;
    }
};

// src: PC_PDB_2019 0x141d2e720
template uint32_t BSTArray<const NiAVObject*, BSTArrayHeapAllocator>::Add<NiAVObject*>(NiAVObject*);
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_NiAVObject

// @f4 0x141d2e7f0
namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_35d00069 {
extern const __m128 xmm_3f0000003f0000003f0000003f000000;
extern const __m128 DirectX_Internal_PermuteHelper_228_0_0_0_1_Permute_selectMask;
extern const __m128 x0y0z0w1C_BSGraphicsUtility;

template <unsigned x, unsigned y, unsigned z, unsigned w>
inline __m128 permuteLanes(__m128 a, __m128 b, __m128 selectB) {
  const int lanes = _MM_SHUFFLE(w & 3, z & 3, y & 3, x & 3);
  __m128 left = _mm_shuffle_ps(a, a, lanes);
  __m128 right = _mm_shuffle_ps(b, b, lanes);
  return _mm_or_ps(_mm_and_ps(right, selectB), _mm_andnot_ps(selectB, left));
}

struct MatrixRows {
  __m128 row[4];

  MatrixRows transpose() const {
    __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
    __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
    __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
    MatrixRows result;
    result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
    result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
    result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
    return result;
  }

  MatrixRows compose(const MatrixRows &rhs) const {
    MatrixRows result;
    result.row[0] = rhs.transform(row[0]);
    result.row[1] = rhs.transform(row[1]);
    result.row[2] = rhs.transform(row[2]);
    result.row[3] = rhs.transform(row[3]);
    return result;
  }
  __m128 transform(__m128 v) const {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), row[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), row[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), row[2]);
    __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), row[3]);
    return _mm_add_ps(_mm_add_ps(x, z), _mm_add_ps(y, w));
  }
};

struct BoneTransform {
  MatrixRows matrix;
  MatrixRows asMatrix() const {
    MatrixRows m = matrix;
    return m;
  }
};

struct BoneRecord {
  __m128 bound;
  BoneTransform transform;
};
struct SkinData {
  const struct SkinDispatch *dispatch;
  unsigned int references;
  unsigned int count;
  BoneRecord *bones;
};
struct BoneScale {
  float x, y, z, alignment;
};
struct SkinWriteContext {
  const BoneScale **scales;
  unsigned int *boneIndex;
  SkinData *skin;
  float **output;
  unsigned int *outputOffset;
};

inline void WriteSkinBone(SkinWriteContext *context,
                          const BoneTransform *const &bone) {
  if (bone) {
    __m128 scale = _mm_setzero_ps();
    if (*context->scales) {
      const BoneScale &s = (*context->scales)[*context->boneIndex];
      float values[4] = {s.x, s.y, s.z, 0.0f};
      scale = _mm_loadu_ps(values);
    }
    __m128 uniform = _mm_set1_ps(bone->matrix.row[3].m128_f32[3]);
    __m128 active =
        _mm_cmplt_ps(xmm_3f0000003f0000003f0000003f000000, _mm_shuffle_ps(scale, scale, 0));
    __m128 factor = _mm_or_ps(_mm_and_ps(active, _mm_mul_ps(uniform, scale)),
                              _mm_andnot_ps(active, uniform));
    factor = permuteLanes<0, 1, 2, 7>(factor, x0y0z0w1C_BSGraphicsUtility, DirectX_Internal_PermuteHelper_228_0_0_0_1_Permute_selectMask);
    MatrixRows local = bone->asMatrix().transpose();
    MatrixRows bind = context->skin->bones[*context->boneIndex]
                          .transform.asMatrix()
                          .transpose();
    local.row[0] = _mm_mul_ps(local.row[0], factor);
    local.row[1] = _mm_mul_ps(local.row[1], factor);
    local.row[2] = _mm_mul_ps(local.row[2], factor);
    MatrixRows result = local.compose(bind);
    _mm_store_ps(*context->output + *context->outputOffset, result.row[0]);
    _mm_store_ps(*context->output + (*context->outputOffset + 4),
                 result.row[1]);
    _mm_store_ps(*context->output + (*context->outputOffset + 8),
                 result.row[2]);
  }
  ++*context->boneIndex;
  *context->outputOffset += 12;
}

struct BoneIterator {
  const BoneTransform *const *current;
  BoneIterator() {}
  const BoneTransform *const &operator*() const { return *current; }
  bool operator!=(const BoneIterator &other) const {
    return current != other.current;
  }
  BoneIterator &operator++() {
    ++current;
    return *this;
  }
};
struct BoneArray {
  BoneIterator BSTArray_NiTransform_BSTArrayHeapAllocator_begin() const;
  BoneIterator BSTArray_NiTransform_BSTArrayHeapAllocator_end() const;
};

unsigned BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_35d00069(const BoneArray *bones, SkinWriteContext &state) {
  const BoneArray *array = bones;
  BoneIterator first = array->BSTArray_NiTransform_BSTArrayHeapAllocator_begin();
  BoneIterator last = array->BSTArray_NiTransform_BSTArrayHeapAllocator_end();
  BoneIterator cur = first;
  BoneIterator stop = last;
  for (; cur != stop; ++cur) {
    const BoneTransform *const &bone = *cur;
    WriteSkinBone(&state, bone);
  }
  return 1;
}
}   // namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_35d00069

// @f4 0x141d2eae0
namespace ns_NiObjectNET_ForEachExtraData_lambda_4d91f0af {
// ForEachExtraData: hands each extra data of an object to a visitor that adds it to a target object
// (NiObjectNET_AddExtraData_NiExtraData, NiObjectNET::Internal_AddExtraData per F4SE 0.6.23 NiObjects.h) and answers 1 (go on). The count
// and each entry are read under the extra-data container's read lock (an object without a container has none).
// Class names from RTTI; the container (CommonLibF4 NiObjectNET.h names it NiExtraDataContainer; its entries laid out
// as include/BSTArray.h, the lock at +0x18) and the visitor are private stand-ins; the lock scope after CommonLibF4
// BSLock.h (BSAutoReadLock).

struct BSReadWriteLock
{
    uint8_t unknown000[8];
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

class NiExtraData;   // src: RTTI

struct NiExtraDataContainer
{
    // The number of entries, read under the lock.
    uint32_t Count()
    {
        BSAutoReadLock lock(&unknown018);
        return base.size;
    }

    // The entry at an index, read under the lock.
    NiExtraData* At(uint16_t index)
    {
        BSAutoReadLock lock(&unknown018);
        return static_cast<NiExtraData**>(allocator.data)[index];
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint8_t unknown014[0x4];
    BSReadWriteLock unknown018;
};

class NiObjectNET;

class ExtraDataAdder
{
public:
    uint32_t operator()(NiExtraData* data) const;

    NiObjectNET*& target;
};

// src: RTTI (class name); the container pointer at +0x20 after CommonLibF4 NiObjectNET.h
class NiObjectNET
{
public:
    void NiObjectNET_AddExtraData_NiExtraData(NiExtraData* data);   // NiObjectNET::Internal_AddExtraData (src: F4SE 0.6.23 NiObjects.h)

    uint32_t ForEachExtraData(const ExtraDataAdder& visitor) const;

    uint16_t GetExtraDataCount() const
    {
        NiExtraDataContainer* container = extra;
        if (!container)
            return 0;
        return static_cast<uint16_t>(container->Count());
    }

    NiExtraData* GetExtraDataAt(uint16_t index) const
    {
        NiExtraDataContainer* container = extra;
        if (!container)
            return 0;
        return container->At(index);
    }

    uint8_t unknown000[0x20];
    NiExtraDataContainer* extra;   // 20
};

inline uint32_t ExtraDataAdder::operator()(NiExtraData* data) const
{
    target->NiObjectNET_AddExtraData_NiExtraData(data);
    return 1;
}

uint32_t NiObjectNET::ForEachExtraData(const ExtraDataAdder& visitor) const
{
    for (uint16_t i = 0; i < GetExtraDataCount(); ++i)
    {
        NiExtraData* data = GetExtraDataAt(i);
        if (data)
            visitor(data);
    }
    return 1;
}
}   // namespace ns_NiObjectNET_ForEachExtraData_lambda_4d91f0af

// @f4 0x141d2eb90
namespace ns_NiObjectNET_ForEachExtraData_lambda_8494ca67 {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the read side of a lock until Leave.
struct ReadLockScope {
    BSSpinLock* lock;

    void Enter(BSSpinLock& target)
    {
        lock = &target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct Item;
struct Sink;

struct ItemList {
    Item** items;
    uint8_t unk08[0x8];
    uint32_t count;
    uint8_t unk14[0x4];
    BSSpinLock lock;

    uint32_t GetCount()
    {
        ReadLockScope scope;
        scope.Enter(lock);
        uint32_t result = count;
        scope.Leave();
        return result;
    }

    Item* GetAt(uint16_t index)
    {
        ReadLockScope scope;
        scope.Enter(lock);
        Item* item = items[index];
        scope.Leave();
        return item;
    }
};

struct Owner {
    uint8_t unk00[0x20];
    ItemList* list;

    uint32_t GetItemCount() { return list ? list->GetCount() : 0; }
    Item* GetItem(uint16_t index) { return list ? list->GetAt(index) : nullptr; }
};

void NiObjectNET_AddExtraData_NiExtraData(Sink* sink, Item* item);

// Hands every item in the owner's list to the sink.
uint32_t NiObjectNET_ForEachExtraData_lambda_8494ca67(Owner* owner, Sink*** sink)
{
    for (uint16_t i = 0; i < static_cast<uint16_t>(owner->GetItemCount()); ++i) {
        Item* item = owner->GetItem(i);
        if (item)
            NiObjectNET_AddExtraData_NiExtraData(**sink, item);
    }
    return 1;
}
}   // namespace ns_NiObjectNET_ForEachExtraData_lambda_8494ca67

// @f4 0x141d2ec40
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_18debf14 {
struct Sub {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void Apply(uint32_t arg);
};

struct NiNode;
struct BSGeom {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual Sub* GetSub();
};
struct NiAVObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {

    uint32_t operator()(BSGeom* g) const {
        Sub* s = g->GetSub();
        if (s) {
            s->Apply(0);
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x141d2ec40
uint32_t Traverse(NiAVObject* obj, Functor& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_18debf14

// @f4 0x141d2ed10
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_4716c5ec {
namespace BSVisit {
enum BSVisitControl { Continue = 0, Stop = 1 };
}

struct Visitor {
    int32_t* counter;
    BSVisit::BSVisitControl operator()(struct BSGeometry* geom);
};

struct BSGeometry {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void* GetGeometryData();
};

struct NiAVObject;
struct NiNode {
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
    NiAVObject* GetAt(uint32_t i) const { return children[i]; }
};

struct NiAVObject {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual NiNode* IsNode();
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual BSGeometry* IsGeometry();
};

BSVisit::BSVisitControl Visitor::operator()(BSGeometry* geom) {
    if (geom->GetGeometryData()) ++(*counter);
    return BSVisit::Continue;
}BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_4716c5ec(NiAVObject* apAVObject, Visitor& visitor) {
    BSVisit::BSVisitControl result = BSVisit::Continue;
    if (apAVObject) {
        BSGeometry* geom = apAVObject->IsGeometry();
        if (geom) {
            result = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->count;
                for (uint32_t i = 0; i < count && result != BSVisit::Stop; ++i) {
                    result = BSVisit_TraverseScenegraphGeometries_lambda_4716c5ec(node->GetAt(i), visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_4716c5ec

// @f4 0x141d2edd0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_9468df09 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_9468df09_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_9468df09(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_9468df09_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_9468df09(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_9468df09

// @f4 0x141d2ee90
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_fc0c40fc {
extern "C" void** BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(void* arr);

struct Sub {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void* Check();
    uint8_t pad08[0x100];
    uint8_t flags;
};

struct NiNode;
struct BSGeom {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual Sub* GetSub();
};
struct NiAVObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    void* arr;
    uint32_t operator()(BSGeom* g) const {
        Sub* s = g->GetSub();
        if (s && !s->Check() && (s->flags & 1) == 0) {
            void** slot = BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(arr);
            if (slot) {
                *slot = s;
            }
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x141d2ee90
uint32_t Traverse(NiAVObject* obj, Functor& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_fc0c40fc
