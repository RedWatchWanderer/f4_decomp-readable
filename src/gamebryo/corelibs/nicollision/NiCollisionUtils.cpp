// Functions of gamebryo/corelibs/nicollision/NiCollisionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiBound.h"
#include "shared/NiBoundingVolume.h"
#include "NiObjectNET.h"
#include "types/NiCollisionObject.h"
#include "types/NiOBBRoot.h"
#include "types/NiNode.h"

// @f4 0x141be1240  gamebryo/corelibs/nicollision/NiCollisionUtils.cpp:32
namespace ns_NiCollisionUtils_BoundingVolumeTestIntersect {
// src: PDB 1.10.155 (members, TestIntersect)
class NiBound
{
public:
    static bool TestIntersect(float fTime, const NiBound& kB0, const NiPoint3& kV0, const NiBound& kB1,
                              const NiPoint3& kV1);

    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PDB 1.10.155 (TestIntersect)
class NiBoundingVolume
{
public:
    static bool TestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0,
                              const NiBoundingVolume& kBV1, const NiPoint3& kVel1);
};

// NiBoundingVolume::ConvertToSphereBV_Fast (src: PDB 1.10.155), which the shared map does not name: a sphere
// bounding volume for the bound
NiBoundingVolume* NiBoundingVolume_ConvertToSphereBV_Fast(const NiBound& kBound);



// src: PDB 1.10.155 (base, members, GetModelSpaceABV, GetWorldSpaceABV, GetWorldVelocity)
class NiCollisionData : public NiCollisionObject
{
public:
    NiBoundingVolume* GetModelSpaceABV() const { return m_pkModelABV; }
    NiBoundingVolume* GetWorldSpaceABV() const { return m_pkWorldABV; }
    const NiPoint3& GetWorldVelocity() const { return m_kWorldVelocity; }

private:
    NiPoint3 m_kLocalVelocity;
    NiPoint3 m_kWorldVelocity;
    uint8_t unknown030[0x8];
    NiBoundingVolume* m_pkModelABV;
    NiBoundingVolume* m_pkWorldABV;
};

// src: PDB 1.10.155 (members, GetWorldBound, GetCollisionObject): only the world bound and the collision object are
// used here
class NiAVObject
{
public:
    const NiBound& GetWorldBound() const { return m_kWorldBound; }
    NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }

private:
    uint8_t unknown000[0xB0];
    NiBound m_kWorldBound;
    uint8_t unknown0C0[0x40];
    NiPointer<NiCollisionObject> m_spCollisionObject;
};

namespace NiCollisionUtils
{
    // Whether the bounding volumes of pkObj1 and pkObj2 meet within fTime: each object's own world volume where it has
    // one, otherwise a sphere around its world bound; when neither has one, the world bounds themselves.
    bool BoundingVolumeTestIntersect(float fTime, NiAVObject* pkObj1, NiAVObject* pkObj2)
    {
        NiCollisionData* pkData1 = static_cast<NiCollisionData*>(pkObj1->GetCollisionObject());
        NiCollisionData* pkData2 = static_cast<NiCollisionData*>(pkObj2->GetCollisionObject());

        if (!pkData1 || !pkData2)
        {
            return false;
        }

        if (pkData1->GetModelSpaceABV())
        {
            if (pkData2->GetModelSpaceABV())
            {
                return NiBoundingVolume::TestIntersect(fTime, *pkData1->GetWorldSpaceABV(),
                                                       pkData1->GetWorldVelocity(), *pkData2->GetWorldSpaceABV(),
                                                       pkData2->GetWorldVelocity());
            }
            else
            {
                return NiBoundingVolume::TestIntersect(fTime, *pkData1->GetWorldSpaceABV(),
                                                       pkData1->GetWorldVelocity(),
                                                       *NiBoundingVolume_ConvertToSphereBV_Fast(pkObj2->GetWorldBound()),
                                                       pkData2->GetWorldVelocity());
            }
        }
        else
        {
            if (pkData2->GetModelSpaceABV())
            {
                return NiBoundingVolume::TestIntersect(fTime, *NiBoundingVolume_ConvertToSphereBV_Fast(pkObj1->GetWorldBound()),
                                                       pkData1->GetWorldVelocity(), *pkData2->GetWorldSpaceABV(),
                                                       pkData2->GetWorldVelocity());
            }
            else
            {
                return NiBound::TestIntersect(fTime, pkObj1->GetWorldBound(), pkData1->GetWorldVelocity(),
                                              pkObj2->GetWorldBound(), pkData2->GetWorldVelocity());
            }
        }
    }
}
}   // namespace ns_NiCollisionUtils_BoundingVolumeTestIntersect

