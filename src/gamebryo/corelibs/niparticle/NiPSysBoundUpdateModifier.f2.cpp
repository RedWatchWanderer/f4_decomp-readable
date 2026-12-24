// Functions of gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <float.h>
#include <math.h>
#include <cmath>

// @f4 0x141c6be50
namespace ns_NiPSysBoundUpdateModifier_UpdateMeshBounds {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO_2;
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int radiusBits;
  };

  void Merge(const NiBound &other);
};
struct ParticleMesh {
  char sceneData[0xb0];
  NiBound worldBound;
};
struct ParticleNode : ParticleMesh {
  char nodeData[0x128 - 0xc0];
  ParticleMesh **children;
};
struct MeshParticleData {
  char objectFields[0x12];
  unsigned short capacity, active;
  char particleFields[0x48 - 0x16];
  float *radii, *sizes;
  char meshFields[0xb0 - 0x58];
  ParticleNode *node;
};
struct NiPSysBoundUpdateModifier {
  char modifierData[0x30];
  short updateSkip;
  unsigned short updateIndex;
  NiBound *bounds;
  void SetUpdateSkip(short);
  void UpdateMeshBounds(float, const MeshParticleData &data);
};
void NiPSysBoundUpdateModifier::UpdateMeshBounds(float,
                                              const MeshParticleData &data) {
  unsigned short active = data.active;
  ParticleNode *node = data.node;
  if (updateSkip == -1)
    SetUpdateSkip(static_cast<short>(data.capacity / 20 + 1));
  int requested = active / 20 + 1;
  int capped = updateSkip < requested ? updateSkip : requested;
  int stride = capped > 1 ? capped : 1;
  NiBound bound = node->children[0]->worldBound;
  for (unsigned short index = updateIndex; index < active;
       index += static_cast<unsigned short>(stride)) {
    bound.Merge(node->children[index]->worldBound);
  }
  bounds[updateIndex].center = bound.center;
  bounds[updateIndex].radius = bound.radius;
  for (int index = stride; index < updateSkip; ++index) {
    bounds[index].center = NiPoint3_ZERO_2;
    bounds[index].radius = 0;
  }
  for (int index = 1; index < stride; ++index) {
    if (bounds[index].radius != 0.0f)
      bound.Merge(bounds[index]);
  }
  float radius = bound.radius;
  if (radius == 0.0f)
    radius = data.radii[0] * data.sizes[0];
  node->worldBound.center = bound.center;
  node->worldBound.radius = radius;
  if (++updateIndex >= stride)
    updateIndex = 0;
}
}   // namespace ns_NiPSysBoundUpdateModifier_UpdateMeshBounds

