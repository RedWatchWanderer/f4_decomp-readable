// Functions of bsshader/BSFadeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "shared/HandleOwner.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "fields/BSFadeNode.h"
#include "types/NiCamera.h"
#include "types/NiUpdateData.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/BSGeometry.h"
#include "types/NiRTTI.h"
#include "types/NiSwitchNode.h"
#include "types/NiTimeController.h"
#include "types/ShadowSceneNode.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"

// @f4 0x1427d0380  bsshader/BSFadeNode.cpp:375
namespace ns_BSFadeNode_CreateClone {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiCloningProcess;

// src: RTTI (.?AVBSFadeNode@@); the fields this function copies
struct BSFadeNode {
    uint8_t unk000[0x108];
    uint64_t m_uFlags;      // 108 (NiAVObject flags)
    uint8_t unk110[0xc];
    uint8_t eMultType;      // 11C
    uint8_t unk11D[0x7b];
    float fNearDistSqr;     // 198
    float fFarDistSqr;     // 19C
};

BSFadeNode* BSFadeNode_ctor(void* memory);   // the constructor; returns the object
void NiNode_CopyMembers(BSFadeNode* object, BSFadeNode* clone, NiCloningProcess& process);  // copies the members

// src: Gamebryo (NiAVObject flag updates on a flags word)
inline void SetFadeNodeFlags(uint64_t& flags, uint64_t bits) throw() { flags |= bits; }
inline void ClearFadeNodeFlags(uint64_t& flags, uint64_t bits) throw() { flags &= ~bits; }

// src: RTTI (slot 26 of BSFadeNode's vtable) and Gamebryo (CreateClone): a new BSFadeNode on the engine heap (0x1c0 bytes, 16-byte aligned) with the base members, the +0x198/+0x19C/+0x11C fields copied and flag bits 15, 37 and 49 cleared, then 14 and 29 set.
BSFadeNode* CreateClone(BSFadeNode* object, NiCloningProcess& arCloneData)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1c0, 0x10, true);
    BSFadeNode* pNode = memory ? BSFadeNode_ctor(memory) : 0;
    NiNode_CopyMembers(object, pNode, arCloneData);
    ClearFadeNodeFlags(pNode->m_uFlags, 0x0002002000008000ull);
    pNode->fNearDistSqr = object->fNearDistSqr;
    pNode->fFarDistSqr = object->fFarDistSqr;
    pNode->eMultType = object->eMultType;
    SetFadeNodeFlags(pNode->m_uFlags, 0x20004000);
    return pNode;
}
}   // namespace ns_BSFadeNode_CreateClone

// @f4 0x1427d0450  bsshader/BSFadeNode.cpp:384
namespace ns_BSFadeNode_CopyMembers {
// src: PC_PDB_2019 0x1427d0450
void NiNode_CopyMembers(void* self, void* dest, void* clone);

struct BSFadeNode
{
    uint8_t pad[0x108];
    volatile uint64_t m_uFlags;
    uint8_t pad2[0xc];
    uint8_t eMultType;
    uint8_t pad3[0x79];
    float fNearDistSqr;
    float fFarDistSqr;
    void CopyMembers(BSFadeNode* dest, void* clone);
};

void BSFadeNode::CopyMembers(BSFadeNode* pDest, void* arCloneData)
{
    NiNode_CopyMembers(this, pDest, arCloneData);
    pDest->m_uFlags &= 0xfffdffdfffff7fffULL;
    pDest->fNearDistSqr = this->fNearDistSqr;
    pDest->fFarDistSqr = this->fFarDistSqr;
    pDest->eMultType = this->eMultType;
    pDest->m_uFlags |= 0x20004000ULL;
}
}   // namespace ns_BSFadeNode_CopyMembers

// @f4 0x1427d0a00  bsshader/BSFadeNode.cpp:230
namespace ns_BSFadeNode_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
void NiNode_dtor(void* node) throw();
void BSFadeNode_ClearGeomArray(void* node) throw();
void BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_dtor(void* array) throw();

// The 16-byte-aligned heap block of a BSTArray (Deallocate and destructor differ from the plain heap allocator).
// src: reasoned name
struct BSTAlignedHeapArrayAllocatorBase {
    void* pBuffer;
    uint32_t iAllocSize;
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(BSTAlignedHeapArrayAllocatorBase* allocator) throw();
void BSTAlignedHeapArrayAllocatorBase_dtor(BSTAlignedHeapArrayAllocatorBase* allocator) throw();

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
        if (allocator.pBuffer) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTAlignedHeapArrayAllocatorBase_dtor(&allocator);
    }

    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

