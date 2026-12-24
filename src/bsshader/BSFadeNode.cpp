// Functions of bsshader/BSFadeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x1427d0380
namespace ns_BSFadeNode_CreateClone {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiCloningProcess;

// src: RTTI (.?AVBSFadeNode@@); the fields this function copies
struct BSFadeNodeCloneView {
    uint8_t unk000[0x108];
    uint64_t flags;      // 108 (NiAVObject flags)
    uint8_t unk110[0xc];
    uint8_t unk11C;      // 11C
    uint8_t unk11D[0x7b];
    uint32_t unk198;     // 198
    uint32_t unk19C;     // 19C
};

BSFadeNodeCloneView* BSFadeNode_ctor_void(void* memory);   // the constructor; returns the object
void NiNode_CopyMembers(BSFadeNodeCloneView* object, BSFadeNodeCloneView* clone, NiCloningProcess& process);  // copies the members

// src: Gamebryo (NiAVObject flag updates on a flags word)
inline void SetFadeNodeFlags(uint64_t& flags, uint64_t bits) throw() { flags |= bits; }
inline void ClearFadeNodeFlags(uint64_t& flags, uint64_t bits) throw() { flags &= ~bits; }

// src: RTTI (slot 26 of BSFadeNode's vtable) and Gamebryo (CreateClone): a new BSFadeNode on the engine heap (0x1c0 bytes, 16-byte aligned) with the base members, the +0x198/+0x19C/+0x11C fields copied and flag bits 15, 37 and 49 cleared, then 14 and 29 set.
BSFadeNodeCloneView* CreateClone(BSFadeNodeCloneView* object, NiCloningProcess& process)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1c0, 0x10, true);
    BSFadeNodeCloneView* clone = memory ? BSFadeNode_ctor_void(memory) : 0;
    NiNode_CopyMembers(object, clone, process);
    ClearFadeNodeFlags(clone->flags, 0x0002002000008000ull);
    clone->unk198 = object->unk198;
    clone->unk19C = object->unk19C;
    clone->unk11C = object->unk11C;
    SetFadeNodeFlags(clone->flags, 0x20004000);
    return clone;
}
}   // namespace ns_BSFadeNode_CreateClone

// @f4 0x1427d0450
namespace ns_BSFadeNode_CopyMembers {
// src: PC_PDB_2019 0x1427d0450
void NiNode_CopyMembers(void* self, void* dest, void* clone);

struct Node
{
    uint8_t pad[0x108];
    volatile uint64_t flags;
    uint8_t pad2[0xc];
    uint8_t f11c;
    uint8_t pad3[0x79];
    uint32_t f198;
    uint32_t f19c;
    void CopyMembers(Node* dest, void* clone);
};

void Node::CopyMembers(Node* pDest, void* arCloneData)
{
    NiNode_CopyMembers(this, pDest, arCloneData);
    pDest->flags &= 0xfffdffdfffff7fffULL;
    pDest->f198 = this->f198;
    pDest->f19c = this->f19c;
    pDest->f11c = this->f11c;
    pDest->flags |= 0x20004000ULL;
}
}   // namespace ns_BSFadeNode_CopyMembers

// @f4 0x1427d0a00
namespace ns_BSFadeNode_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
void NiNode_dtor(void* node) throw();
void BSFadeNode_ClearGeomArray(void* node) throw();
void BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_dtor(void* array) throw();

// The 16-byte-aligned heap block of a BSTArray (Deallocate and destructor differ from the plain heap allocator).
// src: reasoned name
struct BSTAlignedHeapArrayAllocator {
    void* data;
    uint32_t capacity;
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(BSTAlignedHeapArrayAllocator* allocator) throw();
void BSTAlignedHeapArrayAllocatorBase_dtor(BSTAlignedHeapArrayAllocator* allocator) throw();

// A BSTArray<T, BSTArrayHeapAllocator> as its destructor sees it.  src: reasoned name (BSTArray layout from BSTArray.h)
struct HeapArray {
    ~HeapArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray on the aligned heap allocator.  src: reasoned name
struct AlignedHeapArray {
    ~AlignedHeapArray() throw()
    {
        if (allocator.data) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTAlignedHeapArrayAllocatorBase_dtor(&allocator);
    }

