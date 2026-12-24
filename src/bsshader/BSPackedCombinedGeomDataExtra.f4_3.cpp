// Functions of bsshader/BSPackedCombinedGeomDataExtra in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiTransform.h"

// @f4 0x1428444a0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSPackedCombinedGeomDataExtra_BuildMergeInstancedTriShapeData {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiColorA;
class BSFadeNode;
class BSMergeInstancedTriShape;
class BSPackedCombinedGeomDataExtra;

extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

// Bounding sphere for the merged geometry.
struct NiBound {
    NiPoint3 kCenter;
    union {
        float fRadius;
        int iRadiusAsInt;
    };
};

struct NiRTTI;

class BSShaderMaterial {
  public:
    char pad00[0x30];
    int iRefCount;
    char pad34[0x84];
    float fLookupScale;
};

class BSShaderProperty {
  public:
    struct VTable {
        const void *beforeRTTI[2];
        const NiRTTI *(*GetRTTI)(const BSShaderProperty *);
        const void *beforeMaterialType[51];
        int (*GetMaterialType)(const BSShaderProperty *);
    };
    const VTable *vtable;
    const NiRTTI *GetRTTI() const { return vtable->GetRTTI(this); }
    int GetMaterialType() const { return vtable->GetMaterialType(this); }
    char pad08[0x28];
    unsigned __int64 uiFlags; // 0x30
    char pad38[0x20];
    BSShaderMaterial *pMaterial; // 0x58

    bool GetFlag(unsigned __int64 auiMask) const { return (uiFlags & auiMask) > 0; }
};

struct TriShapeRendererData {
    unsigned __int64 uiVertexDesc; // 0x0
    void *pVB;                     // 0x8
    void *pIB;                     // 0x10
};

class BSStaticTriShapeDB {
  public:
    struct CpuBuffer;
};

typedef BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator AlignedAllocator;

// SetAllocSize receives the aligned allocator's functor and the current capacity.
extern const void *BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
struct AlignedAllocatorFunctor {
    const void **vtable;
    BSTAlignedHeapArrayAllocatorBase *allocator;
};
struct BoundsArray {
    AlignedAllocator allocator;
    BSTArrayBase kBase;
    void SetAllocSize(unsigned auiSize) {
        AlignedAllocatorFunctor functor = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, &allocator};
        kBase.SetAllocSize(reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(functor), allocator.iAllocSize,
                           auiSize, sizeof(NiBound));
    }
};

class BSFadeNode {
  public:
    char pad000[0x180];
    BoundsArray MergedGeomBounds; // 0x180
};

// Both descriptor calls receive the shape unchanged at its geometry base.
extern unsigned __int64 BSGeometry_GetVertexDesc(const BSMergeInstancedTriShape *self); // BSGeometry::GetVertexDesc
extern void BSGeometry_SetVertexDesc(BSMergeInstancedTriShape *self,
                          unsigned __int64 auiVertexDesc);                    // BSGeometry::SetVertexDesc
extern unsigned int BSPackedCombinedGeomDataExtra_CalculateBestIndexAlignment(const BSPackedCombinedGeomDataExtra *self); // CalculateBestIndexAlignment
extern void *BSMeshCombinerUtility_TryScrapAlloc(unsigned int auiSize); // BSMeshCombinerUtility::TryScrapAlloc
extern void BSMeshCombinerUtility_TryScrapFree(void *apMem);           // BSMeshCombinerUtility::TryScrapFree
extern unsigned __int64 BSGraphics_Utility_InsertSameVertexColorForAllVertices(const unsigned char *apSource, unsigned __int64 aDesc, unsigned int aNumVerts,
                                      const NiColorA &arColorC, unsigned char *apDest);
