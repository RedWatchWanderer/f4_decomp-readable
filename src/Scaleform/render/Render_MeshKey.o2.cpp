// Functions of Scaleform/render/Render_MeshKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <immintrin.h>
#include <stdint.h>

// @f4 0x14236d700
namespace ns_Scaleform_SIMD_SSE_InstructionSet_Constant_Render_MeshKey {
extern __declspec(align(16)) __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_v_5;

__m128 Scaleform_SIMD_SSE_InstructionSet_Constant_Render_MeshKey()
{
	return Scaleform_SIMD_SSE_InstructionSet_Constant_v_5;
}
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_Constant_Render_MeshKey

// @f4 0x14236d710
namespace ns_Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_0_0_0 {
extern const __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_0_0_0_v;

// Returns the shared constant vector.
__m128 Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_0_0_0() {
    return Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_0_0_0_v;
}
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_0_0_0

// @f4 0x14236d720
namespace ns_Scaleform_Construct_Scaleform_Render_MeshKey {
// Constructs a record in the given memory (null stays null): clears its two pointers and count and sets its
// reference count to one.

struct CountedRecord
{
	CountedRecord() :
		first(0),
		second(0),
		count(0),
		refCount(1)
	{
	}

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	void* first;        // 10
	void* second;       // 18
	uint32_t count;     // 20
	uint32_t refCount;  // 24
};

CountedRecord* Scaleform_Construct_Scaleform_Render_MeshKey(void* a_memory)
{
	return new (a_memory) CountedRecord();
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_MeshKey

// @f4 0x14236d740
namespace ns_Scaleform_SIMD_SSE_InstructionSet_PrefetchObj_Scaleform_Render_MeshBase {
struct Object {
    char unknown000[0x20];
    char unknown020[0x20];
    char unknown040[0x20];
    char unknown060[0x20];
    char unknown080[0x20];
};

void Scaleform_SIMD_SSE_InstructionSet_PrefetchObj_Scaleform_Render_MeshBase(Object* object)
{
    _mm_prefetch(object->unknown080, _MM_HINT_T1);
    _mm_prefetch(object->unknown060, _MM_HINT_T1);
    _mm_prefetch(object->unknown040, _MM_HINT_T1);
    _mm_prefetch(object->unknown020, _MM_HINT_T1);
    _mm_prefetch(object->unknown000, _MM_HINT_T1);
}
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_PrefetchObj_Scaleform_Render_MeshBase

// @f4 0x14236d760
namespace ns_Scaleform_SIMD_SSE_InstructionSet_PrefetchObj_Scaleform_Render_MeshKey {
// Prefetch the second cache line of an object, then its first, ahead of use.
void PrefetchObject(const char* data) // src: reasoned
{
    _mm_prefetch(data + 0x20, _MM_HINT_T1);
    _mm_prefetch(data, _MM_HINT_T1);
}
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_PrefetchObj_Scaleform_Render_MeshKey

// @f4 0x14236d770
namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_1_0_2_3 {
// Scaleform_SIMD_SSE_InstructionSet_Shuffle_1_0_2_3: 8 bytes.

__m128 Scaleform_SIMD_SSE_InstructionSet_Shuffle_1_0_2_3(__m128* a, __m128* b)
{
    return _mm_shuffle_ps(*a, *b, 0xE1);
}
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_1_0_2_3

// @f4 0x14236d780
namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_2_2_0_0 {
// Builds (a.z, a.z, b.x, b.x) from two aligned four-float vectors.
__m128 Scaleform_SIMD_SSE_InstructionSet_Shuffle_2_2_0_0(const float* a, const float* b)
{
    return _mm_shuffle_ps(_mm_load_ps(a), _mm_load_ps(b), 0x0A);
}
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_2_2_0_0

// @f4 0x14236d790
namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_3_3_0_3 {
// Builds (a.w, a.w, b.x, b.w) from two aligned four-float vectors.
__m128 Scaleform_SIMD_SSE_InstructionSet_Shuffle_3_3_0_3(const float* a, const float* b)
{
    return _mm_shuffle_ps(_mm_load_ps(a), _mm_load_ps(b), _MM_SHUFFLE(3, 0, 3, 3));
}
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_3_3_0_3

// @f4 0x14236d7a0
namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_0_2_0_1 {
// Builds a four-float vector from two inputs: x and z of the first,
// x and y of the second.
__m128 Scaleform_SIMD_SSE_InstructionSet_Shuffle_0_2_0_1(const float* a, const float* b)
{
    return _mm_shuffle_ps(_mm_load_ps(a), _mm_load_ps(b), 0x48);
}
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_0_2_0_1

// @f4 0x14236d7b0
namespace ns_Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_ctor {
struct Object
{
    Object* Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_ctor();

    Object* next; // 0x00
    Object* prev; // 0x08
};

// Constructor: an empty circular list (the head points at itself).
Object* Object::Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_ctor()
{
    next = this;
    prev = this;
    return this;
}
}   // namespace ns_Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_ctor

// @f4 0x14236d7c0
namespace ns_Scaleform_Ptr_Scaleform_Render_MeshKeyManager_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_MeshKeyManager_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_MeshKeyManager_ctor(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MeshKeyManager_ctor

// @f4 0x14236d820
namespace ns_Scaleform_Render_MeshKeySet_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char Scaleform_Render_MeshKeySet_vftable[];
void Scaleform_RefCountImpl_AddRef(void*, void*, void*);

void* Scaleform_Render_MeshKeySet_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = Scaleform_Render_MeshKeySet_vftable;
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2, apArg3);
    }
    (&apArg1->m18)[0] = apArg2;
    apArg1->m20 = apArg3;
    Object2* sub = (Object2*)&apArg1->m28;
    sub->m0 = &apArg1->m28;
    sub->m8 = sub;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MeshKeySet_ctor

// @f4 0x14236d880
namespace ns_Scaleform_Render_MeshKeySet_dtor {
uint64_t Scaleform_Render_MeshKeySet_DestroyAllKeys();
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

extern unsigned char Scaleform_Render_MeshKeySet_vftable[];
extern unsigned char Scaleform_Render_MeshProvider_vftable[];

uint64_t Scaleform_Render_MeshKeySet_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_Render_MeshKeySet_vftable);
    Scaleform_Render_MeshKeySet_DestroyAllKeys();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value3 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_Render_MeshProvider_vftable);
        return reinterpret_cast<uintptr_t>(Scaleform_Render_MeshProvider_vftable);
    }
    Scaleform_RefCountImpl_Release(value3);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_Render_MeshProvider_vftable);
    return reinterpret_cast<uintptr_t>(Scaleform_Render_MeshProvider_vftable);
}
}   // namespace ns_Scaleform_Render_MeshKeySet_dtor

// @f4 0x14236d900
namespace ns_Scaleform_Render_MeshKeySet_scalar_deleting_dtor {
struct Object;
class Type;

struct Object
{
	char* p0;
	char pad08[0x10];
	unsigned __int64 u18;
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char Scaleform_Render_MeshKeySet_vftable[];
extern char Scaleform_Render_MeshProvider_vftable[];
extern Type* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_MeshKeySet_DestroyAllKeys();
void Scaleform_RefCountImpl_Release(unsigned __int64);

Object* Scaleform_Render_MeshKeySet_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = Scaleform_Render_MeshKeySet_vftable;
	Scaleform_Render_MeshKeySet_DestroyAllKeys();
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	apThis->p0 = Scaleform_Render_MeshProvider_vftable;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_Render_MeshKeySet_scalar_deleting_dtor

// @f4 0x14236d970
namespace ns_Scaleform_Render_MeshKey_CalcMatrixKey {
// src: PC_PDB_2019 0x14236d970
// Recovered from RetiredSDK/scaleform_sdk Src/Render/Render_MeshKey.cpp (SF_ENABLE_SIMD path).

extern "C" {
extern const __m128i Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_0_v;   // Constant<0,0,0,0>()   -> { 0, 0, 0, 0 }
extern const __m128  Scaleform_SIMD_SSE_InstructionSet_Constant_v_5;   // Constant<0x7fffffff x4> (Abs mask)
extern const __m128  Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_0_0_0_v;   // Constant<0xffffffff,0,0,0>
extern const __m128  c0100_Render_MeshKey;   // c0100 = { 0, 1.0f, 0, 0 }
}

namespace Scaleform {
namespace Render {

template <typename T> class Matrix2x4Data {
public:
    T M[2][4];
};

template <typename T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    using Matrix2x4Data<T>::M;
};

typedef Matrix2x4<float> Matrix2F;

// Scaleform::SIMD::SSE::InstructionSet helpers (Src/Kernel/SF_SIMD_SSE.h).
namespace IS {
typedef __m128 Vector4f;

inline Vector4f Shuffle0(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x00); }
inline Vector4f Shuffle55(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x55); }
inline Vector4f ShuffleA(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x0a); }
inline Vector4f Shuffle04(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x04); }
inline Vector4f ShuffleCF(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0xcf); }
inline Vector4f Shuffle48(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x48); }
inline Vector4f ShuffleE1(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0xe1); }
inline Vector4f Shuffle0E(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x0e); }

inline Vector4f UnpackLo(Vector4f a, Vector4f b) { return _mm_unpacklo_ps(a, b); }
inline Vector4f Multiply(Vector4f a, Vector4f b) { return _mm_mul_ps(a, b); }
inline Vector4f Subtract(Vector4f a, Vector4f b) { return _mm_sub_ps(a, b); }
inline Vector4f Add(Vector4f a, Vector4f b) { return _mm_add_ps(a, b); }
inline Vector4f MultiplyAdd(Vector4f a, Vector4f b, Vector4f c) { return Add(Multiply(a, b), c); }
inline Vector4f And(Vector4f a, Vector4f b) { return _mm_and_ps(a, b); }
inline Vector4f ReciprocalSqrt(Vector4f a) { return _mm_rsqrt_ps(a); }
inline Vector4f Reciprocal(Vector4f a) { return _mm_rcp_ps(a); }
inline bool CompareEQ_Any(Vector4f a, Vector4f b)
{
    Vector4f result = _mm_cmpneq_ps(a, b);
    return (_mm_movemask_ps(result) & 0xF) != 0xF;
}
inline Vector4f CompareGE(Vector4f a, Vector4f b) { return _mm_cmpge_ps(a, b); }
inline Vector4f Zero() { return _mm_castsi128_ps(Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_0_v); }
inline Vector4f Select(Vector4f r0, Vector4f r1, Vector4f mask)
{
    return _mm_xor_ps(r0, _mm_and_ps(mask, _mm_xor_ps(r1, r0)));
}
} // namespace IS