// @f4 0x141be1360  gamebryo/corelibs/nicollision/NiCollisionUtils.cpp:84
namespace ns_NiCollisionUtils_BoundingVolumeFindIntersect {
struct NiCollisionData {
    char collisionState[0x24];
    NiPoint3 m_kWorldVelocity;
    char boundsState[8];
    NiBoundingVolume* m_pkModelABV;
    NiBoundingVolume* m_pkWorldABV;
};
struct NiAVObject {
    char transformState[0xb0];
    NiBound m_kWorldBound;
    char m_kPreviousWorld[0x40];
    NiCollisionData* m_spCollisionObject;
};

extern NiBoundingVolume* NiBoundingVolume_ConvertToSphereBV_Fast(const NiBound&);
extern bool NiBoundingVolume_FindIntersect(float, const NiBoundingVolume&, const NiPoint3&,
                          const NiBoundingVolume&, const NiPoint3&, float&, NiPoint3&,
                          bool, NiPoint3&, NiPoint3&);
extern bool NiBound_FindIntersect(float, const NiBound&, const NiPoint3&,
                          const NiBound&, const NiPoint3&, float&, NiPoint3&,
                          bool, NiPoint3&, NiPoint3&);

bool NiCollisionUtils_BoundingVolumeFindIntersect(float fTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
                   float& fIntrTime, NiPoint3& kIntrPoint, bool bCalcNormals,
                   NiPoint3& kNormal0, NiPoint3& kNormal1) {
    NiCollisionData* pkData1 = pkObj1->m_spCollisionObject;
    NiCollisionData* pkData2 = pkObj2->m_spCollisionObject;
    if (!pkData1 || !pkData2)
        return false;
    if (pkData1->m_pkModelABV) {
        if (pkData2->m_pkModelABV) {
            const NiBoundingVolume* volumeA = pkData1->m_pkWorldABV;
            const NiBoundingVolume* volumeB = pkData2->m_pkWorldABV;
            return NiBoundingVolume_FindIntersect(fTime, *volumeA, pkData1->m_kWorldVelocity, *volumeB, pkData2->m_kWorldVelocity,
                                fIntrTime, kIntrPoint, bCalcNormals, kNormal0, kNormal1);
        }
        const NiBoundingVolume* volumeA = pkData1->m_pkWorldABV;
        return NiBoundingVolume_FindIntersect(fTime, *volumeA, pkData1->m_kWorldVelocity, *NiBoundingVolume_ConvertToSphereBV_Fast(pkObj2->m_kWorldBound), pkData2->m_kWorldVelocity,
                                fIntrTime, kIntrPoint, bCalcNormals, kNormal0, kNormal1);
    }
    if (pkData2->m_pkModelABV) {
        const NiBoundingVolume* volumeB = pkData2->m_pkWorldABV;
        return NiBoundingVolume_FindIntersect(fTime, *NiBoundingVolume_ConvertToSphereBV_Fast(pkObj1->m_kWorldBound), pkData1->m_kWorldVelocity, *volumeB, pkData2->m_kWorldVelocity,
                                fIntrTime, kIntrPoint, bCalcNormals, kNormal0, kNormal1);
    }
    return NiBound_FindIntersect(fTime, pkObj1->m_kWorldBound, pkData1->m_kWorldVelocity,
                        pkObj2->m_kWorldBound, pkData2->m_kWorldVelocity,
                        fIntrTime, kIntrPoint, bCalcNormals, kNormal0, kNormal1);
}
}   // namespace ns_NiCollisionUtils_BoundingVolumeFindIntersect

