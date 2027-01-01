// Functions of shared/regions/TESRegionPointList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSSimpleList.h"
#include <math.h>
#include <float.h>
#include <new>
#include <intrin.h>
#include "types/TESRegionPoint.h"
#include "types/TESRegionPointList.h"
#include "types/MemoryManager.h"

// @f4 0x1402972e0  shared/regions/TESRegionPointList.cpp:203
namespace ns_TESRegionPointList_Add {
class TESRegionPoint {
public:
  float x;
  float y;
  float GetDistanceSquared(const TESRegionPoint *apOther) const;
  static bool LineSegmentsIntersect(const TESRegionPoint *apP1, const TESRegionPoint *apP2, const TESRegionPoint *apR1, const TESRegionPoint *apR2);
};
extern float TESRegionPoint_GetDistanceSquared(const TESRegionPoint *self, const TESRegionPoint *apOther);
extern bool TESRegionPoint_LineSegmentsIntersect(const TESRegionPoint *apP1, const TESRegionPoint *apP2, const TESRegionPoint *apR1, const TESRegionPoint *apR2);
extern void BSSimpleList_TESRegionPoint_RemoveAll(void *self, void *apDeallocateFn, void *apArg);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

typedef BSSimpleList<TESRegionPoint *> PointNode;

class TESRegionPointList : public BSSimpleList<TESRegionPoint *> {
public:
  void *pLastScaleResult;
  bool bOwnsPointMemory;
  struct Point2 { float x, y; };
  Point2 Minimums;
  Point2 Maximums;
  unsigned int iDistanceInsideAtMax;
  unsigned int iCount;
  bool Add(TESRegionPoint *apPoint, float afMaxDelta);
};

float TESRegionPoint::GetDistanceSquared(const TESRegionPoint *apOther) const { return TESRegionPoint_GetDistanceSquared(this, apOther); }
bool TESRegionPoint::LineSegmentsIntersect(const TESRegionPoint *a, const TESRegionPoint *b, const TESRegionPoint *c, const TESRegionPoint *d) { return TESRegionPoint_LineSegmentsIntersect(a, b, c, d); }

// src: PC_PDB_2019 0x1402972e0
bool TESRegionPointList::Add(TESRegionPoint *apPoint, float afMaxDelta) {
  if (!apPoint)
    return false;
  if (m_item && m_item->GetDistanceSquared(apPoint) < afMaxDelta * afMaxDelta)
    return false;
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
  m_item = apPoint;
  if (iCount >= 4) {
    PointNode *prev = this;
    for (PointNode *cur = m_pkNext; cur; prev = cur, cur = cur->m_pkNext) {
      PointNode *a = cur->m_pkNext;
      if (!a)
        break;
      PointNode *b = a->m_pkNext;
      bool done = false;
      for (;;) {
        if (!b)
          done = true;
        if (prev && a && b && TESRegionPoint::LineSegmentsIntersect(prev->m_item, cur->m_item, a->m_item, b->m_item)) {
          PointNode *head = m_pkNext;
          if (head) {
            m_pkNext = head->m_pkNext;
            m_item = head->m_item;
            head->m_pkNext = 0;
            BSSimpleList_TESRegionPoint_RemoveAll(head, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
              MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, head, false);
          } else
            m_item = 0;
          return false;
        }
        a = b;
        if (b)
          b = b->m_pkNext;
        if (done)
          break;
      }
    }
  }
  ++iCount;
  if (apPoint->x < Minimums.x) Minimums.x = apPoint->x;
  if (apPoint->y < Minimums.y) Minimums.y = apPoint->y;
  if (apPoint->x > Maximums.x) Maximums.x = apPoint->x;
  if (apPoint->y > Maximums.y) Maximums.y = apPoint->y;
  return true;
}
}   // namespace ns_TESRegionPointList_Add

// @f4 0x140297510  shared/regions/TESRegionPointList.cpp:241
namespace ns_TESRegionPointList_AddBetweenPoints {


class TESRegionPointList : public BSSimpleList<TESRegionPoint*> {
public:
    struct ScaleResult;

    ScaleResult* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;