// The flattened geometry data array of a fade node (its own AddUninitialized is bound).  src: symbol map
struct BSFadeNode_FlattenedGeometryDataArray {
    ~BSFadeNode_FlattenedGeometryDataArray() throw() { BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_dtor(this); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};


// NiNode as its subclasses' destructors see it; the destructor itself is out of line.  src: modding community (layout)
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class __declspec(novtable) NiNode {
public:
    virtual ~NiNode() throw() { NiNode_dtor(this); }

    uint32_t m_uiRefCount;          // 08
    const char* m_kName;           // 10
    NiTimeController* m_spControllers;          // 18
    NiExtraDataContainer* pExtra;            // 20
    NiNode* m_pkParent;             // 28
    NiTransform m_kLocal;          // 30
    NiTransform m_kWorld;          // 70
    NiTransform previousWorld;  // B0
    NiBound worldBound;         // F0
    NiCollisionObject* m_spCollisionObject;      // 100
    uint64_t m_uFlags;             // 108
    void* uiUserData;             // 110
    float fFadeAmount;           // 118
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

// @f4 0x1427d0ab0  bsshader/BSFadeNode.cpp:244
namespace ns_BSFadeNode_Init {
// The block of settings this routine resets.  src: reasoned name
struct BSFadeNode {
    char pad000[0x108];
    volatile uint64_t m_uFlags;  // +0x108
    char pad110[0x0c];
    uint8_t eMultType;       // +0x11c
    uint8_t cMeshLODFadingLevel;     // +0x11d
    uint8_t ucCurrentMeshLODLevel;         // +0x11e
    uint8_t ucPreviousMeshLODLevel;      // +0x11f
    char pad120[0x1c];
    float fMeshLODFadeAmount;          // +0x13c
    char pad140[0x58];
    float fNearDistSqr;         // +0x198
    float fFarDistSqr;         // +0x19c
    float fCurrentFade;        // +0x1a0
    float fCurrentDecalFade;        // +0x1a4
    void* referenceA;     // +0x1a8
    uint32_t iFrameCounter;       // +0x1b0
    float fPreviousMaxA;           // +0x1b4
    void* referenceB;     // +0x1b8
};

extern "C" uint8_t BSFadeNode_bFadeEnabled;
extern "C" uint8_t bMeshLODRenderAllLevels_uValue_str;

// Puts the settings back to their defaults, taking the two global flags into
// account.  src: reasoned name
void ResetSettingsDefaults(BSFadeNode* self)
{
    self->fNearDistSqr = FLT_MAX;
    self->fFarDistSqr = FLT_MAX;
    self->eMultType = 0;

    if (BSFadeNode_bFadeEnabled != 0) {
        self->fCurrentFade = 0.0f;
        self->fCurrentDecalFade = 0.0f;
        self->m_uFlags &= ~0x2000000000ULL;
        self->ucCurrentMeshLODLevel = (bMeshLODRenderAllLevels_uValue_str != 0) ? 3 : 1;
    } else {
        self->fCurrentDecalFade = 1.0f;
        self->fCurrentFade = 1.0f;
        self->m_uFlags |= 0x2000000000ULL;
        self->ucCurrentMeshLODLevel = 3;
    }

    self->referenceA = 0;
    self->m_uFlags &= ~(0x2000000000000ULL | 0x8000ULL);
    self->referenceB = 0;
    self->fMeshLODFadeAmount = 1.0f;
    self->ucPreviousMeshLODLevel = 0xf;
    self->cMeshLODFadingLevel = 2;
    self->iFrameCounter = 0;
    self->fPreviousMaxA = 1.0f;
    self->m_uFlags |= 0x100000000ULL | 0x4000ULL;
}
}   // namespace ns_BSFadeNode_Init

// @f4 0x1427d12f0  bsshader/BSFadeNode.cpp:793
namespace ns_BSFadeNode_OnVisibleFrameOnly {
extern "C" int BSFadeNode_iFadeCounter;

struct BSFadeNode {
    long long unk00, unk08, m_kName, m_spControllers, pExtra, m_pkParent, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, m_spCollisionObject, m_uFlags, uiUserData, unk118, unk120, m_kChildren_m_pBase, unk130, unk138, unk140, unk148, kLightData_lLightList_pBuffer, unk158, unk160, kGeomArray_pBuffer, unk170, unk178, MergedGeomBounds_pBuffer, unk188, unk190, unk198, unk1A0, unk1A8;
    int iFrameCounter; // 0x1B0
    void OnVisibleFrameOnly();
};

// src: reasoned - copies the global int into the member at +0x1B0.
void BSFadeNode::OnVisibleFrameOnly()
{
    iFrameCounter = BSFadeNode_iFadeCounter;
}
}   // namespace ns_BSFadeNode_OnVisibleFrameOnly

// @f4 0x1427d1310  bsshader/BSFadeNode.cpp:474
namespace ns_BSFadeNode_OnVisibleFadeInOnly {
extern int BSFadeNode_iFadeCounter;
struct BSFadeNode {
    char pad00[0x108];
    uint64_t m_uFlags;  // 108
    char pad110[0x90];
    float fCurrentFade;         // 1A0
    float fCurrentDecalFade;         // 1A4
    char pad1a8[8];
    int32_t iFrameCounter;   // 1B0
    float fPreviousMaxA;         // 1B4
    void OnVisibleFadeInOnly();
};

// Unless flag bit 37 is set, when the value is 20 below the limit at 0x1438c4e6c: resets the three weights and sets the flag.
void BSFadeNode::OnVisibleFadeInOnly()
{
    uint64_t flags = m_uFlags;
    if (!(static_cast<uint8_t>(flags >> 37) & 1) && iFrameCounter < BSFadeNode_iFadeCounter - 20) {
        fPreviousMaxA = 1.0f;
        fCurrentDecalFade = 1.0f;
        fCurrentFade = 1.0f;
        m_uFlags = flags | 0x2000000000;
    }
}
}   // namespace ns_BSFadeNode_OnVisibleFadeInOnly

// @f4 0x1427d1870  bsshader/BSFadeNode.cpp:1123
namespace ns_BSFadeNode_GetMeshLODFadeDistances {
extern const float BSFadeNode_fMeshLODFadeBound;
extern const float BSFadeNode_fMeshLODFadePercent;
extern const float fInvLog2;
extern float BSFadeNode_fMeshLODLevel1Fade[];
extern float BSFadeNode_fMeshLODLevel2Fade[];
extern float BSFadeNode_fInteriorMeshLODLevel1Fade[];
extern float BSFadeNode_fInteriorMeshLODLevel2Fade[];
extern char BSTreeNode_ms_RTTI;
extern bool BSShaderManager_St_bInterior;

class BSFadeNode
{
public:
    virtual void v00();
    virtual void v01();
    virtual void* GetType();             // 0x10

    char pad08[0xb4];
    float level;                         // 0xbc
    char pad0c0[0x48];
    uint64_t m_uFlags;                      // 0x108
    char pad110[0xc];
    uint8_t eMultType;                        // 0x11c

    void BSFadeNode_GetMeshLODFadeDistances(float* first, float* second);
};

void BSFadeNode::BSFadeNode_GetMeshLODFadeDistances(float* afL1Dist, float* afL2Dist)
{
    float fscale = 1.0f;
    if ((uint8_t)(m_uFlags >> 32) & 1)
        fscale = powf(BSFadeNode_fMeshLODFadePercent, logf(level / BSFadeNode_fMeshLODFadeBound) * fInvLog2);
    uint32_t index;
    if (eMultType == 4 && GetType() == &BSTreeNode_ms_RTTI)
        index = 4;
    else
        index = 1;
    *afL1Dist = (BSShaderManager_St_bInterior ? BSFadeNode_fInteriorMeshLODLevel1Fade[index] : BSFadeNode_fMeshLODLevel1Fade[index]) * fscale;
    *afL2Dist = (BSShaderManager_St_bInterior ? BSFadeNode_fInteriorMeshLODLevel2Fade[index] : BSFadeNode_fMeshLODLevel2Fade[index]) * fscale;
}
}   // namespace ns_BSFadeNode_GetMeshLODFadeDistances

// @f4 0x1427d1aa0  bsshader/BSFadeNode.cpp:884
namespace ns_BSFadeNode_UpdateDownwardPass {
// The state shared by one pass over a collection.
struct NiUpdateData {
    bool GetChanged() const { return (Flags >> 21) & 1; }

    uint8_t unknown00[0x10];
    uint32_t Flags;
    uint32_t RenderObjects;
    int32_t FadeNodeDepth;
};

// The root of a static collection.  src: RTTI (BGSStaticCollection::RootFacade)
struct BSFadeNode {
    bool GetLocked() const { return (m_uFlags >> 29) & 1; }

    uint8_t unknown000[0x108];
    uint64_t m_uFlags;
    uint8_t unknown110[0x68];
    uint32_t kGeomArray_iSize;

    void BSFadeNode_UpdateDownwardPass(NiUpdateData* state);
};

void NiNode_UpdateDownwardPass(BSFadeNode* root, NiUpdateData* state);
void BSFadeNode_ComputeGeomArray(BSFadeNode* root);
void BSFadeNode_ClearGeomArray(BSFadeNode* root);
void BSFadeNode_MergeWorldBounds(BSFadeNode* root);

// Visits the collection; the outermost pass also refreshes it and records whether it changed.
void BSFadeNode::BSFadeNode_UpdateDownwardPass(NiUpdateData* arUpdateData)
{
    if (++arUpdateData->FadeNodeDepth == 1) {
        arUpdateData->RenderObjects = 0;
        NiNode_UpdateDownwardPass(this, arUpdateData);
        if (arUpdateData->RenderObjects == kGeomArray_iSize && !GetLocked()) {
            BSFadeNode_MergeWorldBounds(this);
        } else if (arUpdateData->RenderObjects != 0) {
            BSFadeNode_ComputeGeomArray(this);
        } else {
            BSFadeNode_ClearGeomArray(this);
            BSFadeNode_MergeWorldBounds(this);
        }
    } else {
        NiNode_UpdateDownwardPass(this, arUpdateData);
    }
    if (arUpdateData->FadeNodeDepth == 1) {
        if (arUpdateData->GetChanged()) {
            m_uFlags |= 0x200000000ull;
        } else {
            m_uFlags &= ~0x200000000ull;
        }
        arUpdateData->Flags &= ~0x200000u;
    }
    --arUpdateData->FadeNodeDepth;
}
}   // namespace ns_BSFadeNode_UpdateDownwardPass

// @f4 0x1427d1b60  bsshader/BSFadeNode.cpp:940
namespace ns_BSFadeNode_UpdateTransformAndBounds {

struct NiTFlags_unsigned___int64_NiAVObject {
    unsigned __int64 Flags;

    bool TestFlag(unsigned int bit) const { return ((Flags >> bit) & 1) != 0; }
};

struct BSFadeNode {
    char _pad[0x108];          // NiNode base (0x00-0x107)
    NiTFlags_unsigned___int64_NiAVObject m_uFlags;          // 0x108 (8 bytes: unsigned __int64 Flags)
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

// @f4 0x1427d1bf0  bsshader/BSFadeNode.cpp:960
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

// @f4 0x1427d1d40  bsshader/BSFadeNode.cpp:821
namespace ns_BSFadeNode_SetLODMultType {
struct BSFadeNode {
    char m_pad_0x0[0x11c];
    unsigned char eMultType;
    void SetLODMultType(unsigned char v);
};

void BSFadeNode::SetLODMultType(unsigned char aeMultType) { eMultType = aeMultType; }
}   // namespace ns_BSFadeNode_SetLODMultType

// @f4 0x1427d1f40  bsshader/BSFadeNode.cpp:278
class BSFlagObject {
public:
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual BSFlagObject* IsFadeNode() = 0;

    uint64_t unk08, m_kName, m_spControllers, pExtra, m_pkParent, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
    uint64_t unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, m_spCollisionObject;
    uint64_t m_uFlags; // +0x108
};

void BSFadeNode_AddMovingSoundCallback(BSFlagObject* apObj) {
    if (!apObj)
        return;
    if (((uint32_t)(apObj->m_uFlags >> 14) & 1) == 0) return;
    BSFlagObject* pfadenode = apObj->IsFadeNode();
    if (pfadenode)
        pfadenode->m_uFlags |= (1ULL << 49);
}

// @f4 0x1427d2190  bsshader/BSFadeNode.cpp:303
namespace ns_BSFadeNode_KillSDM {
struct NiRefObject;
struct Object2;

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern NiRefObject* BSFadeNode_spFadeAlpha;
extern Object2* BSFadeNode_spNullFadeNode;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
class BSFixedString;
extern BSFixedString* BSFadeNode_pFadeNodeAnimName;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void BSFadeNode_KillSDM()
{
    if (BSFadeNode_spFadeAlpha != 0)
    {
        NiRefObject* value = BSFadeNode_spFadeAlpha;
        BSFadeNode_spFadeAlpha = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    void* value7 = BSFadeNode_pFadeNodeAnimName;
    if (BSFadeNode_pFadeNodeAnimName != 0)
    {
        void* value3 = BSFadeNode_pFadeNodeAnimName;
        BSFixedString_dtor(BSFadeNode_pFadeNodeAnimName);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value3, 0);
        value7 = value3;
    }
    BSFadeNode_pFadeNodeAnimName = 0;
    if (BSFadeNode_spNullFadeNode != 0)
    {
        Object2* value8 = BSFadeNode_spNullFadeNode;
        BSFadeNode_spNullFadeNode = 0;
        if (_InterlockedDecrement((long*)&value8->m_uiRefCount) == 0)
        {
            value8->DeleteThis();
        }
    }
}
}   // namespace ns_BSFadeNode_KillSDM

// @f4 0x1427d2240  bsshader/BSFadeNode.cpp:314
namespace ns_BSFadeNode_SetupSettings {
extern float fMeshLODLevel1FadeDist_uValue_str, fMeshLODLevel2FadeDist_uValue_str, fInteriorMeshLODLevel1FadeDefault_uValue_str, fInteriorMeshLODLevel2FadeDefault_uValue_str;
extern float fMeshLODLevel1FadeTreeDefault_uValue_str, fMeshLODLevel2FadeTreeDefault_uValue_str, fMeshLODFadeScalar_uValue_str;
extern float fMeshLODFadeBoundDefault_uValue_str, fMeshLODFadePercentDefault_uValue_str, fMeshLODFadeTimeDefault_uValue_str;
extern float BSFadeNode_fMeshLODFadeTime, BSFadeNode_fMeshLODFadeBound, BSFadeNode_fMeshLODFadePercent;
extern float BSFadeNode_fMeshLODLevel1Fade[12], BSFadeNode_fMeshLODLevel2Fade[12], BSFadeNode_fInteriorMeshLODLevel1Fade[12], BSFadeNode_fInteriorMeshLODLevel2Fade[12];

// src: reasoned from mesh LOD display settings
void UpdateMeshLODFadeSettings()
{
    // Exterior levels use tree-specific distances for category four.
    BSFadeNode_fMeshLODLevel1Fade[0] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[1] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[2] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[3] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[4] = fMeshLODLevel1FadeTreeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[5] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[6] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[7] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[8] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[9] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[10] = fMeshLODLevel1FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[0] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[1] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[2] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[3] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[4] = fMeshLODLevel2FadeTreeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[5] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[6] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[7] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[8] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[9] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel2Fade[10] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;

    // Interior level two inherits the exterior distance for category eight.
    BSFadeNode_fInteriorMeshLODLevel1Fade[0] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[1] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[2] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[3] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[4] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[5] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[6] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[7] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[8] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[9] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel1Fade[10] = fInteriorMeshLODLevel1FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fMeshLODLevel1Fade[11] = -1.0f;
    BSFadeNode_fInteriorMeshLODLevel2Fade[0] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[1] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[2] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[3] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[4] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[5] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[6] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[7] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[8] = fMeshLODLevel2FadeDist_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[9] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;
    BSFadeNode_fInteriorMeshLODLevel2Fade[10] = fInteriorMeshLODLevel2FadeDefault_uValue_str * fMeshLODFadeScalar_uValue_str;

    // A positive fade time is required.
    BSFadeNode_fMeshLODFadeTime = fMeshLODFadeTimeDefault_uValue_str;
    if (!(BSFadeNode_fMeshLODFadeTime > 0.0f))
        BSFadeNode_fMeshLODFadeTime = 0.001f;
    BSFadeNode_fMeshLODFadeBound = fMeshLODFadeBoundDefault_uValue_str;
    BSFadeNode_fMeshLODFadePercent = fMeshLODFadePercentDefault_uValue_str;
}
}   // namespace ns_BSFadeNode_SetupSettings

// @f4 0x1427d24d0  bsshader/BSFadeNode.cpp:1278
namespace ns_BSFadeNode_QMeshLODLevel1Fade {
extern bool BSShaderManager_St_bInterior;
extern float BSFadeNode_fInteriorMeshLODLevel1Fade[];
extern float BSFadeNode_fMeshLODLevel1Fade[];

// Slot index of the alternate table when the flag at 0x146721bc4 is set, otherwise of the main one.
float BSFadeNode_QMeshLODLevel1Fade(int32_t aeType)
{
    if (BSShaderManager_St_bInterior) {
        return BSFadeNode_fInteriorMeshLODLevel1Fade[aeType];
    }
    return BSFadeNode_fMeshLODLevel1Fade[aeType];
}
}   // namespace ns_BSFadeNode_QMeshLODLevel1Fade

// @f4 0x1427d2500  bsshader/BSFadeNode.cpp:1285
namespace ns_BSFadeNode_QMeshLODLevel2Fade {
extern bool BSShaderManager_St_bInterior;
extern float BSFadeNode_fInteriorMeshLODLevel2Fade[];
extern float BSFadeNode_fMeshLODLevel2Fade[];

// Slot index of the alternate table when the flag at 0x146721bc4 is set, otherwise of the main one.
float BSFadeNode_QMeshLODLevel2Fade(int32_t aeType)
{
    if (BSShaderManager_St_bInterior) {
        return BSFadeNode_fInteriorMeshLODLevel2Fade[aeType];
    }
    return BSFadeNode_fMeshLODLevel2Fade[aeType];
}
}   // namespace ns_BSFadeNode_QMeshLODLevel2Fade

// @f4 0x1427d2570  bsshader/BSFadeNode.cpp:1372
namespace ns_BSFadeNode_FindParentFadeNode {
class BSFadeNode;
class NiNode;
namespace BSStringPool { struct Entry; }


class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
};

class NiObjectNET : public NiObject {
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* GetParent() const { return m_pkParent; }
    bool IsFadeNode() const { return (m_uFlags >> 14) & 1; }
    BSFadeNode* GetFadeNode() { return IsFadeNode() ? AsFadeNode() : 0; }

private:
    NiNode* m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
};

class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* object);
};

// src: PC_PDB_2019 0x1427d2570
BSFadeNode* BSFadeNode::FindParentFadeNode(NiAVObject* apObject)
{
    BSFadeNode* pfn = 0;
    while (apObject) {
        pfn = apObject->GetFadeNode();
        apObject = pfn ? 0 : apObject->GetParent();
    }
    return pfn;
}
}   // namespace ns_BSFadeNode_FindParentFadeNode

// @f4 0x1427d25f0  bsshader/BSFadeNode.cpp:1547
namespace ns_BSFadeNode_AtomicUpdateGeomArray {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class BSFadeNode
{
public:
    bool AtomicUpdateGeomArray(bool abBreak);
protected:
    void ComputeGeomArray();
public:
    bool IsFlagSet() const { return (m_uFlags >> 29) & 1; }

