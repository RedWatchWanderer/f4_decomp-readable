// Functions of shared/regions/TESRegionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include "TESForm.h"
#include <stddef.h>

// @f4 0x1402944a0
namespace ns_TESRegionObject_ConvertOldToNew {
class TESRegionObject
{
public:
    struct REGION_OBJECT_DATA_OLD
    {
        unsigned char cDensity;              // 0x00
        unsigned char cCluster;              // 0x01
        unsigned char cMinSlopeDegrees;      // 0x02
        unsigned char cMaxSlopeDegrees;      // 0x03
        unsigned short sParentRadius;        // 0x04
        unsigned short sGenerateNearRadius;  // 0x06
        unsigned short sDistanceFromWaterLevel; // 0x08
        int eUnderwater;                     // 0x0c
    };

    struct REGION_OBJECT_DATA
    {
        float fDensity;                      // 0x00
        unsigned char cCluster;              // 0x04
        unsigned char cMinSlopeDegrees;      // 0x05
        unsigned char cMaxSlopeDegrees;      // 0x06
        unsigned char cObjectFlags;          // 0x07
        unsigned short sParentRadius;        // 0x08
        unsigned short sGenerateNearRadius;  // 0x0a
        float fMinimumZ;                     // 0x0c
        float fMaximumZ;                     // 0x10
        float fSinkBase;                     // 0x14
        float fSinkVariance;                 // 0x18
        float fScaleVariance;                // 0x1c
        short sXAngleVariance;               // 0x20
        short sYAngleVariance;               // 0x22
        short sZAngleVariance;               // 0x24
        unsigned int dVertexColor;           // 0x28
    };

    // src: PC_PDB_2019 0x1402944a0
    static void ConvertOldToNew(REGION_OBJECT_DATA_OLD& aOld, REGION_OBJECT_DATA& aNew);
};

void TESRegionObject::ConvertOldToNew(TESRegionObject::REGION_OBJECT_DATA_OLD& aOld, TESRegionObject::REGION_OBJECT_DATA& aNew)
{
    aNew.fDensity = static_cast<float>(aOld.cDensity);
    aNew.cCluster = aOld.cCluster;
    aNew.cMinSlopeDegrees = aOld.cMinSlopeDegrees;
    aNew.cMaxSlopeDegrees = aOld.cMaxSlopeDegrees;
    aNew.sParentRadius = aOld.sParentRadius;
    aNew.sGenerateNearRadius = aOld.sGenerateNearRadius;

    const float fDistance = fabsf(static_cast<float>(aOld.sDistanceFromWaterLevel));
    const float fNegDistance = -fDistance;

    switch (aOld.eUnderwater)
    {
    case 0:
        aNew.fMinimumZ = fDistance;
        aNew.fMaximumZ = 200000.0F;
        break;
    case 1:
        aNew.fMinimumZ = 0.0F;
        aNew.fMaximumZ = fDistance;
        break;
    case 2:
        aNew.fMinimumZ = -200000.0F;
        aNew.fMaximumZ = fNegDistance;
        break;
    case 3:
        aNew.fMinimumZ = fNegDistance;
        aNew.fMaximumZ = 0.0F;
        break;
    case 4:
        break;
    case 5:
        aNew.fMinimumZ = fNegDistance;
        aNew.fMaximumZ = fDistance;
        break;
    case 6:
        aNew.fMinimumZ = -200000.0F;
        aNew.fMaximumZ = fDistance;
        break;
    case 7:
        aNew.fMinimumZ = fNegDistance;
        aNew.fMaximumZ = 200000.0F;
        break;
    default:
        aNew.fMinimumZ = 0.0F;
        aNew.fMaximumZ = 200000.0F;
        break;
    }
}

}   // namespace ns_TESRegionObject_ConvertOldToNew

// @f4 0x140294d00
namespace ns_TESRegionObject_SetDensity {
extern "C" float real_42c80000;
extern "C" void TESRegionObject_ConstrainData(void* self);

extern "C" bool TESRegionObject_SetDensity(void* self, float value)
{
    if (!(value < 0.0f) && !(value > real_42c80000) && value != *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x10)) {
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x10) = value;
        TESRegionObject_ConstrainData(self);
        return true;
    }
    return false;
}
}   // namespace ns_TESRegionObject_SetDensity