    TESRegionPoint* Find(TESRegionPoint* apPoint, float afDelta) const;
    bool AddBetweenPoints(TESRegionPoint* apPoint, float afDelta);
};

// src: symbol map
void* AllocateDefaultAlignedBytes(size_t size);

typedef BSSimpleList<TESRegionPoint*> PointNode;

static inline PointNode* NewPointNode()
{
    void* pMemory = AllocateDefaultAlignedBytes(sizeof(PointNode));
    PointNode* pNode;
    if (pMemory) {
        pNode = (PointNode*)pMemory;
        pNode->m_item = 0;
        pNode->m_pkNext = 0;
    } else {
        pNode = 0;
    }
    return pNode;
}

// src: PC_PDB_2019 0x140297510
bool TESRegionPointList::AddBetweenPoints(TESRegionPoint* apPoint, float afDelta)
{
    PointNode* pcurrent = this;
    if (!apPoint || afDelta < 0.0f)
        return false;
    if (Find(apPoint, afDelta))
        return false;

    for (; pcurrent && pcurrent->m_item; pcurrent = pcurrent->m_pkNext) {
        PointNode* pNext = pcurrent->m_pkNext;
        if (pNext && pNext->m_item) {
            if (TESRegionPoint::PointLiesOnLine(pcurrent->m_item, pcurrent->m_pkNext->m_item, apPoint, afDelta)) {
                PointNode* pNew = NewPointNode();
                pNew->m_item = apPoint;
                pNew->m_pkNext = pcurrent->m_pkNext;
                pcurrent->m_pkNext = pNew;
                ++iCount;
                if (apPoint->Point.x < Minimums.x)
                    Minimums.x = apPoint->Point.x;
                if (apPoint->Point.y < Minimums.y)
                    Minimums.y = apPoint->Point.y;
                if (apPoint->Point.x > Maximums.x)
                    Maximums.x = apPoint->Point.x;
                if (apPoint->Point.y > Maximums.y)
                    Maximums.y = apPoint->Point.y;
                return true;
            }
        } else if (TESRegionPoint::PointLiesOnLine(pcurrent->m_item, m_item, apPoint, afDelta)) {
            PointNode* pNew = NewPointNode();
            pNew->m_item = apPoint;
            pNew->m_pkNext = 0;
            pcurrent->m_pkNext = pNew;
            ++iCount;
            if (apPoint->Point.x < Minimums.x)
                Minimums.x = apPoint->Point.x;
            if (apPoint->Point.y < Minimums.y)
                Minimums.y = apPoint->Point.y;
            if (apPoint->Point.x > Maximums.x)
                Maximums.x = apPoint->Point.x;
            if (apPoint->Point.y > Maximums.y)
                Maximums.y = apPoint->Point.y;
            return true;
        }
    }
    return false;
}
}   // namespace ns_TESRegionPointList_AddBetweenPoints

// @f4 0x1402978f0  shared/regions/TESRegionPointList.cpp:365
namespace ns_TESRegionPointList_Move {
// src: PC_PDB_2019 0x1402978f0
// Shared/Regions/TESRegionPointList.cpp



class TESRegionPointList : public BSSimpleList<TESRegionPoint*>
{
public:
    struct ScaleResult;

    TESRegionPoint* Find(TESRegionPoint* apPoint, float afMaxDelta) const;
    bool Move(TESRegionPoint* apOldPointToFind, TESRegionPoint* apNewPoint,
              float afMaxDeltaFind, float afMaxDeltaSet);

    ScaleResult* pLastScaleResult;     // 0x10
    bool bOwnsPointMemory;             // 0x18
    NiPoint2 Minimums;                 // 0x1C
    NiPoint2 Maximums;                 // 0x24
    unsigned int iDistanceInsideAtMax; // 0x2C
    unsigned int iCount;               // 0x30
};

bool TESRegionPointList::Move(TESRegionPoint* apOldPointToFind, TESRegionPoint* apNewPoint,
                              float afMaxDeltaFind, float afMaxDeltaSet)
{
    if (!apOldPointToFind || !apNewPoint)
        return false;

    if (Find(apNewPoint, afMaxDeltaSet))
        return false;


    TESRegionPoint* pmove = Find(apOldPointToFind, afMaxDeltaFind);
    if (pmove)
    {
        pmove->Point.x = apNewPoint->Point.x;
        pmove->Point.y = apNewPoint->Point.y;

        if (pmove->Point.x < Minimums.x)
            Minimums.x = pmove->Point.x;
        if (pmove->Point.y < Minimums.y)
            Minimums.y = pmove->Point.y;
        if (pmove->Point.x > Maximums.x)
            Maximums.x = pmove->Point.x;
        if (pmove->Point.y > Maximums.y)
            Maximums.y = pmove->Point.y;

        return true;
    }

    return false;
}
}   // namespace ns_TESRegionPointList_Move