extern void BSShaderProperty_SetFlag(BSShaderProperty *self, unsigned int aiFlag, bool abSetFlag);
// The result supplies the descriptor and both buffer pointers.
extern TriShapeRendererData *BSGraphics_Renderer_CreateTriShape_u_int_void_u_int64_u_short_u_int(void *self, unsigned int &arDataSize, void *apVertexData,
                                           unsigned __int64 auiVertexDesc, unsigned short *apIndices,
                                           unsigned int auiIndexCount);
extern void BSMergeInstancedTriShape_SetupShapeDataBuffer(BSMergeInstancedTriShape *self, void *apShapeData, unsigned int aShapeCount);
extern void BSMergeInstancedTriShape_SetupShapeIdLookupTable(BSMergeInstancedTriShape *self, void *apLookupTableData, unsigned int aDataSize);
extern void BSShaderProperty_SetMaterial(BSShaderProperty *self, BSShaderMaterial *apMaterial, bool abUnique);
extern void BSGraphics_Renderer_CreateBufferSR_BSGraphics_VertexBuffer(void *self, void *apBuffer);
extern void BSGraphics_Renderer_CreateBufferSR_BSGraphics_IndexBuffer(void *self, void *apBuffer);
extern void BSMergeInstancedTriShape_SetupVertexShaderConstants(BSMergeInstancedTriShape *self, unsigned __int64 aVertexDesc,
                          unsigned int aIndexAlignment);
extern void BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_bool(void *apBuffer, bool aShouldEscalateRequest);
// The second argument is the newly created renderer object. The shape is passed without a base adjustment.
extern void BSGeometry_SetRendererData(BSMergeInstancedTriShape *self, TriShapeRendererData *apData);
// The object base for RemoveExtraData has the same address as the shape.
extern bool NiObjectNET_RemoveExtraData(BSMergeInstancedTriShape *self, const BSFixedString &kKey);

extern char BSGraphics_gRenderer[]; // BSGraphics::Renderer instance
extern const NiColorA NiColorA_WHITE;
extern const BSFixedString BSPackedCombinedGeomDataExtra_TagS;
extern const NiRTTI BSLightingShaderProperty_ms_RTTI;
extern const NiPoint3 NiPoint3_ZERO_2;

struct BSTObjectArenaScrapAllocBase {
    void *pArena;
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void *Allocate(unsigned int auiSize) const;
    void Deallocate(void *apBlock) const;
};

extern void BSTBTreePolicy_ClearNode_BSMeshCombiner_2(void *self, void *appNode, void *arFunctor,
                          bool abFreeMemory); // BSTBTreePolicy::ClearNode<NoOpFunctor>

// Mesh offsets are stored in a tree with 128-byte nodes.
struct MeshOffsetsTree {
    struct Node {
        struct Entry {
            const void *source;
            unsigned short offset;
        };
        Entry kEntries[4];
        Node *pChildren[5]; // 0x40
        unsigned uiCount;   // 0x68
        char pad6c[0x14];
    };
    struct NoOpFunctor {};

    BSTObjectArenaScrapAlloc kAlloc; // 0x0
    unsigned uiSize;                 // 0x8
    unsigned uiCapacity;             // 0xc
    Node *pRoot;                     // 0x10
    Node *pFree;                     // 0x18

    Node *NewNode() {
        Node *pnode = static_cast<Node *>(kAlloc.Allocate(sizeof(Node)));
        pnode->uiCount = 0;
        pnode->pChildren[0] = 0;
        return pnode;
    }

    MeshOffsetsTree() : uiSize(0), uiCapacity(4), pRoot(0), pFree(0) { pRoot = NewNode(); }