    char pad000[0x108];
    uint64_t m_uFlags;                   // 0x108
    char pad110[0x138 - 0x110];
    volatile long DirtyState;       // 0x138
};

// src: PC_PDB_2019 0x1427d25f0
bool BSFadeNode::AtomicUpdateGeomArray(bool abBreak)
{
    bool bResult = false;
    if (IsFlagSet())
    {
        if (_InterlockedCompareExchange(&DirtyState, 1, 0) == 0)
        {
            ComputeGeomArray();
            _InterlockedDecrement(&DirtyState);
            bResult = true;
        }
        else
        {
            uint32_t spins = 0;
            while (_InterlockedCompareExchange(&DirtyState, 0, 0) == 1)
            {
                if (spins < 10000)
                {
                    ++spins;
                    Sleep(0);
                }
                else
                    Sleep(1);
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSFadeNode_AtomicUpdateGeomArray

// @f4 0x1427d26b0  bsshader/BSFadeNode.cpp:1585
namespace ns_BSFadeNode_UpdateGeomArray {
struct Entry;

struct BSFadeNode
{
    uint8_t ownerState[0x108];
    uint64_t flags : 32;
    uint64_t extendedFlags : 32;
    uint8_t entryState[0x58];
    Entry* kGeomArray_pBuffer;
    uint64_t capacity;
    uint32_t kGeomArray_iSize;
    bool UpdateGeomArray(uint32_t count);
};

void BSFadeNode_ComputeGeomArray(BSFadeNode* owner, uint32_t count);
void BSFadeNode_ClearGeomArray(BSFadeNode* owner);
void BSFadeNode_MergeWorldBounds(BSFadeNode* owner);

bool BSFadeNode::UpdateGeomArray(uint32_t aRenderObjects)
{
    if (aRenderObjects == this->kGeomArray_iSize && !(static_cast<uint8_t>(flags >> 29) & 1))
        return false;

    if (aRenderObjects)
        BSFadeNode_ComputeGeomArray(this, aRenderObjects);
    else
    {
        BSFadeNode_ClearGeomArray(this);
        BSFadeNode_MergeWorldBounds(this);
    }
    return true;
}
}   // namespace ns_BSFadeNode_UpdateGeomArray

// @f4 0x1427d2840  bsshader/BSFadeNode.cpp:1608
namespace ns_BSFadeNode_ComputeGeomArray {
struct DoBuildGeomArray {
    void* pTopFadeNode;
    void* pGeomArray;
    uint32_t uiSize;
    uint8_t bOpenGroupedAlpha;
    uint8_t bFirstGroupedAlpha;
    uint8_t bNoSortGrouped;
};

struct BSFadeNode_FlattenedGeometryData {
    uint8_t unk00[0x18];
    uint32_t uiFlags;
};

struct BSTArray_BSFadeNode_FlattenedGeometryData {
    BSFadeNode_FlattenedGeometryData* pBuffer;
    uint8_t unk08[8];
    uint32_t iSize;
};

struct BSFadeNode {
    uint8_t unk00[0x108];
    uint64_t m_uFlags;
    uint8_t unk110[0x58];
    BSTArray_BSFadeNode_FlattenedGeometryData array;
    void ComputeGeomArray();
};

void BSFadeNode_ClearGeomArray(BSFadeNode* object);
void DoBuildGeomArray_Recurse(DoBuildGeomArray* iter, BSFadeNode* object, uint32_t arg);
void BSFadeNode_MergeWorldBounds(BSFadeNode* object);

void BSFadeNode::ComputeGeomArray()
{
    BSFadeNode_ClearGeomArray(this);
    m_uFlags |= 0x4000;

    DoBuildGeomArray buildGeomFunctor;
    buildGeomFunctor.pTopFadeNode = this;
    buildGeomFunctor.pGeomArray = &this->array;
    buildGeomFunctor.uiSize = 0;
    buildGeomFunctor.bOpenGroupedAlpha = 0;
    buildGeomFunctor.bFirstGroupedAlpha = 0;
    buildGeomFunctor.bNoSortGrouped = 0;

    DoBuildGeomArray_Recurse(&buildGeomFunctor, this, 0);

    if (buildGeomFunctor.bOpenGroupedAlpha != 0)
    {
        BSTArray_BSFadeNode_FlattenedGeometryData* array = (BSTArray_BSFadeNode_FlattenedGeometryData*)buildGeomFunctor.pGeomArray;
        uint32_t index = array->iSize - 1;
        BSFadeNode_FlattenedGeometryData* element = (BSFadeNode_FlattenedGeometryData*)((uint8_t*)array->pBuffer + ((uint64_t)index << 5));
        element->uiFlags |= 8;
    }

    m_uFlags &= 0xFFFFFFFFDFFFFFFF;
    BSFadeNode_MergeWorldBounds(this);
}
}   // namespace ns_BSFadeNode_ComputeGeomArray

// @f4 0x1427d28d0  bsshader/BSFadeNode.cpp:238
namespace ns_BSFadeNode_ClearGeomArray {
// src: PC_PDB_2019 0x1427d28d0 (declaration types; members are read and written at byte offsets)

void BSFadeNode_ClearGeomArray(uint8_t* self)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    int32_t interlockedDecrement;
    t0 = *(uint64_t *)&((fields::BSFadeNode *)self)->kGeomArray_pBuffer;
    if ((t0 != (uint64_t)0)) {
        if ((((fields::BSFadeNode *)self)->kGeomArray_iSize != 0)) {
            v0 = (t0 + (uint64_t)0x10);
            v1 = (uint64_t)((fields::BSFadeNode *)self)->kGeomArray_iSize;
            do {
                t1 = *(uint64_t*)((uint8_t*)(uint8_t*)v0);
                if ((t1 != (uint64_t)0)) {
                    interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
                    if ((interlockedDecrement == 0)) {
                        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))(t1);
                    }
                }
                v0 = (v0 + (uint64_t)0x20);
                v1 = (v1 - (uint64_t)1);
            } while ((v1 != (uint64_t)0));
            v2 = v0;
        } else {
            v2 = t0;
        }
        *(uint16_t*)((uint8_t*)(self + 0x178) + 2) = (uint16_t)0x0; *(uint16_t*)(self + 0x178) = (uint16_t)0x0;
        return;
    } else {
        ((fields::BSFadeNode *)self)->kGeomArray_iSize = 0;
        return;
    }
}
}   // namespace ns_BSFadeNode_ClearGeomArray

// @f4 0x1427d2950  bsshader/BSFadeNode.cpp:908
namespace ns_BSFadeNode_MergeWorldBounds {
// src: PC_PDB_2019 (NiBound: center and radius; Merge 0x141bc67a0), Gamebryo accessors
class NiBound
{
public:
    float GetRadius() const { return m_fRadius; }
    const NiPoint3& GetCenter() const { return m_kCenter; }
    // The center is copied member by member, as NiPoint3's operator= (kept copy 0x1400079e0) does; NiPoint3.h keeps
    // the trivial copy, which gives a different address base here.
    void SetCenterAndRadius(const NiPoint3& arCenter, float afRadius)
    {
        m_kCenter.x = arCenter.x;
        m_kCenter.y = arCenter.y;
        m_kCenter.z = arCenter.z;
        m_fRadius = afRadius;
    }
    void Merge(const NiBound* apBound);

    NiPoint3 m_kCenter;   // 0x00
    float m_fRadius;      // 0x0c
};

// src: PC_PDB_2019 (NiAVObject; only the world bound is read here)
class NiAVObject
{
public:
    void* unk00[22];       // 0x00-0xaf, not read here
    const NiBound& GetWorldBound() const { return kWorldBound; }

    NiBound kWorldBound;   // 0xb0
};

class NiNode : public NiAVObject
{
public:
    void* unkC0[16];       // 0xc0-0x13f, not read here
};

class BSGeometry : public NiAVObject
{
};

// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class BSFadeNode : public NiNode
{
public:
    // src: PC_PDB_2019 (BSFadeNode::FlattenedGeometryData, 0x20)
    struct FlattenedGeometryData
    {
        NiBound kBound;            // 0x00
        BSGeometry* pGeometry;     // 0x10
        void* unk18;               // 0x18
    };

    void MergeWorldBounds();

    void* kLightData[5];                               // 0x140 BSShaderPropertyLightData, not read here
    BSTArray<FlattenedGeometryData> kGeomArray;        // 0x168
};

// src: PC_PDB_2019 0x1427d2950
void BSFadeNode::MergeWorldBounds()
{
    kWorldBound.m_fRadius = 0.0f;
    if (kGeomArray.size)
    {
        bool bMerged = false;
        for (BSTArray<FlattenedGeometryData>::iterator it = kGeomArray.begin(), itEnd = kGeomArray.end(); it != itEnd; ++it)
        {
            NiBound* pBound = &it->kBound;
            const NiBound& rWorldBound = it->pGeometry->GetWorldBound();
            const float fRadius = rWorldBound.GetRadius();
            pBound->SetCenterAndRadius(rWorldBound.GetCenter(), fRadius);
            if (fRadius > 0.0f)
            {
                if (bMerged)
                    kWorldBound.Merge(pBound);
                else
                {
                    bMerged = true;
                    kWorldBound.SetCenterAndRadius(pBound->GetCenter(), fRadius);
                }
            }
        }
    }
}
}   // namespace ns_BSFadeNode_MergeWorldBounds

// @f4 0x1427d2a50  bsshader/BSFadeNode.cpp:1013
void NiNode_CreateObject();
void NiStream_RegisterLoader(const char*, void (*)());

void RegisterBSFadeNode()
{
    NiStream_RegisterLoader("BSFadeNode", NiNode_CreateObject);
}

// @f4 0x1427d2a70  bsshader/BSFadeNode.cpp:1019
namespace ns_UnregisterBSFadeNode {
void NiStream_UnregisterLoader(const char*);

void UnregisterBSFadeNode()
{
    NiStream_UnregisterLoader("BSFadeNode");
}
}   // namespace ns_UnregisterBSFadeNode

// @f4 0x1427d2a90  bsshader/BSFadeNode.cpp:1385
bool CheckFlag(unsigned int aFlag, unsigned int aCheck) { return (aFlag & aCheck) != 0; }

// @f4 0x1427d2aa0  bsshader/BSFadeNode.cpp:1386
// Sets or clears the mask bits in flags.
uint32_t SetFlag(uint32_t aFlag, uint32_t aSet, bool abTF)
{
    if (abTF) {
        return aFlag | aSet;
    }
    return ~aSet & aFlag;
}

// @f4 0x1427d2ac0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFadeNode_lambda_0eb890f7_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSFadeNode_lambda_0eb890f7_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}
}   // namespace ns_BSFadeNode_lambda_0eb890f7_ctor

// @f4 0x1427d2ad0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFadeNode_lambda_0eb890f7_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSFadeNode_lambda_0eb890f7_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_NiTexture* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSFadeNode_lambda_0eb890f7_operator_call

// @f4 0x1427d2b60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFadeNode_lambda_eec004f9_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSFadeNode_lambda_eec004f9_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSFadeNode_lambda_eec004f9_operator_call

// @f4 0x1427d2b80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFadeNode_lambda_eec004f9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSFadeNode_lambda_eec004f9_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSFadeNode_lambda_eec004f9_helper_func_cdecl

// @f4 0x1427d2c20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_ctor

// @f4 0x1427d2c40  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_ctor {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_ctor(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_ctor

// @f4 0x1427d2c80  bsshader/BSShaderPropertyLightData.h:41
namespace ns_BSShaderPropertyLightData_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The lights that touch one shader property.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSShaderPropertyLightData {
public:
    BSShaderPropertyLightData();

