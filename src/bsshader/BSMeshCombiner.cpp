// Functions of bsshader/BSMeshCombiner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "shared/BlockTree.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/TreeBlock.h"
#include "types/BSShaderMaterial.h"
#include "types/BSShaderProperty.h"
#include "types/BSLeafAnimNode.h"
#include "types/BSMeshLODTriShape.h"
#include "types/BSFadeNode.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSMeshCombiner.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "shared/Handler.h"
#include "types/MeshOffsetsEntry.h"
#include "enums/BSVisit.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"
#include "layout/BSTBTreePolicy_BSTriShape.h"
#include "layout/BSTBTreePolicy_void.h"

// @f4 0x14283b5a0  bsshader/BSMeshCombiner.cpp:142
namespace ns_BSMeshCombiner_AddLODTriShape {
struct BSMeshLODTriShape {
    uint8_t unk00[0x170];
    uint32_t uiNumPrimitivesA[3];
};

void BSMeshCombiner_AddTriShape(void* a, BSMeshLODTriShape* ctx, uint8_t flag, uint16_t index, int slot, uint32_t count, void* arg, int* out);

void BSMeshCombiner_AddLODTriShape(BSMeshCombiner* a, BSMeshLODTriShape* apShape, bool abPreserveMarkers, BSLeafAnimNode* apRootLeafAnim)
{
    int addindex = -1;
    uint16_t total = 0;
    uint32_t l = 0;
    while (l < 3) {
        uint32_t uicount = apShape->uiNumPrimitivesA[l];
        if (uicount != 0) {
            BSMeshCombiner_AddTriShape(a, apShape, abPreserveMarkers, total, (int)uicount, l, apRootLeafAnim, &addindex);
        }
        uint16_t c = (uint16_t)uicount;
        c = (uint16_t)(c + c * 2);
        total = (uint16_t)(total + c);
        ++l;
    }
}
}   // namespace ns_BSMeshCombiner_AddLODTriShape

// @f4 0x14283b650  bsshader/BSMeshCombiner.cpp:159
namespace ns_BSMeshCombiner_AddAllMeshes {
struct Localm28;
struct Local8;

struct Localm28
{
	unsigned __int64 __this;
	void* abPreserveMarkers;
	void* uitotal;
};

struct Local8
{
	unsigned int u0;
};

void BSVisit_TraverseScenegraphAVObjects_lambda_54fc6ccb(unsigned __int64, void*);

unsigned int BSMeshCombiner_AddAllMeshes(unsigned __int64 auiArg0, unsigned __int64 apObject, bool abPreserveMarkers)
{
	Localm28 kLocalm28;
	Local8 kLocal8;
	kLocalm28.__this = auiArg0;
	kLocalm28.abPreserveMarkers = &abPreserveMarkers;
	kLocalm28.uitotal = &kLocal8;
	kLocal8.u0 = 0;
	BSVisit_TraverseScenegraphAVObjects_lambda_54fc6ccb(apObject, &kLocalm28);
	return kLocal8.u0;
}
}   // namespace ns_BSMeshCombiner_AddAllMeshes