    BSTAlignedHeapArrayAllocator allocator;
    BSTArrayBase base;
};

// The flattened geometry data array of a fade node (its own AddUninitialized is bound).  src: symbol map
struct BSFadeNode_FlattenedGeometryDataArray {
    ~BSFadeNode_FlattenedGeometryDataArray() throw() { BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_dtor(this); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct NiTransform {
    float rotate[3][4];
    float translate[3];
    float scale;
};

struct NiBound {
    float center[3];
    float radius;
};

// NiNode as its subclasses' destructors see it; the destructor itself is out of line.  src: modding community (layout)
class __declspec(novtable) NiNode {
public:
    virtual ~NiNode() throw() { NiNode_dtor(this); }

    uint32_t refCount;          // 08
    const char* name;           // 10
    void* controllers;          // 18
    void* extraData;            // 20
    NiNode* parent;             // 28
    NiTransform local;          // 30
    NiTransform world;          // 70
    NiTransform previousWorld;  // B0
    NiBound worldBound;         // F0
    void* collisionObject;      // 100
    uint64_t flags;             // 108
    void* userData;             // 110
    float fadeAmount;           // 118
    uint32_t multType;          // 11C
    BSTArrayHeapAllocator children;  // 120 (BSTArray<NiPointer<NiAVObject>>, destroyed by the out-of-line NiNode destructor)
    BSTArrayBase childCount;         // 130
    BSSpinLock childrenLock;    // 138
};

// src: RTTI
class BSFadeNode : public NiNode {
public:
    virtual ~BSFadeNode() throw();

    float currentFade;                                     // 140
    float currentDecalFade;                                // 144
    void* culler;                                          // 148
    HeapArray geometry;                                    // 150
    BSFadeNode_FlattenedGeometryDataArray flattenedData;   // 168
    AlignedHeapArray flattenedGeometry;                    // 180
};

// src: RTTI (class); the destructor releases the fade data before the member arrays
BSFadeNode::~BSFadeNode() throw()
{
    BSFadeNode_ClearGeomArray(this);
}
}   // namespace ns_BSFadeNode_dtor

// @f4 0x1427d0ab0
namespace ns_BSFadeNode_Init {
// The block of settings this routine resets.  src: reasoned name
struct Settings {
    char pad000[0x108];
    volatile uint64_t flags;  // +0x108
    char pad110[0x0c];
    uint8_t option;       // +0x11c
    uint8_t category;     // +0x11d
    uint8_t mode;         // +0x11e
    uint8_t bitMask;      // +0x11f
    char pad120[0x1c];
    float ratio;          // +0x13c
    char pad140[0x58];
    float limitA;         // +0x198
    float limitB;         // +0x19c
    float factorX;        // +0x1a0
    float factorY;        // +0x1a4
    void* referenceA;     // +0x1a8
    uint32_t count;       // +0x1b0
    float rate;           // +0x1b4
    void* referenceB;     // +0x1b8
};

extern "C" uint8_t BSFadeNode_bFadeEnabled;
extern "C" uint8_t bMeshLODRenderAllLevels_uValue_str;

// Puts the settings back to their defaults, taking the two global flags into
// account.  src: reasoned name
void ResetSettingsDefaults(Settings* self)
{
    self->limitA = FLT_MAX;
    self->limitB = FLT_MAX;
    self->option = 0;

    if (BSFadeNode_bFadeEnabled != 0) {
        self->factorX = 0.0f;
        self->factorY = 0.0f;
        self->flags &= ~0x2000000000ULL;
        self->mode = (bMeshLODRenderAllLevels_uValue_str != 0) ? 3 : 1;
    } else {
        self->factorY = 1.0f;
        self->factorX = 1.0f;
        self->flags |= 0x2000000000ULL;
        self->mode = 3;
    }

    self->referenceA = 0;
    self->flags &= ~(0x2000000000000ULL | 0x8000ULL);
    self->referenceB = 0;
    self->ratio = 1.0f;
    self->bitMask = 0xf;
    self->category = 2;
    self->count = 0;
    self->rate = 1.0f;
    self->flags |= 0x100000000ULL | 0x4000ULL;
}
}   // namespace ns_BSFadeNode_Init

// @f4 0x1427d12f0
namespace ns_BSFadeNode_OnVisibleFrameOnly {
extern "C" int BSFadeNode_iFadeCounter;

struct Self {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1A0, unk1A8;
    int value; // 0x1B0
};

// src: reasoned - copies the global int into the member at +0x1B0.
void BSFadeNode_OnVisibleFrameOnly(Self* self)
{
    self->value = BSFadeNode_iFadeCounter;
}
}   // namespace ns_BSFadeNode_OnVisibleFrameOnly

// @f4 0x1427d1310
namespace ns_BSFadeNode_OnVisibleFadeInOnly {
extern int BSFadeNode_iFadeCounter;
struct Object {
    char pad00[0x108];
    uint64_t flags;  // 108
    char pad110[0x90];
    float a;         // 1A0
    float b;         // 1A4
    char pad1a8[8];
    int32_t value;   // 1B0
    float c;         // 1B4
};

// Unless flag bit 37 is set, when the value is 20 below the limit at 0x1438c4e6c: resets the three weights and sets the flag.
void BSFadeNode_OnVisibleFadeInOnly(Object* object)
{
    uint64_t flags = object->flags;
    if (!(static_cast<uint8_t>(flags >> 37) & 1) && object->value < BSFadeNode_iFadeCounter - 20) {
        object->c = 1.0f;
        object->b = 1.0f;
        object->a = 1.0f;
        object->flags = flags | 0x2000000000;
    }
}
}   // namespace ns_BSFadeNode_OnVisibleFadeInOnly

// @f4 0x1427d1870
namespace ns_BSFadeNode_GetMeshLODFadeDistances {
extern const float real_3f800000;     // 1.0f
extern const float BSFadeNode_fMeshLODFadeBound;
extern const float BSFadeNode_fMeshLODFadePercent;
extern const float fInvLog2;
extern float BSFadeNode_fMeshLODLevel1Fade[];
extern float BSFadeNode_fMeshLODLevel2Fade[];
extern float BSFadeNode_fInteriorMeshLODLevel1Fade[];
extern float BSFadeNode_fInteriorMeshLODLevel2Fade[];
extern char BSTreeNode_ms_RTTI;
extern bool BSShaderManager_St_bInterior;

class Object
{
public:
    virtual void v00();
    virtual void v01();
    virtual void* GetType();             // 0x10