    int32_t uiLightListFence;
    uint32_t uiShadowAccumFlags;
    uint32_t uiLightListChanged;
    BSTArray lLightList;
};

// src: modding community (Buffout 4 PDB)
BSShaderPropertyLightData::BSShaderPropertyLightData() : uiLightListFence(-1), uiShadowAccumFlags(0), uiLightListChanged(0)
{
}
}   // namespace ns_BSShaderPropertyLightData_ctor

// @f4 0x1427d2cc0  bsshader/BSFadeNode.cpp:1401
namespace ns_DoBuildGeomArray_ctor {
// src: reasoned name
struct Node {
    char unknown000[0x108];
    uint64_t m_uFlags;
};

// src: reasoned name
struct BSFadeNode_FlattenedGeometryData {
    char unknown000[0x18];
    uint32_t uiFlags;
    char unknown01c[4];
};

// src: reasoned name
struct BSTArray_BSFadeNode_FlattenedGeometryData {
    BSFadeNode_FlattenedGeometryData* pBuffer;
    char unknown008[8];
    uint32_t iSize;
};

struct DoBuildGeomArray;
void DoBuildGeomArray_Recurse(DoBuildGeomArray* builder, Node* node, void* a);

// Walks a node while it is marked busy, flagging the last entry when asked.  src: reasoned name
struct DoBuildGeomArray {
    Node* pTopFadeNode;
    BSTArray_BSFadeNode_FlattenedGeometryData* pGeomArray;
    uint32_t uiSize;
    bool bOpenGroupedAlpha;
    bool bFirstGroupedAlpha;
    bool bNoSortGrouped;

