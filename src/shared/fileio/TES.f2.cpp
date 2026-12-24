// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"

// @f4 0x1400f75a0
namespace ns_TES_LineVsRect {
struct tagRECT {
  long left, top, right, bottom;
};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
  void Unitize();
};
class TES {
public:
  static bool LineVsRect(const tagRECT &, const NiPoint3 &, const NiPoint3 &,
                         NiPoint3 &);
};
// src: PC_PDB_2019 0x1400f75a0
bool TES::LineVsRect(const tagRECT &aTestRect, const NiPoint3 &aStartPt,
                     const NiPoint3 &aEndPt, NiPoint3 &aOutputIntersectPt) {
  bool intersects = false;
  if (aTestRect.left >= aTestRect.right)
    return false;
  if (aTestRect.bottom >= aTestRect.top)
    return false;
  if (aStartPt.x < static_cast<float>(aTestRect.left) &&
      aEndPt.x < static_cast<float>(aTestRect.left))
    return false;
  if (aStartPt.y < static_cast<float>(aTestRect.bottom) &&
      aEndPt.y < static_cast<float>(aTestRect.bottom))
    return false;
  if (aStartPt.x > static_cast<float>(aTestRect.right) &&
      aEndPt.x > static_cast<float>(aTestRect.right))
    return false;
  if (aStartPt.y > static_cast<float>(aTestRect.top) &&
      aEndPt.y > static_cast<float>(aTestRect.top))
    return false;
  if (aStartPt.x > static_cast<float>(aTestRect.left) &&
      aStartPt.x < static_cast<float>(aTestRect.right) &&
      aStartPt.y > static_cast<float>(aTestRect.bottom) &&
      aStartPt.y < static_cast<float>(aTestRect.top) &&
      aEndPt.x > static_cast<float>(aTestRect.left) &&
      aEndPt.x < static_cast<float>(aTestRect.right) &&
      aEndPt.y > static_cast<float>(aTestRect.bottom) &&
      aEndPt.y < static_cast<float>(aTestRect.top))
    return false;
  if (aEndPt.x != aStartPt.x && aEndPt.y != aStartPt.y) {
    NiPoint3 first(FLT_MAX, FLT_MAX, FLT_MAX),
        second(FLT_MAX, FLT_MAX, FLT_MAX);
    int count = 0;
    float dx = aEndPt.x - aStartPt.x, dy = aEndPt.y - aStartPt.y;
    float slope = dy / dx, intercept = aEndPt.y - aEndPt.x * slope;
    float y = static_cast<float>(aTestRect.left) * slope + intercept;
    if (y <= static_cast<float>(aTestRect.top) &&
        y >= static_cast<float>(aTestRect.bottom)) {
      first = NiPoint3(static_cast<float>(aTestRect.left), y, 0);
      ++count;
    }
    float inverseSlope = 1.0f / slope;
    float x = (static_cast<float>(aTestRect.top) - intercept) * inverseSlope;
    if (x <= static_cast<float>(aTestRect.right) &&
        x >= static_cast<float>(aTestRect.left)) {
      if (count == 0)
        first = NiPoint3(x, static_cast<float>(aTestRect.top), 0);
      else
        second = NiPoint3(x, static_cast<float>(aTestRect.top), 0);
      ++count;
    }
    if (count < 2) {
      y = static_cast<float>(aTestRect.right) * slope + intercept;
      if (y <= static_cast<float>(aTestRect.top) &&
          y >= static_cast<float>(aTestRect.bottom)) {
        if (count == 0)
          first = NiPoint3(static_cast<float>(aTestRect.right), y, 0);
        else
          second = NiPoint3(static_cast<float>(aTestRect.right), y, 0);
        ++count;
      }
    }
    if (count < 2) {
      x = (static_cast<float>(aTestRect.bottom) - intercept) * inverseSlope;
      if (x <= static_cast<float>(aTestRect.right) &&
          x >= static_cast<float>(aTestRect.left)) {
        if (count == 0)
          first = NiPoint3(x, static_cast<float>(aTestRect.bottom), 0);
        else
          second = NiPoint3(x, static_cast<float>(aTestRect.bottom), 0);
        ++count;
      }
    }
    if (count) {
      intersects = true;
      if (count == 2) {
        if (aStartPt.x > static_cast<float>(aTestRect.left) &&
            aStartPt.x < static_cast<float>(aTestRect.right) &&
            aStartPt.y > static_cast<float>(aTestRect.bottom) &&
            aStartPt.y < static_cast<float>(aTestRect.top)) {
          NiPoint3 linevect(aEndPt.x - aStartPt.x, aEndPt.y - aStartPt.y, 0);
          NiPoint3 intersect1vect(first.x - aStartPt.x, first.y - aStartPt.y,
                                  0);
          linevect.Unitize();
          intersect1vect.Unitize();
          if ((linevect + intersect1vect).Length() > 1.0f)
            aOutputIntersectPt = first;
          else
            aOutputIntersectPt = second;
        } else if ((first - aStartPt).Length() < (second - aStartPt).Length())
          aOutputIntersectPt = first;
        else
          aOutputIntersectPt = second;
      } else
        aOutputIntersectPt = first;
    }
  } else if (aEndPt.x == aStartPt.x && aStartPt.y == aEndPt.y) {
    if (aStartPt.x <= static_cast<float>(aTestRect.right) &&
        aStartPt.x >= static_cast<float>(aTestRect.left) &&
        aStartPt.y <= static_cast<float>(aTestRect.top) &&
        aStartPt.y >= static_cast<float>(aTestRect.bottom)) {
      intersects = true;
      aOutputIntersectPt = aStartPt;
    }
  } else if (aEndPt.x == aStartPt.x) {
    if (aStartPt.x <= static_cast<float>(aTestRect.right) &&
        aStartPt.x >= static_cast<float>(aTestRect.left)) {
      const float boundTop = float(aTestRect.top),
                  boundBottom = float(aTestRect.bottom);
      intersects = true;
      if (aStartPt.y > aEndPt.y) {
        aOutputIntersectPt.x = aStartPt.x;
        aOutputIntersectPt.y = boundTop;
        aOutputIntersectPt.z = 0;
      } else {
        aOutputIntersectPt.x = aStartPt.x;
        aOutputIntersectPt.y = boundBottom;
        aOutputIntersectPt.z = 0;
      }
    }
  } else if (aStartPt.y == aEndPt.y) {
    if (aStartPt.y <= static_cast<float>(aTestRect.top) &&
        aStartPt.y >= static_cast<float>(aTestRect.bottom)) {
      const float boundLeft = float(aTestRect.left),
                  boundRight = float(aTestRect.right);
      intersects = true;
      if (aStartPt.x > aEndPt.x) {
        aOutputIntersectPt.y = aStartPt.y;
        aOutputIntersectPt.x = boundRight;
        aOutputIntersectPt.z = 0;
      } else {
        aOutputIntersectPt.y = aStartPt.y;
        aOutputIntersectPt.x = boundLeft;
        aOutputIntersectPt.z = 0;
      }
    }
  }
  return intersects;
}
}   // namespace ns_TES_LineVsRect

