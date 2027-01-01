#include "NiPoint2.h"
#include "BSSimpleList.h"
#include "types/MemoryManager.h"
void *operator new[](unsigned __int64 aSize);
class TESRegionPoint {
public:
  float x;
  float y;
};
class TESFile {
public:
  char pad0[0x2b8];
  unsigned int m_actualChunkSize;
  int GetTESChunk();
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
};
extern int TESFile_GetTESChunk(TESFile *self);
extern bool TESFile_GetChunkData_uint(TESFile *self, void *apData, unsigned int auiMaxSize);
extern TESRegionPoint *TESRegionPoint_ctor_NiPoint2(void *self, const NiPoint2 *aPoint);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline int TESFile::GetTESChunk() { return TESFile_GetTESChunk(this); }
inline bool TESFile::GetChunkData(void *apData, unsigned int auiMaxSize) { return TESFile_GetChunkData_uint(this, apData, auiMaxSize); }

typedef BSSimpleList<TESRegionPoint *> PointNode;

class TESRegionPointList : public BSSimpleList<TESRegionPoint *> {
public:
  void *pLastScaleResult;
  bool bOwnsPointMemory;
  NiPoint2 Minimums;
  NiPoint2 Maximums;
  unsigned int iDistanceInsideAtMax;
  unsigned int iCount;
  bool LoadPoints(TESFile *apFile);
};

// src: PC_PDB_2019 0x1402970b0
bool TESRegionPointList::LoadPoints(TESFile *apFile) {
  if (!apFile || apFile->GetTESChunk() != 'DLPR')
    return false;
  unsigned int uiSize = apFile->m_actualChunkSize;
  unsigned int uiPoints = uiSize >> 3;
  if ((uiSize & 7) || !uiSize || !uiPoints)
    return false;
  NiPoint2 *pPoints = new NiPoint2[uiPoints];
  apFile->GetChunkData(pPoints, uiSize);
  iCount = 0;
  for (unsigned int i = 0; i < uiPoints; ++i) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 8, 0, false);
    TESRegionPoint *pPt;
    if (mem)
      pPt = TESRegionPoint_ctor_NiPoint2(mem, &pPoints[i]);
    else
      pPt = 0;
    if (!(pPt->x >= Minimums.x)) Minimums.x = pPt->x;
    if (!(pPt->y >= Minimums.y)) Minimums.y = pPt->y;
    if (pPt->x > Maximums.x) Maximums.x = pPt->x;
    if (pPt->y > Maximums.y) Maximums.y = pPt->y;
    if (m_item) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      PointNode *node = (PointNode *)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
      PointNode *n;
      if (node) {
        TESRegionPoint *item = m_item;
        node->m_pkNext = 0;
        node->m_item = item;
        n = node;
      } else
        n = 0;
      n->m_pkNext = m_pkNext;
      m_pkNext = n;
    }
    ++iCount;
    m_item = pPt;
  }
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pPoints, false);
  return true;
}