    char pad08[0xb4];
    float level;                         // 0xbc
    char pad0c0[0x48];
    uint64_t flags;                      // 0x108
    char pad110[0xc];
    uint8_t kind;                        // 0x11c

    void BSFadeNode_GetMeshLODFadeDistances(float* first, float* second);
};

void Object::BSFadeNode_GetMeshLODFadeDistances(float* first, float* second)
{
    float scale = real_3f800000;
    if ((uint8_t)(flags >> 32) & 1)
        scale = powf(BSFadeNode_fMeshLODFadePercent, logf(level / BSFadeNode_fMeshLODFadeBound) * fInvLog2);
    uint32_t index;
    if (kind == 4 && GetType() == &BSTreeNode_ms_RTTI)
        index = 4;
    else
        index = 1;
    *first = (BSShaderManager_St_bInterior ? BSFadeNode_fInteriorMeshLODLevel1Fade[index] : BSFadeNode_fMeshLODLevel1Fade[index]) * scale;
    *second = (BSShaderManager_St_bInterior ? BSFadeNode_fInteriorMeshLODLevel2Fade[index] : BSFadeNode_fMeshLODLevel2Fade[index]) * scale;
}
}   // namespace ns_BSFadeNode_GetMeshLODFadeDistances

// @f4 0x1427d1aa0
namespace ns_BSFadeNode_UpdateDownwardPass {
// The state shared by one pass over a collection.
struct VisitState {
    bool GetChanged() const { return (flags >> 21) & 1; }

