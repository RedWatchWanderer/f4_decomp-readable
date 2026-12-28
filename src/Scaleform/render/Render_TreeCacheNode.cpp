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
#include <math.h>
#include "shared/Matrix.h"
#include "shared/Matrix3x4.h"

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
namespace ns_Scaleform_Render_CacheEffectChain_GetEffectOfType_BlendModeEffect {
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

	ListEntry* Scaleform_Render_CacheEffectChain_GetEffectOfType_BlendModeEffect() const;
};

// Returns the first entry of type 1, or none.
ListEntry* EntryList::Scaleform_Render_CacheEffectChain_GetEffectOfType_BlendModeEffect() const
{
	ListEntry* entry = m_head;
	while (entry && entry->GetType() != 1)
		entry = entry->m_next;
	return entry;
}
}   // namespace ns_Scaleform_Render_CacheEffectChain_GetEffectOfType_BlendModeEffect

// @f4 0x14235ee60
namespace ns_Scaleform_Render_CacheEffectChain_GetEffectOfType_FilterEffect {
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

	ListEntry* Scaleform_Render_CacheEffectChain_GetEffectOfType_FilterEffect() const;
};

// Returns the first entry of type 3, or none.
ListEntry* EntryList::Scaleform_Render_CacheEffectChain_GetEffectOfType_FilterEffect() const
{
	ListEntry* entry = m_head;
	while (entry && entry->GetType() != 3)
		entry = entry->m_next;
	return entry;
}
}   // namespace ns_Scaleform_Render_CacheEffectChain_GetEffectOfType_FilterEffect

// @f4 0x14235ee90
namespace ns_Scaleform_Render_CacheEffectChain_GetEffectOfType_MaskEffect {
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
	ListNode* Scaleform_Render_CacheEffectChain_GetEffectOfType_MaskEffect() const;

	ListNode* head;  // 00
};

ListNode* NodeList::Scaleform_Render_CacheEffectChain_GetEffectOfType_MaskEffect() const
{
	ListNode* node = head;
	while (node && node->GetType() != 4)
		node = node->next;
	return node;
}
}   // namespace ns_Scaleform_Render_CacheEffectChain_GetEffectOfType_MaskEffect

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
namespace ns_Scaleform_Render_SortKey_ctor_Render_TreeCacheNode {
class DispatchInterface_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t Scaleform_Render_SortKey_ctor_Render_TreeCacheNode(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    reinterpret_cast<DispatchInterface_1a*>(value1)->Invoke(value3);
    return arg1;
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_Render_TreeCacheNode

// @f4 0x14235f1f0
namespace ns_Scaleform_Render_TransformArgs_ctor_Matrix3x4 {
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
}   // namespace ns_Scaleform_Render_TransformArgs_ctor_Matrix3x4

// @f4 0x14235f3c0
namespace ns_Scaleform_Render_TransformArgs_ctor_Rect {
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
struct LocalCxform
{
    __m128 M[2];
};

// src: RTTI
struct TransformArgs
{
    TransformArgs(const RectF& cullRect, const Matrix2F& mat, const Matrix3F& mat3D,
                  const LocalCxform& cx);

    RectF CullRect;            // 00
    Matrix3F Mat3D;            // 10
    const void* pViewProj;              // 40
    const void* pPerspective;           // 48
    Matrix4F ViewProj;         // 50
    bool ViewProjValid;                 // 90
    uint8_t unk91[0xf];                 // 91
    Matrix2F Mat;              // A0
    LocalCxform Cx;                 // C0
};

TransformArgs::TransformArgs(const RectF& cullRect, const Matrix2F& mat, const Matrix3F& mat3D,
                             const LocalCxform& cx)
    : CullRect(cullRect), Mat3D(mat3D), pViewProj(0), pPerspective(0), ViewProjValid(false), Mat(mat), Cx(cx)
{
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TransformArgs_ctor_Rect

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

void Scaleform_Render_Matrix3x4_float_Append_GFx_PlayerImpl(void*);

void Scaleform_Render_TransformArgs_AppendMatrix3D(Object* apArg1)
{
    Scaleform_Render_Matrix3x4_float_Append_GFx_PlayerImpl(&apArg1->m10);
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
namespace ns_Scaleform_Render_TreeCacheNode_CalcViewMatrix_Matrix2x4 {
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
}   // namespace ns_Scaleform_Render_TreeCacheNode_CalcViewMatrix_Matrix2x4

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
    extern __m128 c0000;
    extern __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_4294967295_0_0_v;
    extern __m128 c1100;
    extern __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_4294967295_4294967295_v;
    extern __m128 c0011;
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
            c0000 = Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_0_v;
        }
        if ((S2_Render_TreeCacheNode & 2) == 0)
        {
            S2_Render_TreeCacheNode |= 2;
            c1100 = Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_4294967295_0_0_v;
        }
        if ((S2_Render_TreeCacheNode & 4) == 0)
        {
            S2_Render_TreeCacheNode |= 4;
            c0011 = Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_4294967295_4294967295_v;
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

            if ( IS::CompareEQ_All( IS::And(compare2, c1100), c0000) ||
                 IS::CompareEQ_All( IS::And(compare2, c0011), c0000) )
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
            if ( IS::CompareEQ_All( IS::And(compare2, c1100), c0000) )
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

// @f4 0x142362020
namespace ns_Scaleform_Render_TreeCacheNode_RemoveFromParent {
struct Node
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(int arg);
    virtual void unk30(int arg);

    Node* prev;
    Node* next;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    Node* owner;
    uint64_t unk38;
    uint64_t unk40;
    uint16_t unk48;
    uint16_t flags;
};

void Scaleform_Render_TreeCacheNode_RemoveFromParent(Node* node)
{
    Node* prev = node->prev;
    if (prev != 0)
    {
        prev->next = node->next;
        node->next->prev = node->prev;
        node->prev = (Node*)-1;
        node->next = (Node*)-1;
    }
    else
    {
        Node* owner = node->owner;
        if (owner != 0)
        {
            owner->unk40 = 0;
            owner->flags &= 0xffef;
            node->flags &= 0xffdf;
        }
    }

    node->prev = 0;
    node->next = 0;
    node->owner = 0;
    node->unk48 = 0;

    if (node->flags & 0x40)
        node->unk28(0);
    if (node->flags & 0x80)
        node->unk30(0);

    node->unk18();
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_RemoveFromParent

// @f4 0x142362130
namespace ns_Scaleform_Render_TransformArgs_SetViewProj {
// src: PC_PDB_2019 0x142362130 (declaration types; members are read and written at byte offsets)

uint8_t* Scaleform_Render_StateBag_GetState(uint8_t*, int32_t);

void Scaleform_Render_TransformArgs_SetViewProj(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* r0;
    uint8_t* r1;
    if (((uint64_t)a2 != (uint64_t)0)) {
        *(uint64_t*)(self + 0x40) = *(uint64_t*)(a2 + 0x40);
        *(uint64_t*)(self + 0x48) = *(uint64_t*)(a2 + 0x48);
        *(uint8_t*)(self + 0x90) = (uint8_t)*(uint8_t*)(a2 + 0x90);
        *(uint32_t*)(self + 0x50) = *(uint32_t*)(a2 + 0x50);
        *(uint32_t*)(self + 0x54) = *(uint32_t*)(a2 + 0x54);
        *(uint32_t*)(self + 0x58) = *(uint32_t*)(a2 + 0x58);
        *(uint32_t*)(self + 0x5c) = *(uint32_t*)(a2 + 0x5c);
        *(uint32_t*)(self + 0x60) = *(uint32_t*)(a2 + 0x60);
        *(uint32_t*)(self + 0x64) = *(uint32_t*)(a2 + 0x64);
        *(uint32_t*)(self + 0x68) = *(uint32_t*)(a2 + 0x68);
        *(uint32_t*)(self + 0x6c) = *(uint32_t*)(a2 + 0x6c);
        *(uint32_t*)(self + 0x70) = *(uint32_t*)(a2 + 0x70);
        *(uint32_t*)(self + 0x74) = *(uint32_t*)(a2 + 0x74);
        *(uint32_t*)(self + 0x78) = *(uint32_t*)(a2 + 0x78);
        *(uint32_t*)(self + 0x7c) = *(uint32_t*)(a2 + 0x7c);
        *(uint32_t*)(self + 0x80) = *(uint32_t*)(a2 + 0x80);
        *(uint32_t*)(self + 0x84) = *(uint32_t*)(a2 + 0x84);
        *(uint32_t*)(self + 0x88) = *(uint32_t*)(a2 + 0x88);
        *(uint32_t*)(self + 0x8c) = *(uint32_t*)(a2 + 0x8c);
    }
    if (((uint64_t)a1 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xb) & (uint8_t)0x1) != (uint8_t)0x0)) {
            r0 = Scaleform_Render_StateBag_GetState((a1 + 0x40), (int32_t)(0 + 5));
            v0 = r0;
            v1 = r0;
        } else {
            v0 = (uint8_t*)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xb);
            v1 = 0;
        }
        if (((uint8_t)((uint8_t)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xc) & (uint8_t)0x1) != (uint8_t)0x0)) {
            r1 = Scaleform_Render_StateBag_GetState((a1 + 0x40), 6);
            v2 = r1;
            v3 = r1;
        } else {
            v2 = (uint8_t*)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xc);
            v3 = 0;
        }
        if (((uint64_t)v1 != (uint64_t)0)) {
            *(uint64_t*)(self + 0x40) = (uint64_t)v1;
            *(uint8_t*)(self + 0x90) = (uint8_t)0x1;
            v4 = v1;
        } else {
            v4 = 0;
        }
        if (((uint64_t)v3 != (uint64_t)0)) {
            *(uint64_t*)(self + 0x48) = (uint64_t)v3;
            *(uint8_t*)(self + 0x90) = (uint8_t)0x1;
            v5 = v3;
        } else {
            v5 = 0;
        }
        v6 = a1;
    } else {
        v6 = 0;
    }
}
}   // namespace ns_Scaleform_Render_TransformArgs_SetViewProj