// @f4 0x141be1580  gamebryo/corelibs/nicollision/NiCollisionUtils.cpp:141
namespace ns_NiCollisionUtils_TriTriTestIntersect {
class NiAVObject;




class NiCollisionObject : public NiObject
{
public:
    NiAVObject* m_pkSceneObject;  // +0x10
};

class NiCollisionData : public NiCollisionObject
{
public:
    NiPoint3 m_kLocalVelocity;   // +0x18
    NiPoint3 m_kWorldVelocity;   // +0x24
    uint32_t m_ePropagationMode; // +0x30
    uint32_t m_eCollisionMode;   // +0x34
    NiBoundingVolume* m_pkModelABV;          // +0x38
    NiBoundingVolume* m_pkWorldABV;          // +0x40
    NiOBBRoot* m_pfnCollideCallback;  // +0x48
    void* m_pvCollideCallbackData; // +0x50
    void* m_pkMesh;              // +0x58
    NiPoint3* m_pkWorldVertex;   // +0x60
    NiPoint3* m_pkWorldNormal;   // +0x68
    uint16_t m_usNumVertices;    // +0x70
    uint16_t m_usTriangleCount;  // +0x72
    uint16_t m_usNumTriangles; // +0x74

    unsigned short GetActiveTriangleCount() const { return m_usNumTriangles; }
    const NiPoint3& GetWorldVelocity() const { return m_kWorldVelocity; }
    bool GetWorldTriangle(unsigned short usTriangle, NiPoint3*& pkP0, NiPoint3*& pkP1, NiPoint3*& pkP2);
};



class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;                       // +0x28
    NiTransform m_kLocal;                     // +0x30
    NiTransform m_kWorld;                     // +0x70
    NiBound m_kWorldBound;                    // +0xb0
    NiTransform m_kPreviousWorld;             // +0xc0
    NiCollisionObject* m_spCollisionObject;   // +0x100
    uint64_t m_uFlags;                        // +0x108
    uint64_t uiUserData;                      // +0x110
    float fFadeAmount;                        // +0x118
    uint8_t eMultType;                        // +0x11c
    uint8_t cMeshLODFadingLevel;              // +0x11d
    uint8_t ucCurrentMeshLODLevel;            // +0x11e
    uint8_t ucPreviousMeshLODLevel;           // +0x11f

    NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }
};

class NiTriIntersect
{
public:
    NiTriIntersect(NiPoint3* apkP[3], const NiPoint3& rkV0, NiPoint3* apkQ[3], const NiPoint3& rkV1);
    bool Test(float fTMax);

    float m_afState[152];  // intersection workspace, layout not recovered
};

namespace NiCollisionGroup
{
    enum { CONTINUE_COLLISIONS = 0 };
}

namespace NiCollisionUtils
{
int TriTriTestIntersect(float fTime, NiAVObject* pkGeom1, NiAVObject* pkGeom2, bool& bCollision);

// src: PC_PDB_2019 0x141be1580
int TriTriTestIntersect(float fTime, NiAVObject* pkGeom1, NiAVObject* pkGeom2, bool& bCollision)
{
    NiCollisionData* pkData1 = (NiCollisionData*)pkGeom1->GetCollisionObject();
    NiCollisionData* pkData2 = (NiCollisionData*)pkGeom2->GetCollisionObject();
    if (!pkData1 || !pkData2)
        return NiCollisionGroup::CONTINUE_COLLISIONS;

    unsigned short usTris1 = pkData1->GetActiveTriangleCount();
    unsigned short usTris2 = pkData2->GetActiveTriangleCount();

    for (unsigned short i = 0; i < usTris1; i++)
    {
        for (unsigned short j = 0; j < usTris2; j++)
        {
            NiPoint3* apkP[3];
            if (!pkData1->GetWorldTriangle(i, apkP[0], apkP[1], apkP[2]))
                continue;

            NiPoint3* apkQ[3];
            if (!pkData2->GetWorldTriangle(j, apkQ[0], apkQ[1], apkQ[2]))
                continue;

            NiTriIntersect kTI(apkP, pkData1->GetWorldVelocity(), apkQ, pkData2->GetWorldVelocity());
            if (kTI.Test(fTime))
            {
                bCollision = true;
                return NiCollisionGroup::CONTINUE_COLLISIONS;
            }
        }
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
}
}   // namespace ns_NiCollisionUtils_TriTriTestIntersect

// @f4 0x141be16f0  gamebryo/corelibs/nicollision/NiCollisionUtils.cpp:181
namespace ns_NiCollisionUtils_TriTriFindIntersect {
class NiAVObject;

class NiCollisionGroup
{
public:
    enum
    {
        CONTINUE_COLLISIONS = 0,
        TERMINATE_COLLISIONS = 1,
        BREAKOUT_COLLISIONS = 2
    };