// @f4 0x140297a40  shared/regions/TESRegionPointList.cpp:426
namespace ns_TESRegionPointList_Find {
struct TESRegionPoint {
    float Point_x;
    float Point_y;
};

struct TESRegionPointList {
    TESRegionPoint* m_item;
    TESRegionPointList* m_pkNext;
    uint64_t pLastScaleResult;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t iCount;
    TESRegionPoint* Find(TESRegionPoint* point, float tolerance);
};

TESRegionPoint* TESRegionPointList::Find(TESRegionPoint* apFind, float afMaxDelta)
{
    if (!apFind || iCount == 0)
        return 0;
    for (TESRegionPointList* node = this; node; node = node->m_pkNext) {
        if (node->m_item == apFind)
            return apFind;
    }
    if (!(afMaxDelta > 0.0f)) {
        for (TESRegionPointList* node = this; node; node = node->m_pkNext) {
            TESRegionPoint* p = node->m_item;
            if (p && apFind->Point_x == p->Point_x && apFind->Point_y == p->Point_y)
                return p;
        }
        return 0;
    }
    for (TESRegionPointList* node = this; node; node = node->m_pkNext) {
        TESRegionPoint* p = node->m_item;
        if (!(fabsf(apFind->Point_x - p->Point_x) > afMaxDelta) && !(fabsf(apFind->Point_y - p->Point_y) > afMaxDelta))
            return p;
    }
    return 0;
}
}   // namespace ns_TESRegionPointList_Find

