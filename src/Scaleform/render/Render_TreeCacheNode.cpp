// Functions of Scaleform/render/Render_TreeCacheNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include <type_traits>
#include <string.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14235ee10
namespace ns_j_free {
void free_2();

void j_free(void)
{
    free_2();
    return;
}
}   // namespace ns_j_free

// @f4 0x14235ee20
namespace ns_Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_4294967295_0_0 {
extern const __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_4294967295_0_0_v;

__m128 Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_4294967295_0_0()
{
    return Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_4294967295_0_0_v;
}
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_4294967295_0_0

// @f4 0x14235ee30
namespace ns_Scaleform_Render_CacheEffectChain_GetEffectOfType_Render_TreeCacheNode {
// A node of a singly linked list of typed entries: the type comes from the second virtual function.
struct ListEntry
{
	virtual ~ListEntry();
	virtual int GetType() const;

	ListEntry* m_next;  // 08
};

// The list: its first entry.
struct EntryList
{
	ListEntry* m_head;  // 00

	ListEntry* Scaleform_Render_CacheEffectChain_GetEffectOfType_Render_TreeCacheNode() const;
};

// Returns the first entry of type 1, or none.
ListEntry* EntryList::Scaleform_Render_CacheEffectChain_GetEffectOfType_Render_TreeCacheNode() const
{
	ListEntry* entry = m_head;
	while (entry && entry->GetType() != 1)
		entry = entry->m_next;
	return entry;
}
}   // namespace ns_Scaleform_Render_CacheEffectChain_GetEffectOfType_Render_TreeCacheNode

// @f4 0x14235ee60
namespace ns_Scaleform_Render_CacheEffectChain_GetEffectOfType_Render_TreeCacheNode_2 {
// A node of a singly linked list of typed entries: the type comes from the second virtual function.
struct ListEntry
{
	virtual ~ListEntry();
	virtual int GetType() const;

	ListEntry* m_next;  // 08
};

// The list: its first entry.
struct EntryList
{
	ListEntry* m_head;  // 00

	ListEntry* Scaleform_Render_CacheEffectChain_GetEffectOfType_Render_TreeCacheNode_2() const;
};

// Returns the first entry of type 3, or none.
ListEntry* EntryList::Scaleform_Render_CacheEffectChain_GetEffectOfType_Render_TreeCacheNode_2() const
{
	ListEntry* entry = m_head;
	while (entry && entry->GetType() != 3)
		entry = entry->m_next;
	return entry;
}
}   // namespace ns_Scaleform_Render_CacheEffectChain_GetEffectOfType_Render_TreeCacheNode_2

// @f4 0x14235ee90
namespace ns_Scaleform_Render_CacheEffectChain_GetEffectOfType_Render_TreeCacheNode_3 {
class ListNode
{
public:
	virtual void Unk00();
	virtual int32_t GetType() const;  // 08

	ListNode* next;  // 08
};

// src: reasoned - first node of type 4 in the list, or null.
struct NodeList
{
	ListNode* Scaleform_Render_CacheEffectChain_GetEffectOfType_Render_TreeCacheNode_3() const;