// @f4 0x1400fa2e0
namespace ns_TES_GetLandTexture {
// src: PC_PDB_2019 0x1400fa2e0

class TESLandTexture {};

struct LandTextureCache {
    uint64_t unk00;
    TESLandTexture* tex; // +0x08
    int x; // +0x10
    int y; // +0x14
};

LandTextureCache* GetOptimizationData_void();

// src: PC_PDB_2019 0x1400fa2e0
class TESObjectLAND {
public:
    TESLandTexture* GetMainTexture(const NiPoint3& arPos);
};

// src: PC_PDB_2019 0x1400fa2e0
class TESObjectCELL {
public:
    TESObjectLAND* GetLand();
};

// src: PC_PDB_2019 0x1400fa2e0
class TES {
public:
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);
    TESLandTexture* GetLandTexture(const NiPoint3& arPos);
};

static int FloorFloat(float afVal)
{
    int i = static_cast<int>(afVal);
    float f = static_cast<float>(i);
    float res = (afVal - f < 0.0f) ? (f - 1.0f) : f;
    return static_cast<int>(res);
}

// src: PC_PDB_2019 0x1400fa2e0
TESLandTexture* TES::GetLandTexture(const NiPoint3& arPos)
{
    LandTextureCache* pCache = GetOptimizationData_void();
    int gridX = FloorFloat(arPos.x);
    int gridY = FloorFloat(arPos.y);
    int cacheX = gridX - (gridX % 128);
    int cacheY = gridY - (gridY % 128);
    if (cacheX == pCache->x && cacheY == pCache->y) {
        return pCache->tex;
    }
    TESObjectCELL* pCell = GetGridCellCell(gridX >> 12, gridY >> 12);
    if (!pCell) {
        return 0;
    }
    TESLandTexture* pTex = pCell->GetLand()->GetMainTexture(arPos);
    if (pTex) {
        pCache->tex = pTex;
        pCache->x = cacheX;
        pCache->y = cacheY;
    }
    return pTex;
}
}   // namespace ns_TES_GetLandTexture