// @f4 0x140297c10  shared/regions/TESRegionPointList.cpp:566
namespace ns_TESRegionPointList_IntersectsRect {
class TESRegionPoint {
public:
  NiPoint2 Point;
  TESRegionPoint();
  void Set(float x, float y) {
    Point.x = x;
    Point.y = y;
  }
  static bool LineSegmentsIntersect(const TESRegionPoint *,
                                    const TESRegionPoint *,
                                    const TESRegionPoint *,
                                    const TESRegionPoint *);
};
typedef BSSimpleList<TESRegionPoint *> PointNode;
class TESRegionPointList : public PointNode {
public:
  struct ScaleResult;
  ScaleResult *pLastScaleResult;
  bool bOwnsPointMemory;
  NiPoint2 Minimums, Maximums;
  unsigned iDistanceInsideAtMax, iCount;
  bool Validate(bool) const;
  bool IsInsideRegion(const TESRegionPoint *) const;
  bool IntersectsRect(const NiPoint2 &aRectMin, const NiPoint2 &aRectMax) const;
  bool SegmentIntersects(const TESRegionPoint *a,
                         const TESRegionPoint *b) const {
    if (iCount >= 3) {
      const PointNode *node = this;
      do {
        const PointNode *next = node->m_pkNext;
        if (!next)
          next = this;
        if (TESRegionPoint::LineSegmentsIntersect(a, b, node->m_item,
                                                  next->m_item))
          return true;
        node = next;
      } while (node != this);
    }
    return false;
  }
  float GetMinX() const {
    const PointNode *node = this;
    float result = FLT_MAX;
    float cached = Minimums.x;
    if (cached < result)
      return cached;
    for (; node && node->m_item; node = node->m_pkNext) {
      float coord = node->m_item->Point.x;
      if (coord < result)
        result = coord;
    }
    return result;
  }
  float GetMinY() const {
    const PointNode *node = this;
    float result = FLT_MAX;
    float cached = Minimums.y;
    if (cached < result)
      return cached;
    for (; node && node->m_item; node = node->m_pkNext) {
      float coord = node->m_item->Point.y;
      if (coord < result)
        result = coord;
    }
    return result;
  }
  float GetMaxX() const {
    const PointNode *node = this;
    float result = -FLT_MAX;
    float cached = Maximums.x;
    if (cached > result)
      return cached;
    for (; node && node->m_item; node = node->m_pkNext) {
      float coord = node->m_item->Point.x;
      if (coord > result)
        result = coord;
    }
    return result;
  }
  float GetMaxY() const {
    const PointNode *node = this;
    float result = -FLT_MAX;
    float cached = Maximums.y;
    if (cached > result)
      return cached;
    for (; node && node->m_item; node = node->m_pkNext) {
      float coord = node->m_item->Point.y;
      if (coord > result)
        result = coord;
    }
    return result;
  }
};

// src: PC_PDB_2019 0x140297c10
bool TESRegionPointList::IntersectsRect(const NiPoint2 &aRectMin,
                                        const NiPoint2 &aRectMax) const {
  bool bintersect = false;
  if (Validate(true)) {
    TESRegionPoint test1, test2;
    int ixRegionMin = int(GetMinX()), ixRegionMax = int(GetMaxX());
    int iyRegionMin = int(GetMinY()), yMax = int(GetMaxY());
    float fxRectMin = aRectMin.x, fyRectMin = aRectMin.y;
    float fxRectMax = aRectMax.x, fyRectMax = aRectMax.y;
    if (ixRegionMin >= fxRectMin && ixRegionMax < fxRectMax && iyRegionMin >= fyRectMin && yMax < fyRectMax) {
      bintersect = true;
    } else {
      test1.Set((fxRectMin + fxRectMax) * 0.5f, (fyRectMin + fyRectMax) * 0.5f);
      if (IsInsideRegion(&test1)) {
        bintersect = true;
      } else {

        test1.Set(fxRectMin, fyRectMin);
        test2.Set(fxRectMax - 0.001f, fyRectMin);
        if (SegmentIntersects(&test1, &test2)) {
          bintersect = true;
        } else {

          test1.Set(fxRectMin, fyRectMin);
          test2.Set(fxRectMin, fyRectMax - 0.001f);
          if (SegmentIntersects(&test1, &test2)) {
            bintersect = true;
          } else {
            test1.Set(fxRectMax - 0.001f, fyRectMin);
            test2.Set(fxRectMax - 0.001f, fyRectMax - 0.001f);
            if (SegmentIntersects(&test1, &test2)) {
              bintersect = true;
            } else {
              test1.Set(fxRectMin, fyRectMax - 0.001f);
              test2.Set(fxRectMax - 0.001f, fyRectMax - 0.001f);
              if (SegmentIntersects(&test1, &test2))
                bintersect = true;
            }
          }
        }
      }
    }
  }
  return bintersect;
}
}   // namespace ns_TESRegionPointList_IntersectsRect

// @f4 0x1402982e0  shared/regions/TESRegionPointList.cpp:782



__forceinline float TESRegionPointList::GetMinX() const
{
    float fMinX = FLT_MAX;
    const BSSimpleList<TESRegionPoint*>* pNode = this;
    if (Minimums.x < fMinX)
        return Minimums.x;

    while (pNode)
    {
        const TESRegionPoint* pPoint = pNode->m_item;
        if (!pPoint)
            break;
        if (pPoint->Point.x < fMinX)
            fMinX = pPoint->Point.x;
        pNode = pNode->m_pkNext;
    }
    return fMinX;
}

__forceinline float TESRegionPointList::GetMaxX() const
{
    float fMaxX = -FLT_MAX;
    const BSSimpleList<TESRegionPoint*>* pNode = this;
    if (Maximums.x > fMaxX)
        return Maximums.x;

    while (pNode)
    {
        const TESRegionPoint* pPoint = pNode->m_item;
        if (!pPoint)
            break;
        if (pPoint->Point.x > fMaxX)
            fMaxX = pPoint->Point.x;
        pNode = pNode->m_pkNext;
    }
    return fMaxX;
}

__forceinline float TESRegionPointList::GetMinY() const
{
    float fMinY = FLT_MAX;
    const BSSimpleList<TESRegionPoint*>* pNode = this;
    if (Minimums.y < fMinY)
        return Minimums.y;

    while (pNode)
    {
        const TESRegionPoint* pPoint = pNode->m_item;
        if (!pPoint)
            break;
        if (pPoint->Point.y < fMinY)
            fMinY = pPoint->Point.y;
        pNode = pNode->m_pkNext;
    }
    return fMinY;
}