	ListNode* head;  // 00
};

ListNode* NodeList::Scaleform_Render_CacheEffectChain_GetEffectOfType_Render_TreeCacheNode_3() const
{
	ListNode* node = head;
	while (node && node->GetType() != 4)
		node = node->next;
	return node;
}
}   // namespace ns_Scaleform_Render_CacheEffectChain_GetEffectOfType_Render_TreeCacheNode_3

// @f4 0x14235f020
namespace ns_Scaleform_Render_BundleEntry_ctor {
class Callback
{
public:
    virtual void Unk00();
    virtual void Retain(void* argument);
};

struct CallbackRef
{
    Callback* callback;
    void* argument;
};

struct Task
{
    void* first;                    // 0x00
    void* second;                   // 0x08
    uint32_t count;                 // 0x10
    Callback* callback;   // 0x18
    void* argument;                 // 0x20
    void* pending;                  // 0x28
    bool done;                      // 0x30
    void* owner;                    // 0x38
};

Task* Scaleform_Render_BundleEntry_ctor(Task* self, void* owner, const CallbackRef* ref)
{
    self->first = 0;
    self->second = 0;
    self->count = 0;
    self->callback = ref->callback;
    self->argument = ref->argument;
    self->callback->Retain(self->argument);
    self->pending = 0;
    self->owner = owner;
    self->done = false;
    return self;
}
}   // namespace ns_Scaleform_Render_BundleEntry_ctor

// @f4 0x14235f100
namespace ns_Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKey {
class DispatchInterface_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKey(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    reinterpret_cast<DispatchInterface_1a*>(value1)->Invoke(value3);
    return arg1;
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKey

// @f4 0x14235f1f0
namespace ns_Scaleform_Render_TransformArgs_ctor_Render_TreeCacheNode {
// src: PC_PDB_2019 0x14235f1f0

namespace Scaleform {
namespace Render {

struct RectData {
    float x1;
    float y1;
    float x2;
    float y2;
};

struct Matrix3x4Data {
    float M[3][4];
};
struct Matrix3x4 : Matrix3x4Data {};

struct ViewMatrix3DState;
struct ProjectionMatrix3DState;

struct Matrix4x4Data {
    float M[4][4];
};
struct Matrix4x4 : Matrix4x4Data {};

struct Matrix2x4Data {
    float M[2][4];
};
struct Matrix2x4 : Matrix2x4Data {};

struct Cxform {
    unsigned __int64 M[4];
};

struct TransformArgs {
    RectData CullRect;       // +0x00
    Matrix3x4 Mat3D;         // +0x10
    const ViewMatrix3DState* viewState;   // +0x40
    const ProjectionMatrix3DState* projState; // +0x48
    Matrix4x4 ViewProj;      // +0x50
    bool bRecomputeViewProj; // +0x90
    char pad91[0x0f];
    Matrix2x4 Mat;           // +0xa0
    Cxform Cx;               // +0xc0

    TransformArgs(const TransformArgs& copy, const Matrix3x4& mat);
};

} // namespace Render
} // namespace Scaleform

extern float Scaleform_Render_Matrix2x4_float_Identity;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_0_1;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_0_2;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_0_3;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_1_0;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_1_1;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_1_2;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_1_3;

Scaleform::Render::TransformArgs::TransformArgs(
    const Scaleform::Render::TransformArgs& other,
    const Scaleform::Render::Matrix3x4& matrix)
{
    float x2 = other.CullRect.x2;
    float y2 = other.CullRect.y2;
    float y1 = other.CullRect.y1;
    float x1 = other.CullRect.x1;
    CullRect.x1 = x1;
    CullRect.y1 = y1;
    CullRect.x2 = x2;
    CullRect.y2 = y2;

    Mat3D.M[0][0] = matrix.M[0][0];
    Mat3D.M[0][1] = matrix.M[0][1];
    Mat3D.M[0][2] = matrix.M[0][2];
    Mat3D.M[0][3] = matrix.M[0][3];
    Mat3D.M[1][0] = matrix.M[1][0];
    Mat3D.M[1][1] = matrix.M[1][1];
    Mat3D.M[1][2] = matrix.M[1][2];
    Mat3D.M[1][3] = matrix.M[1][3];
    Mat3D.M[2][0] = matrix.M[2][0];
    Mat3D.M[2][1] = matrix.M[2][1];
    Mat3D.M[2][2] = matrix.M[2][2];
    Mat3D.M[2][3] = matrix.M[2][3];

    Mat.M[0][0] = Scaleform_Render_Matrix2x4_float_Identity;
    Mat.M[0][1] = Scaleform_Render_Matrix2x4_float_Identity_M_0_1;
    Mat.M[0][2] = Scaleform_Render_Matrix2x4_float_Identity_M_0_2;
    Mat.M[0][3] = Scaleform_Render_Matrix2x4_float_Identity_M_0_3;
    Mat.M[1][0] = Scaleform_Render_Matrix2x4_float_Identity_M_1_0;
    Mat.M[1][1] = Scaleform_Render_Matrix2x4_float_Identity_M_1_1;
    Mat.M[1][2] = Scaleform_Render_Matrix2x4_float_Identity_M_1_2;
    Mat.M[1][3] = Scaleform_Render_Matrix2x4_float_Identity_M_1_3;

    Cx.M[0] = other.Cx.M[0];
    Cx.M[1] = other.Cx.M[1];
    Cx.M[2] = other.Cx.M[2];
    Cx.M[3] = other.Cx.M[3];

    viewState = other.viewState;
    projState = other.projState;

    bRecomputeViewProj = other.bRecomputeViewProj;

    ViewProj.M[0][0] = other.ViewProj.M[0][0];
    ViewProj.M[0][1] = other.ViewProj.M[0][1];
    ViewProj.M[0][2] = other.ViewProj.M[0][2];
    ViewProj.M[0][3] = other.ViewProj.M[0][3];
    ViewProj.M[1][0] = other.ViewProj.M[1][0];
    ViewProj.M[1][1] = other.ViewProj.M[1][1];
    ViewProj.M[1][2] = other.ViewProj.M[1][2];
    ViewProj.M[1][3] = other.ViewProj.M[1][3];
    ViewProj.M[2][0] = other.ViewProj.M[2][0];
    ViewProj.M[2][1] = other.ViewProj.M[2][1];
    ViewProj.M[2][2] = other.ViewProj.M[2][2];
    ViewProj.M[2][3] = other.ViewProj.M[2][3];
    ViewProj.M[3][0] = other.ViewProj.M[3][0];
    ViewProj.M[3][1] = other.ViewProj.M[3][1];
    ViewProj.M[3][2] = other.ViewProj.M[3][2];
    ViewProj.M[3][3] = other.ViewProj.M[3][3];
}
}   // namespace ns_Scaleform_Render_TransformArgs_ctor_Render_TreeCacheNode

// @f4 0x14235f3c0
namespace ns_Scaleform_Render_TransformArgs_ctor_Render_TreeCacheNode_2 {
// src: PC_PDB_2019 0x14235f3c0 (declaration types; members are read and written at byte offsets)
// Scaleform::Render::TransformArgs::TransformArgs(const Rect<float>&, const Matrix2x4<float>&, const Matrix3x4<float>&,
// const Cxform&) (symbols file)

namespace Scaleform {
namespace Render {

// Rect<float>
struct RectF
{
    float x1, y1, x2, y2;

    RectF(const RectF& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    void SetRect(float l, float t, float r, float b) { x1 = l; y1 = t; x2 = r; y2 = b; }
};

// Matrix2x4<float>
struct Matrix2F
{
    float M[2][4];
};

// Matrix3x4<float>
struct Matrix3F
{
    float M[3][4];
};

// Matrix4x4<float> (left uninitialised here)
struct Matrix4F
{
    float M[4][4];
};

// Cxform: SIMD-aligned colour transform.
struct Cxform14235f3c0
{
    __m128 M[2];
};

// src: RTTI
struct TransformArgs
{
    TransformArgs(const RectF& cullRect, const Matrix2F& mat, const Matrix3F& mat3D,
                  const Cxform14235f3c0& cx);

    RectF CullRect;            // 00
    Matrix3F Mat3D;            // 10
    const void* pViewProj;              // 40
    const void* pPerspective;           // 48
    Matrix4F ViewProj;         // 50
    bool ViewProjValid;                 // 90
    uint8_t unk91[0xf];                 // 91
    Matrix2F Mat;              // A0
    Cxform14235f3c0 Cx;                 // C0
};

TransformArgs::TransformArgs(const RectF& cullRect, const Matrix2F& mat, const Matrix3F& mat3D,
                             const Cxform14235f3c0& cx)
    : CullRect(cullRect), Mat3D(mat3D), pViewProj(0), pPerspective(0), ViewProjValid(false), Mat(mat), Cx(cx)
{
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TransformArgs_ctor_Render_TreeCacheNode_2

// @f4 0x14235f4c0
namespace ns_Scaleform_Render_TreeCacheMeshBase_ctor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    unsigned short m48; // +0x48
    unsigned short m4a; // +0x4a
    int m4c; // +0x4c
    void* m50; // +0x50
    uint8_t pad58[0x8];
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    uint8_t pad84[0x4];
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    void* ma8; // +0xa8
    void* mb0; // +0xb0
};

struct Object2
{
    Object3* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*, Object2*, void*);
};

extern unsigned char Scaleform_Render_TreeCacheMeshBase_vftable[];
extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

Object* Scaleform_Render_TreeCacheMeshBase_ctor(Object* apArg1, void* apArg2, Object2* apArg3, void* apArg4, unsigned short apArg5)
{
    apArg1->m20 = apArg2;
    apArg1->m18 = 0;
    apArg1->m28 = apArg4;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m4a)[0] = apArg5;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m4c = 0x7e0000;
    apArg1->m50 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    (&apArg1->m0)[0] = Scaleform_Render_TreeCacheMeshBase_vftable;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    Object3* hoist1 = apArg3->m0;
    apArg1->m88 = hoist1;
    Object3* value = hoist1;
    void* hoist0 = apArg3->m8;
    apArg1->m90 = hoist0;
    value->vf1(hoist0, apArg3, apArg4);
    (&apArg1->m98)[0] = 0;
    apArg1->ma8 = apArg1;
    apArg1->ma0 = 0;
    (&apArg1->mb0)[0] = Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_TreeCacheMeshBase_ctor

// @f4 0x14235f580
namespace ns_Scaleform_Render_TreeCacheNode_ctor {
// src: PC_PDB_2019 0x14235f580
extern uint8_t Scaleform_Render_TreeCacheNode_vftable[];

struct TreeCacheNode
{
    uint64_t volatile vptr;          // 0x00
    uint64_t volatile list0;         // 0x08
    uint64_t volatile list1;         // 0x10
    uint64_t volatile pRoot;         // 0x18
    uint64_t volatile pNode;         // 0x20
    uint64_t volatile pRenderer2D;   // 0x28
    uint64_t volatile pParent;       // 0x30
    uint64_t volatile Effects;       // 0x38
    uint64_t volatile pMask;         // 0x40
    uint16_t volatile Depth;         // 0x48
    uint16_t volatile Flags;         // 0x4a
    uint32_t volatile UpdateFlags;   // 0x4c
    uint64_t volatile pNextUpdate;   // 0x50
    uint8_t pad58[8];                // 0x58
    uint64_t volatile bounds0;       // 0x60
    uint64_t volatile bounds1;       // 0x68
    TreeCacheNode(void* pnode, void* prenderer2D, unsigned int flags);
};

TreeCacheNode::TreeCacheNode(void* pnode, void* prenderer2D, unsigned int flags)
{
    this->pNode = (uint64_t)pnode;
    this->pRenderer2D = (uint64_t)prenderer2D;
    this->vptr = (uint64_t)Scaleform_Render_TreeCacheNode_vftable;
    this->pRoot = 0;
    this->pParent = 0;
    this->Effects = 0;
    this->pMask = 0;
    this->Depth = 0;
    this->pNextUpdate = 0;
    this->Flags = (uint16_t)flags;
    this->UpdateFlags = 0x7e0000;
    this->bounds0 = 0;
    this->bounds1 = 0;
    this->list1 = 0;
    this->list0 = 0;
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_ctor

// @f4 0x14235f5d0
namespace ns_Scaleform_Render_FixedSizeArray_Scaleform_Render_Rect2F_dtor {
class DispatchInterface_29 {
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
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_Render_FixedSizeArray_Scaleform_Render_Rect2F_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x420);
    *reinterpret_cast<uint64_t*>(arg1 + 0x410) = 0;
    if (value1 == (arg1 + 0xf & 0xfffffffffffffff0ULL)) {
        return (arg1 + 0xf & 0xfffffffffffffff0ULL);
    }
    const uint64_t value3 = Scaleform_Memory_pGlobalHeap;
    return reinterpret_cast<DispatchInterface_29*>(value3)->Invoke(value1);
}
}   // namespace ns_Scaleform_Render_FixedSizeArray_Scaleform_Render_Rect2F_dtor

// @f4 0x14235f600
namespace ns_Scaleform_Render_BundleEntry_dtor {
struct ScaleformResource
{
    const void* dispatch;
    uint32_t referenceCount;
};

struct ResourceEntry;
struct StorageOwner;

struct StorageDispatch
{
    void (*operations[2])();
    void (*release)(StorageOwner* owner, void* storage);
};

struct StorageOwner
{
    const StorageDispatch* dispatch;
};

void Scaleform_RefCountNTSImpl_Release(ScaleformResource* resource);

struct ResourceReference
{
    ScaleformResource* resource;

    void Retain() const
    {
        ++resource->referenceCount;
    }

    void Release() const
    {
        if (resource)
        {
            Scaleform_RefCountNTSImpl_Release(resource);
        }
    }
};

struct ResourceEntry
{
    std::aligned_storage<0x18, 8>::type entryState;
    StorageOwner* owner;
    void* storage;
    ResourceReference reference;
};

void Scaleform_Render_Bundle_RemoveEntry(ScaleformResource* resource, ResourceEntry* entry);

void Scaleform_Render_BundleEntry_dtor(ResourceEntry* entry)
{
    if (entry->reference.resource)
    {
        entry->reference.Retain();
        ResourceReference retained = entry->reference;
        Scaleform_Render_Bundle_RemoveEntry(retained.resource, entry);
        retained.Release();
    }
    entry->reference.Release();
    entry->owner->dispatch->release(entry->owner, entry->storage);
}
}   // namespace ns_Scaleform_Render_BundleEntry_dtor

// @f4 0x14235f7c0
namespace ns_Scaleform_Render_TreeCacheNode_dtor {
extern "C" void* Scaleform_Render_TreeCacheNode_vftable;
extern "C" void Scaleform_Render_TreeCacheNode_RemoveFromParent(void* self);
extern "C" void Scaleform_Render_CacheEffectChain_dtor(void* self);

struct Cls {
    void* vtable;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x18];
    void* unk30;
    uint8_t unk38[8];
    void* unk40;
};

extern "C" void Scaleform_Render_TreeCacheNode_dtor(Cls* self)
{
    self->vtable = &Scaleform_Render_TreeCacheNode_vftable;
    void* p = self->unk08;
    if (p != nullptr) {
        void* a = self->unk10;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(p) + 0x10) = a;
        void* d = self->unk10;
        void* b = self->unk08;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(d) + 8) = b;
        self->unk08 = reinterpret_cast<void*>(0xffffffffffffffffULL);
        self->unk10 = reinterpret_cast<void*>(0xffffffffffffffffULL);
    } else {
        void* q = self->unk30;
        if (q != nullptr) {
            *reinterpret_cast<void**>(static_cast<uint8_t*>(q) + 0x40) = nullptr;
            *reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(q) + 0x4a) &= 0xffef;
        }
    }
    void* r = self->unk40;
    if (r != nullptr) {
        Scaleform_Render_TreeCacheNode_RemoveFromParent(r);
    }
    Scaleform_Render_CacheEffectChain_dtor(&self->unk38);
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_dtor

// @f4 0x14235f8a0
namespace ns_Scaleform_Render_TreeCacheMeshBase_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_TreeCacheMeshBase_dtor(void* apThis);

void* Scaleform_Render_TreeCacheMeshBase_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_TreeCacheMeshBase_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_TreeCacheMeshBase_scalar_deleting_dtor

// @f4 0x14235f8e0
namespace ns_Scaleform_Render_TreeCacheNode_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_TreeCacheNode_dtor(void* apThis);

void* Scaleform_Render_TreeCacheNode_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_TreeCacheNode_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_scalar_deleting_dtor

// @f4 0x14235f920
namespace ns_Scaleform_Render_TreeCacheRoot_AddToDepthUpdate {
namespace Scaleform { namespace Render {

class TreeCacheNode
{
public:
    char pad00[0x48];
    unsigned short Depth;               // 0x48
    unsigned short pad4a;
    unsigned int UpdateFlags;           // 0x4c
    TreeCacheNode* pNextUpdate;         // 0x50
};

template <class T>
class DepthUpdateArrayPOD
{
public:
    void Link(unsigned int depth, T* pnext, T pnode);
    char data[0x38];
};

class TreeCacheRoot
{
public:
    void AddToDepthUpdate(TreeCacheNode* pnode, unsigned int flags);

    char pad00[0xb8];
    TreeCacheNode* pUpdateList;                         // 0xb8
    bool DepthUpdatesChained;                           // 0xc0
    char pad41[7];
    DepthUpdateArrayPOD<TreeCacheNode*> DepthUpdates;   // 0xc8
};

// src: PC_PDB_2019 0x14235f920
void TreeCacheRoot::AddToDepthUpdate(TreeCacheNode* pnode, unsigned int flags)
{
    if (!(pnode->UpdateFlags & 0x80000000u))
    {
        if (DepthUpdatesChained)
        {
            DepthUpdates.Link(pnode->Depth, &pnode->pNextUpdate, pnode);
        }
        else
        {
            pnode->pNextUpdate = pUpdateList;
            pUpdateList = pnode;
        }
        flags |= 0x80000000u;
    }
    pnode->UpdateFlags |= flags;
}

}}
}   // namespace ns_Scaleform_Render_TreeCacheRoot_AddToDepthUpdate

// @f4 0x14235f9a0
namespace ns_Scaleform_Render_TreeCacheRoot_AddToUpdate {
struct DirtyNode
{
    uint8_t unk00[0x4c];
    uint32_t flags;
    DirtyNode* nextDirty;
};

struct DirtyList
{
    uint8_t unk00[0xb8];
    DirtyNode* firstDirty;

    void Scaleform_Render_TreeCacheRoot_AddToUpdate(DirtyNode* node, uint32_t changes);
};

// Marks the node with the given change bits; the first time, it is also linked into the dirty list.
void DirtyList::Scaleform_Render_TreeCacheRoot_AddToUpdate(DirtyNode* node, uint32_t changes)
{
    if (!(node->flags & 0x80000000)) {
        changes |= 0x80000000;
        node->nextDirty = firstDirty;
        firstDirty = node;
    }
    node->flags |= changes;
}
}   // namespace ns_Scaleform_Render_TreeCacheRoot_AddToUpdate

// @f4 0x14235f9d0
namespace ns_Scaleform_Render_BundleEntryRange_Append {
struct List {
    void* head;
    void* tail;
    uint32_t count;
};

extern "C" void Scaleform_Render_BundleEntryRange_Append(List* self, List* other)
{
    void* head = other->head;
    if (head != nullptr) {
        if (self->head != nullptr) {
            *reinterpret_cast<void**>(self->tail) = head;
            self->tail = other->tail;
            self->count += other->count;
            return;
        }
        self->head = head;
        self->tail = other->tail;
        self->count += other->count;
    }
}
}   // namespace ns_Scaleform_Render_BundleEntryRange_Append

// @f4 0x14235fa10
namespace ns_Scaleform_Render_TransformArgs_AppendMatrix3D {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void Scaleform_Render_Matrix3x4_float_Append_Scaleform_Render_Matrix3x4_float(void*);

void Scaleform_Render_TransformArgs_AppendMatrix3D(Object* apArg1)
{
    Scaleform_Render_Matrix3x4_float_Append_Scaleform_Render_Matrix3x4_float(&apArg1->m10);
}
}   // namespace ns_Scaleform_Render_TransformArgs_AppendMatrix3D

// @f4 0x1423601b0
namespace ns_Scaleform_Render_TreeCacheNode_CalcCxform {
// src: PC_PDB_2019 0x1423601b0
// void Scaleform::Render::TreeCacheNode::CalcCxform(Scaleform::Render::Cxform& dest) const

namespace Scaleform
{
namespace Render
{

__declspec(align(16)) class Cxform
{
public:
	float M[8];    // 32 bytes

	void Prepend(const Cxform& other);
};

class TreeNode
{
public:
	unsigned char Pad0[0x0a];
	unsigned short Flags;        // +0x0a
	unsigned char Pad1[0x50 - 0x0c];
	Cxform NodeCxform;           // +0x50
};

class TreeCacheRoot;
class Renderer2DImpl;
class CacheEffectChain;

class TreeCacheNode
{
public:
	unsigned char Base0[0x18];       // +0x00
	TreeCacheRoot* pRoot;            // +0x18
	TreeNode* pNode;                 // +0x20
	Renderer2DImpl* pRenderer2D;     // +0x28
	TreeCacheNode* pParent;          // +0x30

	void CalcCxform(Cxform& dest) const;
};

// Scaleform's paged handle table: the page base is the pointer rounded down to
// 4 KB, the slot index is (offset - 0x38) / 56, and the table of slots hangs off
// the descriptor stored at page + 0x28, with 0x28 bytes of header before the
// entries.
struct SlotTable
{
	unsigned char Pad[0x28];
	void* Slots[1];
};

inline TreeNode* ResolveNode(TreeNode* p)
{
	unsigned __int64 uiPage = (unsigned __int64)p & ~(unsigned __int64)0xfff;
	unsigned int uiIndex = (unsigned int)(((char*)p - (char*)uiPage - 0x38) / 56);
	return (TreeNode*)((unsigned __int64)(*(SlotTable**)((unsigned char*)uiPage + 0x28))->Slots[uiIndex] & ~(unsigned __int64)1);
}

} // namespace Render
} // namespace Scaleform

void Scaleform::Render::TreeCacheNode::CalcCxform(Scaleform::Render::Cxform& dest) const
{
	dest = ResolveNode(pNode)->NodeCxform;

	for (TreeCacheNode* p = pParent; p != 0; p = p->pParent)
	{
		bool bNoBlend = ((ResolveNode(p->pNode)->Flags >> 10) & 1) != 0;
		if (bNoBlend)
			break;

		dest.Prepend(ResolveNode(p->pNode)->NodeCxform);
	}
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_CalcCxform

// @f4 0x142360340
namespace ns_Scaleform_Render_TreeCacheNode_CalcViewMatrix_Scaleform_Render_Matrix2x4_float {
void Scaleform_Render_Matrix2x4_float_Append(uint64_t, uint64_t);

void Scaleform_Render_TreeCacheNode_CalcViewMatrix(int64_t argument1,uint32_t *argument2)

{

  int64_t value1;

  uint64_t value2;

  value1 = *(int64_t *)(argument1 + 0x30);

  value2 = *(uint64_t *)(argument1 + 0x20) & 0xfffffffffffff000;

  value2 = *(uint64_t *)

           (*(int64_t *)(value2 + 0x28) + 0x28 +

           ((int64_t)((*(uint64_t *)(argument1 + 0x20) - value2) + -0x38) / 0x38 & 0xffffffffU) * 8)

          & 0xfffffffffffffffe;

  *argument2 = *(uint32_t *)(value2 + 0x10);

  argument2[1] = *(uint32_t *)(value2 + 0x14);

  argument2[2] = *(uint32_t *)(value2 + 0x18);

  argument2[3] = *(uint32_t *)(value2 + 0x1c);

  argument2[4] = *(uint32_t *)(value2 + 0x20);

  argument2[5] = *(uint32_t *)(value2 + 0x24);

  argument2[6] = *(uint32_t *)(value2 + 0x28);

  argument2[7] = *(uint32_t *)(value2 + 0x2c);

  for (; value1 != 0; value1 = *(int64_t *)(value1 + 0x30)) {

    value2 = *(uint64_t *)(value1 + 0x20) & 0xfffffffffffff000;

    Scaleform_Render_Matrix2x4_float_Append((uint64_t)(argument2),(uint64_t)((*(uint64_t *)

                            (*(int64_t *)(value2 + 0x28) + 0x28 +

                            ((int64_t)((*(uint64_t *)(value1 + 0x20) - value2) + -0x38) / 0x38 &

                            0xffffffffU) * 8) & 0xfffffffffffffffe) + 0x10));

  }

  return;

}
}   // namespace ns_Scaleform_Render_TreeCacheNode_CalcViewMatrix_Scaleform_Render_Matrix2x4_float

// @f4 0x142360920
namespace ns_Scaleform_Render_TreeCacheRoot_ChainUpdatesByDepth {
struct PoolNode {
    uint8_t unk00[0x48];
    uint16_t index;
    uint8_t unk4a[6];
    PoolNode* next;
};

struct NodeTable {
    PoolNode** data;
    uint32_t count;
    uint32_t capacity;
};

bool Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_grow(NodeTable* table, uint32_t capacity);

struct NodeManager {
    void Scaleform_Render_TreeCacheRoot_ChainUpdatesByDepth();

    uint8_t unk00[0xb8];
    PoolNode* pending;
    bool dirty;
    uint8_t unkc1[7];
    NodeTable table;
};

// Moves every pending node into its table slot.
void NodeManager::Scaleform_Render_TreeCacheRoot_ChainUpdatesByDepth() {
    PoolNode* node = pending;
    pending = 0;
    if (node) {
        NodeTable* nodes = &table;
        do {
            uint32_t index = node->index;
            PoolNode* following = node->next;
            if (index < nodes->capacity || Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_grow(nodes, index + 1)) {
                node->next = nodes->data[index];
                nodes->data[index] = node;
                if (nodes->count < index + 1) {
                    nodes->count = index + 1;
                }
            }
            node = following;
        } while (node);
    }
    dirty = true;
}
}   // namespace ns_Scaleform_Render_TreeCacheRoot_ChainUpdatesByDepth

// @f4 0x142360c50
namespace ns_Scaleform_Render_TreeCacheRoot_Draw {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20(__int64, __int64);
};

void Scaleform_Render_HAL_BeginDisplay(__int64, __int64, __int64);
void Scaleform_Render_HAL_EndDisplay(__int64);

void Scaleform_Render_TreeCacheRoot_Draw(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    unsigned int value;
    __int64 value2;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    unsigned int value3;
    __int64 ptr4;
    __int64 value4;
    int value5;
    __int64 value6;
    __int64 ptr5;
    __int64 value7;
    __int64 ptr6;
    value = *(unsigned short*)((char*)obj + 0x4a);
    if (((unsigned char)(unsigned int)(unsigned char)value & 3) != 1) {
        if (((unsigned char)value & 64) == 0) goto done;
    }
    value2 = *(__int64*)((char*)obj + 0x20);
    ptr = value2 & -4096;
    ptr2 = *(__int64*)((char*)*(__int64*)((char*)ptr + 0x28) + (__int64)(unsigned int)((value2 - ptr - 56) / 56) * 8 + 40) & -2;
    ptr3 = ptr2 + 160;
    if (*(int*)ptr3 != 0) {
        if (*(int*)((char*)ptr3 + 4) != 0) {
            value3 = *(int*)((char*)ptr2 + 0xcc);
            ptr4 = *(__int64*)((char*)obj + 0x28);
            value4 = (__int64)&value5;
            value5 = value3;
            Scaleform_Render_HAL_BeginDisplay(*(__int64*)((char*)ptr4 + 0x50), value4, ptr3);
        }
    }
    value6 = *(__int64*)((char*)obj + 0x80);
    ptr5 = *(__int64*)((char*)obj + 0x28);
    value7 = (__int64)&locals;
    ptr6 = *(__int64*)((char*)ptr5 + 0x50);
    locals.first = value6;
    locals.second = *(__int64*)((char*)obj + 0x88);
    *(__int64*)ptr6;
    ((VObject*)ptr6)->Unk_20(value7, ptr5);
    if (*(int*)ptr3 != 0) {
        if (*(int*)((char*)ptr3 + 4) != 0) {
            Scaleform_Render_HAL_EndDisplay(*(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x50));
        }
    }
    done:
    return;
}
}   // namespace ns_Scaleform_Render_TreeCacheRoot_Draw

// @f4 0x142360de0
namespace ns_Scaleform_Render_TreeCacheNode_GetHAL {
struct Inner
{
    uint8_t unk00[0x50];
    void* value; // 0x50
};

struct Object
{
    void* Scaleform_Render_TreeCacheNode_GetHAL() const;

    uint8_t unk00[0x28];
    Inner* inner; // 0x28
};

// Returns the inner object's value.
void* Object::Scaleform_Render_TreeCacheNode_GetHAL() const
{
    return inner->value;
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_GetHAL

// @f4 0x142360df0
namespace ns_Scaleform_Render_BundleEntryRange_GetIterator {
// src: REASONED copies the observed fields in order.
uint64_t* CopyQword0To0And8To8(const uint64_t* src, uint64_t* dest) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace ns_Scaleform_Render_BundleEntryRange_GetIterator

// @f4 0x142360e10
namespace ns_Scaleform_Render_BundleEntryRange_GetLast {
// Node of the singly linked list this getter walks.
struct ListNode {
    uint64_t unk00;  // 0x00
    void*    next;   // 0x08
};

void* Scaleform_Render_BundleEntryRange_GetLast(ListNode* node)
{
    return node->next;
}
}   // namespace ns_Scaleform_Render_BundleEntryRange_GetLast

// @f4 0x142360e20
namespace ns_Scaleform_Render_BundleEntryRange_GetLength {
struct Unk142360E20 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int flags;
};

// Returns the flags word with its top bit cleared.
unsigned int Scaleform_Render_BundleEntryRange_GetLength(Unk142360E20* obj) {
    return (unsigned int)obj->flags & 0x7FFFFFFFu;
}
}   // namespace ns_Scaleform_Render_BundleEntryRange_GetLength

// @f4 0x142360e30
namespace ns_Scaleform_Render_TreeCacheNode_GetMask {
// Object holding a pointer-sized entry at 0x40.
struct Holder40 {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    uint64_t unk10;  // 0x10
    uint64_t unk18;  // 0x18
    uint64_t unk20;  // 0x20
    uint64_t unk28;  // 0x28
    uint64_t unk30;  // 0x30
    uint64_t unk38;  // 0x38
    void*    entry;  // 0x40
};

void* Scaleform_Render_TreeCacheNode_GetMask(Holder40* object)
{
    return object->entry;
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_GetMask

// @f4 0x142360e40
namespace ns_Scaleform_Render_TransformArgs_GetMatrix3D {
namespace Scaleform {
namespace Render {

template<class T>
class Matrix2x4 {
public:
    T M[2][4];
};


template<class T>
class Matrix3x4 {
public:
    T M[3][4];

    void MultiplyMatrix(const Matrix3x4& m1, const Matrix2x4<T>& m2) throw();

    Matrix3x4(const Matrix2x4<T>& m) {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
        _mm_store_ps(M[2], _mm_set_ps(0.0f, 1.0f, 0.0f, 0.0f));
    }
};

class MatrixState {
public:
    char pad00[0x10];
    Matrix3x4<float> M3D; // +0x10
    char pad40[0x60];
    Matrix2x4<float> M2D; // +0xa0

    void GetMatrix3D(unsigned char flags, Matrix3x4<float>* out) const;
};

void MatrixState::GetMatrix3D(unsigned char flags, Matrix3x4<float>* out) const {
    if (flags & 0x80) {
        if (flags & 0x40) {
            out->MultiplyMatrix(M3D, M2D);
        } else {
            *out = M3D;
        }
    } else {
        *out = Matrix3x4<float>(M2D);
    }
}

}
}
}   // namespace ns_Scaleform_Render_TransformArgs_GetMatrix3D

// @f4 0x142360fa0
namespace ns_Scaleform_Render_TreeCacheNode_GetMatrixPool {
struct Owner {
    char pad[0x28];
    char* block;     // 0x28
};

void* Scaleform_Render_TreeCacheNode_GetMatrixPool(Owner* self)
{
    return self->block + 0xd48;
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_GetMatrixPool

// @f4 0x142360fb0
namespace ns_Scaleform_Render_TreeCacheContainer_GetNode {
struct Getter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* value20;
};

void* Scaleform_Render_TreeCacheContainer_GetNode(Getter* self) {
    return self->value20;
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_GetNode

// @f4 0x142360fc0
namespace ns_Scaleform_Render_TreeCacheContainer_GetNodeData {
// src: REASONED finds the entry in its owning page and returns its untagged handle.
uintptr_t ReadPageEntryHandleAt20(const uintptr_t* fields) {
    const uintptr_t entry = fields[4];
    const uintptr_t page = entry & ~uintptr_t(0xfff);
    const uintptr_t* table = *reinterpret_cast<const uintptr_t* const*>(page + 0x28);
    const unsigned index = static_cast<unsigned>((static_cast<intptr_t>(entry - page) - 0x38) / 56);
    return table[static_cast<size_t>(index) + 5] & ~uintptr_t(1);
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_GetNodeData

// @f4 0x142361000
namespace ns_Scaleform_Render_TreeCacheContainer_GetPatternChain {
// src: PC_PDB_2019 0x142361000 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    namespace Render
    {
        class BundleEntry;
        class TreeCacheNode;

        // src: PDB 1.10.155 (enum values)
        enum BundleRangeType
        {
            Range_Empty = 0,
            Range_Invalid = 0x80000000
        };

        // src: PDB 1.10.155 (enum values)
        enum TreeNodeFlags
        {
            NF_Visible = 1,
            NF_Culled = 2,
            NF_PartOfMask = 0x40
        };

        // src: PDB 1.10.155 (enum value)
        enum TreeChangeConstants
        {
            Change_State_Effect_Mask = 0x7e0000
        };

        // src: PDB 1.10.155 (members, Clear, IsEmpty, IsValid, GetLength, StripChainsByDepth)
        class BundleEntryRange
        {
        public:
            void Clear(BundleRangeType type)
            {
                pFirst = pLast = 0;
                Length = type;
            }

            bool IsEmpty() const { return pFirst == 0; }
            bool IsValid() const { return Length != Range_Invalid; }
            unsigned int GetLength() const { return static_cast<unsigned int>(Length & ~Range_Invalid); }

            void StripChainsByDepth(unsigned int depth);

            BundleEntry* pFirst;
            BundleEntry* pLast;
            unsigned long Length;
        };

        // src: PDB 1.10.155 (slots)
        class CacheEffect
        {
        public:
            virtual ~CacheEffect();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void GetRange(BundleEntryRange* chain) = 0;
        };

        // src: PDB 1.10.155 (member, GetRange, UpdateEffects)
        class CacheEffectChain
        {
        public:
            bool GetRange(BundleEntryRange* chain)
            {
                if (pEffect)
                {
                    pEffect->GetRange(chain);
                    return true;
                }
                return false;
            }

            bool UpdateEffects(TreeCacheNode* node, unsigned int changeBits);

            CacheEffect* pEffect;
        };

        // src: PDB 1.10.155 (slots, members, IsDrawn, updateEffectChain)
        class TreeCacheNode
        {
        public:
            virtual ~TreeCacheNode();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknownVirtual040();
            virtual void unknown048();
            virtual bool GetPatternChain(BundleEntryRange* range, unsigned int flags);

            bool IsDrawn() const { return (Flags & (NF_Visible | NF_Culled)) == NF_Visible || (Flags & NF_PartOfMask); }

            void updateEffectChain(BundleEntryRange* range);

            uint8_t unknown008[0x30];
            CacheEffectChain Effects;
            uint8_t unknown040[0x8];
            unsigned short Depth;
            unsigned short Flags;
            unsigned int UpdateFlags;
            uint8_t unknown050[0x20];
        };

        // src: PDB 1.10.155 (base, member, BuildChildPattern)
        class TreeCacheContainer : public TreeCacheNode
        {
        public:
            virtual bool GetPatternChain(BundleEntryRange* range, unsigned int flags);

            void BuildChildPattern(BundleEntryRange* range, unsigned int flags);

            uint8_t unknown070[0x10];
            BundleEntryRange CachedChildPattern;
        };

        bool TreeCacheContainer::GetPatternChain(BundleEntryRange* range, unsigned int flags)
        {
            if (!IsDrawn())
            {
                range->Clear(Range_Empty);
                return false;
            }

            bool chainValid = CachedChildPattern.IsValid();
            unsigned int effectChanges = UpdateFlags & Change_State_Effect_Mask;

            if (chainValid && !effectChanges)
            {
                if (!CachedChildPattern.IsEmpty())
                {
                    if (!Effects.GetRange(range))
                    {
                        *range = CachedChildPattern;
                    }
                    range->StripChainsByDepth(Depth);
                }
            }
            else
            {
                if (chainValid)
                {
                    CachedChildPattern.StripChainsByDepth(Depth);
                }
                else
                {
                    BuildChildPattern(&CachedChildPattern, flags);
                }
                *range = CachedChildPattern;

                if (effectChanges)
                {
                    Effects.UpdateEffects(this, effectChanges);
                    UpdateFlags &= ~Change_State_Effect_Mask;
                }
                if (!CachedChildPattern.IsEmpty())
                {
                    updateEffectChain(range);
                }
            }

            return range->GetLength() != 0;
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_GetPatternChain

// @f4 0x142361150
namespace ns_Scaleform_Render_TreeCacheMeshBase_GetPatternChain {
struct StreamResult
{
    void* begin;
    void* end;
    uint32_t count;
};

struct Stream
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
    uint16_t unk40;
    uint16_t unk42;
    uint16_t unk44;
    uint16_t unk46;
    uint16_t unk48;
    uint16_t unk4a;
    uint32_t unk4c;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
    uint8_t unk71;
    uint8_t unk72;
    uint8_t unk73;
    uint8_t unk74;
    uint8_t unk75;
    uint8_t unk76;
    uint8_t unk77;
    uint64_t unk78;
    uint16_t unk80;
    uint16_t unk82;
    uint64_t unk88;
    uint64_t unk90;
    void* unk98;
    uint8_t unkA0;
};

void Scaleform_Render_CacheEffectChain_UpdateEffects(void* self, Stream* stream, uint32_t flags);
void Scaleform_Render_TreeCacheNode_updateEffectChain(Stream* stream, StreamResult* result);
void Scaleform_Render_BundleEntryRange_StripChainsByDepth(StreamResult* result, uint16_t value);

bool Scaleform_Render_TreeCacheMeshBase_GetPatternChain(Stream* stream, StreamResult* result)
{
    uint16_t flags = stream->unk4a;
    if ((flags & 3) != 1 && (flags & 0x40) == 0)
    {
        result->end = 0;
        result->begin = 0;
        result->count = 0;
        return false;
    }

    uint8_t* buffer = &stream->unk70;
    result->count = 1;
    result->end = buffer;
    result->begin = buffer;

    void* unk38 = stream->unk38;
    stream->unkA0 = 0;

    if (unk38 == 0 && (stream->unk4c & 0x7e0000) == 0)
    {
        void* unk98 = stream->unk98;
        if (unk98 != 0)
            *(uint8_t*)((uint8_t*)unk98 + 0x30) = 1;
        stream->unk78 = 0;
        stream->unk80 = 0;
        return true;
    }

    uint32_t mask = stream->unk4c & 0x7e0000;
    if (mask != 0)
    {
        Scaleform_Render_CacheEffectChain_UpdateEffects(&stream->unk38, stream, mask);
        Scaleform_Render_TreeCacheNode_updateEffectChain(stream, result);
        stream->unk4c &= 0xff81ffff;
    }
    else if (unk38 != 0)
    {
        void** vtable = *(void***)unk38;
        ((void (*)(void*))vtable[5])(unk38);
    }

    Scaleform_Render_BundleEntryRange_StripChainsByDepth(result, stream->unk48);
    return true;
}
}   // namespace ns_Scaleform_Render_TreeCacheMeshBase_GetPatternChain

// @f4 0x142361240
namespace ns_Scaleform_Render_TreeCacheNode_GetPatternChain {
// A record of two pointers and a 32-bit count.
struct PairAndCount
{
	void* m_first;         // 00
	void* m_second;        // 08
	unsigned int m_count;  // 10
};

// Clears the record passed second; the first argument is not read.
void Scaleform_Render_TreeCacheNode_GetPatternChain(void* a_unused, PairAndCount* a_record)
{
	a_record->m_second = 0;
	a_record->m_first = 0;
	a_record->m_count = 0;
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_GetPatternChain

// @f4 0x142361250
namespace ns_Scaleform_Render_TreeCacheNode_GetPrimitiveFillManager {
// Scaleform_Render_TreeCacheNode_GetPrimitiveFillManager: returns the address of the part at +0xD20 of the object held at +0x28.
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
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    Part part;  // D20
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner* inner;  // 28

    Part* Scaleform_Render_TreeCacheNode_GetPrimitiveFillManager();
};

Part* Object::Scaleform_Render_TreeCacheNode_GetPrimitiveFillManager()
{
    return &inner->part;
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_GetPrimitiveFillManager

// @f4 0x142361260
namespace ns_Scaleform_Render_CacheEffectChain_GetRange {
class DispatchInterface_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};

uint8_t Scaleform_Render_CacheEffectChain_GetRange(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        reinterpret_cast<DispatchInterface_f*>(value1)->Invoke();
        return 1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_CacheEffectChain_GetRange

// @f4 0x142361670
namespace ns_Scaleform_Render_TreeCacheContainer_HandleChanges {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheContainer::HandleChanges
// src: PC_PDB_2019 0x142361670

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef unsigned short UInt16;

enum
{
    NF_EdgeAA_Mask = 0xc,
    EdgeAA_On = 4,
    EdgeAA_Disable = 0xc,
    EdgeAA_Inherit = 0,
    Change_Matrix = 0x1,
    Change_CxForm = 0x2,
    Change_EdgeAAMode = 0x20,
    Change_ChildInsert = 0x100,
    Change_ChildRemove = 0x200,
    Update_Pattern = 0x01000000,
    Update_InList = 0x80000000
};
typedef unsigned EdgeAAMode;

template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};

template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    ListNode<B> Root;
    ValueType* GetFirst() { return (ValueType*)Root.pNext; }
    bool IsNull(const ValueType* p) const { return p == (const T*)(const B*)&Root; }
};

class TreeCacheNode;
class TreeNode;
class TreeCacheRoot;

class TreeNodeArray
{
public:
    enum { FixedStoreSize = 2, FirstNodeSize = 2 };
    struct ArrayData
    {
        int       RefCount;
        UPInt     Size;
        TreeNode* pNodes[FirstNodeSize];
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
    static bool       hasArrayDataBit(UPInt data)  { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)      { return (ArrayData*)(data & ~(UPInt)1); }
    bool        hasArrayData() const  { return hasArrayDataBit(pData[0]); }
    ArrayData*  getArrayData() const  { return toArrayData(pData[0]); }

    UPInt GetSize() const
    {
        if (!pNodes[0])
            return 0;
        if (hasArrayData())
            return getArrayData()->Size;
        return pNodes[1] ? 2 : 1;
    }
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode*const* nodes;
        if (hasArrayData())
        {
            ArrayData* data = getArrayData();
            nodes = data->pNodes;
        }
        else
        {
            nodes = pNodes;
        }
        return nodes[index];
    }
};

struct Entry
{
    char           pad[0x18];
    TreeCacheNode* pRenderer;
    char           pad1[56 - 0x20];
    inline TreeCacheNode* GetRenderData() const { return pRenderer; }
};
struct EntryData {};
struct SnapshotPage
{
    char       pad[0x28];
    EntryData* pData[1];
    inline EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
struct EntryPage
{
    char          pad[0x28];
    SnapshotPage* pDisplaySnapshotPage;
    char          pad1[8];
    Entry         Entries[1];
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(0x1000 - 1) );
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    inline EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }
};

struct NodeData
{
    virtual ~NodeData();
    virtual void NSlot1();
    virtual void NSlot2();
    virtual void NSlot3();
    virtual void NSlot4();
    virtual void NSlot5();
    virtual TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert, TreeNode* pnode, UInt16 depth);
    char     pad1[0xa - 0x8];
    UInt16   Flags;
    char     pad2[0x90 - 0xc];
    TreeNodeArray Children;
    inline EdgeAAMode GetEdgeAAMode() const { return Flags & NF_EdgeAA_Mask; }
};

class TreeNode : public Entry
{
public:
    inline const NodeData* GetDisplayData() const { return (const NodeData*)EntryRef(this).GetDisplayData(); }
};

class TreeCacheNode : public ListNode<TreeCacheNode>
{
public:
    virtual ~TreeCacheNode();
    virtual void CSlot1();
    virtual void CSlot2();
    virtual void CSlot3();
    virtual void CSlot4();
    virtual void HandleChanges(unsigned changeBits);
    virtual void CSlot6();
    virtual void propagateEdgeAA(EdgeAAMode parentEdgeAA);
    virtual void CSlot8();
    virtual void CSlot9();
    virtual void CSlot10();
    virtual bool IsPatternChainValid() const;

    TreeCacheRoot*  pRoot;
    TreeNode*       pNode;
    void*           pRenderer2D;
    TreeCacheNode*  pParent;
    void*           Effects;
    TreeCacheNode*  pMask;
    UInt16          Depth;
    UInt16          Flags;
    unsigned        UpdateFlags;
    TreeCacheNode*  pNextUpdate;
    char            padSort[0x70 - 0x58];

    inline unsigned GetFlags() const { return Flags; }
    inline TreeCacheNode* GetParent() const { return pParent; }
    void RemoveFromParent();

    static EdgeAAMode CalcEdgeAAMode(const NodeData* node, TreeCacheNode* parent)
    {
        return CalcEdgeAAMode(node,
            (EdgeAAMode) (parent ? (parent->GetFlags() & NF_EdgeAA_Mask) : EdgeAA_On));
    }
    static EdgeAAMode CalcEdgeAAMode(const NodeData* node, EdgeAAMode parentMode = EdgeAA_On)
    {
        if (parentMode == EdgeAA_Disable)
            return EdgeAA_Disable;
        EdgeAAMode nodeMode = node->GetEdgeAAMode();
        return (nodeMode == EdgeAA_Inherit) ? parentMode : nodeMode;
    }
};

class TreeCacheContainer : public TreeCacheNode
{
public:
    List<TreeCacheNode> Children;
    virtual void HandleChanges(unsigned changeBits);
    inline const NodeData* GetNodeData() const { return pNode->GetDisplayData(); }
};

class TreeCacheRoot : public TreeCacheContainer
{
public:
    char            padRoot[0xb8 - 0x80];
    TreeCacheNode*  pUpdateList;
    void AddToUpdate(TreeCacheNode* pnode, unsigned flags)
    {
        if (!(pnode->UpdateFlags & Update_InList))
        {
            pnode->pNextUpdate = pUpdateList;
            pUpdateList = pnode;
            flags |= Update_InList;
        }
        pnode->UpdateFlags |= flags;
    }
};

// src: PC_PDB_2019 0x142361670
void TreeCacheContainer::HandleChanges(unsigned changeBits)
{
    if (changeBits & Change_EdgeAAMode)
        propagateEdgeAA(CalcEdgeAAMode(GetNodeData(), GetParent()));

    if (!(changeBits & (Change_ChildInsert|Change_ChildRemove)))
        return;

    bool            change = false;
    const NodeData* pdata = GetNodeData();
    UPInt           childCount = pdata->Children.GetSize();
    unsigned        index;
    TreeCacheNode*  pcache1 = Children.GetFirst();

    for(index = 0; index < childCount; index++)
    {
        TreeNode*      pnode0  = pdata->Children.GetAt(index);
        TreeCacheNode* pcache0 = (TreeCacheNode*)pnode0->GetRenderData();

        if (pcache0 == pcache1)
        {
            pcache1 = pcache1->pNext;
            continue;
        }

        if (!pcache0 || (pcache0->GetParent() != this) || !pcache0->pPrev)
        {
            if (pcache0 && pcache0->GetParent())
            {
                TreeCacheNode* oldParent = pcache0->GetParent();
                pcache0->RemoveFromParent();
                if (oldParent->pRoot)
                    oldParent->pRoot->AddToUpdate(oldParent, Update_Pattern);
            }

            TreeCacheNode* pinserted =
                const_cast<NodeData*>(pnode0->GetDisplayData())->updateCache(this, pcache1->pPrev, pnode0, Depth + 1);

            if (pinserted && pinserted->pRoot)
                pinserted->pRoot->AddToUpdate(pinserted, Change_Matrix | Change_CxForm);
            change = true;

            if (!Children.IsNull(pcache1) && (pcache1->GetParent() != this))
            {
                pcache1 = Children.GetFirst();
                index   = (unsigned)-1;
            }
            continue;
        }

        do {
            TreeCacheNode* pcache1Next = pcache1->pNext;
            pcache1->RemoveFromParent();
            pcache1 = pcache1Next;
        } while((pcache1 != pcache0) && !Children.IsNull(pcache1));

        change = true;
        index--;
    }

    while (!Children.IsNull(pcache1))
    {
        TreeCacheNode* pcache1Next = pcache1->pNext;
        pcache1->RemoveFromParent();
        pcache1 = pcache1Next;
        change = true;
    }

    if (change && IsPatternChainValid())
    {
        pRoot->AddToUpdate(this, Update_Pattern);
    }
}

}}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_HandleChanges

// @f4 0x1423619e0
namespace ns_Scaleform_Render_TreeCacheMeshBase_HandleChanges {
// Does nothing (an empty override or callback).
void Scaleform_Render_TreeCacheMeshBase_HandleChanges()
{
}
}   // namespace ns_Scaleform_Render_TreeCacheMeshBase_HandleChanges

// @f4 0x1423619f0
namespace ns_Scaleform_Render_TreeCacheRoot_HandleChanges {
namespace Scaleform { namespace Render {
template<class T> class Rect { public: T Left, Top, Right, Bottom; };
class Viewport { public: bool GetCullRectF(Rect<float>* rect, bool clip) const; };
struct ShapeData { char pad[0xa0]; Viewport viewport; };
struct SnapshotPage { char pad[0x28]; ShapeData* pData[1]; };
struct EntryPage { char pad[0x28]; SnapshotPage* pSnapshotPage; };
class TreeNode;
class TreeCacheNode { public: virtual void vslot0() {} char pad08[0x18]; TreeNode* pNode; };
class TreeCacheContainer : public TreeCacheNode { public: char pad28[0x70]; virtual void HandleChanges(unsigned changeBits); };
class TreeCacheRoot : public TreeCacheContainer {
public:
    char pad98[8]; Rect<float> ViewCullRect; bool ViewValid;
    virtual void HandleChanges(unsigned changeBits);

    ShapeData* dataA() const {
        EntryPage* page = (EntryPage*)((uintptr_t)pNode & ~0xFFFull);
        unsigned int index = (unsigned int)(((int64_t)pNode - (int64_t)page - 0x38) / 56);
        return (ShapeData*)(((uintptr_t)page->pSnapshotPage->pData[index]) & ~1ULL);
    }
    ShapeData* dataB() const {
        uintptr_t node = (uintptr_t)pNode;
        EntryPage* page = (EntryPage*)((node >> 12) << 12);
        unsigned int index = (unsigned int)(((int64_t)node - (int64_t)page - 0x38) / 56);
        return (ShapeData*)(((uintptr_t)page->pSnapshotPage->pData[index]) & ~1ULL);
    }

};
void TreeCacheRoot::HandleChanges(unsigned changeBits) // src: PC_PDB_2019 0x1423619f0
{
    if (changeBits & 0x1000) {
        if (dataA()) ViewValid = dataB()->viewport.GetCullRectF(&ViewCullRect, false);
    }
    TreeCacheContainer::HandleChanges(changeBits & ~0x1000u);
}
} }
}   // namespace ns_Scaleform_Render_TreeCacheRoot_HandleChanges

// @f4 0x142361ac0
namespace ns_Scaleform_Render_TreeCacheContainer_HandleRemoveNode {
struct Notifier {
    void** vtable;
};

struct ListNode {
    void** vtable;
    void* prev;
    ListNode* next;
};

struct ListLink {
    void* head;
    ListNode* first;
};

struct Owner {
    void* word0;
    void* word1;
    void* word2;
    void* cleared;
    void* word4;
    void* word5;
    void* word6;
    void* word7;
    Notifier* notifier;
    void* word9;
    void* word10;
    void* word11;
    void* word12;
    void* word13;
    ListLink list;
    void* data;
    void* size;
    uint32_t capacity;
};

struct ListIter {
    ListNode* cur;
    ListLink* list;
    ListIter(ListLink* l) : cur(l->first), list(l) {}
    ListNode* End() const { return list ? (ListNode*)((uint8_t*)list - 8) : 0; }
};

// Scaleform_Render_TreeCacheContainer_HandleRemoveNode: releases the notifier and destroys every list node.
void Scaleform_Render_TreeCacheContainer_HandleRemoveNode(Owner* self)
{
    self->cleared = 0;
    if (self->notifier)
        ((void (*)(Notifier*))self->notifier->vtable[3])(self->notifier);
    self->size = 0;
    self->data = 0;
    self->capacity = 0x80000000;
    ListIter it(&self->list);
    while (it.cur != it.End()) {
        ((void (*)(ListNode*))it.cur->vtable[3])(it.cur);
        it.cur = it.cur->next;
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_HandleRemoveNode

// @f4 0x142361b40
namespace ns_Scaleform_Render_TreeCacheNode_HandleRemoveNode {
class DispatchInterface_14 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};

void Scaleform_Render_TreeCacheNode_HandleRemoveNode(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = 0;
    const uint64_t value81 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value81 == 0)) {
        const uint64_t value171 = *reinterpret_cast<const uint64_t*>(value81);
        reinterpret_cast<DispatchInterface_14*>(value81)->Invoke();
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_HandleRemoveNode

// @f4 0x142361b60
namespace ns_Scaleform_Render_TreeCacheNode_HasMask {
struct Object
{
    bool Scaleform_Render_TreeCacheNode_HasMask() const;

    uint8_t unk00[0x40];
    void* value; // 0x40
};

// Compares the field with zero.
bool Object::Scaleform_Render_TreeCacheNode_HasMask() const
{
    return value != NULL;
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_HasMask

// @f4 0x142361b70
namespace ns_Scaleform_Render_BundleEntry_HasNextPattern {
class NiObject {
public:
    bool Scaleform_Render_BundleEntry_HasNextPattern();

    void* vtable;
};

bool NiObject::Scaleform_Render_BundleEntry_HasNextPattern()
{
    return vtable != 0;
}
}   // namespace ns_Scaleform_Render_BundleEntry_HasNextPattern

// @f4 0x142361b80
namespace ns_Scaleform_ListNode_Scaleform_Render_TreeCacheNode_InsertNodeAfter {
uint64_t Scaleform_ListNode_Scaleform_Render_TreeCacheNode_InsertNodeAfter(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2 + 0x10) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    return value6;
}
}   // namespace ns_Scaleform_ListNode_Scaleform_Render_TreeCacheNode_InsertNodeAfter

// @f4 0x142361bb0
namespace ns_Scaleform_Render_Rect_float_IntersectRect {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Rect
{
public:
    // Stores the overlap of this rectangle and r in result; false (result untouched) when they do not overlap.
    // src: PC_PDB_2019 0x142361bb0
    bool IntersectRect(Rect* result, const Rect& r) const
    {
        if (y2 >= r.y1 && r.y2 >= y1 && r.x2 >= x1 && x2 >= r.x1)
        {
            result->x1 = (x1 > r.x1) ? x1 : r.x1;
            result->x2 = (x2 > r.x2) ? r.x2 : x2;
            result->y1 = (y1 > r.y1) ? y1 : r.y1;
            result->y2 = (y2 > r.y2) ? r.y2 : y2;
            return true;
        }
        return false;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

template bool Rect<float>::IntersectRect(Rect<float>* result, const Rect<float>& r) const;

}
}
}   // namespace ns_Scaleform_Render_Rect_float_IntersectRect

// @f4 0x142361c50
namespace ns_Scaleform_Render_FixedSizeArrayRect2F_Intersects {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, FixedSizeArrayRect2F::Intersects
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_SIMD_SSE.h (InstructionSet), Src/Render/Render_TreeCacheNode.h (FixedSizeArray)
// src: PC_PDB_2019 0x142361c50

extern "C" {
    extern unsigned int S2_Render_TreeCacheNode;
    extern __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_0_v;
    extern __m128 c0000_Render_TreeCacheNode;
    extern __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_4294967295_0_0_v;
    extern __m128 c1100_Render_TreeCacheNode;
    extern __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_4294967295_4294967295_v;
    extern __m128 c0011_Render_TreeCacheNode;
}

namespace Scaleform {

typedef unsigned __int64 UPInt;

namespace SIMD { namespace SSE {

typedef __m128 Vector4f;
typedef __m128i Vector4i;

class InstructionSet
{
public:
    static Vector4f LoadAligned( const float * p )
    {
        return _mm_load_ps(p);
    }

    template <int f0, int f1, int f2, int f3>
    static Vector4f Shuffle( Vector4f r0, Vector4f r1 )
    {
        return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(f3, f2, f1, f0));
    }

    static Vector4f And( Vector4f r0, Vector4f r1 )
    {
        return _mm_and_ps(r0, r1);
    }

    static Vector4f Or( Vector4f r0, Vector4f r1 )
    {
        return _mm_or_ps(r0, r1);
    }

    static Vector4f CompareGE( Vector4f r0, Vector4f r1 )
    {
        return _mm_cmpge_ps(r0, r1);
    }

    static bool CompareEQ_All( Vector4f r0, Vector4f r1 )
    {
        Vector4f result = _mm_cmpeq_ps(r0,r1);
        return (_mm_movemask_ps(result) & 0xF) == 0xF;
    }
};

}
typedef SSE::InstructionSet IS;
typedef SSE::Vector4f Vector4f;
}

namespace Render {

template<class T>
struct RectData
{
    T x1, y1, x2, y2;
};
template<>
struct __declspec(align(16)) RectData<float>
{
    float x1, y1, x2, y2;
};

template<class T>
struct Rect : public RectData<T>
{
    inline bool IsEmpty() const    { return (this->x1 >= this->x2) || (this->y1 >= this->y2); }
};
typedef Rect<float> RectF;

struct Rect2F
{
    SIMD::Vector4f r0;
    SIMD::Vector4f r1;
};

template<class C>
class FixedSizeArray
{
protected:
    enum { DefSize = 32 };
    char DataReserve[DefSize * sizeof(C) + 16];
    UPInt Size;
    UPInt Reserve;
    C*    pData;
public:
    UPInt GetSize() const { return Size; }
    C& operator [] (UPInt index)             { return pData[index]; }
    const C& operator [] (UPInt index) const { return pData[index]; }
};

class FixedSizeArrayRect2F : private FixedSizeArray<Rect2F>
{
    bool HalfRect;
public:
    bool Intersects(const RectF& bounds);
};

bool FixedSizeArrayRect2F::Intersects(const RectF& bounds)
{
    using namespace Scaleform::SIMD;
    if (!bounds.IsEmpty())
    {
        if ((S2_Render_TreeCacheNode & 1) == 0)
        {
            S2_Render_TreeCacheNode |= 1;
            c0000_Render_TreeCacheNode = Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_0_v;
        }
        if ((S2_Render_TreeCacheNode & 2) == 0)
        {
            S2_Render_TreeCacheNode |= 2;
            c1100_Render_TreeCacheNode = Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_4294967295_0_0_v;
        }
        if ((S2_Render_TreeCacheNode & 4) == 0)
        {
            S2_Render_TreeCacheNode |= 4;
            c0011_Render_TreeCacheNode = Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_4294967295_4294967295_v;
        }

        Vector4f bound_y2x2y1x1 = IS::LoadAligned(&bounds.x1);
        Vector4f b_y1x1y1x1 = IS::Shuffle<0,1,0,1>(bound_y2x2y1x1, bound_y2x2y1x1);
        Vector4f b_y2x2y2x2 = IS::Shuffle<2,3,2,3>(bound_y2x2y1x1, bound_y2x2y1x1);

        UPInt i = 0;
        UPInt count = GetSize();
        if (HalfRect)
            count--;

        for (; i<count; i++)
        {
            Rect2F* pr = &operator[](i);
            Vector4f r1_y1x1_r0_y1x1 = pr->r0;
            Vector4f r1_y2x2_r0_y2x2 = pr->r1;

            Vector4f compare0 = IS::CompareGE(r1_y1x1_r0_y1x1, b_y2x2y2x2);
            Vector4f compare1 = IS::CompareGE(b_y1x1y1x1, r1_y2x2_r0_y2x2);
            Vector4f compare2 = IS::Or(compare0, compare1);

            if ( IS::CompareEQ_All( IS::And(compare2, c1100_Render_TreeCacheNode), c0000_Render_TreeCacheNode) ||
                 IS::CompareEQ_All( IS::And(compare2, c0011_Render_TreeCacheNode), c0000_Render_TreeCacheNode) )
            {
                return true;
            }
        }

        if (HalfRect)
        {
            Rect2F* pr = &operator[](i);
            Vector4f r1_y1x1_r0_y1x1 = pr->r0;
            Vector4f r1_y2x2_r0_y2x2 = pr->r1;

            Vector4f compare0 = IS::CompareGE(r1_y1x1_r0_y1x1, b_y2x2y2x2);
            Vector4f compare1 = IS::CompareGE(b_y1x1y1x1, r1_y2x2_r0_y2x2);
            Vector4f compare2 = IS::Or(compare0, compare1);
            if ( IS::CompareEQ_All( IS::And(compare2, c1100_Render_TreeCacheNode), c0000_Render_TreeCacheNode) )
                return true;
        }
    }
    return false;
}

}}
}   // namespace ns_Scaleform_Render_FixedSizeArrayRect2F_Intersects

// @f4 0x142361e60
namespace ns_Scaleform_Render_TreeCacheContainer_IsPatternChainValid {
bool Scaleform_Render_TreeCacheContainer_IsPatternChainValid(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x90) != 0x80000000u;
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_IsPatternChainValid

// @f4 0x142361e70
namespace ns_Scaleform_Render_BundleEntryRange_IsValid {
bool Scaleform_Render_BundleEntryRange_IsValid(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x10) != 0x80000000u;
}
}   // namespace ns_Scaleform_Render_BundleEntryRange_IsValid

// @f4 0x142361e80
namespace ns_Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_Link {
// The growable pointer array.  src: reasoned name
struct PointerArray {
    uint64_t* data;      // +0x00
    uint32_t field8;     // +0x08
    uint32_t count;      // +0x0c
};

extern "C" bool Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_grow(PointerArray* self, uint32_t count);

// Ensures room at the index, swaps the stored pointer and bumps the used count.
// src: reasoned name
void Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_Link(PointerArray* self, uint32_t index, uint64_t* out, uint64_t value)
{
    if (index >= self->count) {
        if (!Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_grow(self, index + 1))
            return;
    }

    uint64_t old = self->data[index];
    *out = old;
    self->data[index] = value;

    if (self->field8 < index + 1)
        self->field8 = index + 1;
}
}   // namespace ns_Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_Link

// @f4 0x142361ef0
namespace ns_Scaleform_Render_SortKey_MatchSingleItemOverlap {
struct Target
{
    uint8_t unknown000[0xc];
    uint32_t unknown00c;
};

struct Entry
{
    Target* unknown000;
    uint64_t unknown008;
};

bool Scaleform_Render_SortKey_MatchSingleItemOverlap(Entry* left, Entry* right)
{
    Target* target = left->unknown000;
    uint32_t flags = target->unknown00c;
    if (flags & 0x8000)
        return false;
    return left->unknown008 == right->unknown008 && target == right->unknown000 && (flags & 0x4000) != 0;
}
}   // namespace ns_Scaleform_Render_SortKey_MatchSingleItemOverlap

// @f4 0x142361f20
namespace ns_Scaleform_Render_BundleEntryRangeMatcher_MergeMatchingChains {
void Scaleform_Render_BundleEntryRangeMatcher_Match(void* first, void* second, const uint32_t* value);  // takes the value by address

// src: reasoned name (one instance of a template). Passes the value to 0x14081f940 by address.
void Scaleform_Render_BundleEntryRangeMatcher_MergeMatchingChains(void* first, void* second, uint32_t value)
{
    Scaleform_Render_BundleEntryRangeMatcher_Match(first, second, &value);
}
}   // namespace ns_Scaleform_Render_BundleEntryRangeMatcher_MergeMatchingChains

// @f4 0x142361f60
namespace ns_Scaleform_Render_FixedSizeArrayRect2F_PushBack {
namespace Scaleform {
namespace Render {

template <typename T>
struct RectData {
    T Left;
    T Top;
    T Right;
    T Bottom;
};

template <typename T>
struct Rect : RectData<T> {
};

struct Rect2F {
    float Left;
    float Top;
    float Right;
    float Bottom;
};

struct FixedSizeArrayRect2F {
    char pad0[0x410];
    size_t count;
    size_t capacity;
    Rect2F* data;
    bool HalfRect;

    void PushBack(Rect<float> const& r);
};

}
}

extern "C" bool Scaleform_Render_FixedSizeArray_Scaleform_Render_Rect2F_grow(Scaleform::Render::FixedSizeArrayRect2F* obj, size_t n);

// src: PC_PDB_2019 0x142361f60
void Scaleform::Render::FixedSizeArrayRect2F::PushBack(Scaleform::Render::Rect<float> const& r)
{
    if (HalfRect) {
        __m128* p = reinterpret_cast<__m128*>(data) + (count - 1) * 2;
        __m128 a = p[0];
        __m128 b = p[1];
        __m128 x = *reinterpret_cast<const __m128*>(&r);
        p[0] = _mm_shuffle_ps(a, x, 0x44);
        p[1] = _mm_shuffle_ps(b, x, 0xe4);
        HalfRect = false;
        return;
    }

    if (count == capacity) {
        Scaleform_Render_FixedSizeArray_Scaleform_Render_Rect2F_grow(this, count + count);
    }

    size_t idx = count;
    __m128* p = reinterpret_cast<__m128*>(data) + idx * 2;
    count = idx + 1;
    __m128 x = *reinterpret_cast<const __m128*>(&r);
    __m128 a = x;
    __m128 b = x;
    a = _mm_shuffle_ps(a, p[0], 0xe4);
    b = _mm_shuffle_ps(b, p[1], 0xee);
    p[0] = a;
    p[1] = b;
    HalfRect = true;
}
}   // namespace ns_Scaleform_Render_FixedSizeArrayRect2F_PushBack