// @f4 0x1423622b0
namespace ns_Scaleform_Render_SnapRectToPixels {
extern "C" float floorf(float x);
extern "C" float ceilf(float x);


struct Rect
{
    void Scaleform_Render_SnapRectToPixels(float amount);

    float minX;     // 0x00
    float minY;     // 0x04
    float maxX;     // 0x08
    float maxY;     // 0x0c
};

// Grows the rectangle outward by amount scaled by a constant, snapping to whole units.
void Rect::Scaleform_Render_SnapRectToPixels(float amount)
{
    float grow = amount * 20.0f;
    minX = floorf(minX - grow);
    minY = floorf(minY - grow);
    maxX = ceilf(grow + maxX);
    maxY = ceilf(grow + maxY);
}
}   // namespace ns_Scaleform_Render_SnapRectToPixels

// @f4 0x142362450
namespace ns_Scaleform_Render_TreeCacheContainer_UpdateBundlePattern {
namespace Scaleform {
namespace Render {

class CacheEffect;
class TreeCacheNode;

class BundleEntry;

class BundleEntryRange {
public:
    BundleEntryRange() : pFirst(0), pLast(0), Length(0) {}
    explicit BundleEntryRange(uint32_t length) : pFirst(0), pLast(0), Length(length) {}

    uint32_t GetLength() const { return Length & 0x7FFFFFFF; }

    BundleEntry* pFirst;
    BundleEntry* pLast;
    uint32_t Length;
};

class CacheEffectChain {
public:
    void UpdateBundleChain(BundleEntryRange* chain, BundleEntryRange* maskChain)
    {
        if (pEffect) {
            updateBundleChain(pEffect, chain, maskChain);
        }
    }

    CacheEffect* pEffect;

private:
    void updateBundleChain(CacheEffect* effect, BundleEntryRange* chain, BundleEntryRange* maskChain);
};

class TreeCacheRoot {
public:
    void AddToDepthUpdate(TreeCacheNode* node, uint32_t depthFlag);
};

class TreeCacheNode {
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
    virtual void GetPatternChain(BundleEntryRange* range, uint32_t context);
    virtual bool IsPatternChainNode();

    void AddParentToDepthUpdate()
    {
        if (pRoot && pParent) {
            pRoot->AddToDepthUpdate(pParent, 0x1000000);
        }
    }

    char pad08[0x18 - 0x08];
    TreeCacheRoot* pRoot;
    char pad20[0x30 - 0x20];
    TreeCacheNode* pParent;
    CacheEffectChain Effects;
    TreeCacheNode* pMask;
    char pad48[0x4A - 0x48];
    uint16_t Flags;
    uint32_t UpdateFlags;
    char pad50[0x70 - 0x50];
};

class TreeCacheContainer : public TreeCacheNode {
public:
    virtual void UpdateBundlePattern(uint32_t flags);
    void BuildChildPattern(BundleEntryRange* pattern, uint32_t flags);

    char Children[0x10];
    BundleEntryRange CachedChildPattern;
};

// src: PC_PDB_2019 0x142362450
void TreeCacheContainer::UpdateBundlePattern(uint32_t flags)
{
    if (!IsPatternChainNode()) {
        return;
    }

    BundleEntryRange pattern(0x80000000);
    BuildChildPattern(&pattern, flags);
    BundleEntryRange current;
    {
        uint64_t* src = reinterpret_cast<uint64_t*>(&pattern);
        uint64_t* dst = reinterpret_cast<uint64_t*>(&current);
        dst[2] = src[2];
        dst[1] = src[1];
        dst[0] = src[0];
    }

    if (Effects.pEffect && current.pFirst) {
        BundleEntryRange chain = current;
        if (pMask) {
            BundleEntryRange maskChain;
            pMask->GetPatternChain(&maskChain, 0);
            Effects.UpdateBundleChain(&chain, &maskChain);
        } else {
            Effects.UpdateBundleChain(&chain, 0);
        }
    }

    if ((Flags & 3) == 1 || (Flags & 0x40)) {
        if (CachedChildPattern.GetLength() > 8 && pattern.GetLength() > 8 &&
            CachedChildPattern.pFirst == current.pFirst && CachedChildPattern.pLast == current.pLast) {
            if (CachedChildPattern.GetLength() != pattern.GetLength()) {
                if (pParent && pParent->IsPatternChainNode() && !(pParent->UpdateFlags & 0x3000000)) {
                    AddParentToDepthUpdate();
                }
            }
        } else {
            AddParentToDepthUpdate();
        }
    }

    CachedChildPattern = current;
}

}
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_UpdateBundlePattern

// @f4 0x1423625f0
namespace ns_Scaleform_Render_TreeCacheMeshBase_UpdateBundlePattern {
struct Selection
{
    uint64_t first;
    uint64_t second;
    uint32_t count;