// @f4 0x141c6c0e0
namespace ns_NiPSysBoundUpdateModifier_UpdateStripBounds {
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class NiParticlesData;
class NiPSysData;
class NiPSysModifier;
class NiLight;
class BSLines;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiControllerManager;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiProperty;
class NiQuaternion;
class NiParticleInfo;
namespace BSSkin
{
class Instance;
}
namespace BSStringPool
{
struct Entry;
}

// src: PC_PDB_2019 NiRTTI
struct NiRTTI
{
    const char *m_pcName;
    const NiRTTI *m_pkBaseRTTI;
};

// src: PC_PDB_2019 NiObject
// src: PC_PDB_2019 NiPoint3
class NiPoint3
{
  public:
    NiPoint3()
    {
    }
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z)
    {
    }
    NiPoint3 &operator=(const NiPoint3 &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3 &operator+=(const NiPoint3 &other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3 &operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    float x, y, z;
};
extern const NiPoint3 NiPoint3_ZERO_2;
// src: PC_PDB_2019 NiBound
// Alignment inferred from bound placement in containing objects.
class __declspec(align(16)) NiBound
{
  public:
    NiBound() : m_kCenter(NiPoint3_ZERO_2), m_iRadiusAsInt(0)
    {
    }
    void Merge(const NiBound *);
    void SetCenter(const NiPoint3 &center)
    {
        m_kCenter = center;
    }
    void SetRadius(float radius)
    {
        m_fRadius = radius;
    }
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};
// src: PC_PDB_2019 NiColorA
class NiColorA
{
  public:
    float r, g, b, a;
};
// src: PC_PDB_2019 NiParticlesData
class NiParticlesData : public NiObject
{
  public:
    bool m_bIsOldRotatingParticlesObject;
    unsigned short m_usVertices, m_usActive;
    NiBound m_kBound;
    NiQuaternion *m_pkRotations;
    NiPoint3 *pPositions;
    NiColorA *pColors;
    float *m_pfRadii;
    float *m_pfSizes;
    float *m_pfRotationAngles;
    NiPoint3 *m_pkRotationAxes;
    NiColorA *m_pkSubTextureOffsets;
    unsigned char *m_pucTextureIndices;
    unsigned int m_uiSubTextureOffsetCount;
    float fAspectRatio, fSpeedToAspectAspect2, fSpeedToAspectSpeed1, fSpeedToAspectSpeed2;
    unsigned short usFlags;
};
// src: PC_PDB_2019 NiPSysData
class NiPSysData : public NiParticlesData
{
  public:
    NiParticleInfo *m_pkParticleInfo;
    float *m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
};
// src: PC_PDB_2019 BSStripPSysData
class BSStripPSysData : public NiPSysData
{
  public:
    struct PointData
    {
        NiPoint3 kPoint;
        NiPoint3 kVertex[4];
        NiPoint3 kStartVertex[4];
        NiPoint3 kDir;
        NiPoint3 kNormal[2];
        NiPoint3 kVelocity;
        NiColorA kColor;
        float fSize, fRadii, fBirthTime;
    };
    struct StripData
    {
        PointData *pPointList;
        int usPointCount, usHighestPointCount, usMaxPointCount, iFirstIndex, iLastIndex;
        float fLastTime, fTimeOfLastNewSegment;
    };
    const NiPoint3 *GetPointVerts(unsigned short, unsigned short) const;
    float GetPointRadii(unsigned short, unsigned short) const;
    float GetPointSize(unsigned short, unsigned short) const;
    unsigned short GetPointCount(unsigned short) const;
    StripData *pStripList;
    float fStartCapSize, fEndCapSize, fPointAge;
    unsigned short usMaxPointCount;
    bool bDoZPrePass;
};
// src: PC_PDB_2019 NiPSysModifier
class NiPSysModifier : public NiObject
{
  public:
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *) = 0;
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem *m_pkTarget;
    bool m_bActive;
};
// src: PC_PDB_2019 NiPSysBoundUpdateModifier
class NiPSysBoundUpdateModifier : public NiPSysModifier
{
  public:
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    void SetUpdateSkip(short);
    short m_sUpdateSkip;
    unsigned short m_usUpdateCount;
    NiBound *m_pkSkipBounds;