class MeshKey {
public:
    static bool CalcMatrixKey(const Matrix2F& m, float* key, Matrix2F* m2);
    static bool CalcMatrixKey_NonOpt(const Matrix2F& m, float* key, Matrix2F* m2);
};

bool MeshKey::CalcMatrixKey(const Matrix2F& m, float* key, Matrix2F* m2)
{
    if (m2)
        return CalcMatrixKey_NonOpt(m, key, m2);

    IS::Vector4f vx = _mm_load_ps(m.M[0]);
    IS::Vector4f t0 = IS::Multiply(vx, vx);
    IS::Vector4f vy = _mm_load_ps(m.M[1]);
    IS::Vector4f x2x2y2y2 = IS::Shuffle0(vx, vy);
    IS::Vector4f x3x3y3y3 = IS::Shuffle55(vx, vy);
    IS::Vector4f y2y2x2x2 = IS::Shuffle0(vy, vx);

    IS::Vector4f dxdxdydy = IS::Subtract(x3x3y3y3, x2x2y2y2);
    IS::Vector4f pxpxpypy = IS::Multiply(x3x3y3y3, x2x2y2y2);
    IS::Vector4f d = IS::MultiplyAdd(vy, vy, t0);
    IS::Vector4f pypypxpx = IS::ShuffleA(pxpxpypy, pxpxpypy);

    IS::Vector4f dxy2_dxy2_dyx2_dyx2 = IS::Multiply(dxdxdydy, y2y2x2x2);
    IS::Vector4f rsqrt = IS::ReciprocalSqrt(d);
    IS::Vector4f dyx2_dyx2_dxy2_dxy2 = IS::ShuffleA(dxy2_dxy2_dyx2_dyx2, dxy2_dxy2_dyx2_dyx2);
    IS::Vector4f t1 = IS::And(IS::Subtract(dyx2_dyx2_dxy2_dxy2, dxy2_dxy2_dyx2_dyx2), Scaleform_SIMD_SSE_InstructionSet_Constant_v_5);
    IS::Vector4f t2 = IS::Add(pxpxpypy, pypypxpx);

    IS::Vector4f h_w_h_w = IS::Multiply(IS::UnpackLo(t1, t2), IS::Shuffle0(rsqrt, rsqrt));
    bool degenerate = IS::CompareEQ_Any(IS::Shuffle04(d, h_w_h_w), IS::Zero());
    IS::Vector4f w_w_h_w = IS::ShuffleCF(h_w_h_w, h_w_h_w);

    IS::Vector4f dhw_w_h_w = IS::Subtract(h_w_h_w, IS::And(w_w_h_w, Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_0_0_0_v));
    IS::Vector4f dhw_h_d3_d2 = IS::Shuffle48(dhw_w_h_w, rsqrt);
    IS::Vector4f rsp_dhw_h_d3_d2 = IS::Reciprocal(dhw_h_d3_d2);

    IS::Vector4f key_2a_2b_1_0 = IS::MultiplyAdd(h_w_h_w, rsp_dhw_h_d3_d2, c0100_Render_MeshKey);
    IS::Vector4f key_2b_2a_1_0 = IS::ShuffleE1(key_2a_2b_1_0, key_2a_2b_1_0);
    IS::Vector4f key_0 = IS::Select(key_2a_2b_1_0, key_2b_2a_1_0, IS::CompareGE(w_w_h_w, IS::Zero()));
    IS::Vector4f keydata = IS::Shuffle0E(rsp_dhw_h_d3_d2, key_0);

    _mm_store_ps(key, keydata);
    return !degenerate;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_MeshKey_CalcMatrixKey

// @f4 0x14236dd90
namespace ns_Scaleform_Ptr_Scaleform_Render_MeshBase_Clear {
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_Ptr_Scaleform_Render_MeshBase_Clear(void** param) {
    void* sub_ptr = *param;
    if (sub_ptr != nullptr) {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    *param = nullptr;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MeshBase_Clear

// @f4 0x14236ddc0
namespace ns_Scaleform_Ptr_Scaleform_Render_MeshProvider_Clear {
// Scaleform_Ptr_Scaleform_Render_MeshProvider_Clear: tells the object it holds to release itself (virtual function 2) and clears the pointer.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object {
    Inner* object;  // 00

    void Scaleform_Ptr_Scaleform_Render_MeshProvider_Clear();
};

void Object::Scaleform_Ptr_Scaleform_Render_MeshProvider_Clear()
{
    if (object) {
        object->Unk02();
    }
    object = 0;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MeshProvider_Clear

// @f4 0x14236ddf0
namespace ns_Scaleform_Render_MeshBase_ClearProvider {
class DispatchInterface_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

void Scaleform_Render_MeshBase_ClearProvider(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
        return;
    }
    reinterpret_cast<DispatchInterface_15*>(value1)->Invoke();
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    return;
}
}   // namespace ns_Scaleform_Render_MeshBase_ClearProvider

// @f4 0x14236de40
namespace ns_Scaleform_Render_MeshKeySet_CreateKey {
// memcpy_0  // src: PDB 1.10.155
extern "C" void* memcpy_2(void* dest, const void* src, __int64 count);

namespace Scaleform {
namespace Render {

struct MeshBase;
struct MeshKey;

// Scaleform::Ptr<T>  // src: PDB 1.10.155
template <class T>
struct Ptr {
    T* pObject;
};

// Scaleform::ListNode<T> / List<T>  // src: PDB 1.10.155
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template <class T>
struct List {
    ListNode<T> Root;
};

// Scaleform::Render::MemoryHeap's vtable; Alloc_2 lives at offset 0x50.  // src: PDB 1.10.155
struct RenderHeapVtable {
    void* reserved[10];
    void* (*Alloc_2)(void* self, unsigned __int64 size, int flags);
};

struct RenderHeap {
    RenderHeapVtable* vtable;
};

// Scaleform::Render::MeshKeyManager  // src: PDB 1.10.155
struct MeshKeyManager {
    unsigned char reserved[0x58];
    RenderHeap* pRenderHeap;
};

struct MeshKeySet;

// Scaleform::Render::MeshKey  // src: PDB 1.10.155
struct MeshKey {
    MeshKey* pPrev;        // 0x00
    MeshKey* pNext;        // 0x08
    MeshKeySet* pKeySet;   // 0x10
    Ptr<MeshBase> pMesh;   // 0x18
    unsigned short Size;   // 0x20
    unsigned short Flags;  // 0x22
    unsigned int UseCount; // 0x24
    float Data;            // 0x28

    MeshKey() : pMesh(), Size(0), Flags(0), UseCount(1) {}
};

// Scaleform::Render::MeshKeySet  // src: PDB 1.10.155
struct MeshKeySet {
    unsigned char reserved[0x18];  // 0x00
    Ptr<MeshKeyManager> pManager;  // 0x18
    void* pDelegate;               // 0x20
    List<MeshKey> Meshes;          // 0x28

    MeshKey* CreateKey(const float* keyData, unsigned int flags);
};

// Scaleform::Render::MeshKeySet::CreateKey  // src: PC_PDB_2019 0x14236de40
MeshKey* MeshKeySet::CreateKey(const float* keyData, unsigned int flags)
{
    int keyWords = 3;
    if ((flags & 0x10) != 0)
        keyWords = 13;
    unsigned int dataWords = keyWords + 1;

    RenderHeap* heap = pManager.pObject->pRenderHeap;
    void* mem = heap->vtable->Alloc_2(heap, 4LL * (dataWords - 1) + 48, 0);
    if (mem == nullptr)
        return nullptr;
    MeshKey* key = new (mem) MeshKey();
    key->pKeySet = this;
    key->Size = (unsigned short)dataWords;
    key->Flags = (unsigned short)flags;
    memcpy_2(&key->Data, keyData, 4LL * dataWords);
    key->pPrev = Meshes.Root.pPrev;
    key->pNext = (MeshKey*)&Meshes;
    Meshes.Root.pPrev->pNext = key;
    Meshes.Root.pPrev = key;
    return key;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_MeshKeySet_CreateKey

// @f4 0x14236df10
namespace ns_Scaleform_Render_MeshKeyManager_CreateMatchingKey_Render_MeshKey {
struct Result0;

struct Result0
{
	char pad00[0x24];
	unsigned int u24;
};

Result0* Scaleform_Render_MeshKeySet_findMatchingKey(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned __int64);
void Scaleform_Render_MeshKeySet_CreateKey(unsigned __int64, unsigned __int64, unsigned int);

void Scaleform_Render_MeshKeyManager_CreateMatchingKey(void*, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	Result0* r0 = Scaleform_Render_MeshKeySet_findMatchingKey(auiArg1, (unsigned int)auiArg2, (unsigned int)auiArg3, auiArg4, auiArg5);
	Result0* v0 = r0;
	if (v0)
	{
	++v0->u24;
	return;
	}
	Scaleform_Render_MeshKeySet_CreateKey(auiArg1, auiArg4, (unsigned int)auiArg3);
}
}   // namespace ns_Scaleform_Render_MeshKeyManager_CreateMatchingKey_Render_MeshKey