    Selection() throw() : first(0), second(0), count(0) {}
};

struct Options
{
    void* source;       // 0x00
    void* target;       // 0x08
    uint32_t mode;      // 0x10

    explicit Options(void* p) throw() { mode = 1; target = p; source = p; }
};

class Handler;

class Target
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void Collect(Selection* out, int flags);   // 0x50
};

struct Owner
{
    char pad00[0x38];
    Handler* handler;     // 0x38
    Target* target;       // 0x40
    char pad48[0x28];
    char optionsSource[8];          // 0x70

    void Scaleform_Render_TreeCacheMeshBase_UpdateBundlePattern();
};

void Scaleform_Render_CacheEffectChain_updateBundleChain(Handler** self, Handler* handler, Options* options, Selection* selection) throw();

void Owner::Scaleform_Render_TreeCacheMeshBase_UpdateBundlePattern()
{
    if (target && handler)
    {
        Options options(optionsSource);
        Selection selection;
        target->Collect(&selection, 0);
        if (handler)
            Scaleform_Render_CacheEffectChain_updateBundleChain(&handler, handler, &options, &selection);
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheMeshBase_UpdateBundlePattern

// @f4 0x142362670
namespace ns_Scaleform_Render_TreeCacheNode_UpdateBundlePattern {
// Does nothing (an empty override or callback).
void Scaleform_Render_TreeCacheNode_UpdateBundlePattern()
{
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_UpdateBundlePattern

// @f4 0x142362680
namespace ns_Scaleform_Render_TreeCacheContainer_UpdateChildSubtree {
namespace Scaleform {
namespace Render {
class TreeCacheContainer;
class TreeCacheNode;
class TreeNodeArray;
namespace TreeNode {
class NodeData;
}
}
}
namespace Scaleform {
namespace Render {
class TreeCacheContainer {
public:
    virtual void UpdateChildSubtree(Scaleform::Render::TreeNode::NodeData const * pdata, unsigned short depth);
};
class TreeCacheNode {
public:
    virtual void UpdateChildSubtree(Scaleform::Render::TreeNode::NodeData const *, unsigned short);
};
class TreeNodeArray {
public:
    unsigned __int64 GetSize() const;
};
}
}

// src: PC_PDB_2019 0x142362680
void Scaleform::Render::TreeCacheContainer::UpdateChildSubtree(Scaleform::Render::TreeNode::NodeData const * pdata, unsigned short depth)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pdata;
    uint64_t v1;
    uint64_t _Var2;
    uint8_t *v3;
    uint64_t v4;
    int64_t *v5;
    uint8_t *this_00;
    uint64_t v6;

    ((Scaleform::Render::TreeCacheNode *)((uint8_t *)self))->Scaleform::Render::TreeCacheNode::UpdateChildSubtree((Scaleform::Render::TreeNode::NodeData const *)(a1), depth);
    this_00 = (uint8_t *)(a1 + 0x90);
    v4 = *(uint64_t *)(*(int64_t *)(self + 0x78) + 8);
    v6 = 0;
    _Var2 = ((Scaleform::Render::TreeNodeArray *)(this_00))->GetSize();
    if (_Var2 != 0) {
        do {
            v3 = this_00;
            v1 = *(uint64_t *)((((uint8_t)*this_00 & 1) != 0 ? (uint8_t *)((*(uint64_t *)this_00 & 0xfffffffffffffffe) + 0x10) : v3) + v6 * 8);
            v5 = (int64_t *)(*(uint64_t *)(*(int64_t *)((v1 & 0xfffffffffffff000) + 0x28) + 0x28 + ((int64_t)((v1 - (v1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8) & 0xfffffffffffffffe);
            v4 = (*(uint64_t (**)(int64_t *, uint8_t *, uint64_t, uint64_t, uint16_t))(*v5 + 0x30))(v5,self,v4,v1,depth);
            v6 = v6 + 1;
            _Var2 = ((Scaleform::Render::TreeNodeArray *)(this_00))->GetSize();
        } while (v6 < _Var2);
    }
    return;
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_UpdateChildSubtree

// @f4 0x142362760
namespace ns_Scaleform_Render_TreeCacheNode_UpdateChildSubtree {
namespace Scaleform { namespace Render {

class State;
enum StateType { State_None };

class StateBag
{
public:
    const State* GetState(StateType type) const;
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        uint8_t pad00[0x0a];
        uint16_t Flags;          // 0x0a
        uint8_t pad0c[0x34];
        StateBag States;         // 0x40
    };
};

class TreeCacheNode
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short depth);
    void updateMaskCache(const TreeNode::NodeData* data, unsigned short depth, bool);

    uint8_t pad08[0x28];
    TreeCacheNode* pParent;      // 0x30
    uint8_t pad38[0x10];
    uint16_t Depth;              // 0x48
    uint16_t Flags;              // 0x4a
};

// src: PC_PDB_2019 0x142362760
void TreeCacheNode::UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short depth)
{
    unsigned old = Flags;
    unsigned flags = old ^ (((old << 1) ^ old) & 0x40);
    if (data->States.GetState((StateType)2))
        flags |= 0x80;
    if (pParent)
        flags |= pParent->Flags & 0xc0;
    if ((bool)((data->Flags >> 9) & 1))
        flags |= 0x200;
    Flags = (uint16_t)flags;
    updateMaskCache(data, depth, true);
}

}}
}   // namespace ns_Scaleform_Render_TreeCacheNode_UpdateChildSubtree

// @f4 0x142362800
namespace ns_Scaleform_Render_TreeCacheNode_UpdateInsertIntoParent {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::UpdateInsertIntoParent
// src: PC_PDB_2019 0x142362800

namespace Scaleform {

typedef unsigned short UInt16;

template<class T> class ListNode
{
public:
    T* pPrev;
    T* pNext;

    void InsertNodeAfter(T* p)
    {
        p->pPrev          = pNext->pPrev;
        p->pNext          = pNext;
        pNext->pPrev      = p;
        pNext             = p;
    }
};

namespace Render {

enum StateType { State_Scale9 = 2 };

enum NodeFlags
{
    NF_MaskNode         = 0x0020,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_EdgeAA_Mask      = 0x000C
};

enum TreeUpdateFlags
{
    Update_InList           = 0x80000000,
    Update_Pattern          = 0x01000000
};

enum EdgeAAMode { EdgeAA_Inherit = 0 };

class State { };
class Scale9State : public State
{
public:
    static StateType GetType_Static() { return State_Scale9; }
};

class StateBag
{
public:
    const State* Scaleform_Render_StateBag_GetState(StateType type) const;
    template<class S>
    const S*     GetState() const
    {
        return static_cast<const S*>(Scaleform_Render_StateBag_GetState(S::GetType_Static()));
    }
    void* pData;
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        char      pad0[0xa];
        UInt16    Flags;
        char      pad1[0x40 - 0xc];
        StateBag  States;

        bool IsMaskNode() const { return (Flags & NF_MaskNode) != 0; }
        template<class S>
        const S* GetState() const { return States.GetState<S>(); }
    };
};

class TreeCacheNode;

class TreeCacheRoot
{
public:
    char           pad[0xb8];
    TreeCacheNode* pUpdateList;

    void AddToUpdate(TreeCacheNode* pnode, unsigned flags);
};

class CacheEffectChain { public: void* p; };

class TreeCacheNode : public ListNode<TreeCacheNode>
{
public:
    TreeCacheRoot*          pRoot;
    void*                   pNode;
    void*                   pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    unsigned                UpdateFlags;
    TreeCacheNode*          pNextUpdate;

    unsigned    GetFlags() const { return Flags; }
    void        SetFlags(unsigned flags) { Flags = (UInt16) flags; }

    TreeCacheNode* GetMask() const { return pMask; }
    void        SetMask(TreeCacheNode* pmask)
    {
        pMask = pmask;
        SetFlags(GetFlags()|0x10);
    }
    void           SetParent(TreeCacheNode* p)  { pParent = p; }
    TreeCacheNode* GetParent() const            { return pParent; }

    virtual ~TreeCacheNode();
    virtual void    HandleChanges(unsigned changeBits) = 0;
    virtual void    UpdateChildSubtree(const TreeNode::NodeData*, UInt16 depth);
    virtual void    HandleRemoveNode();
    virtual void    UpdateTransform();
    virtual void    propagateMaskFlag(unsigned partOfMask);
    virtual void    propagateScale9Flag(unsigned partOfScale9);
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
    virtual void    propagate3DFlag(unsigned parent3D);
    virtual void    UpdateBundlePattern(unsigned flags);
    virtual bool    GetPatternChain();
    virtual bool    IsPatternChainValid() const;

    void Scaleform_Render_TreeCacheNode_RemoveFromParent();
    void UpdateInsertIntoParent(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                const TreeNode::NodeData* nodeData, UInt16 depth);
};

inline void TreeCacheRoot::AddToUpdate(TreeCacheNode* pnode, unsigned flags)
{
    if (!(pnode->UpdateFlags & Update_InList))
    {
        pnode->pNextUpdate = pUpdateList;
        pUpdateList = pnode;
        flags |= Update_InList;
    }
    pnode->UpdateFlags |= flags;
}

void TreeCacheNode::UpdateInsertIntoParent(TreeCacheNode* pparent,
                                           TreeCacheNode* pinsert,
                                           const TreeNode::NodeData* nodeData,
                                           UInt16 depth)
{
    TreeCacheNode* oldParent = GetParent();
    if ((oldParent != pparent) ||
        (pinsert && pparent->GetMask() == this) ||
        (!pinsert && pparent->GetMask() != this))
    {
        if (oldParent)
        {
            Scaleform_Render_TreeCacheNode_RemoveFromParent();
            if (oldParent->pRoot && oldParent->IsPatternChainValid())
                oldParent->pRoot->AddToUpdate(oldParent, Update_Pattern);
        }

        if (pinsert)
            pinsert->InsertNodeAfter(this);
        if (nodeData)
        {
            if (nodeData->IsMaskNode())
            {
                if (pparent->GetMask() && (pparent->GetMask() != this))
                    pparent->GetMask()->Scaleform_Render_TreeCacheNode_RemoveFromParent();
                pparent->SetMask(this);
                SetFlags(GetFlags()|NF_MaskNode);
                propagateMaskFlag(NF_PartOfMask);
            }

            unsigned s9flag = pparent->GetFlags() & NF_PartOfScale9;
            if (nodeData->GetState<Scale9State>())
                s9flag |= NF_PartOfScale9;
            propagateScale9Flag(s9flag);

            propagateEdgeAA((EdgeAAMode)(pparent->GetFlags() & NF_EdgeAA_Mask));
        }
        SetParent(pparent);
    }

    Depth = depth;
    pRoot = pparent->pRoot;

    UpdateChildSubtree(nodeData, depth + 1);
}

}}
}   // namespace ns_Scaleform_Render_TreeCacheNode_UpdateInsertIntoParent

// @f4 0x1423638c0
namespace ns_Scaleform_Render_VerifyPattern {
extern unsigned char str_Null_pRoot_in_p_p_node[];
extern unsigned char str_Null_pRoot_in_p_p_node_at_chain_loop_d[];
extern unsigned char str_Frame_d_Null_NextPattern_after_p_count_d[];
extern unsigned char str_SourceNode_p_parent_p[];
extern unsigned char str_p_Depth_d[];
extern int BundlePatternFrameId;
__int64 printf_2(__int64, __int64, __int64);
__int64 printf_2(__int64, __int64, __int64, int);
__int64 printf_2(__int64, __int64, int);
__int64 printf_2(__int64, int, __int64, int);

void Scaleform_Render_VerifyPattern(__int64 obj)
{
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value2;
    __int64 ptr6;
    __int64 ptr = *(__int64*)obj;
    __int64 value = *(__int64*)((char*)obj + 8);
    unsigned int index = 0;
    if (ptr != 0) {
        do {
            ptr2 = *(__int64*)((char*)ptr + 0x38);
            ptr3 = ptr;
            if (*(__int64*)((char*)ptr2 + 0x18) == 0) {
                ptr4 = printf_2((__int64)str_Null_pRoot_in_p_p_node, ptr, ptr2);
            }
            ptr5 = ptr + 8;
            value2 = 0;
            if (*(__int64*)ptr5 != value2) {
                do {
                    ptr4 = *(__int64*)((char*)ptr3 + 0x38);
                    if (*(__int64*)((char*)ptr4 + 0x18) == 0) {
                        ptr4 = printf_2((__int64)str_Null_pRoot_in_p_p_node_at_chain_loop_d, ptr, *(__int64*)((char*)ptr + 0x38), (int)(unsigned int)value2);
                    }
                    ptr3 = *(__int64*)ptr5;
                    value2 = (unsigned int)value2 + 1;
                    ptr5 = ptr3 + 8;
                } while (*(__int64*)((char*)ptr3 + 8) != 0);
            }
            if (ptr != *(__int64*)((char*)obj + 8)) {
                if (*(__int64*)ptr == 0) {
                    printf_2((__int64)str_Frame_d_Null_NextPattern_after_p_count_d, (int)(unsigned int)BundlePatternFrameId, ptr, (int)index);
                    ptr6 = *(__int64*)((char*)ptr2 + 0x30);
                    ptr4 = printf_2((__int64)str_SourceNode_p_parent_p, ptr2, ptr6);
                    if (ptr6 != 0) {
                        do {
                            ptr4 = printf_2((__int64)str_p_Depth_d, ptr6, (int)(unsigned int)*(unsigned short*)((char*)ptr6 + 0x48));
                            ptr6 = *(__int64*)((char*)ptr6 + 0x30);
                        } while (ptr6 != 0);
                    }
                }
            }
            if (ptr == value) {
                value = 0;
                ptr = 0;
            } else {
                ptr = *(__int64*)ptr;
            }
            ++index;
        } while (ptr != 0);
    }
}
}   // namespace ns_Scaleform_Render_VerifyPattern

// @f4 0x142364920
namespace ns_Scaleform_Render_TreeCacheContainer_forceUpdateImages {
struct NodeBase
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
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
};

struct Node : NodeBase
{
    uint8_t unknown008[8];
    Node* next;
};

struct Object
{
    uint8_t unknown000[0x68];
    Node* unknown068;
    Node* unknown070;
    Node* first;
};

void Scaleform_Render_TreeCacheContainer_forceUpdateImages(Object* object)
{
    Node* current = object->first;
    Node** endSlot = &object->unknown070;
    while (current != (Node*)(endSlot ? endSlot - 1 : nullptr))
    {
        current->unknown060();
        current = current->next;
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_forceUpdateImages

// @f4 0x142364960
namespace ns_Scaleform_Render_TreeCacheNode_forceUpdateImages {
// Does nothing (an empty override or callback).
void Scaleform_Render_TreeCacheNode_forceUpdateImages()
{
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_forceUpdateImages

// @f4 0x142364970
namespace ns_Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_grow {
class Allocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Allocate(uint64_t size, uint32_t alignment);
};

class Freer
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};

void* memcpy_2(void* dest, const void* src, size_t size);

extern Freer* Scaleform_Memory_pGlobalHeap;

struct SmallArray
{
    uint64_t* data;             // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0c
    Allocator* allocator; // 0x10
    uint64_t fill;              // 0x18
    uint64_t inlineData[4];     // 0x20

    bool Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_grow(uint32_t newCapacity);
};

bool SmallArray::Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_grow(uint32_t newCapacity)
{
    uint32_t rounded = (newCapacity + 31) & 0xffffffe0;
    uint64_t* block = (uint64_t*)allocator->Allocate((uint64_t)rounded * 8, 0);
    if (!block)
        return false;
    memcpy_2(block, data, (uint64_t)size * 8);
    uint32_t extra = rounded - size;
    for (uint32_t i = 0; i < extra; ++i)
        block[size + i] = fill;
    if (data != inlineData)
        Scaleform_Memory_pGlobalHeap->Free(data);
    data = block;
    capacity = newCapacity;
    return true;
}
}   // namespace ns_Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_grow

// @f4 0x142364a20
namespace ns_Scaleform_Render_FixedSizeArray_Scaleform_Render_Rect2F_grow {
void* memcpy_2(void* dst, const void* src, uint64_t n);

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void* Alloc(uint64_t size, uint64_t align, uint64_t info);
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Render
{
struct Rect2F
{
    float x1, y1, x2, y2;
    float z[4];
};

template <class T>
class FixedSizeArray
{
protected:
    bool grow(uint64_t reserve);

    unsigned char DataReserve[1040];    // 0x000
    uint64_t Size;                      // 0x410
    uint64_t Reserve;                   // 0x418
    T* pData;                           // 0x420
};

// src: PC_PDB_2019 0x142364a20
template <class T>
bool FixedSizeArray<T>::grow(uint64_t reserve)
{
    reserve = (reserve + 31) & ~(uint64_t)31;
    T* pnew = (T*)Scaleform_Memory_pGlobalHeap->Alloc(reserve * sizeof(T), 16, 0);
    if (pnew)
    {
        memcpy_2(pnew, pData, Size * sizeof(T));
        if (pData != (T*)(((uintptr_t)DataReserve + 15) & ~(uintptr_t)15))
            Scaleform_Memory_pGlobalHeap->Free(pData);
        pData = pnew;
        Reserve = reserve;
        return true;
    }
    return false;
}

template bool FixedSizeArray<Rect2F>::grow(uint64_t);
}
}
}   // namespace ns_Scaleform_Render_FixedSizeArray_Scaleform_Render_Rect2F_grow

// @f4 0x142364ad0
namespace ns_Scaleform_Render_TreeCacheContainer_propagate3DFlag {
struct Listener;

struct Link
{
    void* prev;
    Listener* next;
};

struct Listener
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Notify(uint32_t flags);

    Link link;

    static Listener* FromLink(Link* l)
    {
        return l ? (Listener*)((char*)l - 8) : 0;
    }
};

struct Owner
{
    char pad[0x4a];
    uint16_t flags;
    char pad2[0x70 - 0x4c];
    Link head;

    void Scaleform_Render_TreeCacheContainer_propagate3DFlag(uint32_t mask);
};

void Owner::Scaleform_Render_TreeCacheContainer_propagate3DFlag(uint32_t mask)
{
    uint32_t bit = flags & 0x200;
    if (mask == 0x200 && bit)
        return;
    mask |= bit;
    for (Listener* n = head.next; n != Listener::FromLink(&head); n = n->link.next)
        n->Notify(mask);
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_propagate3DFlag

// @f4 0x142364b40
namespace ns_Scaleform_Render_TreeCacheNode_propagate3DFlag {
// Does nothing (an empty override or callback).
void Scaleform_Render_TreeCacheNode_propagate3DFlag()
{
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_propagate3DFlag

// @f4 0x142364b50
namespace ns_Scaleform_Render_TreeCacheContainer_propagateEdgeAA {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142364b50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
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
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
enum TreeChangeConstants
{
    Change_Context_NewNode  = 0x80000000,
    Change_Context_Mask     = Change_Context_NewNode,
    Change_Matrix           = 0x00000001,
    Change_CxForm           = 0x00000002,
    Change_Visible          = 0x00000004,
    Change_AproxBounds      = 0x00000008,
    Change_MorphRatio       = 0x00000010,
    Change_EdgeAAMode       = 0x00000020,
    Change_IsMask           = 0x00000080,
    Change_ChildInsert      = 0x00000100,
    Change_ChildRemove      = 0x00000200,
    Change_Shape            = 0x00000400,
    Change_TextLayout       = Change_Shape,
    Change_Viewport         = 0x00001000,
    Change_3D               = 0x00002000,
    Change_Node_Mask        = 0x0000FFFF,
    Change_State_Scale9             = 0x00010000,
    Change_State_BlendMode          = 0x00020000,
    Change_State_MaskNode           = 0x00040000,
    Change_State_ViewMatrix3D       = 0x00080000,
    Change_State_ProjectionMatrix3D = 0x00100000,
    Change_State_Filter             = 0x00200000,
    Change_State_UserData           = 0x00400000,
    Change_State_Mask               = 0x00FF0000,
    Change_State_Effect_Mask= Change_State_BlendMode | Change_State_MaskNode | Change_State_Filter |
                              Change_State_ViewMatrix3D | Change_State_ProjectionMatrix3D | Change_State_UserData,
    Change_HandleChanges_Mask = Change_ChildInsert | Change_ChildRemove | Change_EdgeAAMode |
                                Change_Shape | Change_TextLayout | Change_MorphRatio | Change_3D | Change_Viewport,
    Update_Pattern          = 0x01000000,
    Update_PatternBounds    = 0x02000000,
    Update_Pattern_Mask     = 0x03000000,
    Update_InList           = 0x80000000
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetDisplayDataBase() const;
};
class EntryData
{
public:
    virtual ~EntryData();
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetDisplayData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
    EntryData*      GetCleanData(unsigned index)        { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetDisplayData() const
{
    return pPage->pDisplaySnapshotPage->GetCleanData(Index);
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class ViewMatrix3DState : public State
{
};
class ProjectionMatrix3DState : public State
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        unsigned GetFlags() const   { return Flags; }
        EdgeAAMode GetEdgeAAMode() const          { return (EdgeAAMode)(GetFlags() & NF_EdgeAA_Mask); }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
}}
namespace Scaleform { namespace Render {
class TreeCacheRoot;
}}
namespace Scaleform { namespace Render {
class CacheEffectChain
{
};
}}
namespace Scaleform { namespace Render {
enum TransformFlags
{
    TF_None             = 0,
    TF_Matrix           = Change_Matrix,
    TF_Cxform           = Change_CxForm,
    TF_NeedCull         = 0x00000010,
    TF_CullCxform       = 0x00000020,
    TF_Has2D            = 0x00000040,
    TF_Has3D            = 0x00000080,
    TF_ParentCacheable  = 0x00000100,
    TF_ForceRecache     = 0x00000200,
    TF_ParentLayerBlend = 0x00000400,
    TF_Matrix_Cxform   = TF_Matrix | TF_Cxform,
    TF_Matrix_NeedCull = TF_Matrix | TF_NeedCull,
    TF_Cxform_NeedCull = TF_Cxform | TF_NeedCull,
    TF_Matrix_Cxform_NeedCull = TF_Matrix_Cxform | TF_NeedCull,
    TF_NeedCull_CullCxform = TF_NeedCull | TF_CullCxform,
    TF_Matrix_Cxform_CullCxform   = TF_Matrix | TF_Cxform | TF_CullCxform,
    TF_Matrix_NeedCull_CullCxform = TF_Matrix | TF_NeedCull | TF_CullCxform,
    TF_Cxform_NeedCull_CullCxform = TF_Cxform | TF_NeedCull | TF_CullCxform,
    TF_Matrix_Cxform_NeedCull_CullCxform = TF_Matrix_Cxform | TF_NeedCull | TF_CullCxform
};
struct TransformArgs
{
};
#ifdef __clang__
// Put the vptr before the list links without inheriting the bounds'
// 16-byte alignment for the vptr itself.
struct CacheNodeVptr { virtual ~CacheNodeVptr(); };
class TreeCacheNode : public CacheNodeVptr, public ListNode<TreeCacheNode>,
#else
class TreeCacheNode : public ListNode<TreeCacheNode>,
#endif
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
public:
    TreeCacheRoot*          pRoot;
    TreeNode*               pNode;
    Renderer2DImpl*         pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    TreeCacheNode*          pNextUpdate;
    RectF                   SortParentBounds;
public:
    virtual ~TreeCacheNode();
    unsigned    GetFlags() const { return Flags; }
    inline void  ApplyFlags(unsigned clearMask, unsigned setMask)
    {
        Flags = (UInt16) ((Flags & ~clearMask) | setMask);
    }
    static EdgeAAMode CalcEdgeAAMode(const TreeNode::NodeData* node, EdgeAAMode parentMode = EdgeAA_On)
    {
        if (parentMode == EdgeAA_Disable)
            return EdgeAA_Disable;
        EdgeAAMode nodeMode = node->GetEdgeAAMode();
        return (nodeMode == EdgeAA_Inherit) ? parentMode : nodeMode;
    }
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    virtual void    HandleChanges(unsigned changeBits) = 0;
    virtual void    UpdateChildSubtree(const TreeNode::NodeData*, UInt16 depth);
    virtual void    HandleRemoveNode();
    virtual void    UpdateTransform(const TreeNode::NodeData* pdata,
                                    const TransformArgs& t, TransformFlags flags) = 0;
    virtual void    propagateMaskFlag(unsigned partOfMask);
    virtual void    propagateScale9Flag(unsigned partOfScale9);
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
};
class TreeCacheContainer : public TreeCacheNode
{
public:
    List<TreeCacheNode> Children;
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
};
#ifdef __clang__
static_assert(offsetof(TreeCacheNode, pNode) == 0x20, "node offset");
static_assert(offsetof(TreeCacheContainer, Children) == 0x70, "child list offset");
#endif
template<class C>
class FixedSizeArray
{
};
struct Rect2F
{
};
}}
namespace Scaleform { namespace Render {
void TreeCacheContainer::propagateEdgeAA(EdgeAAMode parentEdgeAA)
{
    EdgeAAMode edgeAA = TreeCacheNode::CalcEdgeAAMode(GetNodeData(), parentEdgeAA);
    if ((GetFlags() & NF_EdgeAA_Mask) == (unsigned)edgeAA)
        return;
    ApplyFlags(NF_EdgeAA_Mask, edgeAA);
    TreeCacheNode* child = Children.GetFirst();
    while(!Children.IsNull(child))
    {
        child->propagateEdgeAA(edgeAA);
        child = child->pNext;
    }
}
}}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_propagateEdgeAA

// @f4 0x142364c20
namespace ns_Scaleform_Render_TreeCacheNode_propagateEdgeAA {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142364c20
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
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
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetDisplayDataBase() const;
};
class EntryData
{
public:
    virtual ~EntryData();
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetDisplayData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
    EntryData*      GetCleanData(unsigned index)        { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetDisplayData() const
{
    return pPage->pDisplaySnapshotPage->GetCleanData(Index);
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        unsigned GetFlags() const   { return Flags; }
        EdgeAAMode GetEdgeAAMode() const          { return (EdgeAAMode)(GetFlags() & NF_EdgeAA_Mask); }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
}}
namespace Scaleform { namespace Render {
class TreeCacheRoot;
}}
namespace Scaleform { namespace Render {
class CacheEffectChain
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>,
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
public:
    TreeCacheRoot*          pRoot;
    TreeNode*               pNode;
    Renderer2DImpl*         pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    inline void  ApplyFlags(unsigned clearMask, unsigned setMask)
    {
        Flags = (UInt16) ((Flags & ~clearMask) | setMask);
    }
    static EdgeAAMode CalcEdgeAAMode(const TreeNode::NodeData* node, EdgeAAMode parentMode = EdgeAA_On)
    {
        if (parentMode == EdgeAA_Disable)
            return EdgeAA_Disable;
        EdgeAAMode nodeMode = node->GetEdgeAAMode();
        return (nodeMode == EdgeAA_Inherit) ? parentMode : nodeMode;
    }
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
};
}}
namespace Scaleform { namespace Render {
void TreeCacheNode::propagateEdgeAA(EdgeAAMode parentEdgeAA)
{
    EdgeAAMode edgeAA = TreeCacheNode::CalcEdgeAAMode(GetNodeData(), parentEdgeAA);
    ApplyFlags(NF_EdgeAA_Mask, edgeAA);
}
}}
}   // namespace ns_Scaleform_Render_TreeCacheNode_propagateEdgeAA

// @f4 0x142364ca0
namespace ns_Scaleform_Render_TreeCacheContainer_propagateMaskFlag {
namespace Scaleform {
namespace Render {

class TreeCacheNode;

struct ListLink {
    void* reserved;
    TreeCacheNode* next;
};

struct ShiftBits { unsigned char bits : 8; };

class TreeCacheNodeBase {
public:
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void propagateMaskFlag(unsigned int partOfMask) {}
};

class TreeCacheNode : public TreeCacheNodeBase, public ListLink {
public:
    unsigned char pad[0x32];
    unsigned short Mask;               // +0x4a
    unsigned char pad2[4];
};

// Singly-linked list whose end iterator is the sentinel base downcast to a node.
struct ChildList {
    ListLink head;

    TreeCacheNode* begin() const { return static_cast<TreeCacheNode*>(head.next); }
    TreeCacheNode* end() const { return static_cast<TreeCacheNode*>(const_cast<ListLink*>(&head)); }
};

class TreeCacheContainer : public TreeCacheNode {
public:
    unsigned char pad3[0x20];
    ChildList Children;
    unsigned char pad4[0x10];

    void propagateMaskFlag(unsigned int partOfMask); // src: PC_PDB_2019 0x142364ca0
};

void TreeCacheContainer::propagateMaskFlag(unsigned int partOfMask) // src: PC_PDB_2019 0x142364ca0
{
    TreeCacheNode* node = Children.begin();
    Mask = static_cast<unsigned short>((Mask & ~0x40) | partOfMask);
    unsigned int savedMask = partOfMask;

    while (node != Children.end())
    {
        unsigned int low = *reinterpret_cast<unsigned char*>(&node->Mask);
        ShiftBits w;
        w.bits = low >> 5;
        if (!(w.bits & 1))
            node->propagateMaskFlag(savedMask);
        node = static_cast<TreeCacheNode*>(node->next);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheContainer_propagateMaskFlag

// @f4 0x142364d10
namespace ns_Scaleform_Render_TreeCacheNode_propagateMaskFlag {
// The object holding the flags word at +0x4a.  src: reasoned name
struct FlagsObject {
    char pad00[0x4a];
    uint16_t flags;   // +0x4a
};

// Replaces the low flag bits while keeping the rest.
void Scaleform_Render_TreeCacheNode_propagateMaskFlag(FlagsObject* self, uint16_t value)
{
    self->flags = (self->flags & 0xffbf) | value;
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_propagateMaskFlag

// @f4 0x142364d20
namespace ns_Scaleform_Render_TreeCacheContainer_propagateScale9Flag {
namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;

// src: PC_PDB_2019 (class name).  An intrusive list node: previous and next.
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

// src: PC_PDB_2019 (class name).  The list keeps a sentinel root; an element is "null" when it is the root.
template <class T, class B = T>
class List {
public:
    T* GetFirst() const { return Root.pNext; }
    bool IsNull(const T* p) const { return p == toElement(&Root); }
    static T* GetNext(const T* p) { return p->pNext; }

private:
    static T* toElement(const ListNode<B>* p) { return static_cast<T*>(static_cast<B*>(const_cast<ListNode<B>*>(p))); }
    ListNode<B> Root;
};

namespace Render {

    enum StateType {
        State_Scale9 = 2
    };

    class State;

    // src: PC_PDB_2019 (class name; GetState is bound in the shared symbol map)
    class StateBag {
    public:
        const State* GetState(StateType type) const;
    };

    // A node's render data.  Reasoned layout: its state bag.
    struct NodeData {
        char Unknown00[0x40];
        StateBag States;   // +0x40
    };

    // The table a page of entries reads its data from: one tagged pointer per entry.  Reasoned layout.
    struct EntryTable {
        char Unknown00[0x28];
        UPInt Data[1];   // +0x28
    };

    struct Entry;

    // Entries live in 4 KB pages; the page header names its table.  Reasoned layout.
    struct EntryPage {
        enum { PageSize = 0x1000 };

        char Unknown00[0x28];
        EntryTable* pTable;   // +0x28
        char Unknown30[0x08];
    };

    // src: PC_PDB_2019 (class name).  A 0x38-byte tree entry.
    struct Entry {
        char Unknown00[0x38];

        EntryPage* GetPage() const { return reinterpret_cast<EntryPage*>(reinterpret_cast<UPInt>(this) & ~(UPInt)(EntryPage::PageSize - 1)); }
        unsigned GetIndex() const
        {
            const Entry* pFirst = reinterpret_cast<const Entry*>(GetPage() + 1);
            return (unsigned)(this - pFirst);
        }
        const NodeData* GetReadOnlyData() const
        {
            return reinterpret_cast<const NodeData*>(GetPage()->pTable->Data[GetIndex()] & ~(UPInt)1);
        }
    };

    // src: PC_PDB_2019 (class and member names).  Reasoned layout.
    class TreeCacheNode : public ListNode<TreeCacheNode> {
    public:
        enum {
            NF_PartOfScale9 = 0x80
        };

        virtual void VirtualFunction00();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void propagateScale9Flag(unsigned partOfScale9);

        char Unknown18[0x08];
        const Entry* pNode;   // +0x20
        char Unknown28[0x22];
        UInt16 Flags;         // +0x4a
    };

    // src: PC_PDB_2019 (class name and member names)
    class TreeCacheContainer : public TreeCacheNode {
    public:
        virtual void propagateScale9Flag(unsigned partOfScale9);

        char Unknown50[0x20];
        List<TreeCacheNode> Children;   // +0x70
    };

    // src: PC_PDB_2019 0x142364d20
    void TreeCacheContainer::propagateScale9Flag(unsigned partOfScale9)
    {
        if (pNode->GetReadOnlyData()->States.GetState(State_Scale9)) {
            partOfScale9 |= NF_PartOfScale9;
        }
        if ((Flags & NF_PartOfScale9) != partOfScale9) {
            Flags = (UInt16)((Flags & ~NF_PartOfScale9) | partOfScale9);
            for (TreeCacheNode* pChild = Children.GetFirst(); !Children.IsNull(pChild); pChild = List<TreeCacheNode>::GetNext(pChild)) {
                pChild->propagateScale9Flag(partOfScale9);
            }
        }
    }

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheContainer_propagateScale9Flag

// @f4 0x142364df0
namespace ns_Scaleform_Render_TreeCacheNode_propagateScale9Flag {
struct ChunkTable
{
    uint8_t unk00[0x28];
    uintptr_t slots[1];
};

struct HeapRegion
{
    uint8_t unk00[0x28];
    ChunkTable* table;
};

struct State
{
    uint8_t unk00[0x20];
    void* chunk;
    uint8_t unk28[0x22];
    uint16_t flags;
};

void* Scaleform_Render_StateBag_GetState(uintptr_t ptr, uint32_t arg);

void Scaleform_Render_TreeCacheNode_propagateScale9Flag(State* state, uint32_t flags)
{
    uintptr_t address = (uintptr_t)state->chunk;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    uintptr_t slot = region->table->slots[(uint32_t)index];
    uintptr_t ptr = (slot & ~(uintptr_t)1) + 0x40;
    if (Scaleform_Render_StateBag_GetState(ptr, 2) != 0)
        flags |= 0x80;
    state->flags &= 0xff7f;
    state->flags |= flags;
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_propagateScale9Flag

// @f4 0x1423656a0
namespace ns_Scaleform_Render_TreeCacheNode_updateEffectChain {
namespace Scaleform { namespace Render {

class BundleEntry;
class CacheEffect;

class BundleEntryRange
{
public:
    BundleEntryRange() : pFirst(0), pLast(0), Length(0) {}

    BundleEntry* pFirst;
    BundleEntry* pLast;
    uint32_t Length;
};

class TreeCacheNode;

class CacheEffectChain
{
    friend class TreeCacheNode;
    void updateBundleChain(CacheEffect* effect, BundleEntryRange* contentChain, BundleEntryRange* maskChain);

public:
    CacheEffect* pFirst;
};

class TreeCacheNode
{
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
    virtual void updateMaskPattern(BundleEntryRange* range, void* unused);   // 0x50

    void updateEffectChain(BundleEntryRange* contentChain);

    char pad08[0x38 - 0x08];
    CacheEffectChain Effects;   // 0x38
    TreeCacheNode* pMask;       // 0x40
};

// src: PC_PDB_2019 0x1423656a0
void TreeCacheNode::updateEffectChain(BundleEntryRange* contentChain)
{
    if (pMask)
    {
        BundleEntryRange maskPattern;
        pMask->updateMaskPattern(&maskPattern, 0);
        if (Effects.pFirst)
            Effects.updateBundleChain(Effects.pFirst, contentChain, &maskPattern);
    }
    else
    {
        if (Effects.pFirst)
            Effects.updateBundleChain(Effects.pFirst, contentChain, 0);
    }
}

}}
}   // namespace ns_Scaleform_Render_TreeCacheNode_updateEffectChain

// @f4 0x1423658c0
namespace ns_Scaleform_Render_TreeCacheNode_updateMaskCache {
// src: PC_PDB_2019 0x1423658c0
// Scaleform::Render::TreeCacheNode::updateMaskCache

namespace Scaleform {
namespace Render {

class TreeNode;
class TreeCacheNode;

enum StateType
{
    State_MaskNode = 4
};

class State
{
public:
    const void* pInterface;
    void* pData;
};

class StateBag
{
public:
    const State* GetState(StateType type) const;

    void* pData;
    uint64_t count;
};

struct EntryTable
{
    uint8_t header[0x28];
    uintptr_t entries[1];
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        virtual ~NodeData();
        virtual void Unused08();
        virtual void Unused10();
        virtual void Unused18();
        virtual void Unused20();
        virtual void Unused28();
        virtual void updateCache(TreeCacheNode* parent, TreeCacheNode* insert, TreeNode* node, uint16_t depth) const;

        uint16_t type;
        uint16_t flags;
        uint32_t padding0C;
        float matrix[12];
        StateBag states;

        bool HasMask() const { return (static_cast<uint8_t>(flags >> 4) & 1) != 0; }
    };

    struct EntryPage
    {
        uint8_t header[0x28];
        EntryTable* table;
        uint64_t reserved30;
        TreeNode* firstEntry;
    };

    const NodeData* GetDisplayData() const
    {
        const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~static_cast<uintptr_t>(0xfff));
        const TreeNode* entries = reinterpret_cast<const TreeNode*>(&page->firstEntry);
        const unsigned index = static_cast<unsigned>(this - entries);
        return reinterpret_cast<const NodeData*>(page->table->entries[index] & ~static_cast<uintptr_t>(1));
    }

    void* pNative;
    void* pParentNode;
    void* pNextNode;
    TreeCacheNode* pRenderCache;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
};

class TreeCacheRoot;

class TreeCacheNode
{
public:
    virtual ~TreeCacheNode();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual bool IsPatternChainValid() const;

    void RemoveFromParent();
    void updateMaskCache(const TreeNode::NodeData* data, uint16_t depth, bool updateSubtree);

    TreeCacheNode* pPrev;
    TreeCacheNode* pNext;
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    void* pRenderer2D;
    TreeCacheNode* pParent;
    void* Effects;
    TreeCacheNode* pMask;
    uint16_t Depth;
    uint16_t Flags;
    uint32_t UpdateFlags;
    TreeCacheNode* pNextUpdate;
};

class TreeCacheRoot
{
public:
    void AddToUpdate(TreeCacheNode* node, uint32_t changeBits)
    {
        if (!(node->UpdateFlags & 0x80000000))
        {
            node->pNextUpdate = pUpdateList;
            pUpdateList = node;
            changeBits |= 0x80000000;
        }
        node->UpdateFlags |= changeBits;
    }

    uint8_t nodeState[0xb8];
    TreeCacheNode* pUpdateList;
};

} // namespace Render
} // namespace Scaleform

extern Scaleform::Render::TreeCacheNode* TCN_This;
extern const Scaleform::Render::TreeNode::NodeData* TCN_ThisData;
extern Scaleform::Render::TreeNode* TCN_ChildNode;

namespace Scaleform {
namespace Render {

void TreeCacheNode::updateMaskCache(const TreeNode::NodeData* data, uint16_t depth, bool updateSubtree)
{
    TCN_This = this;
    TCN_ThisData = data;
    if (data->HasMask())
    {
        const State* maskState = data->states.GetState(State_MaskNode);
        TreeNode* maskNode = static_cast<TreeNode*>(maskState->pData);
        TCN_ChildNode = maskNode;
        if (updateSubtree)
        {
            maskNode->GetDisplayData()->updateCache(this, 0, maskNode, depth);
            return;
        }
        if (maskNode->pRenderCache == pMask && pMask)
            return;
        maskNode->GetDisplayData()->updateCache(this, 0, maskNode, depth);
    }
    else
    {
        if (!pMask)
            return;
        pMask->RemoveFromParent();
    }
    if (pRoot && IsPatternChainValid())
        pRoot->AddToUpdate(this, 0x1000000);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheNode_updateMaskCache

// @f4 0x142365a40
namespace ns_Scaleform_Render_TreeCacheNode_updateMaskTransform {
struct Matrix2F {
    float m[2][4];

    void Scaleform_Render_Matrix2x4_float_Prepend(const Matrix2F& other);
};

struct Matrix3F {
    float m[3][4];

    void Scaleform_Render_Matrix3x4_float_Prepend_GFx_PlayerImpl(const Matrix3F& other);
};

struct NodeData {
    uint64_t unk00;
    uint64_t unk08;
    union {
        Matrix2F m2;
        Matrix3F m3;
    };  // +0x10
};

struct NodeDataTable {
    uint8_t unk00[0x28];
    uintptr_t data[1];  // +0x28, tagged NodeData pointers
};

struct PageEntry {
    uint8_t unk00[0x38];
};

// Entries live in 4 KB pages; the page header points at the table holding each entry's data.
struct EntryPage {
    uint8_t unk00[0x28];
    NodeDataTable* table;  // +0x28
    uint64_t unk30;
    PageEntry entries[1];  // +0x38
};

struct RenderState {
    uint8_t unk00[0x10];
    Matrix3F matrix3D;  // +0x10
    uint8_t unk40[0x60];
    Matrix2F matrix2D;  // +0xa0
};

struct TreeNode {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Draw(NodeData* data, RenderState* state, uint32_t flags);

    uint8_t unk08[0x18];
    PageEntry* entry;  // +0x20

    NodeData* GetData() const {
        EntryPage* page = reinterpret_cast<EntryPage*>(reinterpret_cast<uintptr_t>(entry) & ~static_cast<uintptr_t>(0xfff));
        uint32_t index = static_cast<uint32_t>(entry - page->entries);
        return reinterpret_cast<NodeData*>(page->table->data[index] & ~static_cast<uintptr_t>(1));
    }
};

struct NodeOwner {
    uint8_t unk00[0x40];
    TreeNode* node;  // +0x40

    void Scaleform_Render_TreeCacheNode_updateMaskTransform(RenderState* state, uint32_t flags);
};

void NodeOwner::Scaleform_Render_TreeCacheNode_updateMaskTransform(RenderState* state, uint32_t flags) {
    if (node) {
        NodeData* data = node->GetData();
        if ((flags & 0x80) == 0)
            state->matrix2D.Scaleform_Render_Matrix2x4_float_Prepend(data->m2);
        else
            state->matrix3D.Scaleform_Render_Matrix3x4_float_Prepend_GFx_PlayerImpl(data->m3);
        node->Draw(data, state, flags);
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_updateMaskTransform

// @f4 0x142b31730
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_TreeCacheNode {
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_TreeCacheNode

// @f4 0x142b31770
namespace ns_init_Scaleform_Render_Matrix4x4_float_Identity_Render_TreeCacheNode {
extern Matrix Scaleform_Render_Matrix4x4_float_Identity;

// Sets the global matrix at 0x1465819b0 to the identity.
void init_Scaleform_Render_Matrix4x4_float_Identity_Render_TreeCacheNode()
{
    memset(&Scaleform_Render_Matrix4x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix4x4_float_Identity));
    Scaleform_Render_Matrix4x4_float_Identity.m[0][0] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[1][1] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[2][2] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[3][3] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix4x4_float_Identity_Render_TreeCacheNode