// @f4 0x1400fa480
namespace ns_TES_LineVsLand {
extern const float real_c5000000;
struct NiPoint3 {
  float x, y, z;
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 v = {x - rhs.x, y - rhs.y, z - rhs.z};
    return v;
  }
  void operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
  }
  void operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
  }
  void operator-=(const NiPoint3 &rhs) {
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;
  }
  float normalize() {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    float length = sqrtf(sum);
    if (length > 1e-6f) {
      *this *= 1.0f / length;
    } else {
      x = 0;
      y = 0;
      z = 0;
      length = 0;
    }
    return length;
  }
};
struct TerrainLand;
struct WorldSpace;
enum CellState {
  NotLoaded,
  Unloading,
  LoadingData,
  Loading,
  Loaded,
  Detaching,
  AttachQueued,
  Attaching,
  Attached
};
struct Cell {
  char formData[0x44];
  unsigned char state;
};
static unsigned getState(const Cell *c) { return c->state; }
struct CellGrid;
struct DataHandler;
extern unsigned uGridsToLoad_uValue_str;
extern DataHandler *BSTSingletonSDMBase_pinstanceS_17;
extern Cell **GridCellArray_Get(CellGrid *, int, int);
extern Cell *TESDataHandler_GetCellFromCellCoord(DataHandler *, int, int, WorldSpace *, bool);
extern TerrainLand *TESObjectCELL_GetLand(Cell *);
extern bool TESObjectLAND_GetLandHeight_NiPoint3_float(TerrainLand *, const NiPoint3 &, float &);
struct World {
  char worldState[0x18];
  CellGrid *grid;
  char gridState[0x28];
  int centerX, centerY;
  char locationState[0x88];
  WorldSpace *worldSpace;
  static int coordinate(float value) {
    float n = float(int(value));
    return int(value - n < 0.0f ? n - 1.0f : n) >> 12;
  }
  Cell *cellAtGrid(int x, int y) const {
    unsigned size = uGridsToLoad_uValue_str;
    int ix = x + int(size / 2) - centerX;
    int iy = y + int(size / 2) - centerY;
    Cell *cell = 0;
    if (ix < int(size) && iy < int(size) && ix >= 0 && iy >= 0)
      cell = *GridCellArray_Get(grid, ix, iy);
    if (!cell && worldSpace)
      cell =
          TESDataHandler_GetCellFromCellCoord(BSTSingletonSDMBase_pinstanceS_17, short(x), short(y), worldSpace, false);
    return cell;
  }
};
bool TES_LineVsLand(const World &world, const NiPoint3 &start,
                   const NiPoint3 &end, NiPoint3 &point, float stepSize) {
  NiPoint3 step = end - start;
  float length = step.normalize();
  point.x = start.x;
  point.y = start.y;
  point.z = start.z;
  int count = int(length / stepSize);
  step *= stepSize;
  float elevation;
  for (int i = 0; i < count; ++i) {
    int x = World::coordinate(point.x);
    int y = World::coordinate(point.y);
    elevation = real_c5000000;
    Cell *cell = world.cellAtGrid(x, y);
    if (!cell)
      return false;
    bool found = false;
    switch (getState(cell)) {
    case Loading:
    case Loaded:
    case Detaching:
    case AttachQueued:
    case Attaching:
    case Attached:
      found = TESObjectLAND_GetLandHeight_NiPoint3_float(TESObjectCELL_GetLand(cell), point, elevation);
      break;
    }
    if (!found)
      return false;
    if (elevation >= point.z) {
      point -= step;
      return true;
    }
    point += step;
  }
  point -= step;
  int x = World::coordinate(end.x);
  int y = World::coordinate(end.y);
  elevation = real_c5000000;
  Cell *cell = world.cellAtGrid(x, y);
  bool found = false;
  if (cell) {
    switch (getState(cell)) {
    case Loading:
    case Loaded:
    case Detaching:
    case AttachQueued:
    case Attaching:
    case Attached:
      found = TESObjectLAND_GetLandHeight_NiPoint3_float(TESObjectCELL_GetLand(cell), end, elevation);
      break;
    }
  }
  if (!found)
    return false;
  if (elevation >= end.z)
    return true;
  return false;
}
}   // namespace ns_TES_LineVsLand