// @f4 0x140294f10
namespace ns_TESRegionObject_SetMinimumZ {
uint64_t TESRegionObject_ConstrainData();

uint8_t TESRegionObject_SetMinimumZ(uint64_t arg1, float arg2)
{
    const float value41 = *reinterpret_cast<const float*>(arg1 + 0x1c);
    if (!(arg2 == value41)) {
        const float value101 = *reinterpret_cast<const float*>(arg1 + 0x20);
        if (!(arg2 > value101)) {
            *reinterpret_cast<float*>(arg1 + 0x1c) = arg2;
            TESRegionObject_ConstrainData();
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace ns_TESRegionObject_SetMinimumZ

// @f4 0x140294f40
namespace ns_TESRegionObject_SetMaximumZ {
uint64_t TESRegionObject_ConstrainData();

uint8_t TESRegionObject_SetMaximumZ(uint64_t arg1, float arg2)
{
    const float value41 = *reinterpret_cast<const float*>(arg1 + 0x20);
    if (!(arg2 == value41)) {
        const float value101 = *reinterpret_cast<const float*>(arg1 + 0x1c);
        if (!(arg2 < value101)) {
            *reinterpret_cast<float*>(arg1 + 0x20) = arg2;
            TESRegionObject_ConstrainData();
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace ns_TESRegionObject_SetMaximumZ

// @f4 0x140295070
namespace ns_TESRegionObject_GetDimension {
// Last dimensions computed by TESRegionObject::GetDimension (all zero when nothing has been measured yet).
extern float flastXDim_TESRegionObject;   // flastXDim
extern float flastYDim_TESRegionObject;   // flastYDim
extern float fLastDiagonalDim_TESRegionObject;   // fLastDiagonalDim

class TESBoundObject;

class TESBoundObject : public TESForm
{
public:
	virtual ~TESBoundObject();
};

class TESRegionObjectBase
{
public:
	float	fUnknown00;
};

class TESRegionObjectList;

class TESRegionObject : public TESRegionObjectBase
{
public:
	struct REGION_OBJECT_DATA
	{
		uint32_t	uiData[12];
	};

	float	GetDimension(bool abX, bool abY) const;

	TESForm				*pForm;
	REGION_OBJECT_DATA	Data;
	TESRegionObjectList	*pChildren;
	TESRegionObject		*pParent;
};

// src: PC_PDB_2019 0x140295070
float TESRegionObject::GetDimension(bool abX, bool abY) const
{
	if (!pForm)
		return 0.0f;

	TESBoundObject *pObject = dynamic_cast<TESBoundObject *>(pForm);
	if (!pObject)
		return 0.0f;

	float fXDim = 0.0f;
	float fYDim = 0.0f;
	float fDiagonalDim = 0.0f;
	if (flastXDim_TESRegionObject != 0.0f || flastYDim_TESRegionObject != 0.0f)
	{
		fDiagonalDim = sqrtf(fXDim * fXDim + fYDim * fYDim);
		flastXDim_TESRegionObject = fXDim;
		flastYDim_TESRegionObject = fYDim;
		fLastDiagonalDim_TESRegionObject = fDiagonalDim;
	}

	if (abX)
	{
		if (abY)
			return fLastDiagonalDim_TESRegionObject;
		return flastXDim_TESRegionObject;
	}
	if (abY)
		return flastYDim_TESRegionObject;
	return 0.0f;
}
}   // namespace ns_TESRegionObject_GetDimension

// @f4 0x1402951e0
namespace ns_TESRegionObject_Copy {
struct MemoryManager;
struct TESForm;
struct TESRegionObject;
struct RegionLink {
  TESRegionObject *item;
  RegionLink *next;
};
struct RegionChildren {
  void *methods;
  RegionLink head;
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool);
extern TESRegionObject *TESRegionObject_ctor_TESRegionObject_TESForm_short(void *, TESRegionObject *, TESForm *,
                                      unsigned short);
extern void TESRegionObject_ConstrainData(TESRegionObject *);
extern void TESRegionObjectList_Copy(RegionChildren *, RegionChildren *);
struct TESRegionObject {
  void *methods;
  TESForm *form;
  float density;
  unsigned char clustering, minSlope, maxSlope, flags;
  unsigned short radius, parentRadius;
  float minHeight, maxHeight, sink, sinkVariance, sizeVariance;
  short angleX, angleY, angleZ;
  unsigned color;
  unsigned rgb() const { return color & 0xffffff; }
  unsigned char alpha() const {
    return static_cast<unsigned char>(color >> 24);
  }
  void setRGB(unsigned value) {
    color |= 0xffffff;
    color &= (value | 0xff000000);
  }
  void setAlpha(unsigned char value) {
    color |= 0xff000000;
    color &= ((unsigned(value) << 24) | 0xffffff);
  }

  RegionChildren *children;
  TESRegionObject *parent;
};
static int clampAngle(short v, short lo, short hi) {
  if (v < lo)
    v = lo;
  if (v > hi)
    return hi;
  return v;
}
static void setAngles(TESRegionObject *dest, short x, short y, short z) {
  dest->angleX = clampAngle(x, -180, 180);
  dest->angleY = clampAngle(y, -180, 180);
  dest->angleZ = clampAngle(z, -180, 180);
}
// src: TESRegionObject constructor and its child list
TESRegionObject *TESRegionObject_Copy(TESRegionObject *source,
                               unsigned char copyChildren,
                               TESRegionObject *dest) {
  if (!dest) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *storage =
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(TESRegionObject), 0, false);
    dest = storage ? TESRegionObject_ctor_TESRegionObject_TESForm_short(storage, source->parent, source->form,
                                   source->parentRadius)
                   : 0;
  }
  float density = source->density;
  if (density >= 0 && density <= 100 && density != dest->density) {
    dest->density = density;
    TESRegionObject_ConstrainData(dest);
  }
  unsigned char clustering = source->clustering;
  if (clustering <= 100 && clustering != dest->clustering) {
    dest->clustering = clustering;
    TESRegionObject_ConstrainData(dest);
  }
  {
    unsigned char value = source->minSlope;
    if (dest->parent)
      value = dest->parent->minSlope > value ? dest->parent->minSlope : value;
    if (value <= 90 && value <= dest->maxSlope && value != dest->minSlope) {
      dest->minSlope = value;
      RegionLink *link = dest->children ? &dest->children->head : 0;
      if (dest->parent) {
        if (dest->minSlope < dest->parent->minSlope)
          dest->minSlope = dest->parent->minSlope;
        if (dest->maxSlope > dest->parent->maxSlope)
          dest->maxSlope = dest->parent->maxSlope;
      }
      while (link && link->item) {
        TESRegionObject_ConstrainData(link->item);
        link = link->next;
      }
    }
  }
  {
    unsigned char value = source->maxSlope;
    if (dest->parent)
      value = dest->parent->maxSlope < value ? dest->parent->maxSlope : value;
    if (value <= 90 && value >= dest->minSlope && value != dest->maxSlope) {
      dest->maxSlope = value;
      RegionLink *link = dest->children ? &dest->children->head : 0;
      if (dest->parent) {
        if (dest->minSlope < dest->parent->minSlope)
          dest->minSlope = dest->parent->minSlope;
        if (dest->maxSlope > dest->parent->maxSlope)
          dest->maxSlope = dest->parent->maxSlope;
      }
      while (link && link->item) {
        TESRegionObject_ConstrainData(link->item);
        link = link->next;
      }
    }
  }
  if (source->parentRadius != dest->parentRadius) {
    dest->parentRadius = source->parentRadius;
    TESRegionObject_ConstrainData(dest);
  }
  if (source->radius >= dest->parentRadius && source->radius != dest->radius) {
    dest->radius = source->radius;
    TESRegionObject_ConstrainData(dest);
  }
  if (source->minHeight != dest->minHeight &&
      source->minHeight <= dest->maxHeight) {
    dest->minHeight = source->minHeight;
    TESRegionObject_ConstrainData(dest);
  }
  if (source->maxHeight != dest->maxHeight &&
      source->maxHeight >= dest->minHeight) {
    dest->maxHeight = source->maxHeight;
    TESRegionObject_ConstrainData(dest);
  }
  dest->sink = source->sink;
  float variance = source->sizeVariance;
  if (variance > 100)
    variance = 100;
  else if (variance < -100)
    variance = -100;
  dest->sizeVariance = variance;
  dest->sinkVariance = fabsf(source->sinkVariance);
  dest->flags = source->flags;
  dest->setRGB(source->rgb());
  dest->setAlpha(source->alpha());
  setAngles(dest, source->angleX, source->angleY, source->angleZ);
  if (copyChildren == 1)
    TESRegionObjectList_Copy(source->children, dest->children);
  RegionLink *link = dest->children ? &dest->children->head : 0;
  for (; link && link->item; link = link->next)
    link->item->parent = dest;
  return dest;
}
}   // namespace ns_TESRegionObject_Copy

// @f4 0x140295620
namespace ns_TESRegionObject_ConvertNormalToAngle {
// src: reasoned name. Angle between a vector and the +Z axis: unitizes a copy (Gamebryo NiPoint3::Unitize shape,
// epsilon 1e-6) and returns acos of its z over the original length.

// src: Gamebryo (NiPoint3)
struct NiPoint3
{
    float Length() const { return sqrtf(y * y + x * x + z * z); }
    float Unitize()
    {
        float length = Length();
        if (length > 1e-06f) {
            float recip = 1.0f / length;
            x *= recip;
            y *= recip;
            z *= recip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            length = 0.0f;
        }
        return length;
    }

    float x, y, z;
};

float AngleFromUp(const NiPoint3& vector)
{
    NiPoint3 unit = vector;
    float length = unit.Unitize();
    return acosf(unit.z / length);
}
}   // namespace ns_TESRegionObject_ConvertNormalToAngle