    DoBuildGeomArray(Node* node, BSTArray_BSFadeNode_FlattenedGeometryData* entries);
};

DoBuildGeomArray::DoBuildGeomArray(Node* node, BSTArray_BSFadeNode_FlattenedGeometryData* entries)
    : pTopFadeNode(node), pGeomArray(entries), uiSize(0), bOpenGroupedAlpha(false), bFirstGroupedAlpha(false), bNoSortGrouped(false)
{
    node->m_uFlags |= 0x4000;
    DoBuildGeomArray_Recurse(this, node, 0);
    if (bOpenGroupedAlpha) {
        BSTArray_BSFadeNode_FlattenedGeometryData* list = this->pGeomArray;
        BSFadeNode_FlattenedGeometryData* last = list->pBuffer + (list->iSize - 1);
        last->uiFlags |= 8;
    }
    node->m_uFlags &= ~0x20000000ull;
}
}   // namespace ns_DoBuildGeomArray_ctor

// @f4 0x1427d2db0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_dtor {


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

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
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
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1427d2db0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_dtor

// @f4 0x1427d2e30  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_dtor {
struct BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator { void* pBuffer; };   // the members used here

void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_dtor(BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator* array) {
    auto bytes = reinterpret_cast<unsigned char*>(array);
    if (array->pBuffer) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_dtor

// @f4 0x1427d2e90
namespace ns_BSShaderPropertyLightData_dtor {
struct Array {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
struct BSShaderPropertyLightData {
    char pad00[0x10];
    Array lLightList;  // 10
};
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Frees the array's block, then runs the base and allocator destructors.
inline void DestroyArray(Array* array)
{
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Destroys the array at +0x10.
void BSShaderPropertyLightData_dtor(BSShaderPropertyLightData* object)
{
    DestroyArray(&object->lLightList);
}
}   // namespace ns_BSShaderPropertyLightData_dtor

// @f4 0x1427d2f20
namespace ns_BSFadeNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSFadeNode_dtor(void*, int);

void* BSFadeNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFadeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSFadeNode_scalar_deleting_dtor

// @f4 0x1427d2f80
namespace ns_BSFadeNode_FlattenedGeometryData_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct FlattenedGeometryData
{
	char pad00[0x10];
	NiRefObject* spGeometry;
};


FlattenedGeometryData* BSFadeNode_FlattenedGeometryData_scalar_deleting_dtor(FlattenedGeometryData* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p10 = apThis->spGeometry)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSFadeNode_FlattenedGeometryData_scalar_deleting_dtor

// @f4 0x1427d2ff0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_Add {
struct Object;
struct FlattenedGeometryData;
struct Elem2_0;
struct BSGeometry;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct FlattenedGeometryData
{
	unsigned int kBound_m_kCenter_x;
	unsigned int kBound_m_kCenter_y;
	unsigned int kBound_m_kCenter_z;
	unsigned int uc;
	BSGeometry* spGeometry;
	unsigned int uiFlags;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	BSGeometry* p10;
	unsigned int u18;
	char pad1c[0x4];
};

struct BSGeometry
{
	char pad00[0x8];
	volatile long m_uiRefCount;
};

unsigned int BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_Add(Object* apThis, FlattenedGeometryData* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int iindex = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x20);
	unsigned int v1 = (unsigned int)iindex;
	if ((unsigned int)iindex != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = aValue->kBound_m_kCenter_x;
	v2->u4 = aValue->kBound_m_kCenter_y;
	v2->u8 = aValue->kBound_m_kCenter_z;
	v2->uc = aValue->uc;
	v2->uc = aValue->uc;
	v2->p10 = aValue->spGeometry;
	BSGeometry* p102 = aValue->spGeometry;
	if (p102)
	{
	_InterlockedIncrement(&p102->m_uiRefCount);
	}
	v2->p10 = p102;
	v2->u18 = aValue->uiFlags;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_Add

// @f4 0x1427d3090  bscore/BSTArray.inl:731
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

// @f4 0x1427d30d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_Clear {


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
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (abFreeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_Clear

// @f4 0x1427d3150  bscore/BSTArray.inl:1188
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

// @f4 0x1427d3190  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSFadeNode {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

extern const NiPoint3 NiPoint3_ZERO;

class BSFadeNode {
public:
    struct FlattenedGeometryData {
        NiPoint3 center;
        float radius;
        BSGeometry* geometry;
        unsigned flags;

        FlattenedGeometryData() : center(NiPoint3_ZERO), radius(0.0f), geometry(0), flags(0) {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x1427d3190
void BSTArray<T, Allocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    T* ploc = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) T;
}

template void BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned, unsigned);
}   // namespace ns_BSTArray_ConstructDefaultItems_BSFadeNode

// @f4 0x1427d31f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSFadeNode {
extern "C" long _InterlockedDecrement(long volatile* value);


class BSFadeNode {
public:
    struct FlattenedGeometryData {
        NiBound kBound;
        NiPointer<BSGeometry> spGeometry;
        unsigned int uiFlags;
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
    Element* ploc = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        ploc[i].~Element();
}
}   // namespace ns_BSTArray_DestructItems_BSFadeNode

// @f4 0x1427d3290  bsshader/BSFadeNode.h:72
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

// @f4 0x1427d32a0  bsshader/ShadowSceneNode.h:392
uint32_t ShadowSceneNode_QAlwaysUpdateLights(const ShadowSceneNode* self)
{
    return static_cast<unsigned char>(self->bAlwaysUpdateLights);
}

// @f4 0x1427d32b0  gamebryo/corelibs/nimain/NiObject.h:132
namespace ns_NiUpdateData_QFadeNodeDepth {
struct NiUpdateData {
    uint64_t unk00;
    uint64_t pCamera;
    uint64_t unk10;
    int FadeNodeDepth;
    int QFadeNodeDepth();
};

int NiUpdateData::QFadeNodeDepth() {
    return FadeNodeDepth;
}
}   // namespace ns_NiUpdateData_QFadeNodeDepth

// @f4 0x1427d32c0  bsshader/BSFadeNode.h:191
extern "C" float BSFadeNode_pfFadeOutMultiplierA[];

float BSFadeNode_QFadeOutMultiplier(int32_t aeType)
{
    float val = BSFadeNode_pfFadeOutMultiplierA[aeType];
    return val;
}

// @f4 0x1427d32f0  bsshader/BSFadeNode.h:277
namespace ns_BSFadeNode_QForceNoLightingUpdate {
struct BSFadeNode {
    char pad00[0x108];
    uint64_t m_uFlags;  // 108
    uint32_t QForceNoLightingUpdate();
};

// Bit 51 of the flags at +0x108.
uint32_t BSFadeNode::QForceNoLightingUpdate()
{
    return (m_uFlags >> 51) & 1;
}
}   // namespace ns_BSFadeNode_QForceNoLightingUpdate

// @f4 0x1427d3300  bsshader/BSFadeNode.h:280
namespace ns_BSFadeNode_QMeshLODUseBoundScale {
struct BSFadeNode {
    char pad00[0x108];
    uint64_t m_uFlags;  // 108
    uint32_t QMeshLODUseBoundScale();
};

// Bit 32 of the flags at +0x108.
uint32_t BSFadeNode::QMeshLODUseBoundScale()
{
    return (m_uFlags >> 32) & 1;
}
}   // namespace ns_BSFadeNode_QMeshLODUseBoundScale

// @f4 0x1427d3310  bsshader/BSFadeNode.h:188
// mov eax, dword ptr [rip -> BSFadeNode_iMinNearDistance_uValue_str]. // src: reasoned name

extern "C" { extern int BSFadeNode_iMinNearDistance_uValue_str; }

int BSFadeNode_QMinNearDistance(void)
{
    return BSFadeNode_iMinNearDistance_uValue_str;
}

// @f4 0x1427d3320  bsshader/BSFadeNode.h:274
namespace ns_BSFadeNode_QNeedsLightingUpdate {
struct BSFadeNode {
    char pad00[0x108];
    uint64_t m_uFlags;  // 108
    uint32_t QNeedsLightingUpdate();
};

// Bit 33 of the flags at +0x108.
uint32_t BSFadeNode::QNeedsLightingUpdate()
{
    return (m_uFlags >> 33) & 1;
}
}   // namespace ns_BSFadeNode_QNeedsLightingUpdate

// @f4 0x1427d3330  gamebryo/corelibs/nimain/NiObject.h:128
namespace ns_NiUpdateData_QRenderObjects {
struct NiUpdateData {
    uint64_t unk00;
    uint64_t pCamera;
    uint32_t Flags;
    int RenderObjects;
    int QRenderObjects();
};

int NiUpdateData::QRenderObjects() {
    return RenderObjects;
}
}   // namespace ns_NiUpdateData_QRenderObjects

// @f4 0x1427d3750  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_SetSize {
struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    long m_uiRefCount;
};

struct FlattenedGeometryData
{
    uint8_t pad0[0x10];
    NiRefObject* spGeometry;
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
    bool bres = true;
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
                    NiRefObject* obj = entry->spGeometry;
                    if (obj != nullptr)
                    {
                        long newCount = _InterlockedDecrement(&obj->m_uiRefCount);
                        if (newCount == 0)
                        {
                            obj->DeleteThis();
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
            bres = true;
        }
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
            {
                bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 0x20);
            }
            else
            {
                bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, 0x20);
            }
            if (bres)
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
    if (bres)
    {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BSFadeNode_FlattenedGeometryData_BSTArrayHeapAllocator_SetSize

// @f4 0x142b4a580  bsshader/BSFadeNode.cpp:50
namespace ns_init_BSFadeNode_iMinNearDistance {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFadeNode_iMinNearDistance;   // INISetting "iFadeNodeMinNearDistance:LOD"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFadeNode_iMinNearDistance();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iFadeNodeMinNearDistance:LOD": registers it with the INISettingCollection.
// src: STRING "iFadeNodeMinNearDistance:LOD" (the key of the setting at BSFadeNode_iMinNearDistance)
void InitINISetting_iFadeNodeMinNearDistance_LOD()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFadeNode_iMinNearDistance);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFadeNode_iMinNearDistance);
}
}   // namespace ns_init_BSFadeNode_iMinNearDistance

// @f4 0x142b4a5e0  bsshader/BSFadeNode.cpp:38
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

// @f4 0x142b4a600  bsshader/BSFadeNode.cpp:77
namespace ns_init_BSFadeNode_spFadeAlpha {
void atexit_atonexit(void (*)());
void atexit_BSFadeNode_spFadeAlpha();

void init_BSFadeNode_spFadeAlpha()
{
    atexit_atonexit(atexit_BSFadeNode_spFadeAlpha);
}
}   // namespace ns_init_BSFadeNode_spFadeAlpha

// @f4 0x142b4a610  bsshader/BSFadeNode.cpp:113
namespace ns_init_BSFadeNode_spNullFadeNode {
void atexit_atonexit(void (*)());
void atexit_BSFadeNode_spNullFadeNode();

void init_BSFadeNode_spNullFadeNode()
{
    atexit_atonexit(atexit_BSFadeNode_spNullFadeNode);
}
}   // namespace ns_init_BSFadeNode_spNullFadeNode

// @f4 0x142b4a620  bsshader/BSFadeNode.cpp:73


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bMeshLODRenderAllLevels;   // INISetting "bMeshLODRenderAllLevels:LOD"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bMeshLODRenderAllLevels();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bMeshLODRenderAllLevels:LOD": registers it with the INISettingCollection.
// src: STRING "bMeshLODRenderAllLevels:LOD" (the key of the setting at bMeshLODRenderAllLevels)
void InitINISetting_bMeshLODRenderAllLevels_LOD()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bMeshLODRenderAllLevels);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bMeshLODRenderAllLevels);
}

