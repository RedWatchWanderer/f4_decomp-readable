// Functions of shared/distantterrain/BGSTerrainNode in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESForm.h"

// @f4 0x1407c65a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSTerrainNode_UpdateBlockVisibility {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESObjectCELL : public TESForm {
public:
  char cellComponents[0x24];
  unsigned char cCellState;
  bool QReadyToHideLOD();
};
class BSGeometrySegmentData {
public:
  char segmentStorage[0x2c];
  unsigned uiNumSegments;
  char drawData[13];
  bool bIgnoreSegments;
  bool GetSegmentEnabled(unsigned, unsigned) const;
  bool GetSegmentEmpty(unsigned, unsigned) const;
  void EnableSegment(unsigned, unsigned, bool);
  void DisableSegment(unsigned, unsigned, bool);
  void EnableAllSegments();
  void UpdateDrawData();
};
class BSSubIndexTriShape {
public:
  struct Methods {
    void *geometryMethods[59];
    BSGeometrySegmentData *(*GetSegmentData)(BSSubIndexTriShape *);
  } *methods;
};
struct MeshNode {
  char objectState[0x134];
  unsigned short meshCount;
};
class BGSDistantObjectBlock {
public:
  void *pNode;
  MeshNode *spNode;
  BSSubIndexTriShape *GetMesh(const unsigned &) const;
  void UpdateInstanceVisibility(bool);
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
struct BlockEntry {
  char resource[12];
  volatile unsigned flags;
  char fileInfo[16];
  BGSDistantObjectBlock *object;
  bool Loaded() const {
    unsigned state = flags & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
};
struct TES {
  char grid[0x58];
  TESObjectCELL *pInteriorCell;
};
extern TES *tes_2;
extern bool BGSTerrainManager_bLoadScreen;
class BGSTerrainNode {
public:
  void *pManager;
  void *ChunkHandle;
  BlockEntry *BlockHandle;
  void *TreeHandle;
  void *MapChunkHandle;
  void *MapBlockHandle;
  BGSTerrainNode *pChildren;
  BGSTerrainNode *pParent;
  unsigned uiNodeState;
  bool HasState(unsigned n) const { return (uiNodeState >> n) & 1; }
  void UpdateBlockVisibility();

private:
  void BuildCellCache(BSScrapArray<TESObjectCELL *> &) const;
};
// src: PC_PDB_2019 0x1407c65a0
void BGSTerrainNode::UpdateBlockVisibility() {
  if (!BlockHandle || !BlockHandle->Loaded())
    return;
  BGSDistantObjectBlock *block = BlockHandle->object;
  if (!block)
    return;
  const bool &active = HasState(14);
  const bool &hideLOD = active && !tes_2->pInteriorCell;
  unsigned i;
  unsigned meshCount = block->spNode->meshCount;
  if (!hideLOD) {
    for (unsigned i = 0; i < meshCount; ++i) {
      BSSubIndexTriShape *mesh = block->GetMesh(i);
      mesh->methods->GetSegmentData(mesh)->EnableAllSegments();
    }
  } else {
    bool force = BGSTerrainManager_bLoadScreen;
    BSScrapArray<TESObjectCELL *> cellCache;
    BuildCellCache(cellCache);
    for (i = 0; i < meshCount; ++i) {
      BSSubIndexTriShape *mesh = block->GetMesh(i);
      BSGeometrySegmentData *segments = mesh->methods->GetSegmentData(mesh);
      unsigned count = segments->bIgnoreSegments ? 1 : segments->uiNumSegments;
      for (unsigned j = 0; j < count; ++j) {
        TESObjectCELL *cell = cellCache[j];
        bool enabled = segments->GetSegmentEnabled(j, 255);
        if (cell && !segments->GetSegmentEmpty(j, 255) &&
            (force || cell->QReadyToHideLOD()) && cell->cCellState == 8) {
          if (enabled)
            segments->DisableSegment(j, 255, false);
        } else if (!enabled) {
          segments->EnableSegment(j, 255, false);
        }
      }
      segments->UpdateDrawData();
    }
  }
  block->UpdateInstanceVisibility(!hideLOD);
}
}   // namespace ns_BGSTerrainNode_UpdateBlockVisibility
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