    ~MeshOffsetsTree() {
        Node *proot = pRoot;
        if (proot) {
            NoOpFunctor functor;
            unsigned uicount = proot->uiCount;
            if (uicount) {
                Node **ppchild = proot->pChildren;
                do {
                    BSTBTreePolicy_ClearNode_BSMeshCombiner_2(this, ppchild, &functor, true);
                    ++ppchild;
                } while (--uicount);
                BSTBTreePolicy_ClearNode_BSMeshCombiner_2(this, ppchild, &functor, true);
            }
            kAlloc.Deallocate(proot);
            uiCapacity -= 4;
        }
        Node *pfree = pFree;
        pRoot = 0;
        while (pfree) {
            Node *pblock = pfree;
            pfree = pfree->pChildren[0];
            kAlloc.Deallocate(pblock);
        }
        uiSize = 0;
    }
};

class BSMergeInstancedTriShape {
  public:
    struct ShapeData {
        NiTransform transform;
        float color;
    };

    char pad000[0x60];
    NiPoint3 kLocalTranslate; // 0x60
    char pad06c[0x9c];
    unsigned __int64 uiFlags; // 0x108
    char pad110[0x1c];
    float fWorldBoundRadius; // 0x12c
    char pad130[0x8];
    BSShaderProperty *pShaderProperty; // 0x138
    char pad140[0x10];
    unsigned __int64 uiVertexDesc; // 0x150
    char pad158[0x8];
    unsigned int uiTotalAlignedTris; // 0x160
    unsigned short usNumVerts;       // 0x164
    char pad166[0x3a];
    unsigned int uiLODTris[3]; // 0x1a0

    unsigned int GetVertexSize() const { return static_cast<unsigned int>(uiVertexDesc << 2) & 0x3c; }
};

static __forceinline unsigned int GetAttributeOffset(unsigned __int64 auiDesc, unsigned int auiAttribute) {
    return static_cast<unsigned int>(auiDesc >> (auiAttribute * 4 - 2)) & 0x3c;
}

static __forceinline void SetAttributeOffset(unsigned __int64 &aruiDesc, unsigned int auiAttribute,
                                             unsigned int auiOffset) {
    aruiDesc = (aruiDesc & ~(0xfui64 << (auiAttribute * 4))) |
               (static_cast<unsigned __int64>(auiOffset) << (auiAttribute * 4 - 2));
}

static __forceinline bool HasAttribute(unsigned __int64 auiDesc, unsigned int auiAttribute) {
    return (auiDesc & (0x401ui64 << (auiAttribute + 43))) != 0;
}

static __forceinline void ShiftAttribute(unsigned __int64 &aruiNewDesc, unsigned __int64 auiDesc,
                                         unsigned int auiAttribute) {
    if (HasAttribute(auiDesc, auiAttribute))
        SetAttributeOffset(aruiNewDesc, auiAttribute, GetAttributeOffset(auiDesc, auiAttribute) - 8);
}

class BSPackedCombinedGeomDataExtra {
  public:
    struct GeomData {
        NiTransform transform;
        NiBound bound;
        float color;
    };

    struct ShapeData {
        const BSTArray<GeomData, AlignedAllocator> *instances;
        unsigned int uiLODTris[3];
        unsigned int startIndex[3];
        unsigned int uiNumVerts;
    };

    struct ShapeArray : BSTArray<ShapeData, BSTArrayHeapAllocator> {
        const ShapeData *items() const { return static_cast<const ShapeData *>(data); }
        const ShapeData &operator[](unsigned index) const { return items()[index]; }
        bool empty() const { return size == 0; }
        struct iterator {
            const ShapeData *p;
            iterator(const ShapeData *a) : p(a) {}
            const ShapeData *operator->() const { return p; }
            iterator &operator++() {
                ++p;
                return *this;
            }
            bool operator!=(const iterator &other) const { return p != other.p; }
        };
        iterator begin() const { return empty() ? 0 : items(); }
        iterator end() const { return empty() ? 0 : items() + size; }
    };

    struct MapEntry {
        const BSStaticTriShapeDB::CpuBuffer *pKey; // 0x0
        unsigned int uiValue;                      // 0x8
        MapEntry *pNext;                           // 0x10
    };