    uint8_t unknown00[0x10];
    uint32_t flags;
    uint32_t count;
    int32_t depth;
};

// The root of a static collection.  src: RTTI (BGSStaticCollection::RootFacade)
struct RootFacade {
    bool GetLocked() const { return (flags >> 29) & 1; }

    uint8_t unknown000[0x108];
    uint64_t flags;
    uint8_t unknown110[0x68];
    uint32_t expectedCount;

    void BSFadeNode_UpdateDownwardPass(VisitState* state);
};

void NiNode_UpdateDownwardPass(RootFacade* root, VisitState* state);
void BSFadeNode_ComputeGeomArray(RootFacade* root);
void BSFadeNode_ClearGeomArray(RootFacade* root);
void BSFadeNode_MergeWorldBounds(RootFacade* root);

// Visits the collection; the outermost pass also refreshes it and records whether it changed.
void RootFacade::BSFadeNode_UpdateDownwardPass(VisitState* state)
{
    if (++state->depth == 1) {
        state->count = 0;
        NiNode_UpdateDownwardPass(this, state);
        if (state->count == expectedCount && !GetLocked()) {
            BSFadeNode_MergeWorldBounds(this);
        } else if (state->count != 0) {
            BSFadeNode_ComputeGeomArray(this);
        } else {
            BSFadeNode_ClearGeomArray(this);
            BSFadeNode_MergeWorldBounds(this);
        }
    } else {
        NiNode_UpdateDownwardPass(this, state);
    }
    if (state->depth == 1) {
        if (state->GetChanged()) {
            flags |= 0x200000000ull;
        } else {
            flags &= ~0x200000000ull;
        }
        state->flags &= ~0x200000u;
    }
    --state->depth;
}
}   // namespace ns_BSFadeNode_UpdateDownwardPass

// @f4 0x1427d1b60
namespace ns_BSFadeNode_UpdateTransformAndBounds {
struct NiUpdateData {
    float fTime;              // 0x00
    void* pCamera;            // 0x08
    unsigned int Flags;       // 0x10
    unsigned int RenderObjects; // 0x14
    unsigned int FadeNodeDepth; // 0x18
};

struct NiFlags {
    unsigned __int64 Flags;

    bool TestFlag(unsigned int bit) const { return ((Flags >> bit) & 1) != 0; }
};

struct BSFadeNode {
    char _pad[0x108];          // NiNode base (0x00-0x107)
    NiFlags m_uFlags;          // 0x108 (8 bytes: unsigned __int64 Flags)
    char _pad2[0x68];          // 0x110-0x177
    BSTArrayBase kGeomArray;   // 0x178

    void UpdateTransformAndBounds(NiUpdateData& arUpdateData);
};

void NiNode_UpdateTransformAndBounds(BSFadeNode* thisPtr, NiUpdateData* updateData);  // NiNode::UpdateTransformAndBounds
void NiNode_UpdateTransforms(BSFadeNode* thisPtr, NiUpdateData* updateData);  // NiNode::UpdateTransforms
void BSFadeNode_ComputeGeomArray(BSFadeNode* thisPtr);  // BSFadeNode::ComputeGeomArray
void BSFadeNode_ClearGeomArray(BSFadeNode* thisPtr);  // BSFadeNode::ClearGeomArray
void BSFadeNode_MergeWorldBounds(BSFadeNode* thisPtr);  // BSFadeNode::MergeWorldBounds

void BSFadeNode::UpdateTransformAndBounds(NiUpdateData& arUpdateData) // src: PC_PDB_2019 0x1427d1b60
{
    if (++arUpdateData.FadeNodeDepth == 1) {
        arUpdateData.RenderObjects = 0;
        NiNode_UpdateTransforms(this, &arUpdateData);
        unsigned int renderObjects = arUpdateData.RenderObjects;
        if (renderObjects != this->kGeomArray.size || this->m_uFlags.TestFlag(29)) {
            if (renderObjects) {
                BSFadeNode_ComputeGeomArray(this);
                --arUpdateData.FadeNodeDepth;
                return;
            }
            BSFadeNode_ClearGeomArray(this);
        }
        BSFadeNode_MergeWorldBounds(this);
        --arUpdateData.FadeNodeDepth;
    } else {
        NiNode_UpdateTransformAndBounds(this, &arUpdateData);
        --arUpdateData.FadeNodeDepth;
    }
}
}   // namespace ns_BSFadeNode_UpdateTransformAndBounds

// @f4 0x1427d1bf0
namespace ns_BSFadeNode_UpdateUpwardPass {
class BSFadeNode_UpdateUpwardPass_Object;
void NiNode_UpdateUpwardPass(BSFadeNode_UpdateUpwardPass_Object* object);

// Reasoned: uses the virtual at 0x198 when flag bit 14 (0x108) is set, else the default.
class BSFadeNode_UpdateUpwardPass_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();    virtual void Update(); // 0x198