__forceinline float TESRegionPointList::GetMaxY() const
{
    float fMaxY = -FLT_MAX;
    const BSSimpleList<TESRegionPoint*>* pNode = this;
    if (Maximums.y > fMaxY)
        return Maximums.y;

    while (pNode)
    {
        const TESRegionPoint* pPoint = pNode->m_item;
        if (!pPoint)
            break;
        if (pPoint->Point.y > fMaxY)
            fMaxY = pPoint->Point.y;
        pNode = pNode->m_pkNext;
    }
    return fMaxY;
}

// src: PC_PDB_2019 0x1402982e0
bool TESRegionPointList::IsInsideRegion(const TESRegionPoint* apTest) const
{
    int icrossings = 0;

    if (!apTest || iCount < 3)
        return false;

    const float fxtest = apTest->Point.x;
    const float fytest = apTest->Point.y;

    if (fxtest < GetMinX() || fxtest > GetMaxX() ||
        fytest < GetMinY() || fytest > GetMaxY())
        return false;

    const BSSimpleList<TESRegionPoint*>* pcurrent = this;
    const BSSimpleList<TESRegionPoint*>* pnext;
    do
    {
        pnext = pcurrent->m_pkNext;
        if (!pnext)
            pnext = this;
        const TESRegionPoint* pcurrentItem = pcurrent->m_item;
        const TESRegionPoint* pnextItem = pnext->m_item;

        const float fxcurrent = pcurrentItem->Point.x;
        const float fxnext = pnextItem->Point.x;

        if ((fxcurrent > fxtest && fxnext > fxtest) ||
            ((fxcurrent > fxtest || fxnext > fxtest) &&
             TESRegionPoint::XIntercept(pcurrentItem, pnextItem, fytest) > fxtest))
        {
            const float fycurrent = pcurrentItem->Point.y;
            const float fynext = pnextItem->Point.y;

            if ((fycurrent > fytest && fytest >= fynext) ||
                (fycurrent <= fytest && fytest < fynext))
                ++icrossings;
        }

        pcurrent = pnext;
    } while (pcurrent != this);

    return icrossings % 2 ? true : false;
}

// @f4 0x1402984f0  shared/regions/TESRegionPointList.cpp:846
namespace ns_TESRegionPointList_GetScaleBasedOnLocation {
class TESRegionPoint {
public:
  NiPoint2 Point;
  TESRegionPoint() throw();
  bool operator==(const TESRegionPoint &) const;
  float GetDistanceSquared(const TESRegionPoint *) const;
  float GetDistance(const TESRegionPoint *) const;
  TESRegionPoint *Copy(TESRegionPoint *) const;
};
class TESRegionPointList : public BSSimpleList<TESRegionPoint *> {
public:
  struct ScaleResult : TESRegionPoint {
    float distance, scale;
  };
  ScaleResult *pLastScaleResult;
  bool IsInsideRegion(const TESRegionPoint *) const;
  float GetScaleBasedOnLocation(const TESRegionPoint *, float);
};
extern void operator_delete_BGSAIWorldLocation(void *);
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
inline bool closeDistance(float a, float b) {
  if (a > b)
    return a - b < 0.001f;
  return b - a < 0.001f;
}
// src: PC_PDB_2019 0x1402984f0
float TESRegionPointList::GetScaleBasedOnLocation(const TESRegionPoint *apTest,
                                                  float afDistInsideAtMax) {
  bool wrapped = false;
  if (pLastScaleResult && apTest) {
    float prev = pLastScaleResult->distance;
    if (closeDistance(afDistInsideAtMax, prev) && *apTest == *pLastScaleResult)
      return pLastScaleResult->scale;
  }
  bool bisInsideRegion = IsInsideRegion(apTest);
  if (!apTest || !bisInsideRegion)
    return 0.0f;
  float scale = 1.0f;
  if (afDistInsideAtMax < 1.0f)
    return scale;
  float nearest = FLT_MAX;
  BSSimpleList<TESRegionPoint *> *pcurrent = this;
  do {
    BSSimpleList<TESRegionPoint *> *pnext = pcurrent->m_pkNext;
    if (!pnext) {
      pnext = this;
      wrapped = true;
    }
    float first = apTest->GetDistanceSquared(pcurrent->m_item);
    float second = apTest->GetDistanceSquared(pnext->m_item);
    float length = pcurrent->m_item->GetDistance(pnext->m_item);
    float square = pcurrent->m_item->GetDistanceSquared(pnext->m_item);
    float along = (square - second + first) / (2.0f * length);
    float distance;
    if (along >= length)
      distance = second;
    else if (along <= 0)
      distance = first;
    else
      distance = first - along * along;
    if (distance < nearest)
      nearest = distance;
    pcurrent = pnext;
  } while (!wrapped);
  float distance = sqrtf(nearest);
  if (distance < afDistInsideAtMax)
    scale = distance / afDistInsideAtMax;
  if (pLastScaleResult)
    operator_delete_BGSAIWorldLocation(pLastScaleResult);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  ScaleResult *result = static_cast<ScaleResult *>(
      MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ScaleResult), 0, false));
  result = new (result) ScaleResult;
  pLastScaleResult = result;
  apTest->Copy(result);
  pLastScaleResult->distance = afDistInsideAtMax;
  pLastScaleResult->scale = scale;
  return scale;
}
}   // namespace ns_TESRegionPointList_GetScaleBasedOnLocation