// @f4 0x142b4a760  bsshader/BSFadeNode.cpp:1118
namespace ns_init_fInvLog2 {
extern float fInvLog2;

// Stores 1 / ln of the constant at 0x142c49180.
void init_fInvLog2()
{
    fInvLog2 = 1.0f / logf(2.0f);
}
}   // namespace ns_init_fInvLog2

// @f4 0x142c08550
namespace ns_atexit_BSFadeNode_fLODMultTrees {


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
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* BSFadeNode_spFadeAlpha;

void atexit_BSFadeNode_spFadeAlpha()
{
    NiRefObject* object = BSFadeNode_spFadeAlpha;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BSFadeNode_spFadeAlpha

// @f4 0x142c085f0
namespace ns_atexit_BSFadeNode_spNullFadeNode {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* BSFadeNode_spNullFadeNode;

void atexit_BSFadeNode_spNullFadeNode()
{
    NiRefObject* object = BSFadeNode_spNullFadeNode;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BSFadeNode_spNullFadeNode

// @f4 0x142c08610
namespace ns_atexit_bMeshLODRenderAllLevels {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bMeshLODRenderAllLevels;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bMeshLODRenderAllLevels:LOD" (the key of the setting at bMeshLODRenderAllLevels)
void DestroyINISetting_bMeshLODRenderAllLevels_LOD()
{
	bMeshLODRenderAllLevels = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bMeshLODRenderAllLevels));
	Setting_dtor(&bMeshLODRenderAllLevels);
}
}   // namespace ns_atexit_bMeshLODRenderAllLevels

// @f4 0x142c08790
namespace ns_atexit_fMeshLODFadeTimeDefault {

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
extern SettingStorage fMeshLODFadeTimeDefault;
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
    fMeshLODFadeTimeDefault.__vftable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMeshLODFadeTimeDefault));
    Setting_dtor(reinterpret_cast<Setting*>(&fMeshLODFadeTimeDefault));
}
}   // namespace ns_atexit_fMeshLODFadeTimeDefault