// @f4 0x1400fecc0
namespace ns_TES_InitFadeOutMultipliers {
extern float fLODFadeOutMultItems_uValue_str;
extern float fLODFadeOutMultActors_uValue_str;
extern float fLODFadeOutMultObjects_uValue_str;
extern float fLODFadeOutMultSkyCell_uValue_str;
extern float BSFadeNode_pfFadeOutMultiplierA;
extern float BSFadeNode_pfFadeOutMultiplierA_1;
extern float BSFadeNode_pfFadeOutMultiplierA_2;
extern float BSFadeNode_pfFadeOutMultiplierA_3;
extern float BSFadeNode_pfFadeOutMultiplierA_4;
extern float BSFadeNode_pfFadeOutMultiplierA_5;
extern float BSFadeNode_pfFadeOutMultiplierA_8;
extern float BSFadeNode_pfFadeOutMultiplierA_10;
extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_29;

class BGSGrassManager
{
public:
    void UpdateGrassRadius();
};

struct FadeOutMultiplierSource
{
    unsigned char pad00[0x78];
    float fadeOutMultiplier;
};

struct FadeOutMultiplierHolder
{
    unsigned char pad00[0xcc8];
    FadeOutMultiplierSource* source;
};

class TES
{
public:
    static void InitFadeOutMultipliers();
};

// src: PC_PDB_2019 0x1400fecc0
void TES::InitFadeOutMultipliers()
{
    FadeOutMultiplierHolder* holder = (FadeOutMultiplierHolder*)pPlayer_2;
    float fadeOut = fLODFadeOutMultActors_uValue_str;
    float distant = fLODFadeOutMultItems_uValue_str;
    BSFadeNode_pfFadeOutMultiplierA_2 = distant;
    if (holder)
    {
        FadeOutMultiplierSource* source = holder->source;
        if (source)
        {
            float multiplier = source->fadeOutMultiplier;
            if (multiplier != 0.0f)
                fadeOut *= multiplier;
        }
    }
    float common = fLODFadeOutMultObjects_uValue_str;
    BSFadeNode_pfFadeOutMultiplierA_3 = fadeOut;
    BSFadeNode_pfFadeOutMultiplierA = common;
    BSFadeNode_pfFadeOutMultiplierA_1 = common;
    BSFadeNode_pfFadeOutMultiplierA_4 = common;
    BSFadeNode_pfFadeOutMultiplierA_5 = common;
    BSFadeNode_pfFadeOutMultiplierA_8 = common;
    BSFadeNode_pfFadeOutMultiplierA_10 = fLODFadeOutMultSkyCell_uValue_str;
    ((BGSGrassManager*)BSTSingletonSDMBase_pinstanceS_29)->UpdateGrassRadius();
}
}   // namespace ns_TES_InitFadeOutMultipliers

// @f4 0x140102f80
namespace ns_TES_ForEachLoadedCellOverlappingAABB_TES {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* tes_2;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_TES(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_TES(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140102f80
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_2->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace ns_TES_ForEachLoadedCellOverlappingAABB_TES

// @f4 0x140103170
namespace ns_TES_ForEachLoadedCellOverlappingAABB_TES_2 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* tes_2;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_TES_2(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_TES_2(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103170
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_2->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace ns_TES_ForEachLoadedCellOverlappingAABB_TES_2

// @f4 0x140103360
namespace ns_TES_ForEachLoadedCellOverlappingAABB_TES_3 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* tes_2;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_TES_3(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_TES_3(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103360
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_2->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace ns_TES_ForEachLoadedCellOverlappingAABB_TES_3

// @f4 0x140103550
namespace ns_TES_ForEachLoadedCellOverlappingAABB_TES_4 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* tes_2;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class FindClosestReference;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference> > ClosestByRadiusFilter;
typedef ForEachReferenceFunc<ClosestByRadiusFilter> ClosestByRadiusFunc;

// TESObjectCELL::ForEachReference<ClosestByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_TES_4(TESObjectCELL* pCell, const ClosestByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult ClosestByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_TES_4(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103550
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_2->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const ClosestByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace ns_TES_ForEachLoadedCellOverlappingAABB_TES_4

// @f4 0x140103740
namespace ns_TES_ForEachLoadedCellOverlappingAABB_TES_5 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* tes_2;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_TES_5(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_TES_5(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103740
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_2->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace ns_TES_ForEachLoadedCellOverlappingAABB_TES_5

// @f4 0x140103930
namespace ns_TES_ForEachLoadedCellOverlappingAABB_TES_6 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* tes_2;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_TES_6(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_TES_6(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103930
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_2->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace ns_TES_ForEachLoadedCellOverlappingAABB_TES_6

// @f4 0x14010d960
namespace ns_NiPoint3_UnitizeGetLength {
extern const float real_358637bd;
extern const float real_3f800000;

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    float UnitizeGetLength();
};

// src: PC_PDB_2019 0x14010d960
float NiPoint3::UnitizeGetLength()
{
    float length = sqrtf(x * x + y * y + z * z);
    if (length > real_358637bd)
    {
        float scale = real_3f800000 / length;
        x *= scale;
        y *= scale;
        z *= scale;
        return length;
    }
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    return 0.0f;
}
}   // namespace ns_NiPoint3_UnitizeGetLength