    struct MapIterator {
        MapEntry *pEntry;
        MapEntry *pEnd;
        MapIterator(MapEntry *first, unsigned capacity) : pEntry(0), pEnd(0) {
            if (first) {
                pEntry = first;
                pEnd = first + capacity;
                while (atEmpty())
                    ++pEntry;
            }
        }
        explicit MapIterator(MapEntry *last) : pEntry(last), pEnd(last) {}
        bool atEmpty() const { return pEntry < pEnd && !pEntry->pNext; }
        MapIterator &operator++() {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const MapIterator &arOther) const { return pEntry != arOther.pEntry; }
    };

    struct Map {
        void *pHashPolicy;
        unsigned int uiTraits;
        unsigned int uiCapacity; // 0xc
        unsigned int uiFree;
        unsigned int uiGood;
        MapEntry *pSentinel; // 0x18
        void *pAllocator;
        MapEntry *pEntries; // 0x28

        template <class F> __forceinline void ForEach(const F &func, const ShapeArray &shapes) const {
            MapIterator it = begin();
            MapIterator itEnd = end();
            unsigned iresult = 1;
            while (it != itEnd && iresult == 1) {
                iresult = func.Visit(it.pEntry->pKey, it.pEntry->uiValue, shapes);
                ++it;
            }
        }
        MapIterator begin() const { return MapIterator(pEntries, uiCapacity); }
        MapIterator end() const { return MapIterator(pEntries ? pEntries + uiCapacity : 0); }
    };

    // Each buffer contributes to the same running vertex and index totals.
    struct MergeFunctor {
        unsigned int &lodIndex;
        MeshOffsetsTree &meshOffsets;
        unsigned short &currentShapeIndex;
        unsigned int &vertexSize;
        unsigned char *&pvertexBuffer_current;
        unsigned int &bestIndexAlignment;
        unsigned short *&pindexBuffer_current;
        unsigned int &totalIndexBeingCopied;
        unsigned short *&pCurrentShapeId;
        unsigned int &indexOffset;
        bool &firstBoundToMerge;
        NiBound &mergedObjectBounds;
        BSFadeNode *&apFadeNode;
        BSMergeInstancedTriShape::ShapeData *&pshapeDatas;
        bool &doColor;
        template <class Array>
        unsigned Visit(const BSStaticTriShapeDB::CpuBuffer *buffer, unsigned index, const Array &array) const {
            return lambda_68707ef3_operator_call(this, buffer, array[index]);
        }
    };

    char pad00[0x18];
    Map DataMap; // 0x18
    char pad48[0x30];
    ShapeArray ShapeDataA; // 0x78

    void BuildMergeInstancedTriShapeData(BSMergeInstancedTriShape &arShape, BSFadeNode *apFadeNode) const;
};

extern unsigned lambda_68707ef3_operator_call(const BSPackedCombinedGeomDataExtra::MergeFunctor *self,
                              const BSStaticTriShapeDB::CpuBuffer *apRendererData,
                              const BSPackedCombinedGeomDataExtra::ShapeData &arShapeData);