    void BSFadeNode_UpdateUpwardPass();
    bool HasFlag() const { return flag ? true : false; }

    uint8_t  unk08[0x100];
    uint64_t unkLow : 14;
    uint64_t flag   : 1;
    uint64_t unkHigh : 49;
};

void BSFadeNode_UpdateUpwardPass_Object::BSFadeNode_UpdateUpwardPass()
{
    if (HasFlag())
        Update();
    else
        NiNode_UpdateUpwardPass(this);
}
}   // namespace ns_BSFadeNode_UpdateUpwardPass

// @f4 0x1427d1d40
namespace ns_BSFadeNode_SetLODMultType {
struct Obj {
    char m_pad_0x0[0x11c];
    unsigned char m_value;
};

void BSFadeNode_SetLODMultType(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_BSFadeNode_SetLODMultType

// @f4 0x1427d1f40
namespace ns_BSFadeNode_AddMovingSoundCallback {
class BSFlagObject {
public:
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual BSFlagObject* getRelated() = 0;

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
    uint64_t unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, unk100;
    uint64_t flags; // +0x108
};

void BSFadeNode_AddMovingSoundCallback(BSFlagObject* obj) {
    if (!obj)
        return;
    if (((uint32_t)(obj->flags >> 14) & 1) == 0) return;
    BSFlagObject* related = obj->getRelated();
    if (related)
        related->flags |= (1ULL << 49);
}
}   // namespace ns_BSFadeNode_AddMovingSoundCallback

// @f4 0x1427d3090
namespace ns_BSTArray_AddUninitialized_BSFadeNode {
struct BSFadeNode_FlattenedGeometryData;  // BSFadeNode::FlattenedGeometryData

// BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>
struct BSFadeNode_FlattenedGeometryDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFadeNode_FlattenedGeometryDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSFadeNode::FlattenedGeometryData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSFadeNode

// @f4 0x1427d30d0
namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_Clear {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class BSFadeNode
{
public:
    // An element of the array; its fields are not identified yet.
    struct FlattenedGeometryData
    {
        uint64_t unk00;
        uint64_t unk08;
        NiPointer<NiRefObject> unk10;
        uint64_t unk18;
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x1427d30d0
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_Clear

// @f4 0x1427d3150
namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_Clear {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_Clear

// @f4 0x1427d3190
namespace ns_BSTArray_ConstructDefaultItems_BSFadeNode {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

extern const NiPoint3 NiPoint3_ZERO_2;
class BSGeometry;

class BSFadeNode {
public:
    struct FlattenedGeometryData {
        NiPoint3 center;
        float radius;
        BSGeometry* geometry;
        unsigned flags;

        FlattenedGeometryData() : center(NiPoint3_ZERO_2), radius(0.0f), geometry(0), flags(0) {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x1427d3190
void BSTArray<T, Allocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T;
}

template void BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned, unsigned);
}   // namespace ns_BSTArray_ConstructDefaultItems_BSFadeNode

// @f4 0x1427d31f0
namespace ns_BSTArray_DestructItems_BSFadeNode {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BSGeometry : public NiRefObject {};
class NiBound {
public:
    NiPoint3 center;
    float fRadius;
};

class BSFadeNode {
public:
    struct FlattenedGeometryData {
        NiBound bound;
        NiPointer<BSGeometry> geometry;
        unsigned int flags;
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1427d31f0
void BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSFadeNode::FlattenedGeometryData Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace ns_BSTArray_DestructItems_BSFadeNode

// @f4 0x1427d3290
namespace ns_BSFadeNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSFadeNode_ms_RTTI;

class BSFadeNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFadeNode::GetRTTI() const
{
    return &BSFadeNode_ms_RTTI;
}
}   // namespace ns_BSFadeNode_GetRTTI

// @f4 0x1427d32a0
namespace ns_ShadowSceneNode_QAlwaysUpdateLights {
uint32_t ShadowSceneNode_QAlwaysUpdateLights(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x228);
}
}   // namespace ns_ShadowSceneNode_QAlwaysUpdateLights

// @f4 0x1427d32b0
namespace ns_NiUpdateData_QFadeNodeDepth {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int unk18;
};

int NiUpdateData_QFadeNodeDepth(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_NiUpdateData_QFadeNodeDepth

// @f4 0x1427d32c0
namespace ns_BSFadeNode_QFadeOutMultiplier {
extern "C" float BSFadeNode_pfFadeOutMultiplierA[];

float BSFadeNode_QFadeOutMultiplier(int32_t index)
{
    float val = BSFadeNode_pfFadeOutMultiplierA[index];
    return val;
}
}   // namespace ns_BSFadeNode_QFadeOutMultiplier

// @f4 0x1427d32f0
namespace ns_BSFadeNode_QForceNoLightingUpdate {
struct Object {
    char pad00[0x108];
    uint64_t flags;  // 108
};

// Bit 51 of the flags at +0x108.
uint32_t BSFadeNode_QForceNoLightingUpdate(Object* object)
{
    return (object->flags >> 51) & 1;
}
}   // namespace ns_BSFadeNode_QForceNoLightingUpdate

// @f4 0x1427d3300
namespace ns_BSFadeNode_QMeshLODUseBoundScale {
struct Object {
    char pad00[0x108];
    uint64_t flags;  // 108
};

// Bit 32 of the flags at +0x108.
uint32_t BSFadeNode_QMeshLODUseBoundScale(Object* object)
{
    return (object->flags >> 32) & 1;
}
}   // namespace ns_BSFadeNode_QMeshLODUseBoundScale

// @f4 0x1427d3310
namespace ns_BSFadeNode_QMinNearDistance {
// mov eax, dword ptr [rip -> BSFadeNode_iMinNearDistance_uValue_str]. // src: reasoned name

extern "C" { extern int BSFadeNode_iMinNearDistance_uValue_str; }

int BSFadeNode_QMinNearDistance(void)
{
    return BSFadeNode_iMinNearDistance_uValue_str;
}
}   // namespace ns_BSFadeNode_QMinNearDistance

// @f4 0x1427d3320
namespace ns_BSFadeNode_QNeedsLightingUpdate {
struct Object {
    char pad00[0x108];
    uint64_t flags;  // 108
};

// Bit 33 of the flags at +0x108.
uint32_t BSFadeNode_QNeedsLightingUpdate(Object* object)
{
    return (object->flags >> 33) & 1;
}
}   // namespace ns_BSFadeNode_QNeedsLightingUpdate

// @f4 0x1427d3330
namespace ns_NiUpdateData_QRenderObjects {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    int unk14;
};

int NiUpdateData_QRenderObjects(UnkObject* self) {
    return self->unk14;
}
}   // namespace ns_NiUpdateData_QRenderObjects

// @f4 0x1427d3750
namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_SetSize {
struct RefCountedObject
{
    virtual void vf0();
    virtual void* vf1();
    long refCount;
};

struct FlattenedGeometryData
{
    uint8_t pad0[0x10];
    RefCountedObject* spGeometry;
    uint64_t m18;
};

extern "C" bool BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
extern "C" bool BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
extern "C" void BSTArray_ConstructDefaultItems_BSFadeNode(void*, uint32_t, uint32_t);
extern "C" void BSTArray_DestructItems_BSFadeNode(void*, uint32_t, uint32_t);

class BSTArray_FlattenedGeometryData : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize);
};

bool BSTArray_FlattenedGeometryData::BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        if (data != nullptr)
        {
            if (size != 0)
            {
                FlattenedGeometryData* entry = (FlattenedGeometryData*)data;
                uint64_t count = size;
                do
                {
                    RefCountedObject* obj = entry->spGeometry;
                    if (obj != nullptr)
                    {
                        long newCount = _InterlockedDecrement(&obj->refCount);
                        if (newCount == 0)
                        {
                            obj->vf1();
                        }
                    }
                    entry++;
                    count--;
                } while (count != 0);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t oldSize = size;
        if (aiNewSize == oldSize)
        {
            result = true;
        }
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
            {
                result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 0x20);
            }
            else
            {
                result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, 0x20);
            }
            if (result)
            {
                BSTArray_ConstructDefaultItems_BSFadeNode(this, size, aiNewSize - size);
            }
        }
        else if (aiNewSize < oldSize)
        {
            BSTArray_DestructItems_BSFadeNode(this, aiNewSize, oldSize - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems_BSFadeNode(this, oldSize, aiNewSize - oldSize);
        }
    }
    if (result)
    {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_SetSize

// @f4 0x142b4a580
namespace ns_init_BSFadeNode_iMinNearDistance {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFadeNode_iMinNearDistance;   // INISetting "iFadeNodeMinNearDistance:LOD"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFadeNode_iMinNearDistance();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iFadeNodeMinNearDistance:LOD": registers it with the INISettingCollection.
// src: STRING "iFadeNodeMinNearDistance:LOD" (the key of the setting at BSFadeNode_iMinNearDistance)
void InitINISetting_iFadeNodeMinNearDistance_LOD()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFadeNode_iMinNearDistance);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSFadeNode_iMinNearDistance);
}
}   // namespace ns_init_BSFadeNode_iMinNearDistance

// @f4 0x142b4a5e0
namespace ns_init_BSFadeNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFadeNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFadeNode type by name.  src: STRING "BSFadeNode"
void init_BSFadeNode_ms_RTTI()
{
    NiRTTI_ctor(&BSFadeNode_ms_RTTI, "BSFadeNode", &NiNode_ms_RTTI);
}
}   // namespace ns_init_BSFadeNode_ms_RTTI

// @f4 0x142b4a600
namespace ns_init_BSFadeNode_spFadeAlpha {
void atexit_atonexit(void (*)());
void atexit_BSFadeNode_spFadeAlpha();

void init_BSFadeNode_spFadeAlpha()
{
    atexit_atonexit(atexit_BSFadeNode_spFadeAlpha);
}
}   // namespace ns_init_BSFadeNode_spFadeAlpha

// @f4 0x142b4a610
namespace ns_init_BSFadeNode_spNullFadeNode {
void atexit_atonexit(void (*)());
void atexit_BSFadeNode_spNullFadeNode();

void init_BSFadeNode_spNullFadeNode()
{
    atexit_atonexit(atexit_BSFadeNode_spNullFadeNode);
}
}   // namespace ns_init_BSFadeNode_spNullFadeNode

// @f4 0x142b4a620
namespace ns_init_bMeshLODRenderAllLevels {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bMeshLODRenderAllLevels_2;   // INISetting "bMeshLODRenderAllLevels:LOD"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bMeshLODRenderAllLevels();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bMeshLODRenderAllLevels:LOD": registers it with the INISettingCollection.
// src: STRING "bMeshLODRenderAllLevels:LOD" (the key of the setting at bMeshLODRenderAllLevels_2)
void InitINISetting_bMeshLODRenderAllLevels_LOD()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bMeshLODRenderAllLevels_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bMeshLODRenderAllLevels);
}
}   // namespace ns_init_bMeshLODRenderAllLevels

// @f4 0x142b4a760
namespace ns_init_fInvLog2 {
extern float real_40000000;
extern float real_3f800000;
extern float fInvLog2;

// Stores 1 / ln of the constant at 0x142c49180.
void init_fInvLog2()
{
    fInvLog2 = real_3f800000 / logf(real_40000000);
}
}   // namespace ns_init_fInvLog2

// @f4 0x142c08550
namespace ns_atexit_BSFadeNode_fLODMultTrees {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSFadeNode_fLODMultTrees;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fLODMultTrees:LOD" (the key of the setting at BSFadeNode_fLODMultTrees)
void DestroyINISetting_fLODMultTrees_LOD()
{
	BSFadeNode_fLODMultTrees = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSFadeNode_fLODMultTrees));
	Setting_dtor(&BSFadeNode_fLODMultTrees);
}
}   // namespace ns_atexit_BSFadeNode_fLODMultTrees

// @f4 0x142c08590
namespace ns_atexit_BSFadeNode_iMinNearDistance {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSFadeNode_iMinNearDistance;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iFadeNodeMinNearDistance:LOD" (the key of the setting at BSFadeNode_iMinNearDistance)
void DestroyINISetting_iFadeNodeMinNearDistance_LOD()
{
	BSFadeNode_iMinNearDistance = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSFadeNode_iMinNearDistance));
	Setting_dtor(&BSFadeNode_iMinNearDistance);
}
}   // namespace ns_atexit_BSFadeNode_iMinNearDistance