    class Intersect
    {
    public:
        NiAVObject* pkRoot0;      // +0x0
        NiAVObject* pkRoot1;      // +0x8
        NiAVObject* pkObj0;       // +0x10
        NiAVObject* pkObj1;       // +0x18
        float fTime;              // +0x20
        NiPoint3 kPoint;          // +0x24
        NiPoint3 kNormal0;        // +0x30
        NiPoint3 kNormal1;        // +0x3c
        const NiPoint3** appkTri1; // +0x48
        const NiPoint3** appkTri2; // +0x50
    };
};


class NiCollisionData
{
public:
    enum PropagationMode
    {
        PROPAGATE_ON_SUCCESS,
        PROPAGATE_ON_FAILURE,
        PROPAGATE_ALWAYS,
        PROPAGATE_NEVER
    };

    bool GetWorldTriangle(unsigned short usTriangle, NiPoint3*& pkP0, NiPoint3*& pkP1, NiPoint3*& pkP2);
    int FindCollisionProcessing(NiCollisionGroup::Intersect& kIntr, PropagationMode ePropagationMode1,
        PropagationMode ePropagationMode2);

    void* vtbl;                       // +0x0
    uint32_t m_uiRefCount;            // +0x8
    NiAVObject* m_pkSceneObject;      // +0x10
    uint64_t unk18;
    uint32_t m_kLocalVelocity_z;
    NiPoint3 m_kWorldVelocity;        // +0x24
    PropagationMode m_ePropagationMode; // +0x30
    uint32_t m_eCollisionMode;
    uint64_t m_pkModelABV;
    uint64_t m_pkWorldABV;
    uint64_t m_pkOBBRoot;
    uint64_t m_pfnCollideCallback;
    uint64_t m_pvCollideCallbackData;
    uint64_t m_pkWorldVertex;
    uint64_t m_pkWorldNormal;
    uint32_t unk70;
    unsigned short m_usNumTriangles;     // +0x74
};

template <class T> class NiPointer
{
public:
    T* m_pObject;
};

class NiAVObject
{
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    NiPointer<NiCollisionObject> m_spCollisionObject; // +0x100
};

class NiTriIntersect
{
public:
    NiTriIntersect(NiPoint3** const apkP, const NiPoint3& kV0, NiPoint3** const apkQ, const NiPoint3& kV1);
    bool Find(float fTMax, float& fTime, NiPoint3& kIntr, bool bCalcNormals, NiPoint3* pkNormal0,
        NiPoint3* pkNormal1);