  protected:
    void UpdateStripBounds(float, BSStripPSysData *, NiPoint3 *);
};
inline float MinFloat(float a, float b)
{
    return a < b ? a : b;
}
inline float MaxFloat(float a, float b)
{
    return a > b ? a : b;
}
static_assert(sizeof(NiPoint3) == 12, "point");
static_assert(sizeof(NiBound) == 16, "bound");
static_assert(__alignof(NiBound) == 16, "bound alignment");
static_assert(sizeof(NiParticlesData) == 144, "particle data");
static_assert(offsetof(NiParticlesData, m_kBound) == 32, "particle bound");
static_assert(offsetof(NiParticlesData, m_usActive) == 20, "active count");
static_assert(sizeof(NiPSysData) == 176, "system data");
static_assert(sizeof(BSStripPSysData) == 208, "strip data");
static_assert(offsetof(BSStripPSysData, pStripList) == 176, "strip list");
static_assert(sizeof(BSStripPSysData::StripData) == 40, "strip record");
static_assert(offsetof(BSStripPSysData::StripData, usPointCount) == 8, "point count");
static_assert(offsetof(BSStripPSysData::StripData, usMaxPointCount) == 16, "capacity");
static_assert(offsetof(BSStripPSysData::StripData, iFirstIndex) == 20, "first point");
static_assert(sizeof(BSStripPSysData::PointData) == 184, "point record");
static_assert(offsetof(BSStripPSysData::PointData, kVertex) == 12, "vertex");
static_assert(offsetof(BSStripPSysData::PointData, fSize) == 172, "size");
static_assert(offsetof(BSStripPSysData::PointData, fRadii) == 176, "radii");
static_assert(sizeof(NiPSysModifier) == 48, "modifier");
static_assert(sizeof(NiPSysBoundUpdateModifier) == 64, "bounds modifier");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_sUpdateSkip) == 48, "skip");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_usUpdateCount) == 50, "history index");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_pkSkipBounds) == 56, "history bounds");
// src: PC_PDB_2019 0x141c6c0e0
void NiPSysBoundUpdateModifier::UpdateStripBounds(float, BSStripPSysData *pkStripData, NiPoint3 *)
{
    unsigned short active = pkStripData->m_usActive;
    if (m_sUpdateSkip == -1)
        SetUpdateSkip(static_cast<short>(pkStripData->m_usVertices / 10 + 1));
    unsigned short skip = static_cast<unsigned short>(m_sUpdateSkip);
    unsigned short step = static_cast<unsigned short>(active / 10 + 1);
    if (step > 1)
        step = 1;
    else if (step < skip)
        step = skip;
    float minX = FLT_MAX, minY = FLT_MAX, minZ = FLT_MAX;
    float maxX = -FLT_MAX, maxY = -FLT_MAX, maxZ = -FLT_MAX;
    for (unsigned short strip = m_usUpdateCount; strip < active; strip += step)
    {
        unsigned int count = pkStripData->GetPointCount(strip);
        if (count >= 2)
        {
            unsigned short point = static_cast<unsigned short>(pkStripData->pStripList[strip].iFirstIndex);
            for (unsigned short visited = 0; visited < count; ++visited)
            {
                const NiPoint3 *position = pkStripData->GetPointVerts(strip, point);
                float radius = pkStripData->GetPointRadii(strip, point) * pkStripData->GetPointSize(strip, point);
                minX = MinFloat(minX, position->x - radius);
                maxX = MaxFloat(maxX, position->x + radius);
                minY = MinFloat(minY, position->y - radius);
                maxY = MaxFloat(maxY, position->y + radius);
                minZ = MinFloat(minZ, position->z - radius);
                maxZ = MaxFloat(maxZ, position->z + radius);
                int capacity = pkStripData->pStripList[strip].usMaxPointCount;
                int next = (point + 1) % capacity;
                if (next < 0)
                    next += capacity;
                point = static_cast<unsigned short>(next);
            }
        }
    }
    if (minX != FLT_MAX)
    {
        NiPoint3 center(minX, minY, minZ);
        center += NiPoint3(maxX, maxY, maxZ);
        center *= 0.5f;
        m_pkSkipBounds[m_usUpdateCount].SetCenter(center);
        NiPoint3 extent(maxX - minX, maxY - minY, maxZ - minZ);
        m_pkSkipBounds[m_usUpdateCount].SetRadius(
            sqrtf(extent.x * extent.x + extent.y * extent.y + extent.z * extent.z) * 0.5f);
        for (unsigned int clearIndex = step; clearIndex < static_cast<unsigned int>(m_sUpdateSkip); ++clearIndex)
        {
            m_pkSkipBounds[clearIndex].SetCenter(NiPoint3_ZERO_2);
            m_pkSkipBounds[clearIndex].SetRadius(0.0f);
        }
        NiBound total;
        total.SetCenter(m_pkSkipBounds[m_usUpdateCount].m_kCenter);
        total.SetRadius(m_pkSkipBounds[m_usUpdateCount].m_fRadius);
        for (unsigned int mergeIndex = 1; mergeIndex < step; ++mergeIndex)
            if (m_pkSkipBounds[mergeIndex].m_fRadius != 0.0f)
                total.Merge(&m_pkSkipBounds[mergeIndex]);
        pkStripData->m_kBound.SetCenter(total.m_kCenter);
        pkStripData->m_kBound.SetRadius(total.m_fRadius);
        if (pkStripData->m_kBound.m_fRadius == 0.0f)
            pkStripData->m_kBound.m_fRadius = 1.0f;
    }
    else
    {
        pkStripData->m_kBound.SetCenter(NiPoint3_ZERO_2);
        pkStripData->m_kBound.SetRadius(0.0f);
    }
    ++m_usUpdateCount;
    if (m_usUpdateCount >= step)
        m_usUpdateCount = 0;
}
}   // namespace ns_NiPSysBoundUpdateModifier_UpdateStripBounds

// @f4 0x142af3010
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysBoundUpdateModifier {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysBoundUpdateModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysBoundUpdateModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysBoundUpdateModifier = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysBoundUpdateModifier

// @f4 0x142af3030
namespace ns_init_ISQRT_FACTOR_NiPSysBoundUpdateModifier {
extern const float real_3f758559;
extern const float real_bf000000;
extern const float real_3f800a31;
extern float       ISQRT_FACTOR_NiPSysBoundUpdateModifier;

// Static initialiser: scale / (base * sqrt(base)) * factor.
void init_ISQRT_FACTOR_NiPSysBoundUpdateModifier()
{
    ISQRT_FACTOR_NiPSysBoundUpdateModifier = real_bf000000 / (sqrtf(real_3f758559) * real_3f758559) * real_3f800a31;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysBoundUpdateModifier
