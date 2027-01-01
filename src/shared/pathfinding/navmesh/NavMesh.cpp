// Functions of shared/pathfinding/navmesh/NavMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <string.h>
#include "BSScrapArray.h"
#include <stddef.h>
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/HashMap.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnedRef.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/RefBase.h"
#include "shared/TESChildCell.h"
#include "shared/Visitor.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTableEntry.h"
#include "NiPointer.h"
#include "Setting.h"
#include "types/BSNavmeshObstacleUndoData.h"
#include "types/BSNavmeshTriangle.h"
#include "types/NavMeshWarningData.h"
#include "types/BSPathingDoor.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BSNavmeshObstacleData.h"
#include "types/BSNavmesh.h"
#include "types/NavMeshInfo.h"
#include "enums/BSContainer.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSTArray_BSNavmeshEdgeExtraInfo.h"
#include "layout/BSTScatterTableBase_unsigned_short_unsigned_short.h"
#include "layout/BSTSmartPointer_NavMesh.h"

template <class L, class R> struct ArrayEqualFunctor;

// @f4 0x14073d9d0  shared/pathfinding/navmesh/NavMesh.cpp:111
namespace ns_NavMesh_ctor {
extern "C" void TESForm_ctor(void* self);
extern "C" void BSNavmesh_ctor(void* self);
extern "C" void* TESChildCell_vftable;
extern "C" void* NavMesh_vftable_TESForm;
extern "C" void* NavMesh_vftable_TESChildCell;
extern "C" void* NavMesh_vftable_BSNavmesh;

struct NavMesh {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[0x5];
    void* vtable20;
    void* vtable28;
};

extern "C" NavMesh* NavMesh_ctor(NavMesh* self)
{
    TESForm_ctor(self);
    self->vtable20 = &TESChildCell_vftable;
    BSNavmesh_ctor(&self->vtable28);
    self->vtable = &NavMesh_vftable_TESForm;
    self->cFormType = 0x4c;
    self->vtable20 = &NavMesh_vftable_TESChildCell;
    self->vtable28 = &NavMesh_vftable_BSNavmesh;
    return self;
}
}   // namespace ns_NavMesh_ctor

// @f4 0x14073da30  shared/pathfinding/navmesh/NavMesh.cpp:118
namespace ns_NavMesh_dtor {
extern "C" void BSNavmeshInfo_SetNavMesh(void* self, uint32_t a);
extern "C" void BSNavmesh_dtor(void* self);
extern "C" void TESForm_dtor(void* self);
extern "C" void* NavMesh_vftable_TESForm;
extern "C" void* NavMesh_vftable_TESChildCell;
extern "C" void* NavMesh_vftable_BSNavmesh;
extern "C" void* TESChildCell_vftable;

struct NavMesh {
    void* vtable;
    uint8_t unk08[0x18];
    void* vtable20;
    uint8_t unk28[0x1e8];
    void* pNavmeshInfo;
};

extern "C" void NavMesh_dtor(NavMesh* self)
{
    self->vtable = &NavMesh_vftable_TESForm;
    void* rdi = reinterpret_cast<uint8_t*>(self) + 0x28;
    self->vtable20 = &NavMesh_vftable_TESChildCell;
    void* rcx = self->pNavmeshInfo;
    *reinterpret_cast<void**>(rdi) = &NavMesh_vftable_BSNavmesh;
    if (rcx != nullptr && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 0x40) == rdi) {
        BSNavmeshInfo_SetNavMesh(rcx, 0);
    }
    BSNavmesh_dtor(rdi);
    self->vtable20 = &TESChildCell_vftable;
    TESForm_dtor(self);
}
}   // namespace ns_NavMesh_dtor

// @f4 0x14073dab0  shared/pathfinding/navmesh/NavMesh.cpp:141
namespace ns_NavMesh_GetParentCell {
struct NavMesh;

struct Member208_Object
{
	char pPtr[0x8];
};

struct NavMesh
{
	char pad00[0x208];
	Member208_Object spParentCell;
    void GetParentCell();
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Pathing;
void Pathing_GetCell(unsigned __int64, void*);

void NavMesh::GetParentCell()
{
	Pathing_GetCell(BSTSingletonSDMBase_pinstanceS_Pathing, &spParentCell);
}
}   // namespace ns_NavMesh_GetParentCell

// @f4 0x14073dad0  shared/pathfinding/navmesh/NavMesh.cpp:165
namespace ns_NavMesh_GetSaveParentCell {
struct NavMesh;

struct Member1e8_Object
{
	char pPtr[0x8];
};

struct NavMesh
{
	char pad00[0x1e8];
	Member1e8_Object k1e8;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Pathing;
void Pathing_GetCell(unsigned __int64, void*);

void NavMesh_GetSaveParentCell(NavMesh* apThis)
{
	Pathing_GetCell(BSTSingletonSDMBase_pinstanceS_Pathing, &apThis->k1e8);
}
}   // namespace ns_NavMesh_GetSaveParentCell

// @f4 0x14073daf0  shared/pathfinding/navmesh/NavMesh.cpp:174
namespace ns_NavMesh_GetParentSpace {
uint64_t Pathing_GetCell(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_Pathing;

uint64_t NavMesh_GetParentSpace(uint64_t self)
{
    const uint64_t value131 = BSTSingletonSDMBase_pinstanceS_Pathing;
    const uint64_t callResult231 = Pathing_GetCell(value131, self + 0x208);
    if (!(callResult231 == 0)) {
        const uint64_t value331 = BSTSingletonSDMBase_pinstanceS_Pathing;
        const uint64_t callResult431 = Pathing_GetCell(value331, self + 0x208);
        const uint8_t value481 = *reinterpret_cast<const uint8_t*>(callResult431 + 0x40);
        if ((!((value481 & 1) != 0)) && (!((*reinterpret_cast<const uint64_t*>(callResult431 + 0xc8)) == 0))) {
            const uint64_t value641 = BSTSingletonSDMBase_pinstanceS_Pathing;
            const uint64_t callResult741 = Pathing_GetCell(value641, self + 0x208);
            const uint8_t value791 = *reinterpret_cast<const uint8_t*>(callResult741 + 0x40);
            if (!((value791 & 1) != 0)) {
                const uint64_t value851 = *reinterpret_cast<const uint64_t*>(callResult741 + 0xc8);
                return value851;
            } else {
                return static_cast<uint64_t>(0);
            }
        } else {
            const uint64_t value981 = BSTSingletonSDMBase_pinstanceS_Pathing;
            return Pathing_GetCell(value981, self + 0x208);
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace ns_NavMesh_GetParentSpace

// @f4 0x14073db80  shared/pathfinding/navmesh/NavMesh.cpp:188
// Stand-in for the 0x14 bytes of object state that precede the field handed in.
struct NavMeshTrailingField {
    int unk00;
};

int NavMesh_QNavmeshID(int* field)
{
    return field[-5];
}

// @f4 0x14073db90  shared/pathfinding/navmesh/NavMesh.cpp:194
// Always true (a trivial override).
bool NavMesh_CanChangeNavmesh()
{
    return true;
}

// @f4 0x14073dba0  shared/pathfinding/navmesh/NavMesh.cpp:203
// Reasoned: calls virtual 0x148 with true.
class NavMesh_OnNavmeshChanged_Object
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
    virtual void Unk028();    virtual void Set(bool value); // 0x148

    void NavMesh_OnNavmeshChanged();
};

void NavMesh_OnNavmeshChanged_Object::NavMesh_OnNavmeshChanged()
{
    Set(true);
}

// @f4 0x14073dbc0  shared/pathfinding/navmesh/NavMesh.cpp:208
// Does nothing (an empty override or callback).
void NavMesh_OnNavmeshErrorDetected()
{
}

// @f4 0x14073dbd0  shared/pathfinding/navmesh/NavMesh.cpp:216
namespace ns_NavMesh_ClearNavMesh {
extern "C" void BSNavmesh_DoClearNavMesh(void* self);
extern "C" void* TES_GetNavMeshInfoMap(void* self);
extern "C" void NavMeshInfoMap_DeleteNavMeshInfo(void* self, uint32_t id);
extern "C" void* tes;

struct NavMesh {
    uint8_t unk00[0x28];
    void* vtable28;
    uint8_t unk30[0x1e0];
    void* ptr210;
};

extern "C" void NavMesh_ClearNavMesh(NavMesh* self)
{
    BSNavmesh_DoClearNavMesh(&self->unk00[0x28]);
    if (self->ptr210 != nullptr) {
        void* vtbl = self->vtable28;
        uint32_t id = reinterpret_cast<uint32_t(__fastcall*)(void*)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 8))(&self->unk00[0x28]);
        void* obj = TES_GetNavMeshInfoMap(tes);
        NavMeshInfoMap_DeleteNavMeshInfo(obj, id);
        self->ptr210 = nullptr;
    }
}
}   // namespace ns_NavMesh_ClearNavMesh

// @f4 0x14073e230  shared/pathfinding/navmesh/NavMesh.cpp:583
// Does nothing (an empty override or callback).
void NavMesh_DeleteDoorPortalFromTriangle_TESObjectREFR()
{
}

// @f4 0x14073e240  shared/pathfinding/navmesh/NavMesh.cpp:490
namespace ns_NavMesh_DeleteDoorPortalFromTriangle_ushort {
extern "C" int BSNavmesh_GetDoorPortalArrayIndex(void* self, uint16_t key);
extern "C" void NavMesh_DeleteDoorPortalFromArray(void* self, int index);

struct NavMesh {
    uint8_t unk00[0x28];
    uint8_t unk28[0x28];
    void* Triangles_pBuffer;
};

extern "C" void NavMesh_DeleteDoorPortalFromTriangle_ushort(NavMesh* self, uint16_t aiTriangleDoorPortalIndex)
{
    int idoorPortalIndex = BSNavmesh_GetDoorPortalArrayIndex(&self->unk28, aiTriangleDoorPortalIndex);
    while (idoorPortalIndex != -1) {
        NavMesh_DeleteDoorPortalFromArray(self, idoorPortalIndex);
        idoorPortalIndex = BSNavmesh_GetDoorPortalArrayIndex(&self->unk28, aiTriangleDoorPortalIndex);
    }
    uint64_t off = (uint64_t)aiTriangleDoorPortalIndex + (uint64_t)aiTriangleDoorPortalIndex * 2;
    uint8_t* base = static_cast<uint8_t*>(self->Triangles_pBuffer);
    *reinterpret_cast<uint32_t*>(base + off * 8 + 0x10) &= 0xfffffbffU;
}
}   // namespace ns_NavMesh_DeleteDoorPortalFromTriangle_ushort

// @f4 0x14073e3e0  shared/pathfinding/navmesh/NavMesh.cpp:3021
struct NavMesh {
    char m_pad_0x0[0x210];
    void* pNavmeshInfo;
    void SetNavMeshInfo(NavMeshInfo* v);
};

void NavMesh::SetNavMeshInfo(NavMeshInfo* v) { pNavmeshInfo = v; }

// @f4 0x14073e8d0  shared/pathfinding/navmesh/NavMesh.cpp:636
// addr: 0x14073e8d0
// src: PC_PDB_2019 0x14073e8d0
// src: public symbol name, PC_PDB_2019 0x14073e8d0

// ExtraNavMeshPortal vftable
extern void* ExtraNavMeshPortal_vftable[];

// BSPointerHandle<TESObjectREFR>
struct LocalBSPointerHandle
{
    uint32_t iBits;
    LocalBSPointerHandle() : iBits(0) {}
    LocalBSPointerHandle(const LocalBSPointerHandle& other) : iBits(other.iBits) {}
    const uint32_t* get() const { return &iBits; }
};

// PathingDoor
struct LocalPathingDoor
{
    // QDoor
    LocalBSPointerHandle PathingDoor_QDoor() const throw();
};

// BSHandleRefObject
struct LocalBSHandleRefObject
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};

struct LocalExtraNavMeshPortal;

// ExtraDataList
struct LocalExtraDataList
{
    // SetNavMeshPortal
    void ExtraDataList_SetNavMeshPortal(LocalExtraNavMeshPortal* apPortal) throw();
};

// TESObjectREFR
struct LocalTESObjectREFR
{
    char pad000[0x20];
    LocalBSHandleRefObject handleRefObject;
    char pad030[0xd0];
    LocalExtraDataList* spExtraList;
};

// NiPointer<TESObjectREFR>
struct LocalNiPointer
{
    LocalTESObjectREFR* m_pObject;
};

// LookupREFRByHandle
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, LocalNiPointer& out) throw();

inline LocalTESObjectREFR* LookupDoor(const uint32_t* handle)
{
    LocalNiPointer spdoor;
    spdoor.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spdoor);
    return spdoor.m_pObject;
}

// NavMesh door entry
struct NavMeshDoor
{
    LocalPathingDoor* spDoor;
    uint16_t iOwningTriangleIndex;
};

// NavMesh
struct LocalNavMesh
{
    char pad000[0x80];
    NavMeshDoor* DoorPortals_pBuffer;
    char pad088[8];
    uint32_t DoorPortals_iSize;

    // CreateDoorConnectionsFromNavmesh
    void NavMesh_CreateDoorConnectionsFromNavmesh();
};

// NavMeshPortal
struct LocalNavMeshPortal
{
    LocalNavMesh* pMesh;
    uint16_t iTriIndex;
};

// BSExtraData
struct LocalBSExtraData
{
    void* vftable;
    LocalBSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;

    LocalBSExtraData(uint8_t type) : pNext(0), usFlags(0), ucType(type) {}
};

// ExtraNavMeshPortal
struct LocalExtraNavMeshPortal : LocalBSExtraData
{
    LocalNavMeshPortal portal;

    LocalExtraNavMeshPortal(LocalNavMesh* apMesh, uint16_t usId)
        : LocalBSExtraData(0x57)
    {
        vftable = ExtraNavMeshPortal_vftable;
        portal.pMesh = apMesh;
        portal.iTriIndex = usId;
    }
};

void LocalNavMesh::NavMesh_CreateDoorConnectionsFromNavmesh()
{
    const uint32_t count = DoorPortals_iSize;
    for (uint32_t i = 0; i < count; ++i) {
        NavMeshDoor& door = DoorPortals_pBuffer[i];
        LocalTESObjectREFR* refr = LookupDoor(door.spDoor->PathingDoor_QDoor().get());
        if (!refr)
            continue;
        LocalExtraNavMeshPortal extraPortal(this, door.iOwningTriangleIndex);
        refr->spExtraList->ExtraDataList_SetNavMeshPortal(&extraPortal);
        LocalBSHandleRefObject* ref = &refr->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}

// @f4 0x14073e9e0  shared/pathfinding/navmesh/NavMesh.cpp:881
namespace ns_NavMesh_LinkSingleTriangle {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};

struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;

  bool IsEdgeExtraInfo(int aiEdge) const { return (TriangleFlags & (1 << aiEdge)) != 0; }
  void SetTriangle(int aiEdge, unsigned short ausTriangle) {
    TriangleFlags &= ~(1 << aiEdge);
    Triangles[aiEdge] = ausTriangle;
  }
};

class NavMesh {
public:
  char pad00[0x50];
  BSTArray<BSNavmeshTriangle> Triangles;

  BSNavmeshTriangle &GetTriangle(unsigned short ausTriIndex) { return Triangles[ausTriIndex]; }
  void LinkSingleTriangle(unsigned short aiTriIndex);
};

// src: PC_PDB_2019 0x14073e9e0
void NavMesh::LinkSingleTriangle(unsigned short aiTriIndex) {
  if (aiTriIndex == 0xffff)
    return;
  BSNavmeshTriangle &tri = GetTriangle(aiTriIndex);
  for (int i = 0; i < 3; ++i) {
    if (!tri.IsEdgeExtraInfo(i))
      tri.SetTriangle(i, 0xffff);
  }
  for (int vertex1index = 0; vertex1index < 3; ++vertex1index) {
    unsigned int nextEdge = vertex1index + 1 == 3 ? 0 : vertex1index + 1;
    for (unsigned int j = 0; j < Triangles.size; ++j) {
      if (j == aiTriIndex)
        continue;
      BSNavmeshTriangle &pothertri = GetTriangle(j);
      for (unsigned int k = 0; k < 3; ++k) {
        unsigned int othervert2index = k + 1;
        if (othervert2index == 3)
          othervert2index = 0;
        if (tri.Vertices[vertex1index] == pothertri.Vertices[othervert2index] && tri.Vertices[nextEdge] == pothertri.Vertices[k]) {
          tri.SetTriangle(vertex1index, j);
          pothertri.SetTriangle(k, aiTriIndex);
        }
      }
    }
  }
}
}   // namespace ns_NavMesh_LinkSingleTriangle

// @f4 0x14073ebb0  shared/pathfinding/navmesh/NavMesh.cpp:3224
namespace Navigation {

struct BSNavmeshTriangle {
  unsigned short vertices[3], neighbors[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
  bool external(int edge) const { return (flags & (1u << edge)) != 0; }
};
struct Portal {
  unsigned type, meshID;
  unsigned short triangle;
  unsigned char edge;
};
template <class T> struct MeshArray : BSTArray<T, BSTArrayHeapAllocator> {
  T *entries() const { return static_cast<T *>(data); }
};
struct BSNavmesh {
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const;
  unsigned uiRefCount;
  MeshArray<NiPoint3> Vertices;
  MeshArray<BSNavmeshTriangle> Triangles;
  MeshArray<Portal> portals;
};
class BSNavmeshInfo;
extern bool BSNavmeshInfo_GetNavMesh(BSNavmeshInfo const *self, BSNavmesh *&aReturnNavMeshPtr);
struct BSNavmeshInfoMap {
  virtual ~BSNavmeshInfoMap();
  virtual BSNavmeshInfo *GetNavMeshInfoFixID(unsigned);
  virtual BSNavmeshInfo *GetNavmeshInfo(unsigned);
};
extern BSNavmeshInfoMap *BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
struct TESChildCell {
  virtual ~TESChildCell();
};
struct NavMesh : TESForm, TESChildCell, BSNavmesh {
  bool TryFixPortalEdgeIndices();
  __forceinline void RepairPortal(Portal *portal, unsigned short triangleIndex, int side,
                                  bool &valid) {
    BSNavmeshInfo *info = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavmeshInfo(portal->meshID);
    if (info) {
      BSNavmesh *other = 0;
      if (BSNavmeshInfo_GetNavMesh(info, other)) {
        if (portal->triangle < other->Triangles.size) {
          RepairReturnLink(other, portal, triangleIndex, side, valid);
        } else {
          valid = false;
        }
      } else
        valid = false;
    } else
      valid = false;
  }
  __forceinline void RepairReturnLink(BSNavmesh *&other, Portal *portal,
                                      unsigned short triangleIndex, int side, bool &valid) {
    bool missingForward = true, missingReturn = true;
    BSNavmeshTriangle &adjacent = other->Triangles.entries()[portal->triangle];
    for (int reverse = 0; static_cast<unsigned>(reverse) < 3; ++reverse) {
      if (!adjacent.external(reverse))
        continue;
      unsigned short backIndex = adjacent.neighbors[reverse];
      if (backIndex < other->portals.size) {
        Portal *back = &other->portals.entries()[backIndex];
        if (!back) {
          valid = false;
          continue;
        }
        if (back->meshID == QNavmeshID() && back->triangle == triangleIndex) {
          if (portal->edge == reverse)
            missingForward = false;
          else {
            portal->edge = static_cast<unsigned char>(reverse);
            missingForward = false;
          }
          if (back->edge == side)
            missingReturn = false;
          else {
            back->edge = static_cast<unsigned char>(side);
            missingReturn = false;
          }
        }
      } else
        valid = false;
    }
    if (missingForward || missingReturn)
      valid = false;
  }
};
// Repairs both directions of each external triangle connection.
bool NavMesh::TryFixPortalEdgeIndices() {
  bool valid = true;
  int count = static_cast<unsigned short>(Triangles.size);
  for (unsigned short triIndex = 0; triIndex < count; ++triIndex) {
    BSNavmeshTriangle &ptri = Triangles.entries()[triIndex];
    for (int edgeIndex = 0; edgeIndex < 3; ++edgeIndex) {
      if (!ptri.external(edgeIndex))
        continue;
      unsigned short portalIndex = ptri.neighbors[edgeIndex];
      if (portalIndex < portals.size) {
        Portal *portal = &portals.entries()[portalIndex];
        if (portal) {
          if (!portal->meshID || portal->meshID == ~0u) {
            valid = false;
            continue;
          }
          RepairPortal(portal, triIndex, edgeIndex, valid);
        } else
          valid = false;
      } else
        valid = false;
    }
  }
  return valid;
}
} // namespace Navigation

// @f4 0x14073f0e0  shared/pathfinding/navmesh/NavMesh.cpp:1610
namespace ns_NavMesh_FixPortalsFromNavMeshDeletion_BSTSmartPointer {
struct Object;

struct Object
{
	unsigned __int64 pPtr;
};

unsigned __int64 BSNavmesh_QNavmeshInfo(unsigned __int64);
void NavMesh_FixPortalsFromNavMeshDeletion_NavMeshInfo(unsigned __int64);

void NavMesh_FixPortalsFromNavMeshDeletion_BSTSmartPointer(Object* apNavmesh)
{
	unsigned __int64 navmeshInfo = BSNavmesh_QNavmeshInfo(apNavmesh->pPtr + 0x28);
	NavMesh_FixPortalsFromNavMeshDeletion_NavMeshInfo(navmeshInfo);
}
}   // namespace ns_NavMesh_FixPortalsFromNavMeshDeletion_BSTSmartPointer

// @f4 0x14073f110  shared/pathfinding/navmesh/NavMesh.cpp:1618
namespace ns_NavMesh_FixPortalsFromNavMeshDeletion_NavMeshInfo {
class NavMeshInfo;
class BSNavmeshInfo;
class TESFile;



// src: reasoned from the element stride and destination mesh ID.
struct BSNavmeshExtraEdgeInfo {
    uint16_t triangleIndex;
    uint16_t edgeIndex;
    uint32_t meshID;
    uint16_t targetTriangleIndex;
    uint16_t flags;
};

// src: RTTI and the extra edge array accessed by portal maintenance.
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    volatile long refCount;
    BSTArrayHeapAllocator vertices;
    BSTArrayBase vertexCount;
    BSTArrayHeapAllocator triangles;
    BSTArrayBase triangleCount;
    BSTArrayHeapAllocator extraEdgeInfo;
    BSTArrayBase extraEdgeInfoCount;

    void DeleteExtraEdgeInfo(uint16_t index);
};

// src: PC_PDB_2019 0x14073f110
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    static void FixPortalsFromNavMeshDeletion(NavMeshInfo* apNavmeshInfo);
};

// src: development symbols and the two kinds of adjacency storage.
class BSNavmeshInfo {
public:
    uint32_t NavMeshID;
    float ApproxLocation_x;
    float ApproxLocation_y;
    float ApproxLocation_z;
    uint32_t location;
    uint32_t pathingFlags;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator dynamicAdjacentMeshes;
    BSTArrayBase dynamicAdjacentMeshCount;
    uint32_t precomputedPathFlags;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;
    BSNavmesh* pNavMesh;

    uint16_t GetAdjacentMeshCount() const
    {
        return static_cast<uint16_t>(usAdjacentMeshCount + dynamicAdjacentMeshCount.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t index) const
    {
        uint32_t meshID = 0;
        if (index < usAdjacentMeshCount) {
            if (pAdjacentMeshesA)
                meshID = pAdjacentMeshesA[index];
        } else {
            index -= usAdjacentMeshCount;
            if (index < dynamicAdjacentMeshCount.size)
                meshID = static_cast<uint32_t*>(dynamicAdjacentMeshes.data)[index];
        }
        return meshID;
    }

    void RemoveAdjacentMeshByIndex(uint16_t index);
};

// src: PC_PDB_2019 0x14073f110
class NavMeshInfo : public BSNavmeshInfo {};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

// src: the connected info array uses the shared heap allocator and count.
class ConnectedNavmeshInfos : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }

    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    BSNavmeshInfo* operator[](uint32_t index) const
    {
        return static_cast<BSNavmeshInfo**>(data)[index];
    }
};

// src: RTTI and the map's virtual lookup and collection operations.
class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(uint32_t meshID);
    virtual BSNavmeshInfo* GetNavMeshInfo(uint32_t meshID);
    virtual void GetAllNavMeshInfo(ConnectedNavmeshInfos* infos);
};

// src: RTTI for the two bases.
class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap {};

// src: development symbols for the map and form lookups.
class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};

class Pathing {
public:
    TESForm* GetFormByNumericID(uint32_t meshID) const;
};

extern TES* tes;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

// src: intrusive ownership inferred from the reference count operations.
template <class T>
class NavmeshPtr {
public:
    explicit NavmeshPtr(BSNavmesh* base) : pointer(nullptr)
    {
        if (base) {
            T* ptr = static_cast<T*>(base);
            if (ptr) {
                _InterlockedIncrement(&ptr->refCount);
                pointer = ptr;
            }
        }
    }

    void Release()
    {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }

    NavmeshPtr& operator=(T* ptr)
    {
        if (ptr != pointer) {
            T* previous = pointer;
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            pointer = ptr;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                delete previous;
        }
        return *this;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x14073f110
void NavMesh::FixPortalsFromNavMeshDeletion(NavMeshInfo* apNavmeshInfo)
{
    if (!apNavmeshInfo)
        return;

    ConnectedNavmeshInfos connectedInfosA;
    connectedInfosA.Initialize();
    tes->GetNavMeshInfoMap()->GetAllNavMeshInfo(&connectedInfosA);

    for (uint32_t i = 0; i < connectedInfosA.size; ++i) {
        BSNavmeshInfo* adjacentInfo = connectedInfosA[i];
        uint16_t p = 0;
        while (p < adjacentInfo->GetAdjacentMeshCount()) {
            BSNavmeshInfoMap* infoMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            uint32_t adjacentID = adjacentInfo->GetAdjacentMeshID(p);
            if (infoMap->GetNavMeshInfo(adjacentID) == apNavmeshInfo) {
                NavmeshPtr<NavMesh> adjacentMesh(adjacentInfo->pNavMesh);
                if (!adjacentInfo->pNavMesh) {
                    TESForm* form = BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(adjacentInfo->NavMeshID);
                    if (form)
                        adjacentMesh = dynamic_cast<NavMesh*>(form);
                }

                if (adjacentMesh.get()) {
                    adjacentMesh->SetAltered(true);
                    for (uint16_t e = 0; e < adjacentMesh->extraEdgeInfoCount.size; ++e) {
                        if (static_cast<BSNavmeshExtraEdgeInfo*>(adjacentMesh->extraEdgeInfo.data)[e].meshID ==
                            apNavmeshInfo->NavMeshID) {
                            adjacentMesh->DeleteExtraEdgeInfo(e);
                            --e;
                        }
                    }
                }

                adjacentInfo->RemoveAdjacentMeshByIndex(p);
                adjacentMesh.Release();
            } else {
                ++p;
            }
        }
    }
    connectedInfosA.Destroy();
}
}   // namespace ns_NavMesh_FixPortalsFromNavMeshDeletion_NavMeshInfo

// @f4 0x14073f3a0  shared/pathfinding/navmesh/NavMesh.cpp:158
namespace ns_NavMesh_SetParentCell {
struct NavMesh;

struct Member208_Object
{
	char pPtr[0x8];
};

struct NavMesh
{
	char pad00[0x208];
	Member208_Object spParentCell;
    void SetParentCell(unsigned __int64 auiArg1);
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Pathing;
void Pathing_GetPathingCell_TESObjectCELL(unsigned __int64, unsigned __int64, void*);

void NavMesh::SetParentCell(unsigned __int64 apParentCell)
{
	Pathing_GetPathingCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_Pathing, apParentCell, &spParentCell);
}
}   // namespace ns_NavMesh_SetParentCell

// @f4 0x14073f3c0  shared/pathfinding/navmesh/NavMesh.cpp:2012
namespace ns_NavMesh_GetMatchingEdge {
struct BSNavmesh
{
    virtual ~BSNavmesh() {}
    long uiRefCount;
};

struct RefObject
{
    virtual ~RefObject() {}
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long uiRefCount;
};

struct NavMesh
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSNavmesh handle;
    bool GetMatchingEdge(void* ausTriangleIndex, void* aiEdgeIndex, RefObject** dest, void* arOtherTriangleIndex, void* arOtherEdgeIndex);
};

bool BSNavmesh_GetMatchingEdge_BSTSmartPointer(BSNavmesh* source, void* arg2, void* arg3, BSNavmesh** out, void* arg5, void* arg6);

static inline RefObject* objectFromHandle(BSNavmesh* handle)
{
    return reinterpret_cast<RefObject*>(reinterpret_cast<char*>(handle) - 0x28);
}

bool NavMesh::GetMatchingEdge(void* ausTriangleIndex, void* aiEdgeIndex, RefObject** aspReturnNavMesh, void* arOtherTriangleIndex, void* arOtherEdgeIndex)
{
    BSNavmesh* spreturnNavmesh = 0;
    bool bret = BSNavmesh_GetMatchingEdge_BSTSmartPointer(&this->handle, ausTriangleIndex, aiEdgeIndex, &spreturnNavmesh, arOtherTriangleIndex, arOtherEdgeIndex);

    RefObject* newObject = 0;
    if (spreturnNavmesh)
        newObject = objectFromHandle(spreturnNavmesh);

    RefObject* oldObject = *aspReturnNavMesh;
    if (newObject != oldObject)
    {
        if (newObject)
            _InterlockedIncrement(&newObject->uiRefCount);

        *aspReturnNavMesh = newObject;

        if (oldObject && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
            delete oldObject;
    }

    BSNavmesh* released = spreturnNavmesh;
    if (released && _InterlockedDecrement(&released->uiRefCount) == 0)
        delete released;

    return bret;
}
}   // namespace ns_NavMesh_GetMatchingEdge

// @f4 0x14073f4a0  shared/pathfinding/navmesh/NavMesh.cpp:2041
namespace ns_NavMesh_MakeCopy {
class NavMesh;

extern bool BSTArray_CopyTo_BSNavmeshVertex(const void* self, void* arDestArray);  // BSTArray<BSNavmeshVertex>::CopyTo
extern bool BSTArray_CopyTo_BSNavmeshTriangle(const void* self, void* arDestArray);  // BSTArray<BSNavmeshTriangle>::CopyTo
extern bool BSTArray_CopyTo_BSNavmeshEdgeExtraInfo(const void* self, void* arDestArray);  // BSTArray<BSNavmeshEdgeExtraInfo>::CopyTo
extern bool BSTArray_CopyTo_BSNavmeshCoverEdge(const void* self, void* arDestArray);  // BSTArray<BSNavmeshCoverEdge>::CopyTo
extern void BSTHashMapBase_CopyTo_ushort(const void* self, void* arRhs);        // BSTHashMap<uint16_t, uint16_t>::CopyTo
extern void BSNavmeshGrid_CopyTo(const void* self, void* apGrid);       // BSNavmeshGrid::CopyTo
extern bool BSTArray_CopyTo_BSNavmeshObstacleUndoData(const void* self, void* arDestArray);  // BSTArray<NiPointer<BSNavmeshObstacleUndoData>>::CopyTo
extern bool BSTArray_CopyTo_BSNavmeshClosedDoorInfo(const void* self, void* arDestArray);  // BSTArray<BSNavmeshClosedDoorInfo>::CopyTo
extern bool BSTArray_CopyTo_BSNavmeshWaypoint(const void* self, void* arDestArray);  // BSTArray<BSNavmeshWaypoint>::CopyTo
extern bool BSTArray_CopyTo_BSNavmeshTriangleDoorPortal(const void* self, void* arDestArray);  // BSTArray<BSNavmeshTriangleDoorPortal>::CopyTo
extern void BSTSetBase_CopyTo_uint(const void* self, void* arRhs);        // BSTSet<uint32_t>::CopyTo
extern void BSTHashMapBase_CopyTo_uint_BSTDefaultScatterTable(const void* self, void* arRhs);        // BSTHashMap<uint32_t, uint32_t>::CopyTo
extern bool BSTArray_CopyTo_BSNavmesh(const void* self, void* arDestArray);  // BSTArray<BSNavmesh::DisabledLink>::CopyTo

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        T* p = rhs.pObject;
        T* old = pObject;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            pObject = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    volatile long refCount;
};

class BSNavmeshInfo : public BSIntrusiveRefCounted {};

struct BSTArrayStorage : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

struct BSTScatterTableStorage {
    uint64_t pad00;
    uint8_t pad08[0x28];
};

struct PrecutEntry {
    uint32_t key;
    void* value;  // BSTArray<uint16_t>*
    PrecutEntry* next;
};

struct PrecutIterator {
    PrecutEntry* cur;
    PrecutEntry* limit;
};

struct PrecutMap {
    __forceinline PrecutIterator Begin() const {
        PrecutIterator it = { 0, 0 };
        if (entries) {
            it.limit = entries + capacity;
            it.cur = entries;
            bool found = false;
            while (!found && it.cur < it.limit) {
                if (it.cur->next) found = true; else ++it.cur;
            }
        }
        return it;
    }

    __forceinline PrecutIterator End() const {
        PrecutIterator it = { 0, 0 };
        if (entries) {
            it.limit = entries + capacity;
            it.cur = it.limit;
        }
        return it;
    }

    template <class F>
    __forceinline void ForEach(F& f) const {
        int result = 1;
        PrecutIterator it = Begin();
        PrecutIterator end = End();
        while (it.cur != end.cur && result == 1) {
            result = f(it.cur->key, it.cur->value);
            do {
                ++it.cur;
            } while (it.cur < it.limit && !it.cur->next);
        }
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    void* sentinel;
    void* allocator;
    PrecutEntry* entries;
};

struct CopyPrecutsFunctor;
extern int NavMesh_lambda_5553ead6_operator_call(const CopyPrecutsFunctor* self, uint32_t key, void* pArray);  // lambda in NavMesh::MakeCopy

struct CopyPrecutsFunctor {
    BSTSmartPointer<NavMesh>* pDest;
    int operator()(uint32_t key, void* pArray) const { return NavMesh_lambda_5553ead6_operator_call(this, key, pArray); }
};


class BSNavmesh {
public:
    virtual ~BSNavmesh();
    void ClearPrecuts();

    uint64_t pad08;
    BSTArrayStorage vertices;          // 0x38
    BSTArrayStorage triangles;         // 0x50
    BSTArrayStorage edgeExtraInfo;     // 0x68
    BSTArrayStorage doorPortals;       // 0x80
    BSTArrayStorage closedDoors;       // 0x98
    BSTArrayStorage coverEdges;        // 0xb0
    uint8_t coverEdgeMap[0x30];        // 0xc8
    uint8_t navmeshGrid[0x30];         // 0xf8
    BSTArrayStorage obstacleUndoData;  // 0x128
    uint8_t pad140[0x20];
    PrecutMap precutMap;               // 0x160
    uint8_t triangleSet[0x30];         // 0x190
    uint8_t triangleMap[0x30];         // 0x1c0
    BSTArrayStorage disabledLinks;     // 0x1f0
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    void MakeCopy(BSTSmartPointer<NavMesh>& spDestNavMesh) const;

    BSTSmartPointer<BSNavmeshInfo> spNavmeshInfo;  // 0x208
    uint64_t pad210;
    BSTArrayStorage waypoints;                     // 0x218
};

// src: PC_PDB_2019 0x14073f4a0
void NavMesh::MakeCopy(BSTSmartPointer<NavMesh>& spDestNavMesh) const
{
    spDestNavMesh->spNavmeshInfo = spNavmeshInfo;
    BSTArray_CopyTo_BSNavmeshVertex(&vertices, &spDestNavMesh->vertices);
    BSTArray_CopyTo_BSNavmeshTriangle(&triangles, &spDestNavMesh->triangles);
    BSTArray_CopyTo_BSNavmeshEdgeExtraInfo(&edgeExtraInfo, &spDestNavMesh->edgeExtraInfo);
    BSTArray_CopyTo_BSNavmeshCoverEdge(&coverEdges, &spDestNavMesh->coverEdges);
    BSTHashMapBase_CopyTo_ushort(&coverEdgeMap, &spDestNavMesh->coverEdgeMap);
    BSNavmeshGrid_CopyTo(&navmeshGrid, &spDestNavMesh->navmeshGrid);
    BSTArray_CopyTo_BSNavmeshObstacleUndoData(&obstacleUndoData, &spDestNavMesh->obstacleUndoData);
    BSTArray_CopyTo_BSNavmeshClosedDoorInfo(&closedDoors, &spDestNavMesh->closedDoors);
    BSTArray_CopyTo_BSNavmeshWaypoint(&waypoints, &spDestNavMesh->waypoints);
    BSTArray_CopyTo_BSNavmeshTriangleDoorPortal(&doorPortals, &spDestNavMesh->doorPortals);
    BSTSetBase_CopyTo_uint(&triangleSet, &spDestNavMesh->triangleSet);
    BSTHashMapBase_CopyTo_uint_BSTDefaultScatterTable(&triangleMap, &spDestNavMesh->triangleMap);
    BSTArray_CopyTo_BSNavmesh(&disabledLinks, &spDestNavMesh->disabledLinks);
    spDestNavMesh->ClearPrecuts();
    CopyPrecutsFunctor functor = { &spDestNavMesh };
    precutMap.ForEach(functor);
}
}   // namespace ns_NavMesh_MakeCopy

// @f4 0x14073f6b0  shared/pathfinding/navmesh/NavMesh.cpp:2081
namespace ns_NavMesh_MakeCopyForObstacle {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    typedef V ValueType;
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140744980
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator() : entry(0), last(0) {}
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || !entry->IsEmpty(); }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }
    E& operator*() const { return *entry; }

    unsigned short GetKey() const { return entry->first; }
    typename E::ValueType& GetItem() const { return entry->second; }

    E* entry;
    E* last;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    typedef BSTScatterTableIterator<typename Kernel::Entry> iterator;

    iterator begin() const
    {
        return iterator(this->entries, this->size);
    }
    iterator end() const { return iterator(this->entries ? this->entries + this->size : 0); }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableIterator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> > iterator;

    iterator begin() const { return table.begin(); }
    iterator end() const { return table.end(); }

    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};



class NavMesh;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Manager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

typedef BSTHashMap<unsigned short, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable> ObstacleMap;

class BSNavmeshObstacleInfo {
public:
    ObstacleMap Map;
};

class NavMesh {
public:
    void MakeCopy(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spDestNavMesh) const;
    void MakeCopyForObstacle(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spDestNavMesh) const;

    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t Vertices_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t Triangles_pBuffer;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t ExtraEdgeInfo_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t DoorPortals_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t ClosedDoors_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t CoverArray_pBuffer;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t CoverMap_pTerminator;
    uint64_t unk0E8;
    uint64_t CoverMap_pTable;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t MeshGrid_GridData;
    uint64_t Obstacles_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    BSNavmeshObstacleInfo* pObstacles;
};

// src: PC_PDB_2019 0x14073f6b0
void NavMesh::MakeCopyForObstacle(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spDestNavMesh) const
{
    MakeCopy(spDestNavMesh);
    BSNavmeshObstacleInfo* pinfo = pObstacles;
    // Q14: the copy loop works through a local reference to the destination.
    BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spdest = spDestNavMesh;
    for (ObstacleMap::iterator iter = pinfo->Map.begin(), iterEnd = pinfo->Map.end(); iter != iterEnd; ++iter)
        spdest->pObstacles->Map.SetAt(iter.GetKey(), iter.GetItem());
}
}   // namespace ns_NavMesh_MakeCopyForObstacle

// @f4 0x14073f800  shared/pathfinding/navmesh/NavMesh.cpp:2029
namespace ns_NavMesh_Transform {
struct Item;

struct NavMesh {
    char unknown000[0x28];
    Part second;
    char unknown029[0xf];
    Part first;

    void NavMesh_Transform(Item* item);
};

void BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_ForEach_Transformer(Part* part, Item** item);
void BSNavmesh_CreateGrid(Part* part);

// Adds the item, then updates.
void NavMesh::NavMesh_Transform(Item* aTransform)
{
    { Item* xformer = aTransform; BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_ForEach_Transformer(&first, &xformer); } BSNavmesh_CreateGrid(&second);
}
}   // namespace ns_NavMesh_Transform

// @f4 0x1407416f0  shared/pathfinding/navmesh/NavMesh.cpp:2848
namespace ns_NavMesh_CheckNavMeshAgainstNeighbors {
struct CellReference {
  virtual void destroy(unsigned freeStorage);
  char formState[0x28];
  long uiRefCount;
  void retain() { _InterlockedIncrement(&uiRefCount); }
  void release() {
    if (!_InterlockedDecrement(&uiRefCount))
      destroy(true);
  }
};
struct ReferenceLock {
  void BSReadWriteLock_LockForRead();
  void BSReadWriteLock_UnlockRead();
};
extern ReferenceLock NavMeshArray_ArrayAccessLock;
struct NavMeshArray {
  CellReference **NavMeshes_pBuffer;
  unsigned NavMeshes_iAllocSize, allocatorState, NavMeshes_iSize;
  CellReference *get(unsigned i) {
    NavMeshArray_ArrayAccessLock.BSReadWriteLock_LockForRead();
    CellReference *reference;
    if (i >= NavMeshes_iSize)
      reference = 0;
    else {
      reference = NavMeshes_pBuffer[i];
      if (reference)
        reference->retain();
    }
    NavMeshArray_ArrayAccessLock.BSReadWriteLock_UnlockRead();
    return reference;
  }
};
struct Cell;
struct WorldSpace {
  Cell *TESWorldSpace_GetCellFromKey(unsigned);
};
struct Cell {
  char form[0x40];
  unsigned char flags;
  char cellData[0x87];
  WorldSpace *world;
  void TESObjectCELL_GetDataXandY(short *, short *);
  NavMeshArray *TESObjectCELL_GetNavMeshArray();
};
struct CellHandle {};
struct CellStore {
  Cell *Pathing_GetCell(CellHandle *);
};
extern CellStore *BSTSingletonSDMBase_pinstanceS_Pathing;
struct NavMesh : CellReference {
  char taskData[0x208 - sizeof(CellReference)];
  CellHandle spParentCell;
  Cell *getCell() { return BSTSingletonSDMBase_pinstanceS_Pathing->Pathing_GetCell(&spParentCell); }
  WorldSpace *getWorld() {
    Cell *current = getCell();
    return current->flags & 1 ? 0 : current->world;
  }
    bool CheckNavMeshAgainstNeighbors();
};
bool NavMesh::CheckNavMeshAgainstNeighbors() {
  if (!getCell() || (getCell()->flags & 1))
    return true;
  {
    if (this)
      retain();
    short x, y;
    getCell()->TESObjectCELL_GetDataXandY(&x, &y);
    {
      WorldSpace *world = getWorld();
      unsigned key = (static_cast<unsigned>(static_cast<short>(x - 1)) << 16) |
                     static_cast<unsigned short>(y);
      Cell *pleftCell = world->TESWorldSpace_GetCellFromKey(key);
      if (pleftCell && pleftCell->TESObjectCELL_GetNavMeshArray()) {
        for (unsigned i = 0; i < pleftCell->TESObjectCELL_GetNavMeshArray()->NavMeshes_iSize; ++i)
          pleftCell->TESObjectCELL_GetNavMeshArray()->get(i)->release();
      }
    }
    {
      WorldSpace *world = getWorld();
      unsigned key = (static_cast<unsigned>(static_cast<short>(x + 1)) << 16) |
                     static_cast<unsigned short>(y);
      Cell *prightCell = world->TESWorldSpace_GetCellFromKey(key);
      if (prightCell && prightCell->TESObjectCELL_GetNavMeshArray()) {
        for (unsigned i = 0; i < prightCell->TESObjectCELL_GetNavMeshArray()->NavMeshes_iSize; ++i)
          prightCell->TESObjectCELL_GetNavMeshArray()->get(i)->release();
      }
    }
    {
      WorldSpace *world = getWorld();
      unsigned key = (static_cast<unsigned>(static_cast<short>(x)) << 16) |
                     static_cast<unsigned short>(y - 1);
      Cell *pbottomCell = world->TESWorldSpace_GetCellFromKey(key);
      if (pbottomCell && pbottomCell->TESObjectCELL_GetNavMeshArray()) {
        for (unsigned i = 0; i < pbottomCell->TESObjectCELL_GetNavMeshArray()->NavMeshes_iSize; ++i)
          pbottomCell->TESObjectCELL_GetNavMeshArray()->get(i)->release();
      }
    }
    {
      WorldSpace *world = getWorld();
      unsigned key = (static_cast<unsigned>(static_cast<short>(x)) << 16) |
                     static_cast<unsigned short>(y + 1);
      Cell *ptopCell = world->TESWorldSpace_GetCellFromKey(key);
      if (ptopCell && ptopCell->TESObjectCELL_GetNavMeshArray()) {
        for (unsigned i = 0; i < ptopCell->TESObjectCELL_GetNavMeshArray()->NavMeshes_iSize; ++i)
          ptopCell->TESObjectCELL_GetNavMeshArray()->get(i)->release();
      }
    }
    if (this)
      release();
  }
  return true;
}
}   // namespace ns_NavMesh_CheckNavMeshAgainstNeighbors

// @f4 0x140741c00  shared/pathfinding/navmesh/NavMesh.cpp:2970
namespace ns_NavMesh_CheckCollinear {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
  NiPoint3 operator-(const NiPoint3 &pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 Cross(const NiPoint3 &pt) const {
    return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
  }
};

template <class T> inline T NiMax(T a, T b) { return a > b ? a : b; }
class NavMesh {
public:
  char pad00[0x38];
  NiPoint3 *Vertices_pBuffer;
  bool CheckCollinear(unsigned short ausVertex1, unsigned short ausVertex2, unsigned short ausVertex3);
};

// src: PC_PDB_2019 0x140741c00
bool NavMesh::CheckCollinear(unsigned short ausVertex1, unsigned short ausVertex2, unsigned short ausVertex3) {
  NiPoint3 edge1 = Vertices_pBuffer[ausVertex2] - Vertices_pBuffer[ausVertex1];
  NiPoint3 edge2 = Vertices_pBuffer[ausVertex3] - Vertices_pBuffer[ausVertex1];
  NiPoint3 vec23 = Vertices_pBuffer[ausVertex3] - Vertices_pBuffer[ausVertex2];
  float fmaxSquaredLength = NiMax(NiMax(edge1.SqrLength(), edge2.SqrLength()), vec23.SqrLength());
  return !(edge1.Cross(edge2).SqrLength() / fmaxSquaredLength >= 0.010000001f);
}
}   // namespace ns_NavMesh_CheckCollinear

// @f4 0x140741dc0  shared/pathfinding/navmesh/NavMesh.cpp:2985
namespace ns_NavMesh_ClearCoverData {
void BSTArrayHeapAllocator_Deallocate(void* allocator);   // frees an array's heap buffer

// An entry of the flagged list (24 bytes): flags at +0x10.
struct BSNavmeshTriangle {
    char unk00[0x10];   // 00
    uint32_t TriangleFlags;     // 10
    char unk14[0x04];   // 14
};

// A slot of the slot table (16 bytes): something held at +0x08.
struct E1DC0Slot {
    char unk00[0x08];   // 00
    void* held;         // 08
};

void BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator(E1DC0Slot* slot, void* unk);   // releases what a slot holds
void BSNavmesh_DeleteOrphanVertices(void* part);                   // resets the part at +0x28

// The pending work: an array's data and size.
struct E1DC0Pending {
    void* data;          // 00
    char unk08[0x08];    // 08
    uint32_t size;       // 10
    char unk14[0x04];    // 14

    __forceinline void Clear()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
    }
};

// The owner of the lists.
class NavMesh {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void Refresh(bool unk);  // 41

    char unk08[0x20];          // 08
    char part[0x28];           // 28
    BSNavmeshTriangle* Triangles_pBuffer;       // 50
    char unk58[0x08];          // 58
    uint32_t Triangles_iSize;       // 60
    char unk64[0x4C];          // 64
    E1DC0Pending CoverArray;      // B0
    char unkC8[0x0C];          // C8
    uint32_t CoverMap_uiSize;        // D4
    uint32_t CoverMap_uiFree;            // D8
    uint32_t CoverMap_uiLastFree;            // DC
    char unkE0[0x10];          // E0
    E1DC0Slot* CoverMap_pTable;          // F0
public:
    void ClearCoverData(bool abGeneratedOnly);
};

extern uint32_t NAVMESH_COVER_HAS_COVER_MASK;  // the flag bits to clear

// src: reasoned name (clears flags and pending work; the real name is not known yet).
// Clears the flag bits from every entry; when work is pending, frees it, empties the slots and resets the part.
// Refreshes the owner when anything changed or was pending.
void NavMesh::ClearCoverData(bool abGeneratedOnly)
{
    bool changed = false;
    uint16_t i = 0;
    if (i < Triangles_iSize) {
        const uint32_t mask = NAVMESH_COVER_HAS_COVER_MASK;
        do {
            BSNavmeshTriangle* entry = &Triangles_pBuffer[i];
            const uint32_t flags = entry->TriangleFlags;
            if ((mask & flags) > 0) {
                changed = true;
                entry->TriangleFlags = ~mask & flags;
            }
            ++i;
        } while (i < Triangles_iSize);
    }
    if (CoverArray.size) {
        CoverArray.Clear();
        E1DC0Slot* slot = CoverMap_pTable;
        if (slot) {
            uint32_t remaining = CoverMap_uiSize;
            while (remaining) {
                --remaining;
                if (slot->held) {
                    BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator(slot, reinterpret_cast<char*>(slot) + 2);
                    slot->held = NULL;
                }
                ++slot;
            }
        } else {
            CoverMap_uiSize = 0;
        }
        CoverMap_uiFree = CoverMap_uiSize;
        CoverMap_uiLastFree = CoverMap_uiSize;
        BSNavmesh_DeleteOrphanVertices(part);
    } else if (!changed) {
        return;
    }
    Refresh(true);
}
}   // namespace ns_NavMesh_ClearCoverData

// @f4 0x140741f90  shared/pathfinding/navmesh/NavMesh.cpp:377
namespace ns_NavMesh_lambda_fcdff03b_operator_call {
// addr: 0x140741f90
// src: PC_PDB_2019 0x140741f90
// src: reasoned from the shipped code

struct TriArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct LambdaClosure
{
    unsigned __int16* aiTri;
    unsigned int* itriSize;
};

// <lambda_fcdff03beeecc409e190a04855c90702>::operator()
uint32_t NavMesh_lambda_fcdff03b_operator_call(LambdaClosure* closure, unsigned int /* __formal */, TriArray* apTrisA)
{
    if (apTrisA) {
        const unsigned __int16& tri = *closure->aiTri;
        uint32_t index = 0xFFFFFFFF;
        for (int i = 0; (uint32_t)i < apTrisA->size && index == 0xFFFFFFFF; ++i) {
            if (((unsigned __int16*)apTrisA->data)[i] == tri) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            uint32_t count = 1;
            uint32_t tail = apTrisA->size - index - 1;
            if (tail < count) {
                count = tail;
            }
            apTrisA->MoveItems(apTrisA->data, index, apTrisA->size - count, count, sizeof(unsigned __int16));
            --apTrisA->size;
        }

        const unsigned int& triSize = *closure->itriSize;
        uint32_t size2 = apTrisA->size;
        uint32_t replaceIndex = 0xFFFFFFFF;
        for (int i = 0; (uint32_t)i < size2 && replaceIndex == 0xFFFFFFFF; ++i) {
            if (((unsigned __int16*)apTrisA->data)[i] == triSize) {
                replaceIndex = i;
            }
        }
        if (replaceIndex != 0xFFFFFFFF) {
            ((unsigned __int16*)apTrisA->data)[replaceIndex] = *closure->aiTri;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_NavMesh_lambda_fcdff03b_operator_call

// @f4 0x1407420a0  shared/pathfinding/navmesh/NavMesh.cpp:1529
namespace ns_NavMesh_lambda_280e6e12_operator_call {
// <lambda_280e6e1211cbebd7bb7587ef7f119b3d>::operator() (NavMesh.cpp)
// src: PC_PDB_2019 0x1407420a0
struct ExtraEdgeInfo
{
    unsigned int uiPad;      // +0x00
    unsigned int uiPortalID; // +0x04
    unsigned short usTri;    // +0x08
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const; // slot 1
    void DeleteExtraEdgeInfo(unsigned short ausIndex);
    char pad08[0x30];
    unsigned int uiTriangleCount;                  // +0x38
    char pad3c[0x04];
    ExtraEdgeInfo* pExtraEdgeInfo;       // +0x40
    char pad48[0x08];
    unsigned int uiExtraEdgeInfoCount;             // +0x50
};

struct NavMeshForm
{
    char pad00[0x28];
    BSNavmesh kNavmesh; // +0x28
};

struct BSTSmartPointer_NavMesh { NavMeshForm* pPtr; NavMeshForm* operator->() const { return pPtr; } };

struct Lambda
{
    bool NavMesh_lambda_280e6e12_operator_call(const BSTSmartPointer_NavMesh& arspNavmeshToFix, const BSTSmartPointer_NavMesh& arspNavmeshTrianglesWereDeletedFrom, unsigned short aTriIndex) const;
};

bool Lambda::NavMesh_lambda_280e6e12_operator_call(const BSTSmartPointer_NavMesh& arspNavmeshToFix, const BSTSmartPointer_NavMesh& arspNavmeshTrianglesWereDeletedFrom, unsigned short aTriIndex) const
{
    bool bChanged = false;
    for (unsigned short i = 0; i < arspNavmeshToFix->kNavmesh.uiExtraEdgeInfoCount; ++i)
    {
        ExtraEdgeInfo* pInfo = &arspNavmeshToFix->kNavmesh.pExtraEdgeInfo[i];
        if (pInfo->uiPortalID == arspNavmeshTrianglesWereDeletedFrom->kNavmesh.QNavmeshID())
        {
            if (pInfo->usTri != 0xffff)
            {
                if (aTriIndex == pInfo->usTri)
                {
                    arspNavmeshToFix->kNavmesh.DeleteExtraEdgeInfo(i);
                    --i;
                    bChanged = true;
                }
                else if (pInfo->usTri >= arspNavmeshTrianglesWereDeletedFrom->kNavmesh.uiTriangleCount)
                {
                    pInfo->usTri = aTriIndex;
                    bChanged = true;
                }
            }
        }
    }
    return bChanged;
}
}   // namespace ns_NavMesh_lambda_280e6e12_operator_call

// @f4 0x1407421b0  shared/pathfinding/navmesh/NavMesh.cpp:2063
namespace ns_NavMesh_lambda_5553ead6_operator_call {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);

struct IndexArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies the source array into the target array.
void BSTArray_CopyTo_ushort(IndexArray* source, IndexArray* target);

struct IndexMapInsertHint {
};

struct IndexMapEntry {
    uint32_t Key;
    IndexArray* Value;
    IndexMapEntry* pNext;
};

struct IndexMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    IndexMapEntry* sentinel;
    void* unk18;
    IndexMapEntry* entries;

    bool BSTScatterTableKernel_SetAt_BSTArray_ushort_NoOpPreviousValueFunctor(IndexMapEntry* table, uint32_t hash, const uint32_t& key, IndexArray* const& value, IndexMapInsertHint& hint);
    void BSTScatterTableBase_Rehash_BSTArray_ushort();
};

class IndexMapOwner;

struct BSTSmartPointer_NavMesh {
    IndexMapOwner* pPtr;
};

struct IndexMapUpdater {
    BSTSmartPointer_NavMesh* spDestNavMesh;

    int NavMesh_lambda_5553ead6_operator_call(uint32_t key, IndexArray* source);
};

// Stores a heap copy of the source array in the owner's map under the key.
int IndexMapUpdater::NavMesh_lambda_5553ead6_operator_call(uint32_t aFormID, IndexArray* source)
{
    if (source && source->base.size > 0) {
        uint32_t id = aFormID;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        IndexArray* copy = static_cast<IndexArray*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(IndexArray), 0, false));
        if (copy) {
            BSTArrayHeapAllocator_ctor(&copy->allocator);
            BSTArrayBase_ctor(&copy->base);
        } else {
            copy = 0;
        }
        IndexArray* pnewTriIndices = copy;
        BSTArray_CopyTo_ushort(source, copy);
        IndexMap& map = *reinterpret_cast<IndexMap*>(reinterpret_cast<uint8_t*>(spDestNavMesh->pPtr) + 0x168);
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, id, 0);
        uint32_t hash = crc;
        IndexMapInsertHint hint;
        while (!map.BSTScatterTableKernel_SetAt_BSTArray_ushort_NoOpPreviousValueFunctor(map.entries, hash, aFormID, pnewTriIndices, hint))
            map.BSTScatterTableBase_Rehash_BSTArray_ushort();
    }
    return BSContainer::Continue;
}
}   // namespace ns_NavMesh_lambda_5553ead6_operator_call

// @f4 0x140742300  shared/pathfinding/navmesh/NavMesh.cpp:2085
namespace ns_NavMesh_lambda_8ece5a94_operator_call {
struct Object;
struct BSTSmartPointer_NavMesh;
struct NavMesh;
struct Object4;
struct BSTScatterTableBase;

struct Object
{
    BSTSmartPointer_NavMesh* spDestNavMesh; // +0x0
};

struct BSTSmartPointer_NavMesh
{
    NavMesh* pPtr; // +0x0
};

struct NavMesh
{
    uint8_t pad0[0x140];
    Object4* pTriangleToObstacleMap; // +0x140
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct BSTScatterTableBase
{
    uint8_t pad0[0x20];
    void* pTable; // +0x20
};

unsigned char BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_NoOpPreviousValueFunctor(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_ushort_BSNavmeshObstacleData(void*);
void BSCRC32_GenerateCRC_2(void*, int, int);

int NavMesh_lambda_8ece5a94_operator_call(Object* apArg1, unsigned short ausTriangle, void* arPtr)
{
    int tmp;
    char tmp2;
    BSTScatterTableBase* value = (BSTScatterTableBase*)&apArg1->spDestNavMesh->pPtr->pTriangleToObstacleMap->m8;
    BSCRC32_GenerateCRC_2(&tmp, ausTriangle, 0);
    int value2 = tmp;
    if ((BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_NoOpPreviousValueFunctor(value, value->pTable, tmp, &ausTriangle, arPtr, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_ushort_BSNavmeshObstacleData(value);
        } while ((BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_NoOpPreviousValueFunctor(value, value->pTable, value2, &ausTriangle, arPtr, &tmp2)) == 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_NavMesh_lambda_8ece5a94_operator_call

// @f4 0x1407423c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMesh_lambda_3236ddfd_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMesh_lambda_3236ddfd_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_NavMesh_lambda_3236ddfd_operator_call

// @f4 0x140742440  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMesh_lambda_aa029c54_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMesh_lambda_aa029c54_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_NavMesh_lambda_aa029c54_operator_call

// @f4 0x140742510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMesh_lambda_92b51da4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMesh_lambda_92b51da4_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NavMesh_lambda_92b51da4_operator_call

// @f4 0x140742560  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMesh_lambda_92b51da4_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1407425e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMesh_lambda_c8bfad9a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NavMesh_lambda_c8bfad9a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMesh_lambda_c8bfad9a_operator_call

// @f4 0x140742600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMesh_lambda_c8bfad9a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool NavMesh_lambda_c8bfad9a_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMesh_lambda_c8bfad9a_helper_func_cdecl

// @f4 0x140742660  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchExtractValueFunctor {
struct BSTScatterTableEntry_unsigned_short_unsigned_short {
    uint16_t Key;
    uint16_t Value;
    uint8_t padVal[4];
    BSTScatterTableEntry_unsigned_short_unsigned_short* pNext;
};

struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    uint16_t* pValueStore;
};

struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0C;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pTerminator;

    bool ConditionalRemoveAt(BSTScatterTableEntry_unsigned_short_unsigned_short* entries, uint32_t hash, const uint16_t& key, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x140742660
bool BSTScatterTableKernel::ConditionalRemoveAt(BSTScatterTableEntry_unsigned_short_unsigned_short* apTable, uint32_t auiHashValue, const uint16_t& arKey, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor& arFunctor) {
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry_unsigned_short_unsigned_short* pentry = &apTable[auiHashValue & (uiSize - 1)];
        if (pentry->pNext) {
            uint16_t k = arKey;
            BSTScatterTableEntry_unsigned_short_unsigned_short* prev = 0;
            do {
                if (pentry->Key == k) {
                    removed = true;
                    *arFunctor.pValueStore = pentry->Value;
                    BSTScatterTableEntry_unsigned_short_unsigned_short* pfree = pentry->pNext;
                    if (pfree == pTerminator) {
                        if (prev) {
                            prev->pNext = pTerminator;
                        }
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_unsigned_short_unsigned_short), pfree, sizeof(BSTScatterTableEntry_unsigned_short_unsigned_short));
                        pfree->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    prev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != pTerminator);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchExtractValueFunctor

// @f4 0x1407428d0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSNavmeshVertex {
// A point in 3D space: three floats, copied member by member (members and the copy
// constructor inferred).
class NiPoint3 {
public:
	NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}

	float x;
	float y;
	float z;
};

// One navmesh vertex: its location, 12 bytes.  src: PC_PDB_2019 0x1407428d0
struct BSNavmeshVertex {
	NiPoint3 Location;
};

// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1407428d0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0);
};

// Copy-constructs aiCount elements from aP0, starting at aiStartIndex.
// src: PC_PDB_2019 0x1407428d0
template <class T, class Allocator>
template <class P0>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
{
	T* ploc = static_cast<T*>(this->data) + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++ploc) {
		new (ploc) T(aP0);
	}
}

template void BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::
	ConstructItems<const BSNavmeshVertex&>(uint32_t, uint32_t, const BSNavmeshVertex&);
}   // namespace ns_BSTArray_ConstructItems_BSNavmeshVertex

// @f4 0x1407429c0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSNavmeshWaypoint {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

struct BSNavmeshWaypoint {
    NiPoint3 position;
    unsigned short triangleIndex;
    unsigned flags;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1407429c0
void BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::ConstructItems<const BSNavmeshWaypoint&>(
    unsigned aiStartIndex, unsigned aiCount, const BSNavmeshWaypoint& aP0)
{
    BSNavmeshWaypoint* ploc = static_cast<BSNavmeshWaypoint*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) BSNavmeshWaypoint(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSNavmeshWaypoint

// @f4 0x140742bf0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_ushort {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(uint16_t* item) : item(item) {}
    uint16_t& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    uint16_t* item;
};

class Unknown_Array;

bool BSTArray_unsigned_short_BSTArrayHeapAllocator_SetSize(Unknown_Array* array, uint32_t size);

// A BSTArray of 16-bit values on the heap allocator.  src: PC_PDB_2019 0x140742bf0
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        uint16_t* first = nullptr;
        if (size) {
            first = static_cast<uint16_t*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        uint16_t* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<uint16_t*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    uint16_t& operator[](uint32_t index) { return static_cast<uint16_t*>(data)[index]; }

    // Copies every value of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_ushort(Unknown_Array& arDestArray);
};

// src: PC_PDB_2019 0x140742bf0
bool Unknown_Array::BSTArray_CopyTo_ushort(Unknown_Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_unsigned_short_BSTArrayHeapAllocator_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(uint16_t))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t originalSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < originalSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(uint16_t));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) uint16_t(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_ushort

// @f4 0x140742d80  bscore/bsthashmap.inl:35
namespace ns_BSTHashMapBase_CopyTo_ushort {
struct BSTScatterTableEntry_unsigned_short_unsigned_short
{
    uint16_t Key;           // 0x00
    uint16_t Value;         // 0x02
    uint32_t pad04;
    void* pNext;             // 0x08
};

struct BSTHashMapBase;

struct CopyKV
{
    BSTHashMapBase* pTarget;
};

struct BSTHashMapBase
{
    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;                  // 0x0c
    uint32_t uiFree;                  // 0x10
    uint32_t uiLastFree;                 // 0x14
    uint64_t pad18;
    uint64_t pad20;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pTable;           // 0x28

    void CopyTo(BSTHashMapBase& arRhs) const;
};

void BSTScatterTableBase_ForEachImpl_ushort(const void* table, const CopyKV* fn);
void BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator(const uint16_t& key, const uint16_t& value);

// src: PC_PDB_2019 0x140742d80
void BSTHashMapBase::CopyTo(BSTHashMapBase& arRhs) const
{
    if (this == &arRhs)
        return;
    if (arRhs.pTable)
    {
        uint32_t n = arRhs.uiSize;
        if (n)
        {
            BSTScatterTableEntry_unsigned_short_unsigned_short* e = arRhs.pTable;
            while (n--)
            {
                if (e->pNext)
                {
                    BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator(e->Key, e->Value);
                    e->pNext = 0;
                }
                ++e;
            }
        }
    }
    else
    {
        arRhs.uiSize = 0;
    }
    arRhs.uiFree = arRhs.uiSize;
    arRhs.uiLastFree = arRhs.uiSize;
    CopyKV fn = { &arRhs };
    BSTScatterTableBase_ForEachImpl_ushort((const char*)this + 8, &fn);
}
}   // namespace ns_BSTHashMapBase_CopyTo_ushort

// @f4 0x140742e20  bscore/bsthashmap.inl:35
namespace ns_BSTHashMapBase_CopyTo_uint_BSTDefaultScatterTable {
// The 16-byte element walked by the clear loop.
struct Entry {
    uint32_t field00;
    uint32_t field04;
    void*    pNext;
};

// The array that the loop clears: size at +4, two range fields after it and
// the element block at +0x20.
struct BSTDefaultScatterTable_unsigned_int_unsigned_int {
    uint32_t unk00;
    uint32_t uiSize;      // +0x04
    uint32_t uiFree;    // +0x08
    uint32_t uiLastFree;    // +0x0c
    uint8_t  unk18[0x10];
    Entry*   pTable;       // +0x20
};

struct Container {
    uint8_t vtablePad[8];
    BSTDefaultScatterTable_unsigned_int_unsigned_int   inner;       // +0x08
};

extern void BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(void* object, void* field);
extern void BSTScatterTableBase_ForEachImpl_uint_BSTScatterTableDefaultKVStorage(BSTDefaultScatterTable_unsigned_int_unsigned_int* inner, Container** source);

void BSTHashMapBase_CopyTo_uint_BSTDefaultScatterTable(Container* self, Container* arRhs)
{
    if (self == arRhs)
        return;

    Entry* entry = arRhs->inner.pTable;
    if (entry != 0) {
        uint32_t count = arRhs->inner.uiSize;
        while (count != 0) {
            --count;
            if (entry->pNext != 0) {
                BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(entry, &entry->field04);
                entry->pNext = 0;
            }
            ++entry;
        }
    } else {
        arRhs->inner.uiSize = 0;
    }

    uint32_t count = arRhs->inner.uiSize;
    arRhs->inner.uiFree = count;
    arRhs->inner.uiLastFree = count;
    Container* temp = arRhs;
    BSTScatterTableBase_ForEachImpl_uint_BSTScatterTableDefaultKVStorage(&self->inner, &temp);
}
}   // namespace ns_BSTHashMapBase_CopyTo_uint_BSTDefaultScatterTable

// @f4 0x140742ec0  bscore/bstset.h:107
namespace ns_BSTSetBase_CopyTo_uint {
// 0x140742ec0: releases an array of small entries on "other" and then hands the
// repacked holder to a helper that works on the block at holder + 8.

struct Entry {
    void* first;
    void* second;
};

struct BSTSetBase {
    uint8_t pad00[0x08];
    uint32_t field08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t pad18[0x10];
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(void* left, void* right);
void BSTScatterTableBase_ForEachImpl_SetForEachConstShimFunctor_CopyValues(void* target, void* context);

void BSTSetBase_CopyTo_uint(BSTSetBase* holder, BSTSetBase* other)
{
    if (holder == other)
        return;

    Entry* entry = other->pTable;
    if (entry != 0) {
        uint32_t remaining = other->uiSize;
        while (remaining != 0) {
            --remaining;
            if (entry->second != 0) {
                BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(entry, entry);
                entry->second = 0;
            }
            ++entry;
        }
    } else {
        other->uiSize = 0;
    }

    uint32_t total = other->uiSize;
    other->uiFree = total;
    other->uiLastFree = total;

    BSTSetBase* source = other;
    BSTSetBase** slot = &source;
    BSTScatterTableBase_ForEachImpl_SetForEachConstShimFunctor_CopyValues(&holder->field08, &slot);
}
}   // namespace ns_BSTSetBase_CopyTo_uint

// @f4 0x140742f60  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSNavmeshClosedDoorInfo {

struct NavmeshDoorRefPtr
{
    NavmeshDoorRefPtr& operator=(const NavmeshDoorRefPtr& arOther)
    {
        BSPathingDoor* pNew = arOther.pObject;
        BSPathingDoor* pOld = pObject;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
            pObject = pNew;
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }

    BSPathingDoor* pObject;
};

struct BSNavmeshClosedDoorInfo
{
    NavmeshDoorRefPtr spDoor;
    uint16_t iTriangleIndex;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140742f60
template <>
template <>
bool BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::CopyTo<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>(BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshClosedDoorInfo)))
        {
            uint32_t uiIndex = 0;
            const uint32_t originalSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < originalSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSNavmeshClosedDoorInfo

// @f4 0x140743100  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSNavmeshEdgeExtraInfo {
struct BSNavmeshTriangleEdgePortal
{
    BSNavmeshTriangleEdgePortal& operator=(const BSNavmeshTriangleEdgePortal& arOther)
    {
        uiOtherMeshID = arOther.uiOtherMeshID;
        usTriangle = arOther.usTriangle;
        ucEdgeIndex = arOther.ucEdgeIndex;
        return *this;
    }

    uint32_t uiOtherMeshID;
    uint16_t usTriangle;
    uint8_t ucEdgeIndex;
};

struct BSNavmeshEdgeExtraInfo
{
    uint32_t eType;
    BSNavmeshTriangleEdgePortal Portal;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140743100
template <>
template <>
bool BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::CopyTo<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>(BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshEdgeExtraInfo)))
        {
            uint32_t uiIndex = 0;
            const uint32_t originalSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < originalSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSNavmeshEdgeExtraInfo

// @f4 0x140743280  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSNavmeshTriangle {

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140743280
template <>
template <>
bool BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::CopyTo<BSNavmeshTriangle, BSTArrayHeapAllocator>(BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshTriangle)))
        {
            uint32_t uiIndex = 0;
            const uint32_t originalSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < originalSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSNavmeshTriangle

// @f4 0x140743400  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSNavmeshTriangleDoorPortal {
class BSPathingDoor
{
public:
    virtual ~BSPathingDoor();

    uint32_t uiRefCount;
};

struct NavmeshPortalDoorRefPtr
{
    NavmeshPortalDoorRefPtr& operator=(const NavmeshPortalDoorRefPtr& arOther)
    {
        BSPathingDoor* pNew = arOther.pObject;
        BSPathingDoor* pOld = pObject;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
            pObject = pNew;
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }

    BSPathingDoor* pObject;
};

struct BSNavmeshTriangleDoorPortal
{
    NavmeshPortalDoorRefPtr spDoor;
    uint16_t iOwningTriangleIndex;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140743400
template <>
template <>
bool BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::CopyTo<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>(BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshTriangleDoorPortal)))
        {
            uint32_t uiIndex = 0;
            const uint32_t originalSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < originalSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSNavmeshTriangleDoorPortal

// @f4 0x1407435a0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSNavmeshVertex {
struct BSNavmeshVertex
{
    NiPoint3 location;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1407435a0
template <>
template <>
bool BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::CopyTo<BSNavmeshVertex, BSTArrayHeapAllocator>(BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            { BSNavmeshVertex& rDest = arDestArray[uiIndex++]; rDest.location.x = rItem.location.x; rDest.location.y = rItem.location.y; rDest.location.z = rItem.location.z; }
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshVertex)))
        {
            uint32_t uiIndex = 0;
            const uint32_t originalSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < originalSize)
                    { BSNavmeshVertex& rDest = arDestArray[uiIndex++]; rDest.location.x = rItem.location.x; rDest.location.y = rItem.location.y; rDest.location.z = rItem.location.z; }
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSNavmeshVertex

// @f4 0x140743700  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSNavmeshWaypoint {
struct BSNavmeshWaypoint
{
    BSNavmeshWaypoint& operator=(const BSNavmeshWaypoint& arOther)
    {
        fX = arOther.fX;
        fY = arOther.fY;
        fZ = arOther.fZ;
        usTriangle = arOther.usTriangle;
        uiFlags = arOther.uiFlags;
        return *this;
    }

    float fX;
    float fY;
    float fZ;
    uint16_t usTriangle;
    uint32_t uiFlags;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140743700
template <>
template <>
bool BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::CopyTo<BSNavmeshWaypoint, BSTArrayHeapAllocator>(BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshWaypoint)))
        {
            const uint32_t originalSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this)
            {
                if (uiIndex < originalSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSNavmeshWaypoint

// @f4 0x1407438a0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSNavmesh {
class BSNavmesh {
public:
    struct DisabledLink
    {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1407438a0
template <>
template <>
bool BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::CopyTo<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>(BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmesh::DisabledLink)))
        {
            uint32_t uiIndex = 0;
            const uint32_t originalSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < originalSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSNavmesh

// @f4 0x140743a00  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSNavmeshObstacleUndoData {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A reference-counted object whose count sits at 0x08.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
};

// Holds a reference to an Unknown_Object.
class Unknown_Ptr {
public:
    Unknown_Ptr(const Unknown_Ptr& other) : object(other.object)
    {
        NiRefObject* held = other.object;
        if (held) {
            held->IncRef();
        }
        object = held;
    }
    Unknown_Ptr& operator=(const Unknown_Ptr& other)
    {
        NiRefObject* old = object;
        NiRefObject* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRef();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    NiRefObject* object;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Ptr* item) : item(item) {}
    Unknown_Ptr& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Ptr* item;
};

class Unknown_Array;

void BSTArray_SetSize_BSNavmeshObstacleUndoData(Unknown_Array* array, uint32_t size);

// A BSTArray of references on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Ptr*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Ptr*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    Unknown_Ptr& operator[](uint32_t index) { return static_cast<Unknown_Ptr*>(data)[index]; }

    void Add(const Unknown_Ptr& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Ptr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Ptr*>(data) + index) Unknown_Ptr(item);
        }
    }

    // Copies every reference of this array into other; false when other cannot grow.
    bool BSTArray_CopyTo_BSNavmeshObstacleUndoData(Unknown_Array& other);
};

bool Unknown_Array::BSTArray_CopyTo_BSNavmeshObstacleUndoData(Unknown_Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_SetSize_BSNavmeshObstacleUndoData(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown_Ptr))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t originalSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < originalSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown_Ptr));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown_Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSNavmeshObstacleUndoData

// @f4 0x140743be0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSNavmeshCoverEdge {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown_Item;

// A BSTArray of pointers on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Item* T;

    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown_Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_BSNavmeshCoverEdge(const Unknown_Array* source, Unknown_Array* arDestArray)
{
    bool result = true;
    if (arDestArray->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            arDestArray->Data()[i++] = item;
        }
        arDestArray->BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_SetSize(source->size);
    } else if (arDestArray->capacity >= source->size || arDestArray->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t originalSize = arDestArray->size;
        for (auto& item : *source) {
            if (i < originalSize) {
                arDestArray->Data()[i] = item;
                ++i;
            } else {
                arDestArray->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_BSNavmeshCoverEdge

// @f4 0x140743d70  bscore/bstarrayalg.h:197
struct ShortIndexArray
{
    uint16_t* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    uint32_t Find_ushort_ArrayEqualFunctor_BSTArray_uint(const uint16_t& value, uint32_t first,
    const ArrayEqualFunctor<unsigned short,unsigned short>& arFunctor) const;
};

uint32_t ShortIndexArray::Find_ushort_ArrayEqualFunctor_BSTArray_uint(const uint16_t& value, uint32_t first,
    const ArrayEqualFunctor<unsigned short,unsigned short>& arFunctor) const
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = first; index < count && found == uint32_t(-1); ++index)
    {
        if (entries[index] == value)
            found = index;
    }
    return found;
}

// @f4 0x140743dc0  bscore/bstarrayalg.h:197
struct SearchKey
{
    uint32_t value;
};

struct SearchObject
{
    uint16_t* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_ushort_ArrayEqualFunctor_uint_BSTArray(SearchObject* object, SearchKey* target, uint32_t startIndex,
    const ArrayEqualFunctor<unsigned short,unsigned int>& arFunctor)
{
    uint32_t isize = object->count;
    int result = -1;
    uint64_t index = startIndex;
    while (startIndex < isize)
    {
        if (result != -1)
            break;
        if (object->entries[index] == target->value)
            result = startIndex;
        ++startIndex;
        ++index;
    }
    return result;
}

// @f4 0x140743e10  bscore/bstarrayalg.h:220
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt0Stride2(const BSTArrayHeapAllocator* entries, const uint16_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140743e60  bscore/bstarrayalg.h:220
namespace ns_Find_unsigned_short_BSTArrayHeapAllocator_unsigned_int {
struct BSTArray_unsigned_short
{
    uint16_t* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk0c;
    uint32_t iSize;
};

uint32_t Find_unsigned_short_BSTArrayHeapAllocator_unsigned_int(const BSTArray_unsigned_short* arArray, const uint32_t* arValue)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < arArray->iSize && found == UINT32_MAX; ++index)
    {
        if (arArray->pBuffer[index] == *arValue)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_unsigned_short_BSTArrayHeapAllocator_unsigned_int

// @f4 0x140743eb0  shared/pathfinding/navmesh/NavMesh.cpp:1469
namespace ns_NavMesh_FloodFillTrianglesRecursive_Priv_BSScrapArrayAllocator {

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        unsigned int uiIndex = BSTArrayBase::AddUninitialized(kAllocator, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pSlot = (T*)this->data + uiIndex;
            if (pSlot)
                new (pSlot) T(arItem);
        }
        return uiIndex;
    }
};

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];   // +0x00
    unsigned short Triangles[3];  // +0x06
    char pad0c[4];
    unsigned int TriangleFlags;         // +0x10
    char pad14[4];
    bool IsFound() const { return (TriangleFlags >> 11) & 1; }
    void SetFound() { TriangleFlags |= 0x800; }
};

class NavMesh
{
public:
    template <class A> void FloodFillTrianglesRecursive_Priv(unsigned short ausStartTriangle, BSTArray<unsigned short, A>* apTriangles);
    char pad00[0x50];
    BSNavmeshTriangle* Triangles_pBuffer;    // +0x50
    char pad58[8];
    unsigned int Triangles_iSize;     // +0x60
};

template <class A> void NavMesh::FloodFillTrianglesRecursive_Priv(unsigned short ausStartTriangle, BSTArray<unsigned short, A>* apReturnArray)
{
    if (ausStartTriangle > Triangles_iSize)
        return;
    if (Triangles_pBuffer[ausStartTriangle].IsFound())
        return;
    if (apReturnArray)
        apReturnArray->Add(ausStartTriangle);
    Triangles_pBuffer[ausStartTriangle].SetFound();
    for (int i = 0; i < 3; ++i)
    {
        unsigned short usNeighbor = Triangles_pBuffer[ausStartTriangle].Triangles[i];
        if (usNeighbor != 0xFFFF && !(Triangles_pBuffer[ausStartTriangle].TriangleFlags & (1 << i)))
            FloodFillTrianglesRecursive_Priv(usNeighbor, apReturnArray);
    }
}

template void NavMesh::FloodFillTrianglesRecursive_Priv<BSScrapArrayAllocator>(unsigned short, BSTArray<unsigned short, BSScrapArrayAllocator>*);
}   // namespace ns_NavMesh_FloodFillTrianglesRecursive_Priv_BSScrapArrayAllocator

// @f4 0x140744100  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_uint_CopyValues {
void BSTScatterTableBase_ForEachImpl_SetForEachConstShimFunctor_CopyValues(void* self, void** value);

void BSTSetBase_ForEach_uint_CopyValues(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_SetForEachConstShimFunctor_CopyValues((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_uint_CopyValues

// @f4 0x140744200  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_ushort {
extern "C" {
    void BSCRC32_GenerateCRC_2(void* outHash, uint16_t key, int seed);
    bool BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(void* tbl, void* entries, uint32_t hash, const uint16_t* keyPtr, const void* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(void* tbl);
}

struct Val {
    uint8_t data[6];
};

struct BSTScatterTableEntry_unsigned_short_unsigned_short {
    uint16_t Key;
    Val val;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pNext;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    BSTScatterTableEntry_unsigned_short_unsigned_short* entries;

    void InsertOrGrow(const uint16_t& k, const Val& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_2(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(this);
            } while (!BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer {
    uint64_t pad0;
    Table tbl;
};

struct BSTHashMapBase_CopyKV {
    Outer* pTarget;
};

struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t uiSize;
    uint64_t pad08[3];
    BSTScatterTableEntry_unsigned_short_unsigned_short* pTable;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x140744200
    void ForEachImpl(BSTHashMapBase_CopyKV* dst);
};

void BSTScatterTableBase::ForEachImpl(BSTHashMapBase_CopyKV* aFunctor)
{
    BSTScatterTableEntry_unsigned_short_unsigned_short* cur = NULL;
    BSTScatterTableEntry_unsigned_short_unsigned_short* end = NULL;
    if (pTable) {
        cur = pTable;
        end = pTable + uiSize;
        bool go = true;
        while (go) {
            if (cur >= end || cur->pNext) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    BSTScatterTableEntry_unsigned_short_unsigned_short* end2 = pTable ? pTable + uiSize : NULL;
    while (cur != end2) {
        aFunctor->pTarget->tbl.InsertOrGrow(cur->Key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ushort

// @f4 0x140744320  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_uint_BSTScatterTableDefaultKVStorage {
extern "C" {
    void BSCRC32_GenerateCRC_2(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const uint32_t* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(void* tbl);
}

struct BSTScatterTableEntry_unsigned_int_unsigned_int {
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pNext;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    BSTScatterTableEntry_unsigned_int_unsigned_int* entries;

    void InsertOrGrow(const uint32_t& k, const uint32_t& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_2(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(this);
            } while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer {
    uint64_t pad0;
    Table tbl;
};

struct BSTHashMapBase_CopyKV {
    Outer* pTarget;
};


struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t uiSize;
    uint64_t pad08[3];
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTable;

    // src: reasoned name
    void ScatterTable_CopyTo(BSTHashMapBase_CopyKV* dst);
};


// Copies all occupied 16-byte scatter-table entries into a destination wrapper table.
void BSTScatterTableBase::ScatterTable_CopyTo(BSTHashMapBase_CopyKV* aFunctor)
{
    BSTScatterTableEntry_unsigned_int_unsigned_int* cur = NULL;
    BSTScatterTableEntry_unsigned_int_unsigned_int* end = NULL;
    if (pTable) {
        cur = pTable;
        end = pTable + uiSize;
        bool go = true;
        while (go) {
            if (cur >= end || cur->pNext) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    BSTScatterTableEntry_unsigned_int_unsigned_int* end2 = pTable ? pTable + uiSize : NULL;
    while (cur != end2) {
        aFunctor->pTarget->tbl.InsertOrGrow(cur->Key, cur->Value);
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_uint_BSTScatterTableDefaultKVStorage

// @f4 0x140744440  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5553ead6 {
struct EntryValue;
struct EntryVisitor;

struct Entry {
    uint32_t key;
    EntryValue* value;
    Entry* next;
};

struct EntryIterator {
    Entry* current;
    Entry* end;

    void SkipEmpty() {
        bool found = false;
        while (!found && current < end) {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance() {
        do {
            ++current;
        } while (current < end && !current->next);
    }
};

struct EntryTable {
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    EntryIterator Begin() const {
        EntryIterator iterator = { 0, 0 };
        if (entries) {
            iterator.current = entries;
            iterator.end = entries + capacity;
            iterator.SkipEmpty();
        }
        return iterator;
    }

    Entry* End() const {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ForEachImpl_lambda_5553ead6(EntryVisitor* visitor);
};

extern uint32_t NavMesh_lambda_5553ead6_operator_call(EntryVisitor* visitor, uint32_t key, EntryValue* value);

void EntryTable::BSTScatterTableBase_ForEachImpl_lambda_5553ead6(EntryVisitor* aFunctor) {
    EntryIterator iterator = Begin();
    Entry* end = End();
    uint32_t status = 1;
    for (; iterator.current != end; iterator.Advance()) {
        if (status != 1)
            break;
        status = NavMesh_lambda_5553ead6_operator_call(aFunctor, iterator.current->key, iterator.current->value);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5553ead6

// @f4 0x1407444e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8ece5a94 {
struct Entry
{
    uint16_t key;
    void* value;
    Entry* next;
};

struct Iterator
{
    const Entry* current;
    const Entry* limit;

    void Advance()
    {
        do
        {
            ++current;
        } while (current < limit && !current->next);
    }
};

struct EntryTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    const Entry* sentinel;
    void* allocator;
    Entry* entries;

    Iterator Begin() const
    {
        Iterator iterator = {0, 0};
        if (entries)
        {
            iterator.current = entries;
            iterator.limit = entries + capacity;
            bool occupied = false;
            while (!occupied && iterator.current < iterator.limit)
            {
                if (iterator.current->next)
                {
                    occupied = true;
                }
                else
                {
                    ++iterator.current;
                }
            }
        }
        return iterator;
    }

    const Entry* End() const
    {
        const Entry* end = 0;
        if (entries)
        {
            end = entries + capacity;
        }
        return end;
    }
};

struct EntryCopyVisitor;
enum VisitResult
{
    Continue = 1
};

VisitResult NavMesh_lambda_8ece5a94_operator_call(EntryCopyVisitor* visitor, uint16_t key, void* const& value);

VisitResult BSTScatterTableBase_ForEachImpl_lambda_8ece5a94(const EntryTable* table, EntryCopyVisitor* aFunctor)
{
    Iterator iterator = table->Begin();
    const Entry* end = table->End();
    VisitResult result = Continue;
    for (; iterator.current != end && result == Continue; iterator.Advance())
    {
        result = NavMesh_lambda_8ece5a94_operator_call(aFunctor, iterator.current->key, iterator.current->value);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8ece5a94

// @f4 0x140744580  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fcdff03b {
struct BSTScatterTableEntry {
    int Key;
    void* Value;
    void* pNext;
};

static bool IsEmpty(const BSTScatterTableEntry* current, const BSTScatterTableEntry* limit) { return current < limit && !current->pNext; }

struct EntryIterator {
    BSTScatterTableEntry* current;
    BSTScatterTableEntry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->pNext);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t pHeap;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    BSTScatterTableEntry* entries;
};

int NavMesh_lambda_fcdff03b_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_lambda_fcdff03b(EntryTable* table, Visitor* aFunctor)
{
    BSTScatterTableEntry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = NavMesh_lambda_fcdff03b_operator_call(aFunctor, it.current->Key, it.current->Value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fcdff03b

// @f4 0x140744620  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_SetForEachConstShimFunctor_CopyValues {
struct BSTScatterTableEntry {
    uint32_t Item;
    uint32_t field_4;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_0;
    uint32_t uiSize;
    uint64_t field_8;
    uint64_t pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

static bool IsEmpty(const BSTScatterTableEntry* entry, const BSTScatterTableEntry* scan_end) { return entry < scan_end && entry->pNext == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void BSCRC32_GenerateCRC_2(int* result, uint32_t key, int flag);
bool BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(Sub* sub, uint64_t field, int index, BSTScatterTableEntry* entry, BSTScatterTableEntry* entry_copy, uint8_t* out);
void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void BSTScatterTableBase_ForEachImpl_SetForEachConstShimFunctor_CopyValues(BSTScatterTableBase* table, Holder* const& aFunctor) {
    BSTScatterTableEntry* entry = nullptr;
    BSTScatterTableEntry* scan_end = nullptr;
    if (table->pTable != nullptr) {
        entry = table->pTable;
        scan_end = table->pTable + table->uiSize;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    BSTScatterTableEntry* end = nullptr;
    if (table->pTable != nullptr) {
        end = table->pTable + table->uiSize;
    }
    while (entry != end) {
        Sub* sub = &aFunctor->node->sub;
        int slot;
        BSCRC32_GenerateCRC_2(&slot, entry->Item, 0);
        int index = slot;
        uint8_t out;
        while (!BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(sub, sub->field_20, index, entry, entry, &out)) {
            BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_SetForEachConstShimFunctor_CopyValues

// @f4 0x140744730  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NavMesh {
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

void BSTScatterTableBase_KillTable_NavMesh(layout::BSTScatterTableBase_unsigned_short_unsigned_short* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    uint8_t* table = reinterpret_cast<uint8_t*>(self->pTable);
    if (table != nullptr) {
        uint32_t uisize = self->uiSize;
        while (uisize != 0) {
            --uisize;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                aFunctor(table, table + 2);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 16;
        }
        if (abFreeMemory) {
            HeapFree(self->pTable);
            self->uiSize = 0;
            self->pTable = nullptr;
        }
    } else {
        self->uiSize = 0;
    }
    uint32_t cap = self->uiSize;
    self->uiFree = cap;
    self->uiLastFree = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NavMesh

// @f4 0x1407447f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned_short_unsigned_short {
    uint16_t Key;
    uint16_t Value;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pNext;

    void Set(const uint16_t& newKey, const uint16_t& newValue, BSTScatterTableEntry_unsigned_short_unsigned_short* nextEntry) {
        Key = newKey;
        Value = newValue;
        pNext = nextEntry;
    }
};

struct ScatterTable;
extern BSTScatterTableEntry_unsigned_short_unsigned_short* BSTScatterTableKernel_GetNewEntry_ushort_BSTScatterTableHeapAllocator(ScatterTable* table, BSTScatterTableEntry_unsigned_short_unsigned_short* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_unsigned_short_unsigned_short* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSTScatterTableEntry_unsigned_short_unsigned_short* entries, uint32_t hash, const uint16_t* key, const uint16_t* value);
};

bool ScatterTable::InsertEntry(BSTScatterTableEntry_unsigned_short_unsigned_short* entries, uint32_t auiHashValue, const uint16_t* aKey, const uint16_t* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_short_unsigned_short* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry_unsigned_short_unsigned_short* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry_unsigned_short_unsigned_short* freeEntry = BSTScatterTableKernel_GetNewEntry_ushort_BSTScatterTableHeapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_short_unsigned_short* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_unsigned_short_unsigned_short), phead, sizeof(BSTScatterTableEntry_unsigned_short_unsigned_short));
                        pcoll->pNext = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor

// @f4 0x140744980  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_NoOpPreviousValueFunctor {
struct BSNavmeshObstacleData {
    virtual ~BSNavmeshObstacleData();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct NiPointer_BSNavmeshObstacleData {
    BSNavmeshObstacleData* m_pObject;

    __forceinline NiPointer_BSNavmeshObstacleData& operator=(const NiPointer_BSNavmeshObstacleData& other) {
        BSNavmeshObstacleData* old = m_pObject;
        BSNavmeshObstacleData* p = other.m_pObject;
        if (old != p) {
            if (p) { _InterlockedIncrement(&p->m_uiRefCount); }
            m_pObject = p;
            if (old && _InterlockedDecrement(&old->m_uiRefCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPointer_BSNavmeshObstacleData(const NiPointer_BSNavmeshObstacleData& other) : m_pObject(other.m_pObject) {
        BSNavmeshObstacleData* p = other.m_pObject;
        if (p) { _InterlockedIncrement(&p->m_uiRefCount); }
        m_pObject = p;
    }
};

struct BSTScatterTableEntry {
    uint16_t Key;
    NiPointer_BSNavmeshObstacleData Value;
    BSTScatterTableEntry* pNext;
    BSTScatterTableEntry(const uint16_t& newKey, const NiPointer_BSNavmeshObstacleData& newValue, BSTScatterTableEntry* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_ushort_BSNavmeshObstacleData(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;
    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const uint16_t* key, const NiPointer_BSNavmeshObstacleData* value);
};

// src: PC_PDB_2019 0x140744980
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint16_t* aKey, const NiPointer_BSNavmeshObstacleData* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ushort_BSNavmeshObstacleData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_NoOpPreviousValueFunctor

// @f4 0x140744b50  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTArray_ushort_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSTArray_ushort(BSTScatterTableKernel* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry* entry, BSTScatterTableEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry* Find(BSTScatterTableKernel* table, BSTScatterTableEntry* start, const uint32_t* key)
{
    BSTScatterTableEntry* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTArray_ushort_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSTArray_ushort(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTArray_ushort_NoOpPreviousValueFunctor

// @f4 0x140744cc0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_BSTScatterTableKernel {
extern "C" void BSCRC32_GenerateCRC_2(void* out, uint32_t value, uint32_t zero);
extern "C" bool BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(void* self);

extern "C" void BSTScatterTableBase_SetAtImpl_ushort_BSTScatterTableKernel(layout::BSTScatterTableBase_unsigned_short_unsigned_short* self, void* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t local;
    BSCRC32_GenerateCRC_2(&local, *reinterpret_cast<uint16_t*>(aKey), 0);
    uint32_t r14d = local;
    while (!BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(self, self->pTable, r14d, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(self);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_BSTScatterTableKernel

// @f4 0x140744d50  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_NiPointer_BSNavmeshObstacleData_BSTScatterTableKernel {
struct TableValue;
struct InsertPolicy;


void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ScatterEntry* end;
    void* allocator;
    ScatterEntry* buckets;

    bool BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_NoOpPreviousValueFunctor(ScatterEntry* storage, uint32_t hash, const uint16_t& key,
                       const InsertPolicy& policy, TableValue* const& value);
    void BSTScatterTableBase_Rehash_ushort_BSNavmeshObstacleData();
    bool BSTScatterTableBase_SetAtImpl_ushort_NiPointer_BSNavmeshObstacleData_BSTScatterTableKernel(const uint16_t& key, const InsertPolicy& policy, TableValue* const& value);
};

bool ScatterTable::BSTScatterTableBase_SetAtImpl_ushort_NiPointer_BSNavmeshObstacleData_BSTScatterTableKernel(const uint16_t& aKey, const InsertPolicy& aValue, TableValue* const& arPreviousValue)
{
    uint32_t hashResult;
    BSCRC32_GenerateCRC_2(&hashResult, aKey, 0);
    const uint32_t hash = hashResult;

    bool bresult = BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_NoOpPreviousValueFunctor(buckets, hash, aKey, aValue, arPreviousValue);
    while (!bresult)
    {
        BSTScatterTableBase_Rehash_ushort_BSNavmeshObstacleData();
        bresult = BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_NoOpPreviousValueFunctor(buckets, hash, aKey, aValue, arPreviousValue);
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_NiPointer_BSNavmeshObstacleData_BSTScatterTableKernel

// @f4 0x140744de0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_ushort_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTArray_ushort_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSTArray_ushort(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSTArray_ushort_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTArray_ushort_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSTArray_ushort(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_ushort_BSTScatterTableKernel

// @f4 0x140744e80  bscore/BSTArray.inl:43
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_ctor_NavMesh {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_unsigned_short_BSTArrayHeapAllocator_ctor_NavMesh(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_ctor_NavMesh

// @f4 0x140744ea0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_ctor

// @f4 0x1407450b0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_NavMesh_76_ctor {
class NavMesh;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<NavMesh, 76>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(76, this);
}
}   // namespace ns_ConcreteFormFactory_NavMesh_76_ctor

// @f4 0x140745390  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor {
struct BSNavmeshInfo;  // BSNavmeshInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>
struct BSNavmeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshInfoPtrArray::BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor

// @f4 0x1407454c0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_NavMesh_76_dtor {
class NavMesh;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<NavMesh, 76>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(76);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_NavMesh_76_dtor

// @f4 0x1407455b0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSPathingCell_NavMesh {
// A reference-counted object; slot 0 is its deleting destructor.
struct BSPathingCell {
    virtual ~BSPathingCell();
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct BSTSmartPointer_BSPathingCell {
    BSPathingCell* pPtr;

    BSTSmartPointer_BSPathingCell* BSTSmartPointer_operator_assign_BSPathingCell_NavMesh(const BSTSmartPointer_BSPathingCell& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
BSTSmartPointer_BSPathingCell* BSTSmartPointer_BSPathingCell::BSTSmartPointer_operator_assign_BSPathingCell_NavMesh(const BSTSmartPointer_BSPathingCell& aRhs)
{
    BSPathingCell* newObject = aRhs.pPtr;
    BSPathingCell* ptmp = pPtr;
    if (newObject != ptmp)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        pPtr = newObject;
        if (ptmp != NULL && _InterlockedDecrement(&ptmp->uiRefCount) == 0)
        {
            delete ptmp;
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingCell_NavMesh

// @f4 0x1407455f0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSPathingDoor_NavMesh {
// A reference-counted object; slot 0 is its deleting destructor.
struct BSPathingDoor {
    virtual ~BSPathingDoor();
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct BSTSmartPointer_BSPathingDoor {
    BSPathingDoor* pPtr;

    BSTSmartPointer_BSPathingDoor* BSTSmartPointer_operator_assign_BSPathingDoor_NavMesh(const BSTSmartPointer_BSPathingDoor& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
BSTSmartPointer_BSPathingDoor* BSTSmartPointer_BSPathingDoor::BSTSmartPointer_operator_assign_BSPathingDoor_NavMesh(const BSTSmartPointer_BSPathingDoor& aRhs)
{
    BSPathingDoor* newObject = aRhs.pPtr;
    BSPathingDoor* ptmp = pPtr;
    if (newObject != ptmp)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        pPtr = newObject;
        if (ptmp != NULL && _InterlockedDecrement(&ptmp->uiRefCount) == 0)
        {
            delete ptmp;
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingDoor_NavMesh

// @f4 0x140745630  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_operator_assign {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct NavMesh {
    virtual ~NavMesh();
    char unknown008[0x28];
    volatile long uiRefCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct BSTSmartPointer_NavMesh {
    NavMesh* pPtr;

    BSTSmartPointer_NavMesh* BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_operator_assign(NavMesh* other);
};

// Takes a reference to the new object and releases the old one.
BSTSmartPointer_NavMesh* BSTSmartPointer_NavMesh::BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_operator_assign(NavMesh* apRhs)
{
    NavMesh* ptmp = pPtr;
    if (apRhs != ptmp) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->uiRefCount);
        pPtr = apRhs;
        if (ptmp && _InterlockedDecrement(&ptmp->uiRefCount) == 0)
            delete ptmp;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_operator_assign

// @f4 0x140745670  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSNavmeshObstacleData_operator_assign(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto ptmp = *destination;
    if (ptmp != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (ptmp && _InterlockedDecrement(&ptmp->referenceCount) == 0) {
            ptmp->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1407456b0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSNavmeshObstacleUndoData_operator_assign(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto ptmp = *destination;
    if (ptmp != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (ptmp && _InterlockedDecrement(&ptmp->referenceCount) == 0) {
            ptmp->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1407456f0  bspathfinding/BSNavmeshPortal.h:293
namespace ns_BSNavmeshClosedDoorInfo_operator_assign {
struct RefCounted {
    void** vtable;
    volatile long uiRefCount;
};

struct BSNavmeshClosedDoorInfo {
    RefCounted* spDoor;
    uint16_t iTriangleIndex;
    uint16_t unk0a;
};

extern "C" BSNavmeshClosedDoorInfo* BSNavmeshClosedDoorInfo_operator_assign(BSNavmeshClosedDoorInfo* self, BSNavmeshClosedDoorInfo* arPortal)
{
    RefCounted* rax = arPortal->spDoor;
    RefCounted* rcx = self->spDoor;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->uiRefCount);
        }
        self->spDoor = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->uiRefCount) == 0) {
                typedef void (*Fn)(RefCounted*, int);
                delete reinterpret_cast<BSPathingDoor*>(rcx);
            }
        }
    }
    self->iTriangleIndex = arPortal->iTriangleIndex;
    return self;
}
}   // namespace ns_BSNavmeshClosedDoorInfo_operator_assign

// @f4 0x140745770  bspathfinding/BSNavmeshPortal.h:232
namespace ns_BSNavmeshTriangleDoorPortal_operator_assign {
struct RefCounted {
    void** vtable;
    volatile long uiRefCount;
};

struct BSNavmeshTriangleDoorPortal {
    RefCounted* spDoor;
    uint16_t iOwningTriangleIndex;
    uint16_t unk0a;
};

extern "C" BSNavmeshTriangleDoorPortal* BSNavmeshTriangleDoorPortal_operator_assign(BSNavmeshTriangleDoorPortal* self, BSNavmeshTriangleDoorPortal* arPortal)
{
    RefCounted* rax = arPortal->spDoor;
    RefCounted* rcx = self->spDoor;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->uiRefCount);
        }
        self->spDoor = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->uiRefCount) == 0) {
                typedef void (*Fn)(RefCounted*, int);
                delete reinterpret_cast<BSPathingDoor*>(rcx);
            }
        }
    }
    self->iOwningTriangleIndex = arPortal->iOwningTriangleIndex;
    return self;
}
}   // namespace ns_BSNavmeshTriangleDoorPortal_operator_assign

// @f4 0x140745c20  bscore/bsthashmap.h:435
namespace ns_BSTHashMapBase_CopyKV_operator_call_ushort {
void BSTScatterTableBase_SetAtImpl_ushort_BSTScatterTableHeapAllocator(void*);

int BSTHashMapBase_CopyKV_operator_call_ushort(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_ushort_BSTScatterTableHeapAllocator(v1);
    return BSContainer::Continue;
}
}   // namespace ns_BSTHashMapBase_CopyKV_operator_call_ushort

// @f4 0x140745c40  bscore/bsthashmap.h:435
void BSTScatterTableBase_SetAtImpl_BGSAnimationSubGraphDataSingleton_2(void*);

int BSTHashMapBase_CopyKV_operator_call_uint_BSTDefaultScatterTable(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_BGSAnimationSubGraphDataSingleton_2(v1);
    return BSContainer::Continue;
}

// @f4 0x140745c60  bscore/bstset.h:171
namespace ns_BSTSetBase_CopyValues_operator_call_uint {
void BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void* apThis, void* apA, void* apB);

int BSTSetBase_CopyValues_operator_call_uint(char** apThis, void* aValue)
{
	BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(*apThis + 8, aValue, aValue);
	return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_CopyValues_operator_call_uint

// @f4 0x140745c80  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_uint {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(uint8_t* field, void* source, void* other);

int BSTSetBase_SetForEachConstShimFunctor_operator_call_uint(Outer* object, void* akKey)
{
    Inner* inner = object->unknown000;
    BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(&inner->unknown000->unknown008, akKey, akKey);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_uint

// @f4 0x140745cb0  shared/pathfinding/navmesh/NavMesh.cpp:73
namespace ns_Transformer_operator_call {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

struct Scaled {
    char pad[0x30];
    float body[3];
    float scale;
};

void NiMatrix3_TransformVertices(Scaled* obj, float* body, int flag, NiPoint3* scaled, NiPoint3* original);

struct Ref {
    Scaled* Transform;

    int Transformer_operator_call(NiPoint3* v);
};

int Ref::Transformer_operator_call(NiPoint3* aVert)
{
    Scaled* obj = Transform;
    NiPoint3 tmp(*aVert);
    float scale = obj->scale;
    tmp.x *= scale;
    tmp.y *= scale;
    tmp.z *= scale;
    NiMatrix3_TransformVertices(obj, obj->body, 1, &tmp, aVert);
    return BSContainer::Continue;
}
}   // namespace ns_Transformer_operator_call

// @f4 0x140745d40
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NavMesh {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_NavMesh(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NavMesh

// @f4 0x140745d90
namespace ns_ConcreteFormFactory_NavMesh_76_scalar_deleting_dtor {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

// The vtable of ConcreteFormFactory<NavMesh, 76>.  src: RTTI
extern const void* ConcreteFormFactory_NavMesh_76_vftable[];

// Clears the factory registered for a form type.
void IFormFactory_UnregisterFormFactory(uint8_t formType);

// The factory that makes NavMesh forms (form type 76).
struct NavMeshFormFactory {
    const void* const* vtable;  // 00

    NavMeshFormFactory* ConcreteFormFactory_NavMesh_76_scalar_deleting_dtor(uint32_t flags);
};

// The base factory destructor.
void IFormFactory_dtor(NavMeshFormFactory* factory);

// Deleting destructor: unregisters the NavMesh factory, runs the base destructor and frees the object when asked.
NavMeshFormFactory* NavMeshFormFactory::ConcreteFormFactory_NavMesh_76_scalar_deleting_dtor(uint32_t flags)
{
    vtable = ConcreteFormFactory_NavMesh_76_vftable;
    IFormFactory_UnregisterFormFactory(76);
    IFormFactory_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ConcreteFormFactory_NavMesh_76_scalar_deleting_dtor

// @f4 0x140745e00
namespace ns_NiPointer_BSNavmeshObstacleUndoData_scalar_deleting_dtor {
struct NiPointer_BSNavmeshObstacleUndoData { BSNavmeshObstacleUndoData* m_pObject; };   // the members used here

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

void* NiPointer_BSNavmeshObstacleUndoData_scalar_deleting_dtor(NiPointer_BSNavmeshObstacleUndoData* self, uint32_t flags) {
    BSNavmeshObstacleUndoData* ref = self->m_pObject;
    if (ref != nullptr) {
        reinterpret_cast<NiRefObject*>(ref)->DecRefCount();
    }
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_NiPointer_BSNavmeshObstacleUndoData_scalar_deleting_dtor

// @f4 0x140745e70
namespace ns_BSNavmeshClosedDoorInfo_scalar_deleting_dtor {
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

void* BSNavmeshClosedDoorInfo_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        delete reinterpret_cast<BSPathingDoor*>(ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSNavmeshClosedDoorInfo_scalar_deleting_dtor

// @f4 0x140745ee0
namespace ns_BSNavmeshTriangleDoorPortal_scalar_deleting_dtor {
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

void* BSNavmeshTriangleDoorPortal_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        delete reinterpret_cast<BSPathingDoor*>(ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSNavmeshTriangleDoorPortal_scalar_deleting_dtor

// @f4 0x140745f50
namespace ns_NavMesh_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void NavMesh_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMesh_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NavMesh_dtor(apArg1, apArg2);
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
}   // namespace ns_NavMesh_scalar_deleting_dtor

// @f4 0x140745ff0  bscore/BSTArray.inl:584
namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_Add_NavMesh {
// The same machine code as BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::Add(hknpMotionPropertiesId&) (0x141d884b0); the declarations below are named after that copy's types.

// hknpMotionPropertiesId
struct HknpMotionPropertiesId {
    HknpMotionPropertiesId(const HknpMotionPropertiesId& other)
    {
        value0 = other.value0;
    }

    uint16_t value0;
};
class ScrapHeap;

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
struct HknpMotionPropertiesIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_unsigned_short_BSScrapArrayAllocator_Add_NavMesh(const HknpMotionPropertiesId& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t HknpMotionPropertiesIdArrayScrap::BSTArray_unsigned_short_BSScrapArrayAllocator_Add_NavMesh(const HknpMotionPropertiesId& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HknpMotionPropertiesId));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<HknpMotionPropertiesId*>(data)[iindex]) HknpMotionPropertiesId(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_Add_NavMesh

// @f4 0x140746050  bscore/BSTArray.inl:584
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_Add_NavMesh {
// An array of 16-bit numbers, laid out as the engine's dynamic array.
struct UInt16Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_unsigned_short_BSTArrayHeapAllocator_Add(const uint16_t& item);
};

// Appends the number and returns its index, or -1 when the array could not grow.
uint32_t UInt16Array::BSTArray_unsigned_short_BSTArrayHeapAllocator_Add(const uint16_t& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t iindex = AddUninitialized(functor, capacity, sizeof(uint16_t));
    if (iindex != 0xFFFFFFFF) {
        new (&static_cast<uint16_t*>(data)[iindex]) uint16_t(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_Add_NavMesh

// @f4 0x1407460b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_Add {
struct Object;
struct BSNavmeshClosedDoorInfo;
struct Elem2_0;
struct BSPathingDoor;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct BSNavmeshClosedDoorInfo
{
	BSPathingDoor* spDoor;
	unsigned short iTriangleIndex;
};

struct Elem2_0
{
	BSPathingDoor* p0;
	unsigned short u8;
	char pad0a[0x6];
};

struct BSPathingDoor
{
	char pad00[0x8];
	volatile long uiRefCount;
};

unsigned int BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_Add(Object* apThis, BSNavmeshClosedDoorInfo* aValue)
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
	v2->p0 = aValue->spDoor;
	BSPathingDoor* v3 = aValue->spDoor;
	if (v3)
	{
	_InterlockedIncrement(&v3->uiRefCount);
	}
	v2->u8 = (unsigned short)aValue->iTriangleIndex;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_Add

// @f4 0x140746130  bscore/BSTArray.inl:584
// One stored element: two words, a half word and a byte.  src: reasoned name
struct Element {
    uint32_t eType;  // +0x00
    uint32_t Portal_OtherMeshID;  // +0x04
    uint16_t Portal_sTriangle;  // +0x08
    uint8_t  Portal_EdgeIndex;  // +0x0a
};

// The heap-backed array of elements.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// Appends a copy of an element and returns its index, or -1 when the array
// cannot grow.  src: reasoned name
uint32_t AddElement(ElementArray* self, const Element* value)
{
    uint32_t capacity = self->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);

    uint32_t iindex = self->base.AddUninitialized(functor, capacity, sizeof(Element));

    if (iindex != 0xffffffff) {
        Element* element = (Element*)self->allocator.data + iindex;
        if (element != 0) {
            // The copy may alias the array's block, so the slot is taken again
            // from the allocator before the remaining fields are stored.
            Element* slot = (Element*)self->allocator.data + iindex;
            element->eType = value->eType;
            slot->Portal_OtherMeshID = value->Portal_OtherMeshID;
            slot->Portal_sTriangle = value->Portal_sTriangle;
            slot->Portal_EdgeIndex = value->Portal_EdgeIndex;
        }
    }

    return iindex;
}

// @f4 0x1407461b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_Add {

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSNavmeshTriangle& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshTriangleArray::Add(const BSNavmeshTriangle& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshTriangle));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSNavmeshTriangle*>(data)[iindex]) BSNavmeshTriangle(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_Add

// @f4 0x140746240  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_Add {
// BSNavmeshTriangleDoorPortal's door smart pointer target.  // src: PDB 1.10.155
struct BSPathingDoor
{
    char pad[8];
    volatile long uiRefCount; // +0x08 BSIntrusiveRefCounted
};

// BSNavmeshTriangleDoorPortal  // src: PDB 1.10.155
struct BSNavmeshTriangleDoorPortal
{
    BSPathingDoor* spDoor;      // +0x00 NiPointer<...>::pPtr
    uint16_t iOwningTriangleIndex; // +0x08
};

// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BSTArray_BSNavmeshTriangleDoorPortal
{
    BSNavmeshTriangleDoorPortal* pBuffer; // +0x00 pBuffer
    uint32_t iAllocSize;                  // +0x08 iAllocSize
    uint32_t pad;                        // +0x0c
    BSTArrayBase base;                   // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    BSTArray_BSNavmeshTriangleDoorPortal* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_Add(BSTArray_BSNavmeshTriangleDoorPortal* array, const BSNavmeshTriangleDoorPortal* aValue)
{
    HeapAllocatorFunctor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.owner = array;
    uint32_t iindex = BSTArrayBase_AddUninitialized(&array->base, &functor, array->iAllocSize, 0x10u);
    if (iindex != 0xFFFFFFFFu)
    {
        if (BSNavmeshTriangleDoorPortal* dest = &array->pBuffer[iindex])
        {
            dest->spDoor = aValue->spDoor;
            if (aValue->spDoor != nullptr)
                _InterlockedIncrement(&aValue->spDoor->uiRefCount);
            dest->iOwningTriangleIndex = aValue->iOwningTriangleIndex;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_Add

// @f4 0x1407462c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_Add {
// BSNavmeshVertex
struct BSNavmeshVertex {
    BSNavmeshVertex(const BSNavmeshVertex& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSNavmeshVertex& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshVertexArray::Add(const BSNavmeshVertex& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshVertex));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSNavmeshVertex*>(data)[iindex]) BSNavmeshVertex(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_Add

// @f4 0x140746340  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_Add {
// BSNavmeshWaypoint
struct BSNavmeshWaypoint {
    BSNavmeshWaypoint(const BSNavmeshWaypoint& other)
    {
        Position_x = other.Position_x;
        Position_y = other.Position_y;
        Position_z = other.Position_z;
        usTriangleIndex = other.usTriangleIndex;
        uiFlags = other.uiFlags;
    }

    float Position_x;
    float Position_y;
    float Position_z;
    uint16_t usTriangleIndex;
    uint32_t uiFlags;
};

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSNavmeshWaypoint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshWaypointArray::Add(const BSNavmeshWaypoint& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshWaypoint));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSNavmeshWaypoint*>(data)[iindex]) BSNavmeshWaypoint(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_Add

// @f4 0x1407463d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_Add {
// BSNavmesh::DisabledLink
struct DisabledLink {
    uint32_t value0;
    uint32_t EdgeIndex;
    uint32_t AdjEdgeIndex;
};

// BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>
struct BSNavmesh_DisabledLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const DisabledLink& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmesh_DisabledLinkArray::Add(const DisabledLink& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(DisabledLink));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<DisabledLink*>(data)[iindex]) DisabledLink(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_Add

// @f4 0x140746450  bscore/BSTArray.inl:584
namespace ns_BSTArray_NavMeshWarningData_BSTArrayHeapAllocator_Add {

// BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>
struct NavMeshWarningDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NavMeshWarningData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NavMeshWarningDataArray::Add(const NavMeshWarningData& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NavMeshWarningData));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<NavMeshWarningData*>(data)[iindex]) NavMeshWarningData(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_NavMeshWarningData_BSTArrayHeapAllocator_Add

// @f4 0x1407464d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_Add {



// BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>
struct BSNavmeshObstacleUndoDataNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<BSNavmeshObstacleUndoData>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshObstacleUndoDataNiPtrArray::Add(const NiPointer<BSNavmeshObstacleUndoData>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<BSNavmeshObstacleUndoData>));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<NiPointer<BSNavmeshObstacleUndoData>*>(data)[iindex]) NiPointer<BSNavmeshObstacleUndoData>(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_Add

// @f4 0x140746540  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_Add

// @f4 0x1407465a0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_NavMesh_BSTSmartPointerIntrusiveRefCount {
extern "C" void* BSTObjectArena_Reserve_NavMesh(void* self);

struct BSTObjectArena {
    uint8_t unk00[0x38];
    uint32_t Size;
};

struct RefCounted {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add_NavMesh(BSTObjectArena* self, layout::BSTSmartPointer_NavMesh* arElem)
{
    void* result = BSTObjectArena_Reserve_NavMesh(self);
    if (result != nullptr) {
        void* p = arElem->pPtr;
        *reinterpret_cast<void**>(result) = p;
        RefCounted* q = reinterpret_cast<RefCounted*>(arElem->pPtr);
        if (q != nullptr) {
            _InterlockedIncrement(&q->refCount);
        }
    }
    return self->Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_NavMesh_BSTSmartPointerIntrusiveRefCount

// @f4 0x1407465e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_AddUninitialized {
struct Ushort;  // ushort
class ScrapHeap;

// BSTArray<ushort, BSScrapArrayAllocator>
struct UshortArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UshortArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 2  /* sizeof(ushort) */);
}
}   // namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140746620  bscore/BSTArray.inl:731
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_AddUninitialized {
struct Ushort;  // ushort

// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UshortArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 2  /* sizeof(ushort) */);
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140746660  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_AddUninitialized {
struct BSNavmeshClosedDoorInfo;  // BSNavmeshClosedDoorInfo

// BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>
struct BSNavmeshClosedDoorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshClosedDoorInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSNavmeshClosedDoorInfo) */);
}
}   // namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407466a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_AddUninitialized {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshEdgeExtraInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSNavmeshEdgeExtraInfo) */);
}
}   // namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407466e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_AddUninitialized {
struct BSNavmeshTriangle;  // BSNavmeshTriangle

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshTriangleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSNavmeshTriangle) */);
}
}   // namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140746720  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSNavmeshTriangleDoorPortal {
struct BSNavmeshTriangleDoorPortal;  // BSNavmeshTriangleDoorPortal

// BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>
struct BSNavmeshTriangleDoorPortalArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshTriangleDoorPortalArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSNavmeshTriangleDoorPortal) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSNavmeshTriangleDoorPortal

// @f4 0x140746760  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_AddUninitialized {
struct BSNavmeshVertex;  // BSNavmeshVertex

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshVertexArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSNavmeshVertex) */);
}
}   // namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407467a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_AddUninitialized {
struct BSNavmeshWaypoint;  // BSNavmeshWaypoint

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshWaypointArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(BSNavmeshWaypoint) */);
}
}   // namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407467e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_AddUninitialized {
struct BSNavmesh_DisabledLink;  // BSNavmesh::DisabledLink

// BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>
struct BSNavmesh_DisabledLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmesh_DisabledLinkArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSNavmesh::DisabledLink) */);
}
}   // namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140746820  bscore/BSTArray.inl:731
namespace ns_BSTArray_NavMeshWarningData_BSTArrayHeapAllocator_AddUninitialized {
struct NavMeshWarningData;  // NavMeshWarningData

// BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>
struct NavMeshWarningDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NavMeshWarningDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(NavMeshWarningData) */);
}
}   // namespace ns_BSTArray_NavMeshWarningData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140746860  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSNavmeshObstacleUndoData {
struct NiPointerBSNavmeshObstacleUndoData;  // NiPointer<BSNavmeshObstacleUndoData>

// BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>
struct NiPointerBSNavmeshObstacleUndoDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSNavmeshObstacleUndoDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSNavmeshObstacleUndoData>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSNavmeshObstacleUndoData

// @f4 0x1407468a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_AddUninitialized {
struct BSNavmeshCoverEdge;  // BSNavmeshCoverEdge

// BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>
struct BSNavmeshCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshCoverEdgeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSNavmeshCoverEdge) */);
}
}   // namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407468e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ushort_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ushort_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ushort_BSTScatterTableDefaultKVStorage

// @f4 0x140746930  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ushort_BSNavmeshObstacleData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ushort_BSNavmeshObstacleData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ushort_BSNavmeshObstacleData

// @f4 0x140746980  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSTArray_ushort(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}

// @f4 0x1407469d0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->pCurrAddPos;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->pCurrHeadPos : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->pCurrHeadPos == container->pCurrAddPos ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x140746b00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Clear {
struct BSNavmeshInfo;  // BSNavmeshInfo

// BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>
struct BSNavmeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshInfoPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Clear

// @f4 0x140746b30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_Clear {
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();

    volatile long referenceCount;
};

struct ArrayReferenceEntry {
    BSPathingDoor* object;
    uint64_t associatedData;
};

struct ArrayReferenceStorage : BSTArrayHeapAllocator, BSTArrayBase {
    void ReleaseEntries(bool releaseStorage);
};

// src: REASONED releases stored references and optionally deallocates the backing storage.
void ArrayReferenceStorage::ReleaseEntries(bool abFreeMemory) {
    auto entry = static_cast<ArrayReferenceEntry*>(data);
    if (entry) {
        const uint32_t count = size;
        if (count != 0) {
            for (size_t remaining = count; remaining != 0; --remaining, ++entry) {
                BSPathingDoor* object = entry->object;
                if (object && _InterlockedDecrement(&object->referenceCount) == 0) {
                    delete object;
                }
            }
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_Clear

// @f4 0x140746bb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_Clear {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshEdgeExtraInfoArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_Clear

// @f4 0x140746be0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_Clear {
struct BSNavmeshTriangle;  // BSNavmeshTriangle

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshTriangleArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_Clear

// @f4 0x140746c10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_Clear {
// Empties an array of navmesh door portals: each portal releases its door (the last reference deletes it), the block
// goes back to the heap when asked, and the count drops to zero. An array without a block is left alone.
// Names from the PDB (src: PDB 1.10.155): BSTArray::Clear and QBuffer, BSNavmeshTriangleDoorPortal with its members,
// BSTSmartPointer with pPtr and the intrusive reference-count policy, BSIntrusiveRefCounted with uiRefCount and DecRef;
// BSPathingDoor also from RTTI. BSTArrayHeapAllocator::Deallocate is bound by name. The array and the other types are
// private stand-ins over include/ BSTArray.h until include/ has them.

// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

// src: RTTI; base from PDB 1.10.155
class BSPathingDoor : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingDoor();
};

// src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* object)
    {
        if (object->DecRef() == 0)
            delete object;
    }
};

// src: PDB 1.10.155
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            RefManager<T>::Release(object);
    }

    T* pPtr;
};

// src: PDB 1.10.155 (members)
struct BSNavmeshTriangleDoorPortal
{
    BSTSmartPointer<BSPathingDoor> spDoor;
    uint16_t                       iOwningTriangleIndex;
};

template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    T* QBuffer() { return static_cast<T*>(this->data); }

    void Clear(bool freeMemory);
};

template <>
void BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    BSNavmeshTriangleDoorPortal* items = QBuffer();
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
            items[i].~BSNavmeshTriangleDoorPortal();
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_Clear

// @f4 0x140746c90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_Clear {
struct BSNavmeshVertex;  // BSNavmeshVertex

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshVertexArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_Clear

// @f4 0x140746cc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_Clear {
struct BSNavmeshWaypoint;  // BSNavmeshWaypoint

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshWaypointArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_Clear

// @f4 0x140746cf0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_Clear {
struct BSNavmesh_DisabledLink;  // BSNavmesh::DisabledLink

// BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>
struct BSNavmesh_DisabledLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmesh_DisabledLinkArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_Clear

// @f4 0x140746d20  bscore/BSTArray.inl:1188
struct Elem8 {
    RefBase* m_pObject;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_Clear(bool freeMem) {
    Elem8* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->m_pObject) {
                    p->m_pObject->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        iSize = 0;
    }
}

// @f4 0x140746da0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_Clear {
struct BSNavmeshCoverEdge;  // BSNavmeshCoverEdge

// BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>
struct BSNavmeshCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshCoverEdgeArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_Clear

// @f4 0x140746e70  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSNavmeshClosedDoorInfo {
struct BSNavmeshClosedDoorInfo
{
    uint64_t spDoor_pPtr;
    unsigned short iTriangleIndex;     // 0x08: 0xffff when not set

    BSNavmeshClosedDoorInfo() : spDoor_pPtr(0), iTriangleIndex(0xffff) {}
};

struct BSTArray_BSNavmeshClosedDoorInfo
{
    BSNavmeshClosedDoorInfo* pBuffer;     // 0x00
};

// Builds new entries in place; called by BSTArray<BSNavmeshClosedDoorInfo>::SetSize when the array grows.
void BSTArray_ConstructDefaultItems_BSNavmeshClosedDoorInfo(BSTArray_BSNavmeshClosedDoorInfo* doors, unsigned int aiStartIndex, unsigned int aiCount)
{
    BSNavmeshClosedDoorInfo* ploc = doors->pBuffer + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) BSNavmeshClosedDoorInfo();
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSNavmeshClosedDoorInfo

// @f4 0x140746eb0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSNavmeshEdgeExtraInfo {
void BSTArray_ConstructDefaultItems_BSNavmeshEdgeExtraInfo(layout::BSTArray_BSNavmeshEdgeExtraInfo* self,uint64_t aiStartIndex,uint32_t aiCount)

{

  uint8_t *destination1;

  uint32_t *destination2;

  uint64_t value3;

  destination2 = (uint32_t *)(reinterpret_cast<int64_t>(self->pBuffer) + (aiStartIndex & 0xffffffff) * 0xc);

  if (aiCount != 0) {

    value3 = (uint64_t)aiCount;

    destination1 = (uint8_t *)((int64_t)destination2 + 10);

    do {

      if (destination2 != (uint32_t *)0x0) {

        *(uint32_t *)(destination1 + -6) = 0;

        *(uint16_t *)(destination1 + -2) = 0xffff;

        *destination1 = 3;

        *destination2 = 0xffffffff;

      }

      destination2 = destination2 + 3;

      destination1 = destination1 + 0xc;

      value3 = value3 - 1;

    } while (value3 != 0);

  }

  return;

}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSNavmeshEdgeExtraInfo

// @f4 0x140746f00  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_ConstructDefaultItems()
{
}

// @f4 0x140746f10  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSNavmeshTriangleDoorPortal {
// BSNavmeshTriangleDoorPortal  // src: PDB 1.10.155
struct BSNavmeshTriangleDoorPortal
{
    BSPathingDoor* spDoor;                   // src: PDB 1.10.155
    uint16_t iOwningTriangleIndex;  // src: PDB 1.10.155
};

// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct DoorPortalArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::ConstructDefaultItems  // src: PDB 1.10.155
    void BSTArray_ConstructDefaultItems_BSNavmeshTriangleDoorPortal(unsigned int aiStartIndex, unsigned int aiCount);
};

void DoorPortalArray::BSTArray_ConstructDefaultItems_BSNavmeshTriangleDoorPortal(unsigned int aiStartIndex, unsigned int aiCount)
{
    BSNavmeshTriangleDoorPortal* ploc = (BSNavmeshTriangleDoorPortal*)data + aiStartIndex;
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            if (ploc != nullptr)
            {
                ploc->spDoor = nullptr;
                ploc->iOwningTriangleIndex = (uint16_t)0xFFFF;
            }
            ++ploc;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSNavmeshTriangleDoorPortal

// @f4 0x140746f50  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_ConstructDefaultItems()
{
}

// @f4 0x140746f60  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_ConstructDefaultItems()
{
}

// @f4 0x140746f70  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_DisabledLink()
{
}

// @f4 0x140746f80  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSNavmeshObstacleUndoData {
// BSTArray_ConstructDefaultItems_BSNavmeshObstacleUndoData: fills a run of slots of an array of object pointers with empty pointers, building each in place. The
// pointer and the array are private stand-ins in own words.

struct NiPointer_BSNavmeshObstacleUndoData
{
    NiPointer_BSNavmeshObstacleUndoData() : m_pObject(0) {}

    void* m_pObject;
};

struct BSTArray_NiPointer_BSNavmeshObstacleUndoData
{
    void BSTArray_ConstructDefaultItems_BSNavmeshObstacleUndoData(uint32_t start, uint32_t count);

    NiPointer_BSNavmeshObstacleUndoData* pBuffer;
};

void BSTArray_NiPointer_BSNavmeshObstacleUndoData::BSTArray_ConstructDefaultItems_BSNavmeshObstacleUndoData(uint32_t aiStartIndex, uint32_t aiCount)
{
    NiPointer_BSNavmeshObstacleUndoData* slot = pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
        new (&slot[i]) NiPointer_BSNavmeshObstacleUndoData();
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSNavmeshObstacleUndoData

// @f4 0x140746fb0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_ConstructDefaultItems()
{
}

// @f4 0x140746fc0  bscore/BSTScatterTable.h:209
struct BSTScatterTableKernel_ConstructEntry_ushort_BSTScatterTableHeapAllocator_Target
{
    uint16_t Key;
    uint16_t Value;
    uint64_t pNext;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_ushort_BSTScatterTableHeapAllocator(BSTScatterTableKernel_ConstructEntry_ushort_BSTScatterTableHeapAllocator_Target* apEntry, uint64_t apNext, uint16_t* aKey, uint16_t* aValue)
{
    if (apEntry != nullptr)
    {
        uint16_t r8_val = *aKey;
        apEntry->Key = r8_val;
        uint16_t r9_val = *aValue;
        apEntry->pNext = apNext;
        apEntry->Value = r9_val;
    }
}

// @f4 0x140746fe0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSNavmeshObstacleData {
struct BSNavmeshObstacleData
{
    uint8_t unknown000[8];
    long m_uiRefCount;
};

struct BSTScatterTableEntry
{
    uint16_t Key;
    uint8_t unknown002[6];
    BSNavmeshObstacleData* Value;
    void* pNext;
};

void BSTScatterTableKernel_ConstructEntry_BSNavmeshObstacleData(BSTScatterTableEntry* apEntry, void* apNext, const uint16_t* aKey, BSNavmeshObstacleData* const* aValue)
{
    if (apEntry != nullptr)
    {
        apEntry->Key = *aKey;
        apEntry->Value = *aValue;
        BSNavmeshObstacleData* current = *aValue;
        if (current != nullptr)
            _InterlockedIncrement(&current->m_uiRefCount);
        apEntry->Value = current;
        apEntry->pNext = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSNavmeshObstacleData

// @f4 0x140747010  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_BSTArray_ushort(void* apEntry, void* apNext, void* aKey, void* aValue)
{
    if (apEntry != nullptr)
    {
        int value = *(int*)aKey;
        *(int*)apEntry = value;

        void* ptr1 = *(void**)aValue;
        *(void**)((uint8_t*)apEntry + 8) = ptr1;
        *(void**)((uint8_t*)apEntry + 0x10) = apNext;
    }
}

// @f4 0x140747030  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_NavMesh_76_Create {
extern uint8_t TESChildCell_vftable[];
extern uint8_t NavMesh_vftable_TESForm[];
extern uint8_t NavMesh_vftable_TESChildCell[];
extern uint8_t NavMesh_vftable_BSNavmesh[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void TESForm_ctor(uint64_t);
void BSNavmesh_ctor(uint64_t);

uint64_t * ConcreteFormFactory_NavMesh_76_Create(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0x230),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    TESForm_ctor((uint64_t)(destination1));
    destination1[4] = (uint64_t)TESChildCell_vftable;
    BSNavmesh_ctor((uint64_t)(destination1 + 5));
    *(uint8_t *)((int64_t)destination1 + 0x1a) = 0x4c;
    *destination1 = (uint64_t)NavMesh_vftable_TESForm;
    destination1[4] = (uint64_t)NavMesh_vftable_TESChildCell;
    destination1[5] = (uint64_t)NavMesh_vftable_BSNavmesh;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_ConcreteFormFactory_NavMesh_76_Create

// @f4 0x1407470d0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ushort_BSTScatterTableDefaultKVStorage {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ushort_BSTScatterTableDefaultKVStorage(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ushort_BSTScatterTableDefaultKVStorage

// @f4 0x140747110  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ushort_BSNavmeshObstacleData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ushort_BSNavmeshObstacleData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ushort_BSNavmeshObstacleData

// @f4 0x140747150  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTArray_ushort {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSTArray_ushort(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTArray_ushort

// @f4 0x1407471b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_DestructItems {
struct BSPathingDoor
{
    virtual void unk00(int flags) = 0;

    long uiRefCount;
};

struct BSNavmeshClosedDoorInfo
{
    BSPathingDoor* spDoor;
    uint64_t unk08;
};

struct BSTArray_BSNavmeshClosedDoorInfo
{
    BSNavmeshClosedDoorInfo* pBuffer;
};

void BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_DestructItems(BSTArray_BSNavmeshClosedDoorInfo* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    BSNavmeshClosedDoorInfo* ploc = &array->pBuffer[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSPathingDoor* object = ploc->spDoor;
        if (object != 0 && _InterlockedDecrement(&object->uiRefCount) == 0)
            object->unk00(1);
        ++ploc;
    }
}
}   // namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_DestructItems

// @f4 0x140747220  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_DestructItems {
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    T* ptr;
};

struct BSNavmeshTriangleDoorPortal {
    BSTSmartPointer<BSPathingDoor> door;
    unsigned short owningTriangleIndex;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140747220
void BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSNavmeshTriangleDoorPortal* first = static_cast<BSNavmeshTriangleDoorPortal*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~BSNavmeshTriangleDoorPortal();
}
}   // namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_DestructItems

// @f4 0x1407472a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSNavmeshObstacleUndoData {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_DestructItems_BSNavmeshObstacleUndoData(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_BSNavmeshObstacleUndoData

// @f4 0x140747490  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_NavMesh_76_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class NavMesh;

const ENUM_FORM_ID kNAVM = static_cast<ENUM_FORM_ID>(0x4C);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<NavMesh, kNAVM>*)
{
    return kNAVM;
}
}   // namespace ns_ConcreteFormFactory_NavMesh_76_GetFormID

// @f4 0x1407474a0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_NavMesh_76_GetFormName {
struct ConcreteFormFactory_NavMesh_76 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteFormFactory_NavMesh_76_GetFormName(ConcreteFormFactory_NavMesh_76* self) {
    return self->pName;
}
}   // namespace ns_ConcreteFormFactory_NavMesh_76_GetFormName

// @f4 0x1407474b0  shared/pathfinding/navmeshinfo/NavMeshInfo.h:79
namespace ns_NavMeshInfo_GetNavMesh {

struct Ref {
    void* vtable;
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" bool NavMeshInfo_GetNavMesh(const NavMeshInfo* self, layout::BSTSmartPointer_NavMesh* aReturnNavMeshPtr)
{
    void* raw = self->pNavMesh;
    void* obj;
    if (raw != nullptr) {
        obj = static_cast<uint8_t*>(raw) - 0x28;
    } else {
        obj = nullptr;
    }
    void* old = aReturnNavMeshPtr->pPtr;
    if (obj != old) {
        if (obj != nullptr) {
            _InterlockedIncrement(&static_cast<Ref*>(obj)->refCount);
        }
        aReturnNavMeshPtr->pPtr = reinterpret_cast<NavMesh*>(obj);
        if (old != nullptr) {
            if (_InterlockedDecrement(&static_cast<Ref*>(old)->refCount) == 0) {
                void** vt = *static_cast<void***>(old);
                typedef void (*Fn)(void*, int);
                reinterpret_cast<Fn>(vt[0])(old, 1);
            }
        }
    }
    return self->pNavMesh != nullptr;
}
}   // namespace ns_NavMeshInfo_GetNavMesh

// @f4 0x140747520  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ushort_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry_unsigned_short_unsigned_short
{
    uint64_t value;     // 00
    BSTScatterTableEntry_unsigned_short_unsigned_short* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry_unsigned_short_unsigned_short* BSTScatterTableKernel_GetNewEntry_ushort_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_short_unsigned_short* apTable)
{
    BSTScatterTableEntry_unsigned_short_unsigned_short* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_unsigned_short_unsigned_short* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ushort_BSTScatterTableHeapAllocator

// @f4 0x140747570  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ushort_BSNavmeshObstacleData {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry {
    uint64_t key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_ushort_BSNavmeshObstacleData(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ushort_BSNavmeshObstacleData

// @f4 0x1407475d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTArray_ushort {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry {
    uint64_t key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSTArray_ushort(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTArray_ushort

// @f4 0x140747880  bscore/BSTArray.inl:1478
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_MoveItems {
struct Ushort;  // ushort

// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UshortArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 2  /* sizeof(ushort) */);
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407478b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_MoveItems {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshEdgeExtraInfoArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 12  /* sizeof(BSNavmeshEdgeExtraInfo) */);
}
}   // namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407478e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_MoveItems {
struct BSNavmeshTriangle;  // BSNavmeshTriangle

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshTriangleArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(BSNavmeshTriangle) */);
}
}   // namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_MoveItems

// @f4 0x140747910  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_MoveItems {
struct BSNavmeshTriangleDoorPortal;  // BSNavmeshTriangleDoorPortal

// BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>
struct BSNavmeshTriangleDoorPortalArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshTriangleDoorPortalArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSNavmeshTriangleDoorPortal) */);
}
}   // namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_MoveItems

// @f4 0x140747940  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator

// @f4 0x140747950  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_NavMesh(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}

// @f4 0x140747960  bspathfinding/BSNavmeshInfo.h:116
struct IndexedTable
{
    char pad00[0x18];
    uint32_t* pAdjacentMeshesA;
    uint32_t* AdjacentDynamicMeshesA_pBuffer;
    char pad28[0x08];
    uint32_t AdjacentDynamicMeshesA_iSize;
    char pad34[0x06];
    uint16_t usAdjacentMeshCount;
};

uint32_t BSNavmeshInfo_QAdjacentMesh(IndexedTable* table, uint16_t index)
{
    uint16_t firstCount = table->usAdjacentMeshCount;
    if (index < firstCount)
    {
        uint32_t* first = table->pAdjacentMeshesA;
        if (first != 0)
            return first[index];
    }
    else
    {
        uint16_t secondIndex = (uint16_t)(index - firstCount);
        if (secondIndex < table->AdjacentDynamicMeshesA_iSize)
            return table->AdjacentDynamicMeshesA_pBuffer[secondIndex];
    }
    return 0;
}

// @f4 0x1407479a0  bspathfinding/BSNavmeshInfo.h:112
namespace ns_BSNavmeshInfo_QAdjacentMeshCount {
struct BSNavmeshInfo;

struct BSNavmeshInfo
{
	char pad00[0x30];
	unsigned short u30;
	char pad32[0x8];
	unsigned short usAdjacentMeshCount;
    unsigned int QAdjacentMeshCount();
};

unsigned int BSNavmeshInfo::QAdjacentMeshCount()
{

	return usAdjacentMeshCount + u30;
}
}   // namespace ns_BSNavmeshInfo_QAdjacentMeshCount

// @f4 0x1407479b0  bscore/BSTArray.inl:367
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_QAllocSize {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct BSTArray_unsigned_short {
    uint64_t pBuffer;
    int32_t iAllocSize;
};

int32_t BSTArray_unsigned_short_BSTArrayHeapAllocator_QAllocSize(BSTArray_unsigned_short* self) {
    return self->iAllocSize;
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1407479c0  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_QAllocSize {
struct BSTArray_BSNavmeshClosedDoorInfo
{
    uint8_t unk00[0x8];
    uint32_t iAllocSize; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_QAllocSize(const BSTArray_BSNavmeshClosedDoorInfo* object)
{
    return object->iAllocSize;
}
}   // namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1407479d0  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_QAllocSize {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct BSTArray_BSNavmeshEdgeExtraInfo {
    uint64_t pBuffer;
    int32_t iAllocSize;
};

int32_t BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_QAllocSize(BSTArray_BSNavmeshEdgeExtraInfo* self) {
    return self->iAllocSize;
}
}   // namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1407479e0  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_QAllocSize {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct BSTArray_BSNavmeshTriangle {
    uint64_t pBuffer;
    int32_t iAllocSize;
};

int32_t BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_QAllocSize(BSTArray_BSNavmeshTriangle* self) {
    return self->iAllocSize;
}
}   // namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1407479f0  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_QAllocSize {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct BSTArray_BSNavmeshTriangleDoorPortal {
    uint64_t pBuffer;
    int32_t iAllocSize;
};

int32_t BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_QAllocSize(BSTArray_BSNavmeshTriangleDoorPortal* self) {
    return self->iAllocSize;
}
}   // namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_QAllocSize

// @f4 0x140747a00  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_QAllocSize {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct BSTArray_BSNavmeshVertex {
    uint64_t pBuffer;
    int32_t iAllocSize;
};

int32_t BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_QAllocSize(BSTArray_BSNavmeshVertex* self) {
    return self->iAllocSize;
}
}   // namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_QAllocSize

// @f4 0x140747a10  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_QAllocSize {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct BSTArray_BSNavmeshWaypoint {
    uint64_t pBuffer;
    int32_t iAllocSize;
};

int32_t BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_QAllocSize(BSTArray_BSNavmeshWaypoint* self) {
    return self->iAllocSize;
}
}   // namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_QAllocSize

// @f4 0x140747a20  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_QAllocSize {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct BSTArray_BSNavmesh_DisabledLink {
    uint64_t pBuffer;
    int32_t iAllocSize;
};

int32_t BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_QAllocSize(BSTArray_BSNavmesh_DisabledLink* self) {
    return self->iAllocSize;
}
}   // namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_QAllocSize

// @f4 0x140747a30  bscore/BSTArray.inl:367
// Reads the word at offset 8 of the object.
// src: reasoned name from the field offset it reads
int BSTArray_QAllocSize_BSNavmeshObstacleUndoData(int* object)
{
    return object[2];
}

// @f4 0x140747a40  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_QAllocSize {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct BSTArray_BSNavmeshCoverEdge {
    uint64_t pBuffer;
    int32_t iAllocSize;
};

int32_t BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_QAllocSize(BSTArray_BSNavmeshCoverEdge* self) {
    return self->iAllocSize;
}
}   // namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_QAllocSize

// @f4 0x140747a50  bspathfinding/BSNavmeshInfo.h:138
namespace ns_BSNavmeshInfo_QConnectedDoorCount {
struct BSNavmeshInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pConnectedDoorsA;
    uint64_t pAdjacentMeshesA;
    uint64_t AdjacentDynamicMeshesA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t usConnectedDoorCount;
    unsigned int QConnectedDoorCount();
};

unsigned int BSNavmeshInfo::QConnectedDoorCount() {
    return usConnectedDoorCount;
}
}   // namespace ns_BSNavmeshInfo_QConnectedDoorCount

// @f4 0x140747a60  shared/pathfinding/navmeshinfo/NavMeshInfo.h:56
namespace ns_NavMeshInfo_QHasMesh {
// NavMeshInfo_QHasMesh: whether the pointer at +0x40 is set.
// src: reasoned (name unknown)
struct NavMeshInfo {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t pConnectedDoorsA;  // 10
    uint64_t pAdjacentMeshesA;  // 18
    uint64_t AdjacentDynamicMeshesA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    void*    pNavMesh;  // 40

    bool NavMeshInfo_QHasMesh();
};

bool NavMeshInfo::NavMeshInfo_QHasMesh()
{
    return pNavMesh != 0;
}
}   // namespace ns_NavMeshInfo_QHasMesh

// @f4 0x140747a70  bscore/bstsingleton.h:336
namespace ns_BSTSingletonExplicit_BSNavmeshInfoMap_QInstance {
extern void* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

void* BSTSingletonExplicit_BSNavmeshInfoMap_QInstance()
{
    return BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
}
}   // namespace ns_BSTSingletonExplicit_BSNavmeshInfoMap_QInstance

// @f4 0x140747a80  bscore/BSTScatterTable.h:1615
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_unsigned_short_unsigned_short_QKey(void* object) {
    return object;
}

// @f4 0x140747a90  bscore/BSTScatterTable.h:1615
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_BSNavmeshObstacleData(void* object) {
    return object;
}

// @f4 0x140747aa0  bscore/BSTScatterTable.h:1615
// Returns the object it is given unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BSTArray_ushort(void* self)
{
    return self;
}

// @f4 0x140747ab0  bscore/BSTScatterTable.h:77
// Returns the object pointer it is given.
void* BSTScatterTableEntry_QKey_ushort_BSTScatterTableDefaultKVStorage(void* object)
{
    return object;
}

// @f4 0x140747ac0  bscore/BSTScatterTable.h:77
// Returns the object it is given unchanged.
void* BSTScatterTableEntry_QKey_BSNavmeshObstacleData(void* self)
{
    return self;
}

// @f4 0x140747ad0  bscore/BSTScatterTable.h:77
// Returns the object pointer it is given.
void* BSTScatterTableEntry_QKey_BSTArray_ushort(void* object)
{
    return object;
}

// @f4 0x140747ae0  bscore/BSTObjectArena.h:154
// An object with a 32-bit field at 0x38; the words below it are not read here.
struct Word38Holder
{
    uint64_t pScrapHeap;
    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pCurr;
    uint64_t pAvail;
    uint64_t pCurrAddPos;
    uint64_t pCurrHeadPos;
    uint32_t Size;   // 0x38
};

// Reads the object's 32-bit field at 0x38.
uint32_t BSTObjectArena_QSize_NavMesh(Word38Holder* target)
{
    return target->Size;
}

// @f4 0x140747af0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_short_unsigned_short_QValue {
struct UnkObject {
    uint16_t Key;
    uint16_t Value;
};

void* BSTScatterTableDefaultKVStorage_unsigned_short_unsigned_short_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_short_unsigned_short_QValue

// @f4 0x140747b00  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSNavmeshObstacleData {
// An object whose second word is handed out by address.
struct BSTScatterTableDefaultKVStorage
{
    uint64_t unk00; // 000
    uint64_t Value; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* BSTScatterTableDefaultKVStorage_QValue_BSNavmeshObstacleData(BSTScatterTableDefaultKVStorage* object)
{
    return &object->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSNavmeshObstacleData

// @f4 0x140747b10  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSTArray_ushort {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSTArray_ushort(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSTArray_ushort

// @f4 0x140747b20  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_ushort_BSTScatterTableDefaultKVStorage {
struct UnkObject {
    uint16_t Key;
    uint16_t Value;
};

void* BSTScatterTableEntry_QValue_ushort_BSTScatterTableDefaultKVStorage(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_ushort_BSTScatterTableDefaultKVStorage

// @f4 0x140747b30  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSNavmeshObstacleData {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_BSNavmeshObstacleData(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSNavmeshObstacleData

// @f4 0x140747b40  bscore/BSTScatterTable.h:78
// An object whose word at 0x08 is handed out by address.
struct Word08Target
{
    uint64_t unk00; // 000
    uint64_t Value; // 008
};

uint64_t* BSTScatterTableEntry_QValue_BSTArray_ushort(Word08Target* object)
{
    return &object->Value;
}

// @f4 0x140747b50  bscore/bstsingleton.h:306
// src: reasoned name

extern unsigned char BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS[];

void* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr()
{
    return BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
}

// @f4 0x140747b60  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry_unsigned_short_unsigned_short
{
    unsigned short Key;
    unsigned short pad02;
    unsigned int pad04;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pNext;
};

struct Table_BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_unsigned_short_unsigned_short* entries;
};

void BSTScatterTableKernel_SetAt_ushort_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator* table, BSTScatterTableEntry_unsigned_short_unsigned_short* entries, unsigned int hash, BSTScatterTableEntry_unsigned_short_unsigned_short* source);

void BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_unsigned_short_unsigned_short* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_unsigned_short_unsigned_short* entries = (BSTScatterTableEntry_unsigned_short_unsigned_short*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_unsigned_short_unsigned_short), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_short_unsigned_short* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_ushort_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator

// @f4 0x140747c70  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ushort_BSNavmeshObstacleData {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint16_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint16_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_ushort_BSNavmeshObstacleData();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_ushort_BSNavmeshObstacleData() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ushort_BSNavmeshObstacleData

// @f4 0x140747d80  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSTArray_ushort {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BSTArray_ushort_BSTScatterTableHeapAllocator(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BSTArray_ushort();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BSTArray_ushort() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* poldTable  = entries;
    uint32_t           uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(uinewsize) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = uinewsize;
    freeCount = uinewsize;
    entries   = newEntries;
    lastFree  = uinewsize;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterTableEntry* pentry     = poldTable;
        uint32_t           uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BSTArray_ushort_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTArray_ushort

// @f4 0x140747ef0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_ushort {
struct Table
{
    char pad00[0x20];
    void* entries;                    // 0x20
};

struct Owner
{
    char pad00[8];
    Table table;            // 0x08
};

struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor
{
    void* pValueStore;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchExtractValueFunctor(Table* table, void* entries, uint32_t hash, const uint16_t* key, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

void* BSTHashMapBase_RemoveAt_ushort(Owner* self, const uint16_t* key, void* aValue)
{
    Table* table = &self->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor value;
    value.pValueStore = aValue;
    return BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchExtractValueFunctor(table, table->entries, hash, key, &value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_ushort

// @f4 0x140747f50  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_ushort {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_ushort(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_ushort

// @f4 0x140747f80  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_ushort {
extern "C" void BSCRC32_GenerateCRC_2(void* out, uint32_t value, uint32_t zero);
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchExtractValueFunctor(void* self, void* a, uint32_t b, void* c, void* d);

extern "C" void BSTScatterTableBase_RemoveAtImpl_ushort(layout::BSTScatterTableBase_unsigned_short_unsigned_short* self, uint16_t* key, void* aValue)
{
    uint32_t local40;
    void* local48;
    BSCRC32_GenerateCRC_2(&local40, *key, 0);
    uint32_t r8d = local40;
    void* rdx = self->pTable;
    local48 = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchExtractValueFunctor(self, rdx, r8d, key, &local48);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_ushort

// @f4 0x140747fe0  bscore/BSTArray.inl:1146
void BSTArray_unsigned_short_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 2);
    array->elements.size -= count;
}

// @f4 0x140748040  bscore/BSTArray.inl:1146
void BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 12);
    array->elements.size -= count;
}

// @f4 0x1407480a0  bscore/BSTArray.inl:1146
void BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 24);
    array->elements.size -= count;
}

// @f4 0x140748100  bscore/BSTArray.inl:1146
// BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_RemoveFast: removes a run of 16-byte records from an array without keeping the order: each record in the run
// is destroyed (its counted pointer at +0 releases its object, the last release deletes it), the gap is filled from
// the end of the array (as many records as the run has, or the tail after it when that is shorter), and the size
// drops by the run's length. The array uses include/BSTArray.h; the record and the counted object are private
// stand-ins in own words.

struct CountedObject
{
    virtual ~CountedObject();

    long refCount;
};

// A pointer that holds one count of its object.
struct CountedPointer
{
    ~CountedPointer()
    {
        CountedObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
            delete released;
    }

    CountedObject* object;
};

struct CountedRecord
{
    CountedPointer pointer;
    uint8_t unknown008[0x8];
};

struct CountedRecordArray
{
    void BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);

    CountedRecord* data() { return static_cast<CountedRecord*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void CountedRecordArray::BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t tail = base.size - index - count;
    uint32_t iitemsToMove = tail < count ? tail : count;
    CountedRecord* records = data() + index;
    for (uint32_t i = 0; i < count; ++i)
        records[i].~CountedRecord();
    base.MoveItems(allocator.data, index, base.size - iitemsToMove, iitemsToMove, sizeof(CountedRecord));
    base.size -= count;
}

// @f4 0x1407481c0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_NavMesh {
// BSTObjectArena_Reserve_NavMesh: hands out the next 8-byte slot from a chain of 32-slot blocks. When the current
// block is full (or there is none), takes a block from the free list or allocates a new one,
// appends it to the chain and continues from its start. Returns the slot.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct BSTObjectArena
{
    void** BSTObjectArena_Reserve_NavMesh();
    SlotBlock* BSTObjectArenaScrapAlloc_Allocate(uint64_t a_size);

    void* pScrapHeap;
    void* pHead;
    SlotBlock** ppTail;
    SlotBlock* pCurr;
    SlotBlock* pAvail;
    void** pCurrAddPos;
    SlotBlock* pCurrHeadPos;
    uint32_t Size;
};

void** BSTObjectArena::BSTObjectArena_Reserve_NavMesh()
{
    if (!pCurr || pCurrAddPos == reinterpret_cast<void**>(&pCurr->next)) {
        SlotBlock* block = pAvail;
        if (block) {
            pAvail = block->next;
        } else {
            block = BSTObjectArenaScrapAlloc_Allocate(sizeof(SlotBlock));
        }
        if (block) {
            block->next = 0;
            *ppTail = block;
            ppTail = &block->next;
        }
        pCurr = block;
        pCurrAddPos = block->slots;
        if (!pCurrHeadPos) {
            pCurrHeadPos = block;
        }
    }
    void** slot = pCurrAddPos;
    ++Size;
    pCurrAddPos = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_NavMesh

// @f4 0x140748250  bscore/BSTArray.inl:451
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_unsigned_short_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_unsigned_short_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 2);
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140748290  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1407482d0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 12);
}
}   // namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140748310  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_SetAllocSize {
struct BSNavmeshTriangle;  // BSNavmeshTriangle
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSNavmeshTriangleArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 24  /* sizeof(BSNavmeshTriangle) */);
}
}   // namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140748350  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140748390  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 12);
}
}   // namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1407483d0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 20);
}
}   // namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140748410  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 12);
}
}   // namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140748450  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSNavmeshObstacleUndoData {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSNavmeshObstacleUndoData(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSNavmeshObstacleUndoData(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSNavmeshObstacleUndoData

// @f4 0x140748490  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140748500  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_ushort_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry_unsigned_short_unsigned_short
{
    uint16_t Key;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pTerminator;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline BSTScatterTableEntry_unsigned_short_unsigned_short* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_short_unsigned_short* entries)
{
    BSTScatterTableEntry_unsigned_short_unsigned_short* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry_unsigned_short_unsigned_short* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_ushort_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_short_unsigned_short* entries, uint32_t auiHashValue, const BSTScatterTableEntry_unsigned_short_unsigned_short* apEntry)
{
    if (entries) {
    BSTScatterTableEntry_unsigned_short_unsigned_short* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry_unsigned_short_unsigned_short* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
    BSTScatterTableEntry_unsigned_short_unsigned_short* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ushort_BSTScatterTableHeapAllocator

// @f4 0x1407486a0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_BSTScatterTableHeapAllocator {

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ushort_BSNavmeshObstacleData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            phead->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_ushort_BSNavmeshObstacleData(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[existingHash & (capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(ScatterEntry), phead, sizeof(ScatterEntry));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                phead->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_BSTScatterTableHeapAllocator

// @f4 0x1407487f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTArray_ushort_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTArray_ushort(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTArray_ushort_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSTArray_ushort(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTArray_ushort_BSTScatterTableHeapAllocator

// @f4 0x140748940  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_BSTScatterTableHeapAllocator {
// BSTScatterTableBase_SetAtImpl_ushort_BSTScatterTableHeapAllocator: inserts a key and its value into a scatter table keyed by 16-bit values, growing the table until the
// insertion succeeds.


void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint16_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 16-bit values; a private stand-in until include/ has the type.
class BSTScatterTableBase
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(Entry* table, uint32_t hash, const uint16_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator();  // grows the table
    void BSTScatterTableBase_SetAtImpl_ushort_BSTScatterTableHeapAllocator(const uint16_t& key, const TableValue& value);

    unsigned char unknown000[0x20];
    Entry* pTable;
};

void BSTScatterTableBase::BSTScatterTableBase_SetAtImpl_ushort_BSTScatterTableHeapAllocator(const uint16_t& aKey, const TableValue& aValue)
{
    uint32_t hash = HashKey(aKey);
    bool functor;
    while (!BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(pTable, hash, aKey, aValue, functor))
        BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_BSTScatterTableHeapAllocator

// @f4 0x1407489d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_NiPointer_BSNavmeshObstacleData_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(unsigned int* a_hash, unsigned short a_key, unsigned int a_seed);

struct BSTScatterTableBase
{
    void* m_flags;    // 0x00
    void* m_next;    // 0x08
    void* pTerminator;    // 0x10
    void* unk18;    // 0x18
    void* pTable;  // 0x20

    bool BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_NoOpPreviousValueFunctor(void* a_entries, unsigned int a_hash, const unsigned short* a_key, void* a_value, bool* a_existed);
    void BSTScatterTableBase_Rehash_ushort_BSNavmeshObstacleData();

    static unsigned int HashKey(unsigned short a_key)
    {
        unsigned int crc;
        BSCRC32_GenerateCRC_2(&crc, a_key, 0);
        return crc;
    }

    void BSTScatterTableBase_SetAtImpl_ushort_NiPointer_BSNavmeshObstacleData_BSTScatterTableHeapAllocator(const unsigned short* a_key, void* a_value);
};

void BSTScatterTableBase::BSTScatterTableBase_SetAtImpl_ushort_NiPointer_BSNavmeshObstacleData_BSTScatterTableHeapAllocator(const unsigned short* aKey, void* aValue)
{
    const unsigned int hash = HashKey(*aKey);
    bool functor;
    while (!BSTScatterTableKernel_SetAt_ushort_NiPointer_BSNavmeshObstacleData_NoOpPreviousValueFunctor(pTable, hash, aKey, aValue, &functor)) {
        BSTScatterTableBase_Rehash_ushort_BSNavmeshObstacleData();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_NiPointer_BSNavmeshObstacleData_BSTScatterTableHeapAllocator

// @f4 0x140748a60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_ushort_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTArray_ushort_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSTArray_ushort(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSTArray_ushort_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTArray_ushort_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSTArray_ushort(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_ushort_BSTScatterTableHeapAllocator

// @f4 0x140748b20  bscore/BSTArray.inl:380
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// The engine's dynamic array of 16-bit items, built on the shared allocator and base types.
class WordArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void clear()
    {
        if (data)
            size = 0;
    }

    bool BSTArray_unsigned_short_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

// Sets the number of items, growing the block when needed; returns false when it cannot grow.
bool WordArray::BSTArray_unsigned_short_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0)
    {
        clear();
    }
    else if (aiNewSize == size)
    {
        bres = true;
    }
    else if (aiNewSize > capacity)
    {
        if (capacity == 0)
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(uint16_t));
        else
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(uint16_t));
    }
    if (bres)
        size = aiNewSize;
    return bres;
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_SetSize

// @f4 0x140748bb0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ConstructDefaultItems_BSNavmeshClosedDoorInfo(void*, uint32_t, uint32_t);
void __fastcall BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_DestructItems(void*, uint32_t, uint32_t);
}

struct BSPathingDoor {
    virtual ~BSPathingDoor() = 0;
    volatile long uiRefCount;
};
struct BSNavmeshClosedDoorInfo {
    BSPathingDoor* spDoor;
    uint8_t rest[0x8];
    __forceinline ~BSNavmeshClosedDoorInfo() {
        BSPathingDoor* p = spDoor;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

struct ArrAlloc {
    BSNavmeshClosedDoorInfo* data;
    uint32_t capacity;
    uint32_t pad;
};

struct BSTArray_BSNavmeshClosedDoorInfo : public ArrAlloc {
    uint32_t iSize;

    __forceinline void Clear() {
        if (data) {
            BSNavmeshClosedDoorInfo* p = data;
            uint32_t count = iSize;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~BSNavmeshClosedDoorInfo();
                    ++p;
                } while (--i);
            }
            iSize = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x140748bb0
    bool BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

bool BSTArray_BSNavmeshClosedDoorInfo::BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize) {
    bool bres = true;
    if (aiNewSize == 0) {
        Clear();
    } else if (aiNewSize == iSize) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSNavmeshClosedDoorInfo));
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, iSize, 0, 0, sizeof(BSNavmeshClosedDoorInfo));
        }
        if (bres) {
            BSTArray_ConstructDefaultItems_BSNavmeshClosedDoorInfo(this, iSize, aiNewSize - iSize);
        }
    } else if (aiNewSize < iSize) {
        BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_DestructItems(this, aiNewSize, iSize - aiNewSize);
    } else {
        BSTArray_ConstructDefaultItems_BSNavmeshClosedDoorInfo(this, iSize, aiNewSize - iSize);
    }
    if (bres) {
        iSize = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_SetSize

// @f4 0x140748cb0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_SetSize {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_BSNavmeshEdgeExtraInfo(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSNavmeshEdgeExtraInfoArray::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 12  /* sizeof(BSNavmeshEdgeExtraInfo) */);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 12  /* sizeof(BSNavmeshEdgeExtraInfo) */);
        }
        if (bres) {
            BSTArray_ConstructDefaultItems_BSNavmeshEdgeExtraInfo(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_ConstructDefaultItems_BSNavmeshEdgeExtraInfo(size, aiNewSize - size);
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_SetSize

// @f4 0x140748d50  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_SetSize {
struct BSNavmeshTriangle;  // BSNavmeshTriangle
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshTriangleArray::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 24  /* sizeof(BSNavmeshTriangle) */);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 24  /* sizeof(BSNavmeshTriangle) */);
        }
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_SetSize

// @f4 0x140748de0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ConstructDefaultItems_BSNavmeshTriangleDoorPortal(void*, uint32_t, uint32_t);
void __fastcall BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_DestructItems(void*, uint32_t, uint32_t);
}

struct BSPathingDoor {
    virtual ~BSPathingDoor() = 0;
    volatile long uiRefCount;
};
struct BSNavmeshTriangleDoorPortal {
    BSPathingDoor* spDoor;
    uint8_t rest[0x8];
    __forceinline ~BSNavmeshTriangleDoorPortal() {
        BSPathingDoor* p = spDoor;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

struct ArrAlloc {
    BSNavmeshTriangleDoorPortal* data;
    uint32_t capacity;
    uint32_t pad;
};

struct BSTArray_BSNavmeshTriangleDoorPortal : public ArrAlloc {
    uint32_t iSize;

    __forceinline void Clear() {
        if (data) {
            BSNavmeshTriangleDoorPortal* p = data;
            uint32_t count = iSize;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~BSNavmeshTriangleDoorPortal();
                    ++p;
                } while (--i);
            }
            iSize = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x140748de0
    bool BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

bool BSTArray_BSNavmeshTriangleDoorPortal::BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize) {
    bool bres = true;
    if (aiNewSize == 0) {
        Clear();
    } else if (aiNewSize == iSize) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSNavmeshTriangleDoorPortal));
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, iSize, 0, 0, sizeof(BSNavmeshTriangleDoorPortal));
        }
        if (bres) {
            BSTArray_ConstructDefaultItems_BSNavmeshTriangleDoorPortal(this, iSize, aiNewSize - iSize);
        }
    } else if (aiNewSize < iSize) {
        BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_DestructItems(this, aiNewSize, iSize - aiNewSize);
    } else {
        BSTArray_ConstructDefaultItems_BSNavmeshTriangleDoorPortal(this, iSize, aiNewSize - iSize);
    }
    if (bres) {
        iSize = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetSize

// @f4 0x140748ee0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_SetSize {
struct BSNavmeshVertex;  // BSNavmeshVertex
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshVertexArray::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 12  /* sizeof(BSNavmeshVertex) */);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 12  /* sizeof(BSNavmeshVertex) */);
        }
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_SetSize