// @f4 0x140298780  shared/regions/TESRegionPointList.cpp:916
namespace ns_TESRegionPointList_GetNearestPoint {
struct Point;

// Singly linked list node (BSSimpleList<Point*>): the item, then the next node.
struct TESRegionPointList
{
    Point* m_item;
    TESRegionPointList* m_pkNext;  // 0x08
};


float TESRegionPoint_GetDistanceSquared(Point* from, Point* to);

// Returns the listed point closest to target (other than target itself), or null.
Point* TESRegionPointList_GetNearestPoint(const TESRegionPointList* node, Point* apTest)
{
    Point* pclosest = 0;
    float fcurrentMin = FLT_MAX;
    if (!apTest)
        return 0;
    for (; node && node->m_item; node = node->m_pkNext)
    {
        if (node->m_item != apTest)
        {
            float fdistance = TESRegionPoint_GetDistanceSquared(node->m_item, apTest);
            if (fdistance < fcurrentMin)
            {
                pclosest = node->m_item;
                fcurrentMin = fdistance;
            }
        }
    }
    return pclosest;
}
}   // namespace ns_TESRegionPointList_GetNearestPoint

// @f4 0x140298890  shared/regions/TESRegionPointList.cpp:981
namespace ns_TESRegionPointList_CalcDistanceToPoint {

float TESRegionPoint_GetDistanceSquared(void* first, void* second);
float TESRegionPoint_GetDistance(void* first, void* second);

    struct TESRegionPointList { void* m_item; TESRegionPointList* m_pkNext;
    float CalcDistanceToPoint(void* observer);
};

float TESRegionPointList::CalcDistanceToPoint(void* apTest)
{
    float fminDistPI = FLT_MAX;
    float two = 2.0f;
    bool bQuit = false;
    TESRegionPointList* pcurrent = this;
    do
    {
        TESRegionPointList* pnext = pcurrent->m_pkNext;
        if (pnext == 0) { pnext = this; bQuit = true; }
        float fdistsqPV1 = TESRegionPoint_GetDistanceSquared(apTest, pcurrent->m_item);
        float fdistsqPV2 = TESRegionPoint_GetDistanceSquared(apTest, pnext->m_item);
        float fdistV1V2 = TESRegionPoint_GetDistance(pcurrent->m_item, pnext->m_item);
        float fdistsqV1V2 = TESRegionPoint_GetDistanceSquared(pcurrent->m_item, pnext->m_item);
        float proj = (fdistsqV1V2 - fdistsqPV2 + fdistsqPV1) / (fdistV1V2 * two);
        float fdistPI = fdistsqPV1;
        if (!(proj < fdistV1V2)) fdistPI = fdistsqPV2;
        else if (!(proj > 0.0f)) fdistPI = fdistsqPV1;
        else fdistPI = fdistsqPV1 - proj * proj;
        if (fdistPI < fminDistPI) fminDistPI = fdistPI;
        pcurrent = pnext;
    } while (!bQuit);
    return sqrtf(fminDistPI);
}
}   // namespace ns_TESRegionPointList_CalcDistanceToPoint