    uint8_t m_aucData[0x260];
};

namespace NiCollisionUtils
{
int TriTriFindIntersect(float fTime, NiAVObject* pkGeom1, NiAVObject* pkGeom2, bool bCalcNormals,
    NiCollisionGroup::Intersect& kIntr, bool& bCollision);
}

// src: PC_PDB_2019 0x141be16f0
int NiCollisionUtils::TriTriFindIntersect(float fTime, NiAVObject* pkGeom1, NiAVObject* pkGeom2, bool bCalcNormals,
    NiCollisionGroup::Intersect& kIntr, bool& bCollision)
{
    NiCollisionData* pkData1 = (NiCollisionData*)pkGeom1->m_spCollisionObject.m_pObject;
    NiCollisionData* pkData2 = (NiCollisionData*)pkGeom2->m_spCollisionObject.m_pObject;
    if (!pkData1 || !pkData2)
        return NiCollisionGroup::CONTINUE_COLLISIONS;

    unsigned short usTris1 = pkData1->m_usNumTriangles;
    unsigned short usTris2 = pkData2->m_usNumTriangles;
    for (unsigned short i = 0; i < usTris1; i++)
    {
        for (unsigned short j = 0; j < usTris2; j++)
        {
            NiPoint3* apkP[3];
            if (!pkData1->GetWorldTriangle(i, apkP[0], apkP[1], apkP[2]))
                continue;

            NiPoint3* apkQ[3];
            if (!pkData2->GetWorldTriangle(j, apkQ[0], apkQ[1], apkQ[2]))
                continue;

            NiTriIntersect kTI(apkP, pkData1->m_kWorldVelocity, apkQ, pkData2->m_kWorldVelocity);
            if (kTI.Find(fTime, kIntr.fTime, kIntr.kPoint, bCalcNormals, &kIntr.kNormal0, &kIntr.kNormal1))
            {
                kIntr.appkTri1 = (const NiPoint3**)apkP;
                kIntr.appkTri2 = (const NiPoint3**)apkQ;
                bCollision = true;

                int iRet = pkData1->FindCollisionProcessing(kIntr, pkData1->m_ePropagationMode,
                    pkData2->m_ePropagationMode);
                if (iRet == NiCollisionGroup::TERMINATE_COLLISIONS)
                    return NiCollisionGroup::TERMINATE_COLLISIONS;
                if (iRet == NiCollisionGroup::BREAKOUT_COLLISIONS)
                    return NiCollisionGroup::CONTINUE_COLLISIONS;
            }
        }
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
}   // namespace ns_NiCollisionUtils_TriTriFindIntersect

// @f4 0x141be18d0  gamebryo/corelibs/nicollision/NiCollisionUtils.cpp:234
namespace ns_NiCollisionUtils_TriToBndVolTestIntersect {
struct NiPoint3 {
  float x, y, z;
  void set(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
struct NiTransform {
  struct Row {
    float x, y, z, w;
    void set(const Row &v) {
      x = v.x;
      y = v.y;
      z = v.z;
      w = v.w;
    }
  };
  Row m_Rotate[3];
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform() : m_fScale(1.0f) {}
  void set(const NiTransform &other) {
    m_Rotate[0].set(other.m_Rotate[0]);
    m_Rotate[1].set(other.m_Rotate[1]);
    m_Rotate[2].set(other.m_Rotate[2]);
    m_Translate.set(other.m_Translate);
    m_fScale = other.m_fScale;
  }
};
struct CollisionVolume;
struct VolumeMethods {
  void (*precedingMethods[5])();
  void (*update)(CollisionVolume *, CollisionVolume *,
                 const NiTransform &);
};
struct CollisionVolume {
  const VolumeMethods *methods;
};
struct CollisionData {
  char baseFields[0x24];
  NiPoint3 velocity;
  int propagation;
  unsigned mode;
  CollisionVolume *modelVolume, *worldVolume;
  char geometry[0x18];
  void *vertices;
  char vertexInfo[0xc];
  unsigned short triangleCount;
};
struct NiAVObject {
  char baseFields[0x70];
  NiTransform m_kWorld;
  char properties[0x50];
  CollisionData *m_spCollisionObject;
};
struct TriangleView {
  const NiPoint3 *a, *b, *c;
};
extern void NiCollisionData_CreateWorldVertices(CollisionData *);
extern void NiCollisionData_UpdateWorldVertices(CollisionData *);
extern bool NiCollisionData_GetWorldTriangle(CollisionData *, unsigned short,
                          const NiPoint3 *&, const NiPoint3 *&,
                          const NiPoint3 *&);
extern bool NiBoundingVolume_TestTriIntersect(float, CollisionVolume *, const NiPoint3 &,
                          const NiPoint3 *, const NiPoint3 *,
                          const NiPoint3 *, const NiPoint3 &);
extern int NiCollisionData_TestCollisionProcessing(CollisionData *, int, int);

bool NiCollisionUtils_TriToBndVolTestIntersect(float fTime, NiAVObject *pkTBG, NiAVObject *pkOther,
                  bool &bCollision) {
  CollisionData *pkData1 = pkTBG->m_spCollisionObject;
  CollisionData *pkData2 = pkOther->m_spCollisionObject;
  CollisionData *pkTriData;
  CollisionData *solid;
  NiTransform kTrans;
  if (pkData1->mode > 1) {
    pkTriData = pkData2;
    solid = pkData1;
    kTrans.set(pkTBG->m_kWorld);
  } else {
    pkTriData = pkData1;
    solid = pkData2;
    kTrans.set(pkOther->m_kWorld);
  }
  if (!solid->modelVolume)
    return false;
  if (!pkTriData->vertices)
    NiCollisionData_CreateWorldVertices(pkTriData);
  NiCollisionData_UpdateWorldVertices(pkTriData);
  CollisionVolume *pkB2 = solid->worldVolume;
  pkB2->methods->update(pkB2, solid->modelVolume, kTrans);
  int count = pkTriData->triangleCount;
  for (unsigned short i = 0; i < count; ++i) {
    TriangleView apkVerts;
    if (NiCollisionData_GetWorldTriangle(pkTriData, i, apkVerts.a, apkVerts.b, apkVerts.c) &&
        NiBoundingVolume_TestTriIntersect(fTime, pkB2, solid->velocity, apkVerts.a, apkVerts.b,
                      apkVerts.c, pkTriData->velocity)) {
      bCollision = true;
      int iRet =
          NiCollisionData_TestCollisionProcessing(pkTriData, pkTriData->propagation, solid->propagation);
      if (iRet == 1)
        return true;
    }
  }
  return false;
}
}   // namespace ns_NiCollisionUtils_TriToBndVolTestIntersect

// @f4 0x141be1be0  gamebryo/corelibs/nicollision/NiCollisionUtils.cpp:308
namespace ns_NiCollisionUtils_TriToBndVolFindIntersect {
struct NiPoint3 {
  float x, y, z;
  void set(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
struct NiTransform {
  struct Row {
    float x, y, z, w;
    void set(const Row &v) {
      x = v.x;
      y = v.y;
      z = v.z;
      w = v.w;
    }
  };
  Row m_Rotate[3];
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform() : m_fScale(1.0f) {}
  void set(const NiTransform &other) {
    m_Rotate[0].set(other.m_Rotate[0]);
    m_Rotate[1].set(other.m_Rotate[1]);
    m_Rotate[2].set(other.m_Rotate[2]);
    m_Translate.set(other.m_Translate);
    m_fScale = other.m_fScale;
  }
};
struct CollisionVolume;
struct VolumeMethods {
  void (*precedingMethods[5])();
  void (*update)(CollisionVolume *, CollisionVolume *,
                 const NiTransform &);
};
struct CollisionVolume {
  const VolumeMethods *methods;
};
struct CollisionData {
  char baseFields[0x24];
  NiPoint3 velocity;
  int propagation;
  unsigned mode;
  CollisionVolume *modelVolume, *worldVolume;
  char geometry[0x18];
  void *vertices;
  char vertexInfo[0xc];
  unsigned short triangleCount;
};
struct NiAVObject {
  char baseFields[0x70];
  NiTransform m_kWorld;
  char properties[0x50];
  CollisionData *m_spCollisionObject;
};
struct TriangleView {
  const NiPoint3 *a, *b, *c;
};
struct Intersect {
  char objects[0x20];
  float fTime;
  NiPoint3 kPoint, kNormal0, kNormal1;
  TriangleView *appkTri1, *appkTri2;
};
extern void NiCollisionData_CreateWorldVertices(CollisionData *);
extern void NiCollisionData_UpdateWorldVertices(CollisionData *);
extern bool NiCollisionData_GetWorldTriangle(CollisionData *, unsigned short,
                          const NiPoint3 *&, const NiPoint3 *&,
                          const NiPoint3 *&);
extern bool NiBoundingVolume_FindTriIntersect(float, CollisionVolume *, const NiPoint3 &,
                          const NiPoint3 *, const NiPoint3 *,
                          const NiPoint3 *, const NiPoint3 &,
                          float &, NiPoint3 &, bool, NiPoint3 &,
                          NiPoint3 &);
extern int NiCollisionData_FindCollisionProcessing(CollisionData *, Intersect &, int, int);

int NiCollisionUtils_TriToBndVolFindIntersect(float fTime, NiAVObject *pkTBG, NiAVObject *pkOther,
                  bool bCalcNormals, Intersect &kIntr, bool &bCollision) {
  CollisionData *pkData1 = pkTBG->m_spCollisionObject;
  CollisionData *secondData = pkOther->m_spCollisionObject;
  CollisionData *pkTriData;
  CollisionData *pkABVData;
  NiTransform kTrans;
  if (pkData1->mode > 1) {
    pkTriData = secondData;
    pkABVData = pkData1;
    kTrans.set(pkTBG->m_kWorld);
  } else {
    pkTriData = pkData1;
    pkABVData = secondData;
    kTrans.set(pkOther->m_kWorld);
  }
  if (!pkABVData->modelVolume)
    return 0;
  if (!pkTriData->vertices)
    NiCollisionData_CreateWorldVertices(pkTriData);
  NiCollisionData_UpdateWorldVertices(pkTriData);
  CollisionVolume *pkB2 = pkABVData->worldVolume;
  pkB2->methods->update(pkB2, pkABVData->modelVolume, kTrans);
  int count = pkTriData->triangleCount;
  for (unsigned short i = 0; i < count; ++i) {
    TriangleView apkVerts;
    if (NiCollisionData_GetWorldTriangle(pkTriData, i, apkVerts.a, apkVerts.b, apkVerts.c) &&
        NiBoundingVolume_FindTriIntersect(fTime, pkB2, pkABVData->velocity, apkVerts.a, apkVerts.b,
                      apkVerts.c, pkTriData->velocity, kIntr.fTime, kIntr.kPoint,
                      bCalcNormals, kIntr.kNormal0, kIntr.kNormal1)) {
      if (pkTriData == pkData1)
        kIntr.appkTri1 = &apkVerts;
      else
        kIntr.appkTri2 = &apkVerts;
      bCollision = true;
      int iRet =
          NiCollisionData_FindCollisionProcessing(pkTriData, kIntr, pkTriData->propagation, pkABVData->propagation);
      if (iRet == 1)
        return 1;
      if (iRet == 2)
        break;
    }
  }
  return 0;
}
}   // namespace ns_NiCollisionUtils_TriToBndVolFindIntersect

// @f4 0x141be1f50  gamebryo/corelibs/nicollision/NiCollisionUtils.cpp:392
namespace ns_NiCollisionUtils_FindBoundIntersect {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3 operator-(const NiPoint3& other) const
    {
        NiPoint3 difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }

    float Dot(const NiPoint3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    float SqrLength() const { return x * x + y * y + z * z; }
};

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject {
public:
    const NiBound& GetWorldBound() const { return m_kWorldBound; }

private:
    unsigned char m_stateBeforeWorldBound[0xb0];
    NiBound m_kWorldBound;
};

namespace NiCollisionUtils {
    bool FindBoundIntersect(NiAVObject* object, const NiPoint3& origin, const NiPoint3& direction);
}

// src: PC_PDB_2019 0x141be1f50
bool NiCollisionUtils::FindBoundIntersect(NiAVObject* pkObj, const NiPoint3& kOrigin,
                                          const NiPoint3& kDir)
{
    const NiBound& bound = pkObj->GetWorldBound();
    const NiPoint3 offset = kOrigin - bound.m_kCenter;
    const float distance = offset.SqrLength() - bound.m_fRadius * bound.m_fRadius;
    if (!(distance > 0.0f))
        return true;

    const float b = kDir.Dot(offset);
    if (b >= 0.0f)
        return false;
    return b * b >= kDir.SqrLength() * distance;
}
}   // namespace ns_NiCollisionUtils_FindBoundIntersect