// @f4 0x140748f70  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_SetSize {
struct BSNavmeshWaypoint;  // BSNavmeshWaypoint
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshWaypointArray::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 20  /* sizeof(BSNavmeshWaypoint) */);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 20  /* sizeof(BSNavmeshWaypoint) */);
        }
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_SetSize

// @f4 0x140749000  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// BSTArray of 12-byte elements.
struct Element12Array : BSTArrayHeapAllocator, BSTArrayBase
{
    bool BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

// Sets the element count, growing the block first when needed; returns false when the allocation fails.
bool Element12Array::BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (aiNewSize == size)
    {
        bres = true;  // already the right size
    }
    else if (aiNewSize > capacity)
    {
        if (capacity == 0)
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 12);
        else
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 12);
    }
    if (bres)
        size = aiNewSize;
    return bres;
}
}   // namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_SetSize

// @f4 0x140749090  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSNavmeshObstacleUndoData {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);




// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x140749090
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (bres) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}

template bool BSTArray<NiPointer<BSNavmeshObstacleUndoData> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_SetSize_BSNavmeshObstacleUndoData

// @f4 0x1407491c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        bres = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (bres) {
        array->base.size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_SetSize

// @f4 0x140749500  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->pCurrAddPos;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->pCurrHeadPos : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->pCurrHeadPos == container->pCurrAddPos ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x142a64680  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh

// @f4 0x142a646b0  bsmain/bspointerhandlemanager.h:614
// At-exit destructor of a global.
void BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock();
// atexit
int BSReadWriteLock_ctor(void (*function)());

// Static initializer: schedule the destructor of a global that needs no dynamic construction.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NavMesh()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a646c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh

// @f4 0x142a646d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh

// @f4 0x142a646e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh

// @f4 0x142a646f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh

// @f4 0x142a64700  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh

// @f4 0x142a64710  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_NavMesh[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NavMesh()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NavMesh, 0);
}

// @f4 0x142a64780  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMesh {
extern float fHk2BSScaleSC_NavMesh;
extern float fBS2HkScaleSC_NavMesh;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_NavMesh()
{
    fBS2HkScaleSC_NavMesh = 1.0f / fHk2BSScaleSC_NavMesh;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMesh

// @f4 0x142a647a0  shared/pathfinding/navmesh/NavMesh.cpp:44
extern unsigned char sNavMeshFactory[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sNavMeshFactory();

void init_sNavMeshFactory()
{
    IFormFactory_RegisterFormFactory(0x4c, sNavMeshFactory);
    atexit_atonexit(atexit_sNavMeshFactory);
}

// @f4 0x142a647d0  shared/pathfinding/navmesh/NavMesh.cpp:90
namespace ns_init_uNavmeshTriangleCountInteriorWarnThreshold {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uNavmeshTriangleCountInteriorWarnThreshold;   // INISetting "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uNavmeshTriangleCountInteriorWarnThreshold();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration": registers it with the INISettingCollection.
// src: STRING "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration" (the key of the setting at uNavmeshTriangleCountInteriorWarnThreshold)
void InitINISetting_uNavmeshTriangleCountInteriorWarnThreshold_NavMeshGeneration()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uNavmeshTriangleCountInteriorWarnThreshold);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uNavmeshTriangleCountInteriorWarnThreshold);
}
}   // namespace ns_init_uNavmeshTriangleCountInteriorWarnThreshold

// @f4 0x142a64830  shared/pathfinding/navmesh/NavMesh.cpp:89
namespace ns_init_uNavmeshTriangleCountWarnThreshold {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uNavmeshTriangleCountWarnThreshold;   // INISetting "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uNavmeshTriangleCountWarnThreshold();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration": registers it with the INISettingCollection.
// src: STRING "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration" (the key of the setting at uNavmeshTriangleCountWarnThreshold)
void InitINISetting_uNavmeshTriangleCountWarnThreshold_NavMeshGeneration()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uNavmeshTriangleCountWarnThreshold);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uNavmeshTriangleCountWarnThreshold);
}
}   // namespace ns_init_uNavmeshTriangleCountWarnThreshold

// @f4 0x142a64890  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_NavMesh {
extern float fBS2HkScaleSC_NavMesh;
extern float vBS2HkScaleSC_NavMesh;
extern float vBS2HkScaleSC_m128_f32_1_NavMesh;
extern float vBS2HkScaleSC_m128_f32_2_NavMesh;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_NavMesh()
{
    vBS2HkScaleSC_NavMesh = fBS2HkScaleSC_NavMesh;
    vBS2HkScaleSC_m128_f32_1_NavMesh = fBS2HkScaleSC_NavMesh;
    vBS2HkScaleSC_m128_f32_2_NavMesh = fBS2HkScaleSC_NavMesh;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_NavMesh

// @f4 0x142a648c0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_NavMesh {
extern float fHk2BSScaleSC_NavMesh;
extern float vHk2BSScaleSC_NavMesh;
extern float vHk2BSScaleSC_m128_f32_1_NavMesh;
extern float vHk2BSScaleSC_m128_f32_2_NavMesh;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_NavMesh()
{
    vHk2BSScaleSC_NavMesh = fHk2BSScaleSC_NavMesh;
    vHk2BSScaleSC_m128_f32_1_NavMesh = fHk2BSScaleSC_NavMesh;
    vHk2BSScaleSC_m128_f32_2_NavMesh = fHk2BSScaleSC_NavMesh;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_NavMesh

// @f4 0x142bbd7d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh {
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh

// @f4 0x142bbd830
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh

// @f4 0x142bbd840
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh

// @f4 0x142bbd850
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh()
{
}

// @f4 0x142bbd860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh

// @f4 0x142bbd870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh

// @f4 0x142bbd8f0
namespace ns_atexit_uNavmeshTriangleCountInteriorWarnThreshold {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration".
extern SettingT<INISettingCollection> uNavmeshTriangleCountInteriorWarnThreshold;

// Exit-time destructor of the INI setting "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration".  src: STRING "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration" (the setting's key)
void DestroyINISetting_uNavmeshTriangleCountInteriorWarnThreshold_NavMeshGeneration()
{
    uNavmeshTriangleCountInteriorWarnThreshold.~SettingT();
}
}   // namespace ns_atexit_uNavmeshTriangleCountInteriorWarnThreshold

// @f4 0x142bbd930
namespace ns_atexit_uNavmeshTriangleCountWarnThreshold {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration".
extern SettingT<INISettingCollection> uNavmeshTriangleCountWarnThreshold;

// Exit-time destructor of the INI setting "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration".  src: STRING "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration" (the setting's key)
void DestroyINISetting_uNavmeshTriangleCountWarnThreshold_NavMeshGeneration()
{
    uNavmeshTriangleCountWarnThreshold.~SettingT();
}
}   // namespace ns_atexit_uNavmeshTriangleCountWarnThreshold
