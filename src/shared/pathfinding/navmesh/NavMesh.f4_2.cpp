// Functions of shared/pathfinding/navmesh/NavMesh in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14073ee00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMesh_FixPortalsFromTriangleRemoval {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* SourceFiles;                  // TESFileContainer
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESChildCell
{
public:
    virtual ~TESChildCell();
};

struct BSIntrusiveRefCounted
{
    uint32_t uiRefCount;
};

struct BSNavmeshTriangleEdgePortal
{
    uint32_t NavMeshID;
    uint16_t sTriangle;
    uint8_t cEdgeIndex;
};

struct BSNavmeshEdgeExtraInfo
{
    uint32_t eType;                     // EDGE_EXTRA_INFO_TYPE
    BSNavmeshTriangleEdgePortal Portal;
};

struct BSNavmeshVertex;
struct BSNavmeshTriangle;
class BSNavmeshInfo;

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavMeshID() const;  // src: reasoned (returns the form ID)

    BSNavmeshInfo* QNavmeshInfo();     // QNavmeshInfo, not bound in the symbol map
    void DeleteExtraEdgeInfo(uint16_t asIndex);

    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
};

class BSNavmeshInfo
{
public:
    uint8_t unk00[0x18];                // not used here
    uint32_t* pDoorNavmeshIDs;          // src: reasoned
    BSTArray<uint32_t> ConnectedNavmeshIDs;   // src: reasoned
    uint16_t unk38;
    uint16_t sDoorCount;                // src: reasoned
};

class BSNavmeshInfoMap
{
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(uint32_t auiNavMeshID);
    virtual BSNavmeshInfo* GetNavMeshInfo(uint32_t auiNavMeshID);      // src: reasoned
    virtual void Unknown18();
    virtual void GetConnectedNavmeshInfos(BSNavmeshInfo* apInfo, BSTArray<BSNavmeshInfo*>& arInfos);   // src: reasoned
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;   // BSNavmeshInfoMap::pInstanceS

class NavMeshInfoMap
{
public:
    uint8_t unk00[0x20];                // TESForm part, not used here
    BSNavmeshInfoMap InfoMap;
};

class TES
{
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};

extern TES* tes_2;

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    static void FixPortalsFromTriangleRemoval(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& apNavmesh, unsigned short aTriIndex);
};

// src: PC_PDB_2019 0x14073ee00
void NavMesh::FixPortalsFromTriangleRemoval(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& apNavmesh, unsigned short aTriIndex)
{
    if (!apNavmesh->QNavmeshInfo())
        return;

    BSTArray<BSNavmeshInfo*> connectedInfos;
    tes_2->GetNavMeshInfoMap()->InfoMap.GetConnectedNavmeshInfos(apNavmesh->QNavmeshInfo(), connectedInfos);

    for (uint16_t i = 0; i < apNavmesh->ExtraEdgeInfo.size; ++i) {
        BSNavmeshEdgeExtraInfo& edge = apNavmesh->ExtraEdgeInfo[i];
        if (edge.Portal.NavMeshID == apNavmesh->GetNavMeshID() && edge.Portal.sTriangle != 0xFFFF) {
            if (aTriIndex == edge.Portal.sTriangle) {
                apNavmesh->DeleteExtraEdgeInfo(i);
                --i;
            } else if (edge.Portal.sTriangle >= apNavmesh->Triangles.size) {
                edge.Portal.sTriangle = aTriIndex;
            }
        }
    }

    for (uint32_t i = 0; i < connectedInfos.size; ++i) {
        BSNavmeshInfo* pInfo = connectedInfos[i];
        for (uint16_t j = 0; j < (uint16_t)(pInfo->ConnectedNavmeshIDs.size + pInfo->sDoorCount); ++j) {
            BSNavmeshInfoMap* pInfoMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            uint32_t uiID = 0;
            if (j < pInfo->sDoorCount) {
                if (pInfo->pDoorNavmeshIDs)
                    uiID = pInfo->pDoorNavmeshIDs[j];
            } else {
                uint16_t k = j - pInfo->sDoorCount;
                if (k < pInfo->ConnectedNavmeshIDs.size)
                    uiID = pInfo->ConnectedNavmeshIDs[k];
            }
            BSNavmeshInfo* pOtherInfo = pInfoMap->GetNavMeshInfo(uiID);
            if (pOtherInfo && pOtherInfo == apNavmesh->QNavmeshInfo()) {
                // the game never loads the connected navmesh here: it reads through a null pointer
                NavMesh* pOther = 0;
                for (uint16_t e = 0; e < pOther->ExtraEdgeInfo.size; ++e) {
                    BSNavmeshEdgeExtraInfo& edge = pOther->ExtraEdgeInfo[e];
                    if (edge.Portal.NavMeshID == apNavmesh->GetNavMeshID() && edge.Portal.sTriangle != 0xFFFF) {
                        if (aTriIndex == edge.Portal.sTriangle) {
                            pOther->DeleteExtraEdgeInfo(e);
                            --e;
                        } else if (edge.Portal.sTriangle >= apNavmesh->Triangles.size) {
                            edge.Portal.sTriangle = aTriIndex;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_NavMesh_FixPortalsFromTriangleRemoval
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