// @f4 0x142c085d0
namespace ns_atexit_BSFadeNode_spFadeAlpha {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* BSFadeNode_spFadeAlpha;

void atexit_BSFadeNode_spFadeAlpha()
{
    RefObject* object = BSFadeNode_spFadeAlpha;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BSFadeNode_spFadeAlpha

// @f4 0x142c085f0
namespace ns_atexit_BSFadeNode_spNullFadeNode {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* BSFadeNode_spNullFadeNode;

void atexit_BSFadeNode_spNullFadeNode()
{
    RefObject* object = BSFadeNode_spNullFadeNode;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BSFadeNode_spNullFadeNode

// @f4 0x142c08610
namespace ns_atexit_bMeshLODRenderAllLevels {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bMeshLODRenderAllLevels_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bMeshLODRenderAllLevels:LOD" (the key of the setting at bMeshLODRenderAllLevels_2)
void DestroyINISetting_bMeshLODRenderAllLevels_LOD()
{
	bMeshLODRenderAllLevels_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bMeshLODRenderAllLevels_2));
	Setting_dtor(&bMeshLODRenderAllLevels_2);
}
}   // namespace ns_atexit_bMeshLODRenderAllLevels

// @f4 0x142c08790
namespace ns_atexit_fMeshLODFadeTimeDefault {
// src: CommonLibF4 (RE::Setting / RE::SettingCollection)
class Setting
{
public:
    virtual ~Setting();
};

// src: CommonLibF4 (RE::SettingCollection: destructor, Add, Remove)
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

// src: PDB 1.10.155 (Setting: vtable, data, name)
struct SettingStorage
{
    const void* __vftable;  // 00
    uint64_t data;          // 08
    const char* name;       // 10
};

// src: PDB 1.10.155 (fMeshLODFadeTimeDefault, a SettingT<INISettingCollection>)
extern SettingStorage fMeshLODFadeTimeDefault_2;
// src: PDB 1.10.155 (SettingT<INISettingCollection>::`vftable')
extern const unsigned char SettingT_INISettingCollection_vftable[];
// src: PDB 1.10.155 (SettingT<INISettingCollection>::pCollection)
extern SettingCollection* SettingT_INISettingCollection_pCollection;

extern void SettingT_INISettingCollection_InitCollection();                     // SettingT<INISettingCollection>::InitCollection
extern void Setting_dtor(Setting* setting);     // Setting::~Setting

// src: PDB 1.10.155
// BSFadeNode::`dynamic atexit destructor for 'fMeshLODFadeTimeDefault''
void atexit_fMeshLODFadeTimeDefault()
{
    fMeshLODFadeTimeDefault_2.__vftable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMeshLODFadeTimeDefault_2));
    Setting_dtor(reinterpret_cast<Setting*>(&fMeshLODFadeTimeDefault_2));
}
}   // namespace ns_atexit_fMeshLODFadeTimeDefault