// @f4 0x14283b940  bsshader/BSMeshCombiner.cpp:205
namespace ns_BSMeshCombiner_CanCombine {
extern "C" uint64_t BSGeometry_GetVertexDesc(void* self);
extern "C" bool BSMeshCombiner_MaterialsCompatible(void* self, void* other);

struct BSTriShape {
    uint8_t unk00[0x138];
    uint8_t* unk138;
};

extern "C" bool BSMeshCombiner_CanCombine(BSTriShape* apShape0, BSTriShape* apShape1)
{
    uint64_t a = BSGeometry_GetVertexDesc(apShape0);
    uint64_t b = BSGeometry_GetVertexDesc(apShape1);
    bool same = (a == b);
    bool r = BSMeshCombiner_MaterialsCompatible(apShape0, apShape1);
    if (same && r) {
        uint8_t* p1 = apShape0->unk138;
        uint8_t* p2 = apShape1->unk138;
        uint64_t v1 = *reinterpret_cast<uint64_t*>(p1 + 0x30);
        uint64_t v2 = *reinterpret_cast<uint64_t*>(p2 + 0x30);
        uint64_t diff = v1 ^ v2;
        if ((diff & 0xfffffdffffffffffULL) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSMeshCombiner_CanCombine

// @f4 0x14283e650  bsshader/BSMeshCombiner.cpp:1039
namespace ns_BSMeshCombiner_MaterialsCompatible {


class NiAlphaProperty : public NiRefObject {
public:
    enum AlphaFunction {
        ALPHA_ONE
    };
    enum TestFunction {
        TEST_ALWAYS
    };

    char pad10[0x28 - sizeof(NiRefObject)];
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;

    bool GetAlphaBlending() const { return (m_uFlags & 0x1) != 0; }
    AlphaFunction GetSrcBlendMode() const { return static_cast<AlphaFunction>((m_uFlags >> 1) & 0xf); }
    AlphaFunction GetDestBlendMode() const { return static_cast<AlphaFunction>((m_uFlags >> 5) & 0xf); }
    bool GetAlphaTesting() const { return ((m_uFlags >> 9) & 0x1) != 0; }
    TestFunction GetTestMode() const { return static_cast<TestFunction>((m_uFlags >> 10) & 0x7); }
};

class BSTriShape : public NiRefObject {
public:
    char pad10[0x130 - sizeof(NiRefObject)];
    NiAlphaProperty* spAlphaProperty;
    BSShaderProperty* spShaderProperty;
};

class BSMeshCombiner {
public:
    static bool MaterialsCompatible(const BSTriShape* apShape0, const BSTriShape* apShape1);
};

// src: PC_PDB_2019 0x14283e650
bool BSMeshCombiner::MaterialsCompatible(const BSTriShape* apShape0, const BSTriShape* apShape1)
{
    if (apShape0->spShaderProperty->pMaterial->ComputeCRC32(0, true) !=
        apShape1->spShaderProperty->pMaterial->ComputeCRC32(0, true))
        return false;

    const NiAlphaProperty* palpha0 = apShape0->spAlphaProperty;
    const NiAlphaProperty* palpha1 = apShape1->spAlphaProperty;
    if (palpha0) {
        if (!palpha1) {
        incompat:
            return false;
        }
        if (palpha0->GetAlphaTesting() != palpha1->GetAlphaTesting())
            return false;
        if (palpha0->GetAlphaTesting() &&
            (palpha0->m_ucAlphaTestRef != palpha1->m_ucAlphaTestRef || palpha0->GetTestMode() != palpha1->GetTestMode()))
            return false;
        if (palpha0->GetAlphaBlending() != palpha1->GetAlphaBlending())
            return false;
        if (palpha0->GetAlphaBlending() &&
            (palpha0->GetSrcBlendMode() != palpha1->GetSrcBlendMode() ||
             palpha0->GetDestBlendMode() != palpha1->GetDestBlendMode()))
            return false;
    } else if (palpha1) {
        // Listing +0x00ed..+0x00f2 emits `test rdx, rdx; jne +0xe9; mov al, 1`, sharing the single
        // `xor al, al; jmp +0xf4` block at +0x00e9; plain `return false` here falls through `je +0xf6`
        // into a non-whole block (13 B <= 20 B tail-merge threshold) and duplicates `xor al, al; jmp`.
        goto incompat;
    }
    return true;
}
}   // namespace ns_BSMeshCombiner_MaterialsCompatible

// @f4 0x14283e780  bsshader/BSMeshCombiner.cpp:161
namespace ns_BSMeshCombiner_lambda_54fc6ccb_operator_call {
class BSTriShape;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVisitControl_Continue = 0,
        BSVisitControl_Stop = 1,
        BSVisitControl_StopRecurse = 2
    };
}

class NiAVObject : public NiRefObject
{
public:
    virtual void GetRTTI(); virtual void v03();
    virtual void v04(); virtual void IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual BSTriShape* IsTriShape();
};

class BSTriShape : public NiAVObject
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    uint64_t m_pkParent;
    void* pParent;
    uint64_t unk38;
    NiTransform kLocal;
    NiTransform kWorld;
    NiTransform m_kPreviousWorld;
    NiPoint3 kWorldBoundCenter;
    float fWorldBoundRadius;
    uint64_t uiUserData;
    uint64_t unk118;
    NiPoint3 kModelBound_m_kCenter;
    float fModelBoundRadius;
    void* pAlphaProperty;
    void* pShaderProperty;
    void* spSkinInstance;
    void* pRendererData;
    uint64_t uiVertexDesc;
    uint8_t ucType;
    uint8_t Registered;
    uint16_t unk15A;
    uint32_t unk15C;
    uint32_t TriangleCount;
};


class BSMeshCombiner
{
public:
    void AddTriShape(BSTriShape* apShape, bool abFlag, uint16_t ausFlags, uint32_t auiNumTris, uint32_t auiStartTri, BSLeafAnimNode* apAnimNode, uint32_t* apuiOut);
    void AddLODTriShape(BSMeshLODTriShape* apShape, bool abFlag, BSLeafAnimNode* apAnimNode);
};

struct BSMeshCombiner_LeafGeometryVisitor
{
    bool& abPreserveMarkers;
    BSLeafAnimNode*& pAnimNode;
    BSMeshCombiner* const& __this;
    uint32_t& uitotal;
};

BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_3b1d1956(BSLeafAnimNode* apNode, const BSMeshCombiner_LeafGeometryVisitor& arVisitor);

struct lambda_54fc6ccbc9d5f7f52cf768c3a8d4082c
{
    BSMeshCombiner* __this;
    bool& abPreserveMarkers;
    uint32_t& uitotal;

    BSVisit::BSVisitControl operator()(NiAVObject* ap3D) const;
};

// src: PC_PDB_2019 0x14283e780
BSVisit::BSVisitControl lambda_54fc6ccbc9d5f7f52cf768c3a8d4082c::operator()(NiAVObject* ap3D) const
{
    BSVisit::BSVisitControl eRet = BSVisit::BSVisitControl_Continue;
    if (BSFadeNode* pFadeNode = ap3D->IsFadeNode())
    {
        if (BSLeafAnimNode* pAnimNode = pFadeNode->IsLeafAnimNode())
        {
            eRet = BSVisit::BSVisitControl_StopRecurse;
            BSMeshCombiner_LeafGeometryVisitor kVisitor = { abPreserveMarkers, pAnimNode, __this, uitotal };
            BSVisit_TraverseScenegraphGeometries_lambda_3b1d1956(pAnimNode, kVisitor);
        }
    }
    else if (BSTriShape* pshape = ap3D->IsTriShape())
    {
        if (pshape->ucType == 5)
        {
            __this->AddLODTriShape(reinterpret_cast<BSMeshLODTriShape*>(pshape), abPreserveMarkers, 0);
        }
        else
        {
            __this->AddTriShape(pshape, abPreserveMarkers, 0, pshape->TriangleCount, 0, 0, 0);
        }
        ++uitotal;
    }
    return eRet;
}
}   // namespace ns_BSMeshCombiner_lambda_54fc6ccb_operator_call

// @f4 0x14283e890  bsshader/BSMeshCombiner.cpp:172
namespace ns_BSMeshCombiner_lambda_3b1d1956_operator_call {

struct NiObject {
    virtual void Vfunc0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Vfunc3();
    virtual void Vfunc4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual BSMeshLODTriShape* IsTriShape();
};

void BSMeshCombiner_AddLODTriShape(Handler* handler, BSMeshLODTriShape* target, uint8_t mode, void* arg);
void BSMeshCombiner_AddTriShape(Handler* handler, BSMeshLODTriShape* target, uint8_t mode, void* arg, uint32_t amount, uint32_t zero, void* extra, void* none);

struct Captures {
    uint8_t* abPreserveMarkers;
    void** pAnimNode;
    Handler** __this;
    int* uitotal;
};

int BSMeshCombiner_lambda_3b1d1956_operator_call(Captures* c, NiObject* apGeometry) {
    BSMeshLODTriShape* target = apGeometry->IsTriShape();
    if (target) {
        if (target->ucType == 5)
            BSMeshCombiner_AddLODTriShape(*c->__this, target, *c->abPreserveMarkers, *c->pAnimNode);
        else
            BSMeshCombiner_AddTriShape(*c->__this, target, *c->abPreserveMarkers, 0, target->TriangleCount, 0, *c->pAnimNode, 0);
        ++*c->uitotal;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSMeshCombiner_lambda_3b1d1956_operator_call

// @f4 0x14283e940  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSMeshCombiner_lambda_a07f230e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSMeshCombiner_lambda_a07f230e_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiTexture* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BSMeshCombiner_lambda_a07f230e_operator_call

// @f4 0x14283e9c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSMeshCombiner_lambda_66e64f9f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BSMeshCombiner_lambda_66e64f9f_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BSMeshCombiner_lambda_66e64f9f_operator_call

// @f4 0x14283ea50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMeshCombiner_lambda_8b4ae039_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSMeshCombiner_lambda_8b4ae039_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSMeshCombiner_lambda_8b4ae039_operator_call

// @f4 0x14283ea70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMeshCombiner_lambda_8b4ae039_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSMeshCombiner_lambda_8b4ae039_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSMeshCombiner_lambda_8b4ae039_helper_func_cdecl

// @f4 0x14283eac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMeshCombiner_lambda_28b91b8e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSMeshCombiner_lambda_28b91b8e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSMeshCombiner_lambda_28b91b8e_operator_call

// @f4 0x14283eae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMeshCombiner_lambda_28b91b8e_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BSMeshCombiner_lambda_28b91b8e_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSMeshCombiner_lambda_28b91b8e_helper_func_cdecl

// @f4 0x14283eb10  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_BSTriShape {
extern void BSTBTreePolicy_ClearNode_BSTriShape(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BSTriShape(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BSTriShape(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* pavail = *reinterpret_cast<uint8_t**>(base + 0x18); pavail != nullptr; ) {
            uint8_t* pcurr = pavail;
            pavail = *reinterpret_cast<uint8_t**>(pavail + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, pcurr);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSTriShape

// @f4 0x14283eb70  bscore/bstbtree.h:359
extern void BSTBTreePolicy_ClearNode_MeshOffsetsEntry(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_MeshOffsetsEntry(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_MeshOffsetsEntry(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* pavail = *reinterpret_cast<uint8_t**>(base + 0x18); pavail != nullptr; ) {
            uint8_t* pcurr = pavail;
            pavail = *reinterpret_cast<uint8_t**>(pavail + 0x40);
            BSTObjectArenaScrapAlloc_Deallocate(self, pcurr);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}

// @f4 0x14283ebd0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BSTriShape {
struct BSTBTreePolicy_Node;

struct BSTBTreePolicy {
    char field_00[0xc];
    int uiAllocatedSize;
    char field_10[8];
    BSTBTreePolicy_Node* pAvailNodes;
};

struct BSTBTreePolicy_Node {
    char field_00[0x30];
    BSTBTreePolicy_Node* pNodes[7];
    unsigned int uiUsedEntries;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* owner, BSTBTreePolicy_Node* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_BSTriShape(BSTBTreePolicy* owner, BSTBTreePolicy_Node** appNode, void* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_Node* pnode = *appNode;
    if (pnode != 0) {
        unsigned int uientry = pnode->uiUsedEntries;
        if (uientry != 0) {
            BSTBTreePolicy_Node** ppcurr = pnode->pNodes;
            do {
                BSTBTreePolicy_ClearNode_BSTriShape(owner, ppcurr, arFunctor, abFreeMemory);
                ++ppcurr;
                --uientry;
            } while (uientry != 0);
            BSTBTreePolicy_ClearNode_BSTriShape(owner, ppcurr, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, pnode);
            owner->uiAllocatedSize -= 6;
        } else {
            pnode->pNodes[0] = owner->pAvailNodes;
            pnode->uiUsedEntries = 0;
            owner->pAvailNodes = pnode;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSTriShape

// @f4 0x14283ecb0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_MeshOffsetsEntry {
struct Node {
    uint8_t unk00[0x40];
    union {
        Node* children[5];
        Node* next;
    };
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy;
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* self, void* node);

struct BSTBTreePolicy {
    uint64_t pScrapHeap;
    uint32_t uiActiveEntry;
    int32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

    void BSTBTreePolicy_ClearNode_MeshOffsetsEntry(Node*& nodeRef, void* scratch, bool releaseMem);
};

void BSTBTreePolicy::BSTBTreePolicy_ClearNode_MeshOffsetsEntry(Node*& appNode, void* arFunctor, bool abFreeMemory) {
    Node* pnode = appNode;
    if (pnode != nullptr) {
        uint32_t uientry = pnode->uiUsedEntries;
        if (uientry != 0) {
            Node** p = pnode->children;
            do {
                BSTBTreePolicy_ClearNode_MeshOffsetsEntry(*p, arFunctor, abFreeMemory);
                ++p;
            } while (--uientry != 0);
            BSTBTreePolicy_ClearNode_MeshOffsetsEntry(*p, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(this, pnode);
            uiAllocatedSize -= 4;
            appNode = nullptr;
            return;
        }
        pnode->next = pAvailNodes;
        pnode->uiUsedEntries = 0;
        pAvailNodes = pnode;
        appNode = nullptr;
        return;
    }
    appNode = nullptr;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_MeshOffsetsEntry

// @f4 0x14283ede0  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_BSTObjectArenaScrapAlloc {
struct MeshOffsetsEntry {
    const void *key;
    unsigned short value;
    MeshOffsetsEntry() : key(0), value(0) {}
    MeshOffsetsEntry& operator=(const MeshOffsetsEntry& rhs) {
        key = rhs.key;
        value = rhs.value;
        return *this;
    }
};

extern bool BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, const void *const &arKey, unsigned short const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<const void *, unsigned short, MeshOffsetsEntry,
                       BSTObjectArenaScrapAlloc, 128, false> MeshOffsetsTree;
template <>
class BSTBTreePolicy<const void *, unsigned short, MeshOffsetsEntry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef MeshOffsetsEntry Entry;
    struct Node {
        Entry keys[4];
        Node *children[5];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const void *const &arKey, const unsigned short &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x14283ede0
bool MeshOffsetsTree::InsertEntry(Node *&arpNode, const void *const &arKey, const unsigned short &arValue,
                          unsigned short &arPreviousValue, bool abRequireUnique)
{
    Node *pnode = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<unsigned short> pvhid(arPreviousValue);
    bool bresult = BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect(this, pnode, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaScrapAlloc_Allocate(this, 128));
            uiAllocatedSize += 4;
        }
        root->size = 1;
        root->children[0] = pnode;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return bresult;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_BSTObjectArenaScrapAlloc

// @f4 0x14283eed0  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect {
typedef unsigned __int64 Key;
typedef unsigned short Value;
struct MeshOffsetsEntry {
  Key pKey;
  Value usValue;
  MeshOffsetsEntry() : pKey(0), usValue(0) {}
  MeshOffsetsEntry(const MeshOffsetsEntry &rhs) : pKey(rhs.pKey), usValue(rhs.usValue) {}
};
struct BSTBTreePolicy_Node {
  MeshOffsetsEntry Entries[4];
  BSTBTreePolicy_Node *pNodes[5];
  unsigned uiUsedEntries;
};
struct Tree;
struct BSTBTreePolicy_EntryAccum {
  MeshOffsetsEntry Entry;
  BSTBTreePolicy_Node *pNode;
  BSTBTreePolicy_EntryAccum() : pNode(0) {}
};
struct BSTBTreePolicy_PreviousValueInvokedDetect {
  Value *rHandler;
  unsigned uiUniqueKey;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_MeshOffsetsEntry(BSTBTreePolicy_EntryAccum *, BSTBTreePolicy_Node *, unsigned);
extern void BSTBTreePolicy_MoveToNode_MeshOffsetsEntry(BSTBTreePolicy_Node *, unsigned, BSTBTreePolicy_Node *, unsigned, unsigned);
extern BSTBTreePolicy_Node *BSTBTreePolicy_NewNode_MeshOffsetsEntry(Tree *);
inline void putEntry(BSTBTreePolicy_Node *page, unsigned index, const BSTBTreePolicy_EntryAccum &p) {
  new (page->Entries + index) MeshOffsetsEntry(p.Entry);
  page->pNodes[index + 1] = p.pNode;
}
extern void BSTBTreePolicy_ShiftRight_MeshOffsetsEntry(BSTBTreePolicy_Node *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect(Tree *tree, BSTBTreePolicy_Node *apNode, unsigned &aruiHeightModified,
                   BSTBTreePolicy_EntryAccum &arAccum, const Key &arKey, const Value &arValue,
                   BSTBTreePolicy_PreviousValueInvokedDetect &arPreviousValue, bool abRequireUnique) {
  unsigned index = 0;
  unsigned uiused = apNode->uiUsedEntries;
  unsigned uileft = 0, last = uiused;
  if (uiused) {
    do {
      unsigned mid = (uileft + last) / 2;
      if (arKey <= apNode->Entries[mid].pKey)
        last = mid;
      else
        uileft = mid + 1;
    } while (uileft < last);
    if (last < uiused && apNode->Entries[last].pKey == arKey) {
      *arPreviousValue.rHandler = apNode->Entries[last].usValue;
      arPreviousValue.uiUniqueKey = 0;
      if (!abRequireUnique) {
        apNode->Entries[last].usValue = arValue;
        return true;
      }
      return false;
    }
  }
  BSTBTreePolicy_EntryAccum accum;
  if (apNode->pNodes[last]) {
    bool success = BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect(tree, apNode->pNodes[last], aruiHeightModified, accum, arKey,
                                 arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return success;
  } else {
    accum.Entry.pKey = arKey;
    accum.Entry.usValue = arValue;
    aruiHeightModified = 1;
  }
  if (uiused < 4) {
    BSTBTreePolicy_ShiftRight_MeshOffsetsEntry(apNode, last, uiused);
    putEntry(apNode, last, accum);
    apNode->uiUsedEntries = uiused + 1;
    aruiHeightModified = 0;
  } else {
    BSTBTreePolicy_Node *pnewNode = BSTBTreePolicy_NewNode_MeshOffsetsEntry(tree);
    if (last < 2) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry_MeshOffsetsEntry(&arAccum, apNode, 1);
      unsigned move = 1 - last;
      if (move) {
        size_t bytes = move * sizeof(MeshOffsetsEntry);
        memmove_s(apNode->Entries + last + 1, bytes, apNode->Entries + last, bytes);
        bytes = move * sizeof(BSTBTreePolicy_Node *);
        memmove_s(apNode->pNodes + 2 + last, bytes, apNode->pNodes + 1 + last,
                  bytes);
      }
      putEntry(apNode, last, accum);
      memcpy_s(pnewNode->Entries, 2 * sizeof(MeshOffsetsEntry), apNode->Entries + 2,
               2 * sizeof(MeshOffsetsEntry));
      memcpy_s(pnewNode->pNodes + 1, 2 * sizeof(BSTBTreePolicy_Node *), apNode->pNodes + 3,
               2 * sizeof(BSTBTreePolicy_Node *));
    } else {
      unsigned distance = last - 2;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_MeshOffsetsEntry(&arAccum, apNode, 2);
        BSTBTreePolicy_MoveToNode_MeshOffsetsEntry(pnewNode, 0, apNode, 3, distance - 1);
        putEntry(pnewNode, distance - 1, accum);
        index = distance;
      } else
        arAccum = accum;
      if (index < 2)
        BSTBTreePolicy_MoveToNode_MeshOffsetsEntry(pnewNode, index, apNode, 2 + index, 2 - index);
    }
    apNode->uiUsedEntries = 2;
    pnewNode->uiUsedEntries = 2;
    pnewNode->pNodes[0] = arAccum.pNode;
    arAccum.pNode = pnewNode;
  }
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect

// @f4 0x14283f230  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_BSTriShape_PreviousValueInvokedDetect {
class BSTriShape;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSTriShape const *, BSTriShape const *,
                       BSTScrapSet<BSTriShape const *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BSTriShapeScrapTree;

template <>
class BSTBTreePolicy<BSTriShape const *, BSTriShape const *,
                     BSTScrapSet<BSTriShape const *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BSTriShape const *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_BSTriShape(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_BSTriShape(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the BSTriShape const * scrap set.
template <>
bool BSTriShapeScrapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum, const Key &arKey,
    const Key &arValue, PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned uiused = apNode->size;
  unsigned uileft = 0, hi = uiused;
  while (uileft < hi) {
    const unsigned mid = (uileft + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      uileft = mid + 1;
  }
  if (hi < uiused && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  EntryAccum accum;
  accum.right = 0;
  Node *pnextNode = apNode->children[hi];
  if (pnextNode) {
    bool ok = InsertEntry(pnextNode, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.entry.key = arKey;
    aruiHeightModified = 1;
  }
  if (uiused < Capacity) {
    apNode->BSTBTreePolicy_ShiftRight_BSTriShape(hi, uiused);
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    apNode->size = uiused + 1;
    aruiHeightModified = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    arAccum.AdoptNodeEntry(apNode, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
    }
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             apNode->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      arAccum.AdoptNodeEntry(apNode, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BSTriShape(0, apNode, Half + 1, prefix);
      new (right->keys + prefix) Entry(accum.entry);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      arAccum.entry.key = accum.entry.key;
      arAccum.right = accum.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_BSTriShape(dest, apNode, Half + dest, Half - dest);
  }
  apNode->size = Half;
  right->size = Half;
  right->children[0] = arAccum.right;
  arAccum.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSTriShape_PreviousValueInvokedDetect

// @f4 0x14283f510  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_BSTriShape_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int uiUsedEntries;              // +0x68
};

struct BSTBTreePolicy {
    char pad00[0x08];     // Q4 debt
    int uiActiveEntry;               // +0x08
    int uiAllocatedSize;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* pAvailNodes;   // +0x18
};

struct BSTBTreePolicy_EntryAccum {
    void* Entry;
    void* pNode;
};

struct BSTBTreePolicy_PreviousValueInvokedDetect {
    uint64_t rHandler;
    int uiUniqueKey;
};

extern bool BSTBTreePolicy_InsertEntry_BSTriShape_PreviousValueInvokedDetect(BSTBTreePolicy*, Node*, int*, BSTBTreePolicy_EntryAccum*, void*, void*, BSTBTreePolicy_PreviousValueInvokedDetect*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy*, int);

bool BSTBTreePolicy_InsertEntry_BSTriShape_BSTScrapSet(BSTBTreePolicy* self, Node** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node* pnode = *arpNode;
    BSTBTreePolicy_EntryAccum accum;
    accum.pNode = 0;
    int uiheightModified = 0;
    BSTBTreePolicy_PreviousValueInvokedDetect pvhid;
    pvhid.rHandler = arPreviousValue;
    pvhid.uiUniqueKey = 1;
    bool bresult = BSTBTreePolicy_InsertEntry_BSTriShape_PreviousValueInvokedDetect(self, pnode, &uiheightModified, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified != 0) {
        Node* n = self->pAvailNodes;
        if (n != 0) {
            self->pAvailNodes = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->uiAllocatedSize += 6;
        }
        n->uiUsedEntries = 1;
        n->f30 = pnode;
        n->f00 = accum.Entry;
        n->f38 = accum.pNode;
        *arpNode = n;
    }
    self->uiActiveEntry += pvhid.uiUniqueKey;
    return bresult;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSTriShape_BSTScrapSet

// @f4 0x14283f5f0  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_MeshOffsetsEntry {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_BSTObjectArenaScrapAlloc(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct BSTBTreePolicy_Node {
    char pad_a[0x40];
    BSTBTreePolicy_Node *next;
    char pad_b[0x20];
    unsigned int uiUsedEntries;
};

// Owner holding the active slot and the free list head.
struct BSTBTreePolicy {
    char pad_a[0xc];
    unsigned int uiAllocatedSize;
    BSTBTreePolicy_Node *pRoot;
    BSTBTreePolicy_Node *pAvailNodes;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch(BSTBTreePolicy *pool, unsigned long long arKey,
                             unsigned long long arValue, unsigned long long arPreviousValue, bool abRequireUnique) {
    if (pool->pRoot == 0) {
        BSTBTreePolicy_Node *node = pool->pAvailNodes;
        if (node != 0) {
            pool->pAvailNodes = node->next;
        } else {
            node = (BSTBTreePolicy_Node *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->uiAllocatedSize += 0x4;
        }
        node->uiUsedEntries = 0;
        pool->pRoot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_BSTObjectArenaScrapAlloc(pool, (void *)&pool->pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_MeshOffsetsEntry

// @f4 0x14283f690  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSTriShape {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy {
    char field_00[0xc];
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSTriShape_BSTScrapSet(BSTBTreePolicy* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BSTriShape(BSTBTreePolicy* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->pRoot) {
        Node* node = pool->pAvailNodes;
        if (node) {
            pool->pAvailNodes = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 0;
        pool->pRoot = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BSTriShape_BSTScrapSet(pool, &pool->pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSTriShape

// @f4 0x14283f730  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSStaticTriShapeDB_CpuBuffer {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSStaticTriShapeDB_CpuBuffer(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSStaticTriShapeDB_CpuBuffer

// @f4 0x14283f7f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSGraphics_TriShape {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSGraphics_TriShape(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSGraphics_TriShape

// @f4 0x14283f8b0  bscore/bstbtree.h:280
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_ushort {
void BSTBTreePolicy_InsertEntryAtRoot_MeshOffsetsEntry(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_ushort(void* first, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_MeshOffsetsEntry(first, arKey, arValue, arPreviousValue, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_ushort

// @f4 0x14283f8d0  bscore/bstbtree.h:280
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_NoOpFunctor {
void BSTBTreePolicy_InsertEntryAtRoot_BSTriShape(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_NoOpFunctor(void* first, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSTriShape(first, arKey, arValue, arPreviousValue, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_NoOpFunctor

// @f4 0x14283f8f0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_54fc6ccb {
struct TraversalVisitor;

int BSMeshCombiner_lambda_54fc6ccb_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_54fc6ccb(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        result = BSMeshCombiner_lambda_54fc6ccb_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* pnode = apAVObject->GetChildren();
            if (pnode) {
                unsigned int icount = pnode->childCount;
                for (; i < icount && result != 1; ++i) {
                    TraversalNode* child = static_cast<TraversalNode*>(pnode->children[i]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_54fc6ccb(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_54fc6ccb

// @f4 0x14283f9c0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_3b1d1956 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** m_kChildren_m_pBase;    // 0x128
    uint16_t m_kChildren_m_usMaxSize;              // 0x130
    uint16_t m_kChildren_m_usSize;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSMeshCombiner_lambda_3b1d1956_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_3b1d1956(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = BSVisit::Continue;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = BSMeshCombiner_lambda_3b1d1956_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->m_kChildren_m_usSize;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == BSVisit::Stop)
                    break;
                NiAVObject* child = pnode->m_kChildren_m_pBase[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_3b1d1956(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_3b1d1956

// @f4 0x14283fa90  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ShapeData {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_ShapeData: construct the array allocator and base, then return it.
void* BSTArray_ctor_ShapeData(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_ShapeData

// @f4 0x14283fab0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_ctor

// @f4 0x14283fb10  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BSTriShape {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BSTriShape(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BSTriShape

// @f4 0x14283fb60  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_MeshOffsetsEntry {
// Base initializer: stores the resolved base pointer at offset 0 of the object.
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* self);

// Allocates a block of the given byte size through the object's base allocator.
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* self, unsigned int size);

// Layout of the object this routine constructs.
struct BSTBTree {
    void* pScrapHeap;
    int uiActiveEntry;
    int uiAllocatedSize;
    void* pRoot;
    void* pAvailNodes;
};

// Stand-in layout of the allocated block, with named fields at the two offsets
// this routine initializes.
struct BSTBTreePolicy_Node {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* field40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    int uiUsedEntries;
};

BSTBTree* BSTBTree_ctor_MeshOffsetsEntry(BSTBTree* self) {
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->uiAllocatedSize = 4;
    self->uiActiveEntry = 0;
    self->pRoot = nullptr;
    self->pAvailNodes = nullptr;
    BSTBTreePolicy_Node* block = (BSTBTreePolicy_Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
    block->uiUsedEntries = 0;
    block->field40 = nullptr;
    self->pRoot = block;
    return self;
}
}   // namespace ns_BSTBTree_ctor_MeshOffsetsEntry

// @f4 0x14283fbb0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BSTriShape {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BSTriShape(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSTriShape

// @f4 0x14283fc00  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_MeshOffsetsEntry {
struct Node {
    char pad0[0x40];
    void* f40;
    char pad1[0x20];
    int uiUsedEntries;
};

struct BSTBTreePolicy {
    void BSTObjectArenaScrapAllocBase_ctor() throw();
    Node* BSTObjectArenaScrapAlloc_Allocate(uint32_t size) throw();
    char pad[8];
    int uiActiveEntry;
    int uiAllocatedSize;
    Node* pRoot;
    void* pAvailNodes;
};

BSTBTreePolicy* BSTBTreePolicy_ctor_MeshOffsetsEntry(BSTBTreePolicy* self) {
    self->BSTObjectArenaScrapAllocBase_ctor();
    self->uiAllocatedSize = 4;
    self->uiActiveEntry = 0;
    self->pRoot = 0;
    self->pAvailNodes = 0;
    Node* n = self->BSTObjectArenaScrapAlloc_Allocate(0x80);
    n->uiUsedEntries = 0;
    n->f40 = 0;
    self->pRoot = n;
    return self;
}
}   // namespace ns_BSTBTreePolicy_ctor_MeshOffsetsEntry

// @f4 0x14283fd10  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSTriShape {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BSTriShape(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BSTriShape

// @f4 0x14283fd60  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_MeshOffsetsEntry {
struct BSTBTreePolicy_Node
{
    uint8_t unknown000[0x40];
    void* unknown040;
    uint8_t unknown048[0x20];
    uint32_t uiUsedEntries;
};

struct BSTHashMapBase
{
    uint8_t unknown000[0x8];
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    void* pAvailNodes;
};

void BSTObjectArenaScrapAllocBase_ctor(BSTHashMapBase* object);
BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTHashMapBase* object, uint32_t size);

BSTHashMapBase* BSTHashMapBase_ctor_MeshOffsetsEntry(BSTHashMapBase* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->uiAllocatedSize = 4;
    object->uiActiveEntry = 0;
    object->pRoot = nullptr;
    object->pAvailNodes = nullptr;
    BSTBTreePolicy_Node* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->uiUsedEntries = 0;
    result->unknown040 = nullptr;
    object->pRoot = result;
    return object;
}
}   // namespace ns_BSTHashMapBase_ctor_MeshOffsetsEntry

// @f4 0x14283feb0  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_BSTriShape_ctor {
struct BSTBTreePolicy_Node
{
    char pad00[0x30];
    void* next;
    char pad38[0x30];
    int uiUsedEntries;
};

struct BSTScrapSet_BSTriShape_ptr
{
    void* Map_pScrapHeap;
    int Map_uiActiveEntry;
    int Map_uiAllocatedSize;
    BSTBTreePolicy_Node* Map_pRoot;
    void* Map_pAvailNodes;
};

void BSTObjectArenaScrapAllocBase_ctor(BSTScrapSet_BSTriShape_ptr* pool);
BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTScrapSet_BSTriShape_ptr* pool, int size);

// src: reasoned name (initializes pool fields then allocates the first block)
BSTScrapSet_BSTriShape_ptr* InitBlockPoolWithFirstBlock(BSTScrapSet_BSTriShape_ptr* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->Map_uiAllocatedSize = 6;
    pool->Map_uiActiveEntry = 0;
    pool->Map_pRoot = 0;
    pool->Map_pAvailNodes = 0;
    BSTBTreePolicy_Node* block = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
    block->uiUsedEntries = 0;
    block->next = 0;
    pool->Map_pRoot = block;
    return pool;
}
}   // namespace ns_BSTScrapSet_BSTriShape_ctor

// @f4 0x14283ff20  bsshader/BSMeshCombinerUtility.h:132
namespace ns_BSMeshCombinerUtility_AutoBuffer_ctor {
struct AutoBuffer { void* pBuffer; };   // the members used here

void* BSMeshCombinerUtility_TryScrapAlloc(uint32_t id);

// Stores the object BSMeshCombinerUtility_TryScrapAlloc finds for the id.
void** BSMeshCombinerUtility_AutoBuffer_ctor(AutoBuffer* result, uint32_t aSize)
{
    result->pBuffer = BSMeshCombinerUtility_TryScrapAlloc(aSize);
    return reinterpret_cast<void**>(result);
}
}   // namespace ns_BSMeshCombinerUtility_AutoBuffer_ctor

// @f4 0x14283ff40  bsshader/BSPackedCombinedGeomDataExtra.h:70
namespace ns_BSPackedCombinedGeomDataExtra_ctor {
// src: PC_PDB_2019 0x14283ff40
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);

extern BSFixedString BSPackedCombinedGeomDataExtra_TagS;
extern unsigned int BSTScatterTableKernel_deadbeef_BSStaticTriShapeDB;
extern unsigned int BSTScatterTableKernel_deadbeef_TriShape;

class NiExtraData
{
public:
    NiExtraData(const BSFixedString& kName);
    virtual void unused();
    char pad08[0x10];
};

struct ScatterTable
{
    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    ScatterTable(void* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(0) {}
};

struct Array
{
    void* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    Array()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&uiSize);
    }
};

struct PtrPair
{
    void* p90;
    void* p98;
    PtrPair() : p90(nullptr), p98(nullptr) {}
};

struct FlagByte
{
    bool b;
    FlagByte() : b(true) {}
};

class BSPackedCombinedGeomDataExtra : public NiExtraData
{
public:
    BSPackedCombinedGeomDataExtra();
    ScatterTable DataMap;
    ScatterTable SrcDataMap;
    Array ShapeDataA;
    PtrPair kPtrPair;
    void* pFieldA0;
    FlagByte bOwnShapeData;
};

BSPackedCombinedGeomDataExtra::BSPackedCombinedGeomDataExtra()
    : NiExtraData(BSPackedCombinedGeomDataExtra_TagS), DataMap(&BSTScatterTableKernel_deadbeef_BSStaticTriShapeDB), SrcDataMap(&BSTScatterTableKernel_deadbeef_TriShape)
{
    pFieldA0 = nullptr;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ctor

// @f4 0x14283ffe0  bsshader/BSMeshCombiner.h:70
namespace ns_BSMeshCombiner_DescEntry_ctor {
// src: PC_PDB_2019 0x14283ffe0
void BSTArrayBase_ctor(void* self);
void BSTArrayHeapAllocator_ctor(void* self);
struct Alloc { uint64_t pBuffer; };
struct ArrayBase { uint64_t x; };
struct Elem { Alloc alloc; uint64_t pad; ArrayBase base; };
struct DescEntry {
    uint64_t uldesc;
    Elem shapes[3];
    uint32_t uiNumVerts;
    float fExtraLeafAnimData[2];
    bool bHasExtraLeafAnimData;
    DescEntry();
};
DescEntry::DescEntry()
{
    uldesc = 0;
    Elem* p = shapes;
    for (int i = 2; i >= 0; --i) {
        BSTArrayHeapAllocator_ctor(&p->alloc);
        BSTArrayBase_ctor(&p->base);
        ++p;
    }
    uiNumVerts = 0;
    bHasExtraLeafAnimData = false;
    fExtraLeafAnimData[0] = 0;
    fExtraLeafAnimData[1] = 0;
}
}   // namespace ns_BSMeshCombiner_DescEntry_ctor

// @f4 0x142840110  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ShapeData {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ShapeData();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor_ShapeData()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ShapeData

// @f4 0x1428401b0  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BSTriShape {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy;
extern "C" void BSTBTreePolicy_ClearNode_BSTriShape(BSTBTreePolicy* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(BSTBTreePolicy* self);

struct BSTBTreePolicy {
    uint64_t pScrapHeap;
    uint32_t uiActiveEntry;
    int32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

    void BSTBTreePolicy_dtor_BSTriShape();
};

void BSTBTreePolicy::BSTBTreePolicy_dtor_BSTriShape() {
    Node* r = pRoot;
    if (r != nullptr) {
        uint32_t n = r->uiUsedEntries;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_BSTriShape(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_BSTriShape(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        uiAllocatedSize -= 6;
    }
    pRoot = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = pAvailNodes; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    uiActiveEntry = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BSTriShape

// @f4 0x142840270  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_MeshOffsetsEntry {
struct Node {
    uint8_t unk00[0x40];
    union {
        void* children[5];
        Node* next;
    };
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy;
extern "C" void BSTBTreePolicy_ClearNode_MeshOffsetsEntry(BSTBTreePolicy* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(BSTBTreePolicy* self);

struct BSTBTreePolicy {
    uint64_t pScrapHeap;
    uint32_t uiActiveEntry;
    int32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

    void BSTBTreePolicy_dtor_MeshOffsetsEntry();
};

void BSTBTreePolicy::BSTBTreePolicy_dtor_MeshOffsetsEntry() {
    Node* r = pRoot;
    if (r != nullptr) {
        uint32_t n = r->uiUsedEntries;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_MeshOffsetsEntry(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_MeshOffsetsEntry(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        uiAllocatedSize -= 4;
    }
    pRoot = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = pAvailNodes; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    uiActiveEntry = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_MeshOffsetsEntry

// @f4 0x1428403d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSStaticTriShapeDB {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSStaticTriShapeDB(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSStaticTriShapeDB(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSStaticTriShapeDB(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSStaticTriShapeDB

// @f4 0x142840490  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TriShape {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TriShape(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TriShape(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TriShape(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TriShape

// @f4 0x142840780
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSStaticTriShapeDB(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1428407d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TriShape {
struct BSTScatterTableEntry_BSGraphics_TriShape_ptr_unsigned_int { char pad00[0x10]; BSTScatterTableEntry_BSGraphics_TriShape_ptr_unsigned_int* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TriShape(BSTScatterTableEntry_BSGraphics_TriShape_ptr_unsigned_int* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TriShape

// @f4 0x142840820
namespace ns_BSPackedCombinedGeomDataExtra_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPackedCombinedGeomDataExtra_dtor(void*, int);

void* BSPackedCombinedGeomDataExtra_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPackedCombinedGeomDataExtra_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPackedCombinedGeomDataExtra_scalar_deleting_dtor

// @f4 0x142840880
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSTriShape {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_BSTriShape(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSTriShape

// @f4 0x1428408d0
namespace ns_MeshOffsetsEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MeshOffsetsEntry_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_MeshOffsetsEntry_scalar_deleting_dtor

// @f4 0x142840920  bscore/BSTArray.inl:616
namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Add {
// Constructors of the two parts of a BSTArray sub-object (not declared in the shared header yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Virtual tables of the array's allocator functor and of its base interface.
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// One BSTArray<ShapeEntry, BSTArrayHeapAllocator> of the descriptor entry.
struct DescShapeArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    __forceinline void Init() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// BSMeshCombiner::DescEntry  src: PDB 1.10.155
struct DescEntry {
    unsigned __int64 uldesc;
    DescShapeArray shapes[3];
    unsigned int uiNumVerts;
    float fExtraLeafAnimData[2];
    bool bHasExtraLeafAnimData;

    __forceinline void Init() {
        uldesc = 0;
        DescShapeArray* pShape = shapes;
        for (int n = 2; n >= 0; --n, ++pShape)
            pShape->Init();
        uiNumVerts = 0;
        bHasExtraLeafAnimData = false;
        fExtraLeafAnimData[0] = 0.0f;
        fExtraLeafAnimData[1] = 0.0f;
    }
};

// The array that owns the descriptor entries: its heap block, its slot count, its element count.
struct DescEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Allocator functor handed to AddUninitialized; the last store drops it back to the base interface.
struct DescAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;

    DescAllocatorFunctor(BSTArrayHeapAllocator* a) : vtable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(a) {}
};

// BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::Add  src: PDB 1.10.155
unsigned int BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Add(DescEntryArray* array)
{
    DescAllocatorFunctor functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                      array->allocator.capacity, sizeof(DescEntry));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFFu) {
        DescEntry* entry = static_cast<DescEntry*>(array->allocator.data) + index;
        if (entry)
            entry->Init();
    }
    return index;
}
}   // namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Add

// @f4 0x142840a00  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Add {
struct Object;
struct ShapeEntry;
struct Elem2_0;
struct BSTriShape;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct ShapeEntry
{
	BSTriShape* spShape;
	unsigned short uiOffset;
	char pad0a[0x2];
	unsigned int uiPrimCount;
};

struct Elem2_0
{
	BSTriShape* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
};

struct BSTriShape
{
	char pad00[0x8];
	volatile long m_uiRefCount;
};

unsigned int BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Add(Object* apThis, ShapeEntry* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int iindex = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	unsigned int v1 = (unsigned int)iindex;
	if ((unsigned int)iindex != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = aValue->spShape;
	BSTriShape* v3 = aValue->spShape;
	if (v3)
	{
	_InterlockedIncrement(&v3->m_uiRefCount);
	}
	v2->p0 = v3;
	v2->u8 = (unsigned short)aValue->uiOffset;
	v2->uc = aValue->uiPrimCount;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Add

// @f4 0x142840a90  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_AddUninitialized {
struct BSMeshCombiner_DescEntry;  // BSMeshCombiner::DescEntry

// BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>
struct BSMeshCombiner_DescEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMeshCombiner_DescEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 96  /* sizeof(BSMeshCombiner::DescEntry) */);
}
}   // namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x142840ad0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSMeshCombiner {
struct BSMeshCombiner_ShapeEntry;  // BSMeshCombiner::ShapeEntry

// BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>
struct BSMeshCombiner_ShapeEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMeshCombiner_ShapeEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSMeshCombiner::ShapeEntry) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSMeshCombiner

// @f4 0x142840b10  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSTriShape {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t Entry;
    uint64_t pNode;
};

struct BSTBTreePolicy_Node
{
    uint64_t Entries[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSTriShape(Output* output, BSTBTreePolicy_Node* apNode, uint32_t auiIndex)
{
    memcpy_s(output, 8, &apNode->Entries[auiIndex], 8);
    output->pNode = apNode->unknown030[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSTriShape

// @f4 0x142840b60  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_MeshOffsetsEntry {
struct BSTBTreePolicy_Node {
    char Entries[4][0x10];  // 00
    void* pNodes[5];      // 40
};
struct BSTBTreePolicy_EntryAccum {
    char Entry[0x10];  // 00
    void* pNode;      // 10
};

// Copies item index of the source and the extra after it.
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_MeshOffsetsEntry(BSTBTreePolicy_EntryAccum* object, const BSTBTreePolicy_Node* apNode, uint32_t auiIndex)
{
    memcpy_s(object->Entry, 0x10, apNode->Entries[auiIndex], 0x10);
    object->pNode = apNode->pNodes[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_MeshOffsetsEntry

// @f4 0x142840bb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ShapeData {
struct BSPackedCombinedGeomDataExtra_ShapeData;  // BSPackedCombinedGeomDataExtra::ShapeData

// BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator>
struct BSPackedCombinedGeomDataExtra_ShapeDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPackedCombinedGeomDataExtra_ShapeDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ShapeData

// @f4 0x142840be0  bscore/bsthashmap.h:283
namespace ns_BSTHashMapBase_Clear_BSTriShape {
extern void BSTBTreePolicy_ClearNode_BSTriShape(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTHashMapBase_Clear_BSTriShape(void* self, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSTriShape(self, base + 0x10, &dummy, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTHashMapBase_Clear_BSTriShape

// @f4 0x142840c40  bscore/bstscrapset.h:74
namespace ns_BSTScrapSet_BSTriShape_Clear {
extern void BSTBTreePolicy_ClearNode_BSTriShape(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTScrapSet_BSTriShape_Clear(void* self, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSTriShape(self, base + 0x10, &dummy, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTScrapSet_BSTriShape_Clear

// @f4 0x142840ca0  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_BSTriShape {
extern void BSTBTreePolicy_ClearNode_BSTriShape(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BSTriShape(void* self, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSTriShape(self, base + 0x10, &dummy, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSTriShape

// @f4 0x142840d00  bscore/bstbtree.h:401
extern void BSTBTreePolicy_ClearNode_MeshOffsetsEntry(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_MeshOffsetsEntry(void* self, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_MeshOffsetsEntry(self, base + 0x10, &dummy, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x40);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}

// @f4 0x142840df0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSStaticTriShapeDB {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSStaticTriShapeDB(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSStaticTriShapeDB

// @f4 0x142840e30  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TriShape {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TriShape(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TriShape

// @f4 0x142840e70  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BSTriShape {
struct Node { char pad00[0x30]; Node* pNodes[7]; unsigned int uiUsedEntries; };   // the members used here

void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSTriShape(layout::BSTBTreePolicy_BSTriShape* apArg1, Node* apNode, uint8_t abFreeMemory)
{
    layout::BSTBTreePolicy_BSTriShape* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        obj->uiAllocatedSize -= 6;
    }
    else
    {
        void* value = obj->pAvailNodes;
        apNode->uiUsedEntries = 0;
        apNode->pNodes[0] = reinterpret_cast<Node*>(value);
        obj->pAvailNodes = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSTriShape

// @f4 0x142840eb0  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_MeshOffsetsEntry {
struct BSTBTreePolicy_Node {
    char pad00[0x40];
    BSTBTreePolicy_Node* next;  // 40
    char pad48[0x20];
    uint32_t uiUsedEntries;        // 68
};
struct BSTBTreePolicy {
    char pad00[0xc];
    int32_t uiAllocatedSize;              // 0C
    char pad10[8];
    BSTBTreePolicy_Node* pAvailNodes;      // 18
};
void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* pool, BSTBTreePolicy_Node* item);

// Returns the item: released through BSTObjectArenaScrapAlloc_Deallocate when discarding, else pushed on the free list.
void BSTBTreePolicy_DeleteNode_MeshOffsetsEntry(BSTBTreePolicy* pool, BSTBTreePolicy_Node* apNode, bool abFreeMemory)
{
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(pool, apNode);
        pool->uiAllocatedSize -= 4;
        return;
    }
    BSTBTreePolicy_Node* head = pool->pAvailNodes;
    apNode->uiUsedEntries = 0;
    apNode->next = head;
    pool->pAvailNodes = apNode;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_MeshOffsetsEntry

// @f4 0x142840f20  bsshader/BSPackedCombinedGeomDataExtra.h:40
namespace ns_BSPackedCombinedGeomDataExtra_GetRTTI {
class NiRTTI;
class BSPackedCombinedGeomDataExtra;
extern const NiRTTI BSPackedCombinedGeomDataExtra_ms_RTTI;

// src: RTTI identifies the receiver of BSPackedCombinedGeomDataExtra_GetRTTI_BSMeshCombiner. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSPackedCombinedGeomDataExtra_GetRTTI(const BSPackedCombinedGeomDataExtra*)
{
    return &BSPackedCombinedGeomDataExtra_ms_RTTI;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_GetRTTI

// @f4 0x142840f30  bsshader/BSPackedCombinedGeomDataExtra.h:86
namespace ns_BSPackedCombinedGeomDataExtra_KeepForExport {
class BSPackedCombinedGeomDataExtra;

bool BSPackedCombinedGeomDataExtra_KeepForExport(const BSPackedCombinedGeomDataExtra*)
{
    return true;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_KeepForExport

// @f4 0x142840f40  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_BSTriShape {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BSTriShape(uint64_t* apDestNode, uint32_t auiDestIndex, const uint64_t* apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount != 0) {
        size_t bytes = auiCount * sizeof(uint64_t);
        size_t to = auiDestIndex;
        size_t from = auiSourceIndex;
        memcpy_s(&apDestNode[to], bytes, &apSourceNode[from], bytes);
        memcpy_s(&apDestNode[to + 7], bytes, &apSourceNode[from + 7], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSTriShape

// @f4 0x142840fc0  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_MeshOffsetsEntry {
// BSTBTreePolicy_MoveToNode_MeshOffsetsEntry: copies a run of entries from another set into this one: the 16-byte parts (from +0) and the 8-byte
// parts (from +0x48) of the given count, starting at the given positions on each side. The set and its parts are
// private stand-ins in own words (four entries per part array, as the offsets give).


struct NarrowPart
{
    uint8_t unknown000[0x8];
};

struct BSTBTreePolicy_Node
{
    void BSTBTreePolicy_MoveToNode_MeshOffsetsEntry(uint32_t index, const BSTBTreePolicy_Node& source, uint32_t sourceIndex, uint32_t count);

    MeshOffsetsEntry Entries[4];
    uint8_t unknown040[0x8];
    NarrowPart narrow[4];
};

void BSTBTreePolicy_Node::BSTBTreePolicy_MoveToNode_MeshOffsetsEntry(uint32_t auiDestIndex, const BSTBTreePolicy_Node& apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount)
    {
        memcpy_s(&Entries[auiDestIndex], auiCount * sizeof(MeshOffsetsEntry), &apSourceNode.Entries[auiSourceIndex], auiCount * sizeof(MeshOffsetsEntry));
        memcpy_s(&narrow[auiDestIndex], auiCount * sizeof(NarrowPart), &apSourceNode.narrow[auiSourceIndex], auiCount * sizeof(NarrowPart));
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_MeshOffsetsEntry

// @f4 0x142841060  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSTriShape {
struct Node;

extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BSTriShape(layout::BSTBTreePolicy_BSTriShape* pool)
{
    uint8_t* presult = reinterpret_cast<uint8_t*>(pool->pAvailNodes);
    if (presult != nullptr) {
        pool->pAvailNodes = reinterpret_cast<Node*>(*reinterpret_cast<void**>(presult + 0x30));
    } else {
        presult = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        pool->uiAllocatedSize += 6;
    }
    *reinterpret_cast<void**>(presult + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(presult + 0x68) = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSTriShape

// @f4 0x1428410b0  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_MeshOffsetsEntry {
struct Node;

extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_MeshOffsetsEntry(layout::BSTBTreePolicy_void* pool)
{
    uint8_t* presult = reinterpret_cast<uint8_t*>(pool->pAvailNodes);
    if (presult != nullptr) {
        pool->pAvailNodes = reinterpret_cast<Node*>(*reinterpret_cast<void**>(presult + 0x40));
    } else {
        presult = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        pool->uiAllocatedSize += 4;
    }
    *reinterpret_cast<void**>(presult + 0x40) = nullptr;
    *reinterpret_cast<uint32_t*>(presult + 0x68) = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_MeshOffsetsEntry

// @f4 0x142841100  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSStaticTriShapeDB {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSStaticTriShapeDB()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSStaticTriShapeDB

// @f4 0x142841110  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TriShape {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TriShape()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TriShape

// @f4 0x142841120  bsshader/BSLeafAnimNode.h:56
namespace ns_BSLeafAnimNode_QFrequency {
float BSLeafAnimNode_QFrequency(const BSLeafAnimNode* self)
{
    return self->fLeafFrequency;
}
}   // namespace ns_BSLeafAnimNode_QFrequency

// @f4 0x142841130  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BSStaticTriShapeDB {
// Returns the pointer it is given (identity).
void* BSTScatterTableDefaultKVStorage_QKey_BSStaticTriShapeDB(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BSStaticTriShapeDB

// @f4 0x142841140  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QKey {
// BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QKey: hands its argument back unchanged.
void* BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QKey(void* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QKey

// @f4 0x142841150  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BSStaticTriShapeDB(void* self) {
    return self;
}

// @f4 0x142841160  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_TriShape(void* self) {
    return self;
}

// @f4 0x142841170  bscore/bstscrapset.h:41
void* BSTScrapSet_Entry_QKey_BSTriShape(void* self) {
    return self;
}

// @f4 0x142841180  bsshader/BSMeshCombinerUtility.h:37
namespace ns_MeshOffsetsEntry_QKey {
struct MeshOffsetsEntry {
    void* pKey;
    void* QKey();
};

void* MeshOffsetsEntry::QKey() {
    return pKey;
}
}   // namespace ns_MeshOffsetsEntry_QKey

// @f4 0x142841190  bscore/bstbtree.h:180
namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_BSTriShape {
struct Object
{
    void* BSTBTreePolicy_Node_QLeftEntryNode_BSTriShape(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QLeftEntryNode_BSTriShape(uint32_t auiEntryIndex) const
{
    return items[auiEntryIndex];
}
}   // namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_BSTriShape

// @f4 0x1428411a0  bscore/bstbtree.h:180
namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_ushort {
struct Object
{
    void* BSTBTreePolicy_Node_QLeftEntryNode_ushort(uint32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QLeftEntryNode_ushort(uint32_t auiEntryIndex) const
{
    return items[auiEntryIndex];
}
}   // namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_ushort

// @f4 0x1428411b0  bsshader/BSMeshLODTriShape.h:96
namespace ns_BSMeshLODTriShape_QNumPrimitivesAtLevel {
struct BSMeshLODTriShape {
    char pad00[0x170];
    uint32_t values[1];  // 170
    uint32_t QNumPrimitivesAtLevel(uint32_t index);
};

// Returns entry index of the array at +0x170.
uint32_t BSMeshLODTriShape::QNumPrimitivesAtLevel(uint32_t auiLevel)
{
    return values[auiLevel];
}
}   // namespace ns_BSMeshLODTriShape_QNumPrimitivesAtLevel

// @f4 0x1428411c0  bsshader/BSMeshCombinerUtility.h:143
namespace ns_BSMeshCombinerUtility_AutoBuffer_QPtr {
struct AutoBuffer {
    void* pBuffer;
    void* QPtr();
};

void* AutoBuffer::QPtr() {
    return pBuffer;
}
}   // namespace ns_BSMeshCombinerUtility_AutoBuffer_QPtr

// @f4 0x1428411d0  bsshader/BSLeafAnimNode.h:44
namespace ns_BSLeafAnimNode_QReferenceAmplitude {
float BSLeafAnimNode_QReferenceAmplitude(const BSLeafAnimNode* self)
{
    return self->fLeafAmplitudeRefr;
}
}   // namespace ns_BSLeafAnimNode_QReferenceAmplitude

// @f4 0x1428411e0  bscore/bstbtree.h:184
namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BSTriShape {
struct Object
{
    void* BSTBTreePolicy_Node_QRightEntryNode_BSTriShape(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QRightEntryNode_BSTriShape(uint32_t auiIndex) const
{
    return items[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BSTriShape

// @f4 0x1428411f0  bscore/bstbtree.h:184
namespace ns_BSTBTreePolicy_Node_QRightEntryNode_ushort {
struct Object
{
    void* BSTBTreePolicy_Node_QRightEntryNode_ushort(uint32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QRightEntryNode_ushort(uint32_t auiIndex) const
{
    return items[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_Node_QRightEntryNode_ushort

// @f4 0x142841200  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSStaticTriShapeDB {
extern char BSTScatterTableKernel_deadbeef_BSStaticTriShapeDB;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSStaticTriShapeDB() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSStaticTriShapeDB() const
{
    return &BSTScatterTableKernel_deadbeef_BSStaticTriShapeDB;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSStaticTriShapeDB

// @f4 0x142841210  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TriShape {
extern char BSTScatterTableKernel_deadbeef_TriShape;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_TriShape() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_TriShape() const
{
    return &BSTScatterTableKernel_deadbeef_TriShape;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TriShape

// @f4 0x142841220  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSStaticTriShapeDB {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSStaticTriShapeDB(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSStaticTriShapeDB

// @f4 0x142841230  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QValue {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QValue

// @f4 0x142841240  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSStaticTriShapeDB {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableEntry_QValue_BSStaticTriShapeDB(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSStaticTriShapeDB

// @f4 0x142841250  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TriShape {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableEntry_QValue_TriShape(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TriShape

// @f4 0x142841260  bscore/bstscrapset.h:43
namespace ns_BSTScrapSet_Entry_QValue_BSTriShape {
void* BSTScrapSet_Entry_QValue_BSTriShape(void* self) {
    return self;
}
}   // namespace ns_BSTScrapSet_Entry_QValue_BSTriShape

// @f4 0x142841270  bsshader/BSMeshCombinerUtility.h:39
namespace ns_MeshOffsetsEntry_QValue {
// Stand-in for the object whose 16-bit field at +0x08 is read.
struct MeshOffsetsEntry {
    uint32_t unk00;  // +0x00
    uint32_t unk04;  // +0x04
    uint16_t usValue; // +0x08
    uint16_t QValue();
};

uint16_t MeshOffsetsEntry::QValue()
{
    return usValue;
}
}   // namespace ns_MeshOffsetsEntry_QValue

// @f4 0x142841280  bscore/bstscrapset.h:35
namespace ns_BSTScrapSet_Entry_Set_BSTriShape {
void BSTScrapSet_Entry_Set_BSTriShape(unsigned __int64* destination, const unsigned __int64* arKey)
{
    *destination = *arKey;
}
}   // namespace ns_BSTScrapSet_Entry_Set_BSTriShape

// @f4 0x142841290  bsshader/BSMeshCombinerUtility.h:31
namespace ns_MeshOffsetsEntry_Set {
// A pointer at +0x0 and a 16-bit value at +0x8.
struct MeshOffsetsEntry
{
	void* pKey;        // 00
	unsigned short usValue;  // 08

	void MeshOffsetsEntry_Set(void* a_pointer, unsigned short a_value);
};

// Sets both.
void MeshOffsetsEntry::MeshOffsetsEntry_Set(void* apKey, unsigned short ausValue)
{
	pKey = apKey;
	usValue = ausValue;
}
}   // namespace ns_MeshOffsetsEntry_Set

// @f4 0x1428412a0  bscore/bsthashmap.h:196
namespace ns_BSTHashMapBase_SetAtIfNotPresent_BSTriShape {
void BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_BSTScrapSet();

void BSTHashMapBase_SetAtIfNotPresent_BSTriShape(void)
{
    BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_BSTScrapSet();
    return;
}
}   // namespace ns_BSTHashMapBase_SetAtIfNotPresent_BSTriShape

// @f4 0x1428412b0  bscore/bsthashmap.h:202
namespace ns_BSTHashMapBase_SetAtIfNotPresent_ushort {
void BSTBTreePolicy_InsertEntryAtRoot_MeshOffsetsEntry(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTHashMapBase_SetAtIfNotPresent_ushort(void* first, void* aKey, void* aValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_MeshOffsetsEntry(first, aKey, aValue, arPreviousValue, 1);
}
}   // namespace ns_BSTHashMapBase_SetAtIfNotPresent_ushort

// @f4 0x1428412d0  bscore/bstbtree.h:291
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_BSTScrapSet {
struct BSTBTreePolicy_Node {
    uint64_t Entries[6];
    BSTBTreePolicy_Node* pNodes[7];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy_EntryAccum {
    uint64_t Entry;
    BSTBTreePolicy_Node* pNode;
    BSTBTreePolicy_EntryAccum() : pNode(0) {}
};

struct BSTBTreePolicy_PreviousValueInvokedDetect {
    uint8_t* rHandler;
    uint32_t uiUniqueKey;
    BSTBTreePolicy_PreviousValueInvokedDetect(uint8_t* where) : rHandler(where), uiUniqueKey(1) {}
};

struct BSTBTreePolicy;
void* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_BSTriShape_PreviousValueInvokedDetect(BSTBTreePolicy* tree, BSTBTreePolicy_Node* node, uint32_t& splitNeeded,
                   BSTBTreePolicy_EntryAccum& split, const uint64_t& key, const uint64_t& value,
                   BSTBTreePolicy_PreviousValueInvokedDetect& position, bool replace);

struct BSTBTreePolicy {
    uint64_t pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;

    BSTBTreePolicy_Node* AllocNode() {
        BSTBTreePolicy_Node* node = pAvailNodes;
        if (node) {
            pAvailNodes = node->pNodes[0];
        } else {
            node = (BSTBTreePolicy_Node*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            uiAllocatedSize += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_BSTScrapSet(BSTBTreePolicy* tree, const uint64_t& arKey, const uint64_t& arValue) {
    if (tree->pRoot == 0) {
        BSTBTreePolicy_Node* first = tree->AllocNode();
        first->uiUsedEntries = 0;
        tree->pRoot = first;
        first->pNodes[0] = 0;
    }
    BSTBTreePolicy_Node* oldRoot = tree->pRoot;
    BSTBTreePolicy_EntryAccum split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    BSTBTreePolicy_PreviousValueInvokedDetect position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_BSTriShape_PreviousValueInvokedDetect(tree, oldRoot, splitNeeded, split, arKey, arValue, position, true);
    if (splitNeeded) {
        BSTBTreePolicy_Node* newRoot = tree->AllocNode();
        newRoot->uiUsedEntries = 1;
        newRoot->pNodes[0] = oldRoot;
        newRoot->Entries[0] = split.Entry;
        newRoot->pNodes[1] = split.pNode;
        tree->pRoot = newRoot;
    }
    tree->uiActiveEntry += position.uiUniqueKey;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_BSTScrapSet

// @f4 0x1428414d0  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_BSTriShape {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_BSTriShape(uint64_t* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count == 0)
        return;

    memmove_s(apNode + auiStart + 1, count * sizeof(uint64_t), apNode + auiStart, count * sizeof(uint64_t));
    memmove_s(apNode + auiStart + 8, count * sizeof(uint64_t), apNode + auiStart + 7, count * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSTriShape

// @f4 0x142841540  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_MeshOffsetsEntry {

// A four-entry node of the tree: the entries, the child pointers and the live
// entry count.  src: reasoned name
struct BSTBTreePolicy_Node
{
    MeshOffsetsEntry Entries[4];  // 0x00
    void* pNodes[5];    // 0x40
    uint32_t uiUsedEntries;        // 0x68
};

// Opens one slot at pos: the entries from pos on and the child pointers from
// pos+1 on move one place to the right.  src: reasoned name
void BSTBTreePolicy_ShiftRight_MeshOffsetsEntry(BSTBTreePolicy_Node* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t n = auiEnd - auiStart;
    if (n == 0)
        return;

    memmove_s(&apNode->Entries[auiStart] + 1, n * sizeof(MeshOffsetsEntry),
              &apNode->Entries[auiStart], n * sizeof(MeshOffsetsEntry));

    void** child = apNode->pNodes + auiStart + 1;
    void** dest = apNode->pNodes + auiStart + 2;
    memmove_s(dest, n * sizeof(void*), child, n * sizeof(void*));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_MeshOffsetsEntry

// @f4 0x142b4be70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner

// @f4 0x142b4be80  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSMeshCombiner();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSMeshCombiner()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSMeshCombiner);
}

// @f4 0x142b4be90  bsshader/BSMeshCombiner.cpp:49
namespace ns_init_MarkerName {
class BSFixedString;

extern BSFixedString MarkerName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_MarkerName();
extern int atexit_atonexit(void (*cleanup)());

void init_MarkerName()
{
    BSFixedString_ctor_char(&MarkerName, "EditorMarker");
    atexit_atonexit(atexit_MarkerName);
}
}   // namespace ns_init_MarkerName

// @f4 0x142c094c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner

// @f4 0x142c094d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSMeshCombiner {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSMeshCombiner()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSMeshCombiner

// @f4 0x142c094e0
namespace ns_atexit_MarkerName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MarkerName;
void BSFixedString_dtor(void *object);

void atexit_MarkerName() { BSFixedString_dtor(&MarkerName); }
}   // namespace ns_atexit_MarkerName