// src: PC_PDB_2019 0x1428444a0
void BSPackedCombinedGeomDataExtra::BuildMergeInstancedTriShapeData(BSMergeInstancedTriShape &arShape,
                                                                    BSFadeNode *apFadeNode) const {
    MemoryContext context(0x2c);
    unsigned __int64 uidesc = BSGeometry_GetVertexDesc(&arShape);
    unsigned int vertexSize = arShape.GetVertexSize();
    unsigned __int64 uiprecision = uidesc & 0x40100000000000ui64;
    // A compact position frees eight bytes before the remaining vertex attributes.
    if (uiprecision == 0x40100000000000ui64 || !uiprecision) {
        unsigned __int64 uinewDesc = uidesc & ~0x40000000000000ui64;
        ShiftAttribute(uinewDesc, uidesc, 2);
        ShiftAttribute(uinewDesc, uidesc, 3);
        ShiftAttribute(uinewDesc, uidesc, 4);
        ShiftAttribute(uinewDesc, uidesc, 5);
        ShiftAttribute(uinewDesc, uidesc, 6);
        ShiftAttribute(uinewDesc, uidesc, 7);
        ShiftAttribute(uinewDesc, uidesc, 8);
        ShiftAttribute(uinewDesc, uidesc, 9);
        ShiftAttribute(uinewDesc, uidesc, 10);
        vertexSize -= 8;
        uinewDesc = (uinewDesc & ~0xfui64) | (((static_cast<unsigned int>(uidesc << 2) & 0x3c) - 8 + 3) >> 2);
        uidesc = uinewDesc;
        BSGeometry_SetVertexDesc(&arShape, uidesc);
    }

    const unsigned initialVertexSize = vertexSize;
    unsigned int uitotalIndices = 0;
    unsigned int uishapeCount = 0;
    unsigned int uitotalTris = 0;
    unsigned int uitotalVerts = 0;
    unsigned int bestIndexAlignment = BSPackedCombinedGeomDataExtra_CalculateBestIndexAlignment(this);
    // Each level has its own index range. All levels share the vertex buffer.
    for (unsigned int uilod = 0; uilod < 3; ++uilod) {
        unsigned int uilodTris = 0;
        for (ShapeArray::iterator pshape = ShapeDataA.begin(), pend = ShapeDataA.end(); pshape != pend; ++pshape) {
            if (uilod == 0)
                uitotalVerts += pshape->uiNumVerts;
            unsigned int uitris = pshape->uiLODTris[uilod];
            if (uitris) {
                const unsigned int uiinstances = pshape->instances->size;
                const unsigned int padded = ((uitris - 1) / bestIndexAlignment + 1) * bestIndexAlignment;
                const unsigned int uialigned = padded * uiinstances;
                uishapeCount += uiinstances;
                uilodTris += uialigned;
                uitotalIndices += padded * 3 * uiinstances;
            }
        }
        uitotalTris += uilodTris;
        arShape.uiLODTris[uilod] = uilodTris;
    }

    unsigned char *pvertexBuffer = static_cast<unsigned char *>(BSMeshCombinerUtility_TryScrapAlloc(uitotalVerts * initialVertexSize));
    unsigned short *pindexBuffer = static_cast<unsigned short *>(BSMeshCombinerUtility_TryScrapAlloc(uitotalIndices * 2));
    unsigned int uishapeIdSize = uitotalTris / bestIndexAlignment * 2;
    if (uishapeIdSize & 3)
        uishapeIdSize += 2;
    unsigned short *pshapeIds = static_cast<unsigned short *>(BSMeshCombinerUtility_TryScrapAlloc(uishapeIdSize));

    unsigned int totalIndexBeingCopied = 0;
    unsigned short currentShapeIndex = 0;
    unsigned char *pvertexBuffer_current = pvertexBuffer;
    unsigned short *pindexBuffer_current = pindexBuffer;
    MeshOffsetsTree meshOffsets;

    if (apFadeNode)
        apFadeNode->MergedGeomBounds.SetAllocSize(uishapeCount);

    NiBound mergedObjectBounds;
    mergedObjectBounds.kCenter = NiPoint3_ZERO_2;
    mergedObjectBounds.iRadiusAsInt = 0;
    bool firstBoundToMerge = true;
    BSShaderProperty *pproperty = arShape.pShaderProperty;
    bool doColor = pproperty && pproperty->GetRTTI() == &BSLightingShaderProperty_ms_RTTI &&
                   (pproperty->GetFlag(0x10) || pproperty->GetFlag(0x20));

    BSMergeInstancedTriShape::ShapeData *pshapeDatas = static_cast<BSMergeInstancedTriShape::ShapeData *>(
        BSMeshCombinerUtility_TryScrapAlloc(uishapeCount * sizeof(BSMergeInstancedTriShape::ShapeData)));
    unsigned int indexOffset = 0;
    unsigned short *pCurrentShapeId = pshapeIds;
    for (unsigned int lodIndex = 0; lodIndex < 3; ++lodIndex) {
        MergeFunctor functor = {lodIndex,
                                meshOffsets,
                                currentShapeIndex,
                                vertexSize,
                                pvertexBuffer_current,
                                bestIndexAlignment,
                                pindexBuffer_current,
                                totalIndexBeingCopied,
                                pCurrentShapeId,
                                indexOffset,
                                firstBoundToMerge,
                                mergedObjectBounds,
                                apFadeNode,
                                pshapeDatas,
                                doColor};
        DataMap.ForEach(functor, ShapeDataA);
    }

    for (unsigned int uishape = 0; uishape < uishapeCount; ++uishape)
        pshapeDatas[uishape].transform.m_Translate -= mergedObjectBounds.kCenter;

    if (doColor && !HasAttribute(uidesc, 6)) {
        vertexSize += 4;
        unsigned char *pcolored = static_cast<unsigned char *>(BSMeshCombinerUtility_TryScrapAlloc(uitotalVerts * vertexSize));
        uidesc = BSGraphics_Utility_InsertSameVertexColorForAllVertices(pvertexBuffer, uidesc, uitotalVerts, NiColorA_WHITE, pcolored);
        BSMeshCombinerUtility_TryScrapFree(pvertexBuffer);
        pvertexBuffer = pcolored;
        BSShaderProperty_SetFlag(pproperty, 0x25, true);
    }

    unsigned int uitotalSize = uitotalVerts * vertexSize;
    TriShapeRendererData *ptriShape =
        BSGraphics_Renderer_CreateTriShape_u_int_void_u_int64_u_short_u_int(BSGraphics_gRenderer, uitotalSize, pvertexBuffer, uidesc, pindexBuffer, uitotalIndices);
    arShape.usNumVerts = static_cast<unsigned short>(uitotalVerts);
    arShape.uiTotalAlignedTris = uitotalTris;
    BSMergeInstancedTriShape_SetupShapeDataBuffer(&arShape, pshapeDatas, uishapeCount);
    BSMergeInstancedTriShape_SetupShapeIdLookupTable(&arShape, pshapeIds, uishapeIdSize);
    BSMeshCombinerUtility_TryScrapFree(pvertexBuffer);
    BSMeshCombinerUtility_TryScrapFree(pindexBuffer);
    BSMeshCombinerUtility_TryScrapFree(pshapeIds);
    BSMeshCombinerUtility_TryScrapFree(pshapeDatas);

    if (doColor && pproperty->GetMaterialType() == 8) {
        if (pproperty->pMaterial->iRefCount == 0)
            BSShaderProperty_SetMaterial(pproperty, pproperty->pMaterial, true);
        pproperty->pMaterial->fLookupScale = 1.0f;
    }

    arShape.fWorldBoundRadius = mergedObjectBounds.fRadius;
    arShape.kLocalTranslate = mergedObjectBounds.kCenter;
    BSGraphics_Renderer_CreateBufferSR_BSGraphics_VertexBuffer(BSGraphics_gRenderer, ptriShape->pVB);
    BSGraphics_Renderer_CreateBufferSR_BSGraphics_IndexBuffer(BSGraphics_gRenderer, ptriShape->pIB);
    BSMergeInstancedTriShape_SetupVertexShaderConstants(&arShape, ptriShape->uiVertexDesc, bestIndexAlignment);
    BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_bool(ptriShape->pIB, false);
    BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_bool(ptriShape->pVB, false);
    BSGeometry_SetRendererData(&arShape, ptriShape);
    arShape.uiFlags &= ~0x200ui64;
    NiObjectNET_RemoveExtraData(&arShape, BSPackedCombinedGeomDataExtra_TagS);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_BuildMergeInstancedTriShapeData
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
