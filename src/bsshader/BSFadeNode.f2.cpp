// Functions of bsshader/BSFadeNode in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSTArray.h"
#include <math.h>
#include "NiPoint3.h"
#include "NiTransform.h"
#include "types/NiPlane.h"
#include "types/NiCollisionObject.h"
#include "types/NiCamera.h"
#include "types/NiUpdateData.h"
#include "enums/ENUM_LOD_MULT.h"

// @f4 0x1427d0ba0  bsshader/BSFadeNode.cpp:584
namespace ns_BSFadeNode_OnVisible_NiCullingProcess {
class NiCullingProcess;
class NiBound {
public:
  int WhichSide(const NiPlane &plane) const;
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
};
extern bool BSPreCulledObjects_QEnabled();
struct NiFrustumPlanes {
  NiPlane m_akCullingPlanes[6];
  unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
  __forceinline bool Cull(const NiBound &bound) const {
    unsigned plane = 0;
    unsigned mask = 1;
    const unsigned active = m_uiActivePlanes;
    for (; plane < 6; ++plane, mask = (mask << 1) | (mask >> 31))
      if ((mask & active) && bound.WhichSide(m_akCullingPlanes[plane]) == 2)
        break;
    return plane != 6;
  }
};
class NiCamera;
struct NiRTTI {
  const char *name;
  const NiRTTI *base;
};
extern NiRTTI BSShaderAccumulator_ms_RTTI;
struct Accumulator;
struct AccumulatorMethods {
  void *referenceMethods[2];
  const NiRTTI *(*GetRTTI)(Accumulator *);
  void *accumulationMethods[41];
  void (*FinishFade)(Accumulator *);
};
struct Accumulator {
  AccumulatorMethods *methods;
};
class NiCullingProcess {
public:
  char visibleSet[0x18];
  const NiCamera *m_pkCamera;
  char m_kFrustum[0x1c];
  NiFrustumPlanes m_kPlanes;
  NiFrustumPlanes kCustomCullPlanes;
  bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag;
  char roomAndPortalData[0x190 - 0x11e];
  Accumulator *spAccumulator;
  char accumulationState[0x225 - 0x198];
  bool fadeActive;
};
class NiAVObject;
struct SceneMethods {
  void *objectMethods[57];
  void (*OnVisible)(NiAVObject *, NiCullingProcess &);
};
struct SceneBase { virtual ~SceneBase(); };
class NiAVObject : public SceneBase {
public:
  virtual ~NiAVObject();
  SceneMethods *Methods() const {
    return *reinterpret_cast<SceneMethods *const *>(this);
  }
  char sceneState[0x30 - 8];
  NiTransform m_kLocal, m_kWorld;
  NiBound m_kWorldBound;
  char previousWorldAndCollision[0x108 - 0xc0];
  struct Flags {
    unsigned __int64 bits;
    void Set(unsigned bit) { bits |= (1ull << bit); }
    void Clear(unsigned bit) { bits &= ~(1ull << bit); }
    bool Has(unsigned bit) const { return ((bits >> bit) & 1) != 0; }
  } m_uFlags;
  void *uiUserData;
  float fFadeAmount;
  unsigned char eMultType;
  char meshLodLevels[3];
};
class NiCamera : public NiAVObject {
public:
  char projection[0x194 - 0x120];
  float m_fLODAdjust;
  const NiPoint3 &GetWorldLocation() const { return m_kWorld.m_Translate; }
  float GetLODAdjust() const { return m_fLODAdjust; }
};
class NiNode : public NiAVObject {
public:
  char childState[0x20];
  virtual void OnVisible(NiCullingProcess &);
};

extern bool BSFadeNode_bDrawFadingEnabled, BSFadeNode_bFadeEnabled;
extern float BSFadeNode_fFadeDistanceOverride, BSShaderManager_St_fTimerValues_1, BSFadeNode_fFadeInTime, BSFadeNode_maxFadeIncrement;
extern int BSFadeNode_iFadeCounter;
class BSFadeNode : public NiNode {
public:
  struct FlattenedGeometryData {
    NiBound bound;
    NiAVObject *geometry;
    struct GeometryFlags {
      unsigned bits;
      bool Has(unsigned bit) const { return ((bits >> bit) & 1) != 0; }
    } flags;
  };
  struct FadeUpdateData {
    FadeUpdateData(const NiPoint3 &pos, float lod)
        : Pos(pos), fFadeAdjust(lod) {}
    NiPoint3 Pos;
    float fFadeAdjust;
  };
  char kLightData[40];
  struct GeometryArray : BSTArrayHeapAllocator, BSTArrayBase {
    FlattenedGeometryData *Get(unsigned i) {
      return static_cast<FlattenedGeometryData *>(data) + i;
    }
  } kGeomArray;
  char MergedGeomBounds[24];
  float fNearDistSqr, fFarDistSqr, fCurrentFade, fCurrentDecalFade,
      fBoundRadius, fTimeSinceUpdate;
  int iFrameCounter;
  float fPreviousMaxA;

protected:
  float ComputeFadeAmount(const FadeUpdateData &, float &);

public:
  void DetermineMeshLODLevel(float);
  bool UpdateFadeAmount(float, const FadeUpdateData &);
  virtual void OnVisible(NiCullingProcess &arCuller);
};
// src: PC_PDB_2019 0x1427d0ba0
void BSFadeNode::OnVisible(NiCullingProcess &arCuller) {
  if (!BSFadeNode_bDrawFadingEnabled ||
      (m_uFlags.Has(15) && fFadeAmount == 1.0f && fCurrentFade == 1.0f)) {
    NiNode::OnVisible(arCuller);
    return;
  }
  float fmaxA = fFadeAmount;
  bool bspecialAlphaGroup = false;
  if (!arCuller.m_bCameraRelatedUpdates) {
    if (m_uFlags.Has(37) && fmaxA > 0 && fmaxA != 1)
      bspecialAlphaGroup = true;
  } else if (eMultType == LOD_MULT_DISTANTLOD && BSFadeNode_fFadeDistanceOverride == -1.0f) {
    const NiCamera &cam = *arCuller.m_pkCamera;
    float fadjusteddist;
    ComputeFadeAmount(
        FadeUpdateData(cam.GetWorldLocation(), cam.GetLODAdjust()),
        fadjusteddist);
    if (m_uFlags.Has(12))
      DetermineMeshLODLevel(fadjusteddist);
    if (!BSFadeNode_bFadeEnabled) {
      fPreviousMaxA = 1;
      fCurrentDecalFade = 1;
      fCurrentFade = 1;
      m_uFlags.Set(37);
    }
    if (!m_uFlags.Has(37)) {
      float step = BSShaderManager_St_fTimerValues_1 / BSFadeNode_fFadeInTime;
      float fade = fCurrentFade + (step < BSFadeNode_maxFadeIncrement ? step : BSFadeNode_maxFadeIncrement);
      if (fade > 1)
        fade = 1;
      fCurrentFade = fade;
      if (fCurrentFade >= 1)
        m_uFlags.Set(37);
    }
    NiNode::OnVisible(arCuller);
    iFrameCounter = BSFadeNode_iFadeCounter;
    return;
  } else {
    const NiCamera &cam = *arCuller.m_pkCamera;
    bspecialAlphaGroup = UpdateFadeAmount(
        fmaxA, FadeUpdateData(cam.GetWorldLocation(), cam.GetLODAdjust()));
    iFrameCounter = BSFadeNode_iFadeCounter;
  }
  if (fCurrentFade <= 0 || fmaxA == 0)
    return;
  if (m_kWorldBound.m_iRadiusAsInt || m_uFlags.Has(11)) {
    const NiFrustumPlanes &kplanes = arCuller.m_kPlanes;
    unsigned count = kGeomArray.size;
    for (unsigned i = 0; i < count; ++i) {
      FlattenedGeometryData *geom = kGeomArray.Get(i);
      if (!geom || !geom->geometry || geom->flags.Has(0))
        continue;
      if (!geom->flags.Has(1) && !BSPreCulledObjects_QEnabled() && kplanes.Cull(geom->bound)) {
        if (arCuller.bUpdateAccumulateFlag)
          geom->geometry->m_uFlags.Clear(42);
      } else {
        geom->geometry->Methods()->OnVisible(geom->geometry, arCuller);
        if (arCuller.bUpdateAccumulateFlag)
          geom->geometry->m_uFlags.Set(42);
      }
    }
  }
  if (bspecialAlphaGroup) {
    Accumulator *acc = arCuller.spAccumulator;
    const NiRTTI *type = acc ? acc->methods->GetRTTI(acc) : 0;
    for (; type; type = type->base) {
      if (type == &BSShaderAccumulator_ms_RTTI) {
        acc = arCuller.spAccumulator;
        acc->methods->FinishFade(acc);
        return;
      }
    }
    arCuller.fadeActive = false;
  }
}
}   // namespace ns_BSFadeNode_OnVisible_NiCullingProcess

// @f4 0x1427d1000  bsshader/BSFadeNode.cpp:720
namespace ns_BSFadeNode_OnVisible_NiCamera {
struct FadeView {
  float x, y, z, fFadeAdjust;
};
struct NiCamera {
  char transform[0xa0];
  float x, y, z;
  char projection[0x194 - 0xac];
  float m_fLODAdjust;
};
struct ShadowSceneNode {
  char renderState[0x228];
  bool bAlwaysUpdateLights;
};
extern ShadowSceneNode *BSShaderManager_St[];
extern unsigned char BSShaderManager_St_cSceneGraph;
extern bool BSFadeNode_bDrawFadingEnabled, BSFadeNode_bFadeEnabled;
extern float BSShaderManager_St_fTimerValues_1, BSFadeNode_fFadeInTime, BSFadeNode_maxFadeIncrement, BSFadeNode_fFadeDistanceOverride;
extern int BSFadeNode_iFadeCounter;

// src: BSFadeNode fade fields and the camera-dependent fade update
class BSFadeNode {
public:
  char transformAndBoundCenter[0xbc];
  float worldBoundRadius;
  char previousTransform[0x108 - 0xc0];
  struct ObjectFlags {
    unsigned __int64 Flags;
    operator unsigned __int64() const { return Flags; }
    void operator|=(unsigned __int64 mask) { Flags |= mask; }
  } m_uFlags;
  char uiUserData[8];
  float fFadeAmount;
  signed char eMultType;
  char nodeData[0x1a0 - 0x11d];
  float fCurrentFade, fCurrentDecalFade, fBoundRadius, fTimeSinceUpdate;
  int iFrameCounter;
  float fPreviousMaxA;

  bool flag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  float ComputeFadeAmount(const FadeView &view, float &distance);
  void BSFadeNode_DetermineMeshLODLevel(float distance);
  bool UpdateFadeAmount(float maxAlpha, const FadeView &view);
  void ShadowSceneNode_UpdateQueuedObjectLightingStart(ShadowSceneNode *, unsigned, unsigned, bool, bool);
  void OnVisible(const NiCamera &camera, bool update);
};

void BSFadeNode::OnVisible(const NiCamera &aCamera, bool abLockLightAdd) {
  if (BSFadeNode_bDrawFadingEnabled && (!flag(15) || fFadeAmount != 1.0f ||
                        fCurrentFade != 1.0f || fCurrentDecalFade != 1.0f)) {
    float maxAlpha = fFadeAmount;
    if (flag(37) && fCurrentDecalFade < 1.0f) {
      if (flag(15)) {
        fCurrentDecalFade = 1.0f;
      } else {
        float step = BSShaderManager_St_fTimerValues_1 / BSFadeNode_fFadeInTime;
        float next =
            fCurrentDecalFade + (step < BSFadeNode_maxFadeIncrement ? step : BSFadeNode_maxFadeIncrement);
        if (next > 1.0f)
          next = 1.0f;
        fCurrentDecalFade = next;
      }
    }
    if (eMultType == 6 && BSFadeNode_fFadeDistanceOverride == -1.0f) {
      FadeView udData = {aCamera.x, aCamera.y, aCamera.z, aCamera.m_fLODAdjust};
      float fadjusteddist;
      ComputeFadeAmount(udData, fadjusteddist);
      if (fCurrentFade == 0.0f)
        fCurrentDecalFade = 0.0f;
      if (flag(12))
        BSFadeNode_DetermineMeshLODLevel(fadjusteddist);
      if (!BSFadeNode_bFadeEnabled) {
        fPreviousMaxA = 1.0f;
        fCurrentDecalFade = 1.0f;
        fCurrentFade = 1.0f;
        m_uFlags |= 1ull << 37;
      }
      if (!flag(37)) {
        float step = BSShaderManager_St_fTimerValues_1 / BSFadeNode_fFadeInTime;
        float next =
            fCurrentFade + (step < BSFadeNode_maxFadeIncrement ? step : BSFadeNode_maxFadeIncrement);
        if (next > 1.0f)
          next = 1.0f;
        fCurrentFade = next;
        if (fCurrentFade >= 1.0f)
          m_uFlags |= 1ull << 37;
      }
    } else {
      FadeView udData = {aCamera.x, aCamera.y, aCamera.z, aCamera.m_fLODAdjust};
      UpdateFadeAmount(maxAlpha, udData);
      if (fCurrentFade == 0.0f)
        fCurrentDecalFade = 0.0f;
    }
    iFrameCounter = BSFadeNode_iFadeCounter;
  }
  ShadowSceneNode *pssn = BSShaderManager_St[BSShaderManager_St_cSceneGraph];
  if (!flag(51) && (flag(33) || pssn->bAlwaysUpdateLights ||
                    (fCurrentFade < 1.0f && fCurrentFade > 0.0f))) {
    if (worldBoundRadius < 150.0f)
      ShadowSceneNode_UpdateQueuedObjectLightingStart(pssn, 0, 0, true, abLockLightAdd);
    else
      ShadowSceneNode_UpdateQueuedObjectLightingStart(pssn, 0, 0, false, abLockLightAdd);
  }
}
}   // namespace ns_BSFadeNode_OnVisible_NiCamera

// @f4 0x1427d1370  bsshader/BSFadeNode.cpp:486
namespace ns_BSFadeNode_UpdateFadeAmount {
struct FadeUpdateData {
  float Pos[3], fFadeAdjust;
};
extern float BSFadeNode_fFadeInTime, BSFadeNode_fFadeOutTime, BSFadeNode_fFadeInAlphaThreshold, BSFadeNode_fFadeOutAlphaThreshold,
    BSFadeNode_maxFadeIncrement;
extern float BSShaderManager_St_fTimerValues_1, BSFadeNode_fActorAlphaFadeSeconds;
extern int BSFadeNode_iFadeCounter;

// src: BSFadeNode runtime data and NiAVObject flags
class BSFadeNode {
public:
  char objectData[0x108];
  struct ObjectFlags {
    unsigned __int64 Flags;
    operator unsigned __int64() const { return Flags; }
    void operator|=(unsigned __int64 mask) { Flags |= mask; }
    void operator&=(unsigned __int64 mask) { Flags &= mask; }
  } m_uFlags;
  char fadeSettings[0xc];
  signed char eMultType;
  char nodeData[0x1a0 - 0x11d];
  float fCurrentFade, fCurrentDecalFade, fBoundRadius, fTimeSinceUpdate;
  int iFrameCounter;
  float fPreviousMaxA;

  bool flag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  float ComputeFadeAmount(const FadeUpdateData &view, float &distance);
  void BSFadeNode_DetermineMeshLODLevel(float distance);
  bool UpdateFadeAmount(float maxAlpha, const FadeUpdateData &view);
};

static inline float fadeStep(float duration) {
  float step = BSShaderManager_St_fTimerValues_1 / duration;
  return step < BSFadeNode_maxFadeIncrement ? step : BSFadeNode_maxFadeIncrement;
}

bool BSFadeNode::UpdateFadeAmount(float afMaxAlpha, const FadeUpdateData &arData) {
  float fadjusteddist = 0.0f;
  float ffadeperc = ComputeFadeAmount(arData, fadjusteddist);
  if (flag(12))
    BSFadeNode_DetermineMeshLODLevel(fadjusteddist);
  const unsigned __int64 visible = 1ull << 37;
  if (eMultType != 8 && iFrameCounter < BSFadeNode_iFadeCounter - 20 &&
      fBoundRadius < 600.0f) {
    if (ffadeperc > BSFadeNode_fFadeInAlphaThreshold ||
        (flag(37) && ffadeperc > BSFadeNode_fFadeOutAlphaThreshold)) {
      fPreviousMaxA = 1.0f;
      fCurrentDecalFade = 1.0f;
      fCurrentFade = 1.0f;
      m_uFlags |= visible;
    } else {
      fCurrentFade = 0.0f;
      fCurrentDecalFade = 0.0f;
      fPreviousMaxA = 1.0f;
      m_uFlags &= ~visible;
    }
  }
  if ((!flag(38) && flag(37) && afMaxAlpha != 1.0f) || fPreviousMaxA != 1.0f) {
    if (eMultType == 3 && afMaxAlpha <= 1.0f) {
      fCurrentFade = afMaxAlpha;
    } else {
      float fstep = fadeStep(BSFadeNode_fActorAlphaFadeSeconds);
      if (afMaxAlpha > 1.5f) {
        fCurrentFade = afMaxAlpha - 2.0f;
      } else if (afMaxAlpha < fPreviousMaxA) {
        float next = fPreviousMaxA - fstep;
        fCurrentFade = next > afMaxAlpha ? next : afMaxAlpha;
      } else {
        float next = fPreviousMaxA + fstep;
        fCurrentFade = next < afMaxAlpha ? next : afMaxAlpha;
      }
    }
    fPreviousMaxA = fCurrentFade;
    return true;
  }
  if (!flag(38) && ((!flag(37) && ffadeperc > BSFadeNode_fFadeInAlphaThreshold) ||
                    (fCurrentFade > 0.0f && fCurrentFade < 1.0f &&
                     ffadeperc > BSFadeNode_fFadeOutAlphaThreshold))) {
    float next = fCurrentFade + fadeStep(BSFadeNode_fFadeInTime);
    if (next > 1.0f)
      next = 1.0f;
    fCurrentFade = next;
    if (fCurrentFade >= 1.0f)
      m_uFlags |= visible;
  } else if ((flag(37) && (flag(38) || ffadeperc < BSFadeNode_fFadeOutAlphaThreshold)) ||
             (fCurrentFade > 0.0f && fCurrentFade < 1.0f &&
              (flag(38) || ffadeperc < BSFadeNode_fFadeInAlphaThreshold))) {
    float next = fCurrentFade - fadeStep(BSFadeNode_fFadeOutTime);
    if (next < 0.0f)
      next = 0.0f;
    fCurrentFade = next;
    if (fCurrentFade <= 0.0f)
      m_uFlags &= ~visible;
  }
  return false;
}
}   // namespace ns_BSFadeNode_UpdateFadeAmount

// @f4 0x1427d1660  bsshader/BSFadeNode.cpp:1157
namespace ns_BSFadeNode_DetermineMeshLODLevel {
struct NiTFlags_unsigned___int64_NiAVObject { unsigned __int64 Flags; void clear(unsigned __int64 bit) { Flags &= ~bit; } void set(unsigned __int64 bit) { Flags |= bit; } };
struct NiAVObject {
    unsigned char transformsAndBound[0x100];
    NiCollisionObject* collisionObject;
    NiTFlags_unsigned___int64_NiAVObject flags;
    void* userData;
    float fadeAmount;
    unsigned char multType;
    unsigned char meshLODFadingLevel;
    unsigned char currentMeshLODLevel;
    unsigned char previousMeshLODLevel;

};

struct NiNode : NiAVObject {
    unsigned char children[0x18];
    unsigned int dirtyState;
    float meshLODFadeAmount;
};
struct BSFadeNode : NiNode {
    unsigned char lightsAndGeometry[0x58];
    float fNearDistSqr;
    float fFarDistSqr;
    float fCurrentFade;
    float fCurrentDecalFade;
    float fBoundRadius;
    float fTimeSinceUpdate;
    int iFrameCounter;
    void DetermineMeshLODLevel(float distance);
};

extern bool BSFadeNode_bFadeEnabled;
extern bool BSFadeNode_bMeshLODEnabled;
extern int BSFadeNode_iFadeCounter;
extern float BSShaderManager_St_fTimerValues_1;
extern float BSFadeNode_fMeshLODFadeTime;
extern void BSFadeNode_GetMeshLODFadeDistances(BSFadeNode*, float&, float&);

void BSFadeNode::DetermineMeshLODLevel(float afDist)
{
    const bool ismeshlodfading = iFrameCounter >= BSFadeNode_iFadeCounter - 20 && BSFadeNode_bFadeEnabled && BSFadeNode_bMeshLODEnabled;
    previousMeshLODLevel = currentMeshLODLevel;
    flags.clear(0x80000000ULL);

    unsigned char ucnewMeshLODLevel = currentMeshLODLevel;
    if (!BSFadeNode_bMeshLODEnabled) {
        ucnewMeshLODLevel = 3;
    } else if ((meshLODFadingLevel == 2 && (fCurrentFade == 1.0f || !ismeshlodfading)) || !BSFadeNode_bFadeEnabled) {
        float flevel1dist = 0.0f;
        float flevel2dist = 0.0f;
        BSFadeNode_GetMeshLODFadeDistances(this, flevel1dist, flevel2dist);
        ucnewMeshLODLevel = afDist > flevel1dist ? 1 : afDist > flevel2dist ? 2 : 3;
    }

    if (ismeshlodfading) {
        if (meshLODFadingLevel > 2) {
            meshLODFadingLevel = 3;
            float meshLODFadeAmount = this->meshLODFadeAmount + BSShaderManager_St_fTimerValues_1 / BSFadeNode_fMeshLODFadeTime;
            if (meshLODFadeAmount > 1.0f)
                meshLODFadeAmount = 1.0f;
            this->meshLODFadeAmount = meshLODFadeAmount;
            if (this->meshLODFadeAmount == 1.0f) {
                flags.set(0x80000000ULL);
                ++currentMeshLODLevel;
                meshLODFadingLevel = 2;
            }
        } else if (meshLODFadingLevel < 2) {
            meshLODFadingLevel = 1;
            float meshLODFadeAmount = this->meshLODFadeAmount - BSShaderManager_St_fTimerValues_1 / BSFadeNode_fMeshLODFadeTime;
            if (meshLODFadeAmount < 0.0f)
                meshLODFadeAmount = 0.0f;
            this->meshLODFadeAmount = meshLODFadeAmount;
            if (this->meshLODFadeAmount == 0.0f) {
                flags.set(0x80000000ULL);
                meshLODFadingLevel = 2;
            }
        } else if (previousMeshLODLevel < ucnewMeshLODLevel) {
            flags.set(0x80000000ULL);
            meshLODFadingLevel = 4;
            this->meshLODFadeAmount = 0.0f;
        } else if (previousMeshLODLevel > ucnewMeshLODLevel) {
            flags.set(0x80000000ULL);
            meshLODFadingLevel = 0;
            this->meshLODFadeAmount = 1.0f;
            currentMeshLODLevel = ucnewMeshLODLevel;
        }
    } else {
        currentMeshLODLevel = ucnewMeshLODLevel;
        meshLODFadingLevel = 2;
    }
}
}   // namespace ns_BSFadeNode_DetermineMeshLODLevel

// @f4 0x1427d1970  bsshader/BSFadeNode.cpp:830
namespace ns_BSFadeNode_UpdateSelectedDownwardPass {

struct BSFadeNode
{
    unsigned char pad0[0x108];
    union
    {
        unsigned __int64 m_uFlags;
        struct
        {
            unsigned __int64 unusedBits : 29;
            unsigned __int64 keepMergedBounds : 1;
            unsigned __int64 upperBits : 34;
        };
    };
    unsigned char pad110[0x18];
    void** m_kChildren_m_pBase;
    unsigned char pad130[2];
    unsigned short m_kChildren_m_usSize;
    unsigned char pad134[0x44];
    unsigned int kGeomArray_iSize;
    unsigned char pad17C[0x30];
    float fTimeSinceUpdate;
};

extern unsigned char BSFadeNode_bFadeEnabled;
extern unsigned __int64 BSFadeNode_pApplicationDefinedFrustrumTest;

void NiControllerManager_GetNiControllerManager(void* node);
void NiNode_UpdateSelectedDownwardPass(BSFadeNode* actor, NiUpdateData* data, unsigned int flags);
void BSFadeNode_MergeWorldBounds(BSFadeNode* actor);
void BSFadeNode_ComputeGeomArray(BSFadeNode* actor);
void BSFadeNode_ClearGeomArray(BSFadeNode* actor);

void BSFadeNode_UpdateSelectedDownwardPass(BSFadeNode* actor, NiUpdateData* arUpdateData, unsigned int aFlags)
{
    ++arUpdateData->FadeNodeDepth;

    if (BSFadeNode_bFadeEnabled == 0)
    {
        actor->fTimeSinceUpdate = arUpdateData->fTime;
        bool btestFrustum = 0.0f < arUpdateData->fTime;
        if (btestFrustum)
        {
            if (BSFadeNode_pApplicationDefinedFrustrumTest != 0)
                btestFrustum = reinterpret_cast<int (*)(BSFadeNode*)>(BSFadeNode_pApplicationDefinedFrustrumTest)(actor) == 0;
            if (btestFrustum)
            {
                void* pchild = actor->m_kChildren_m_usSize <= 0 ? 0 : actor->m_kChildren_m_pBase[0];
                NiControllerManager_GetNiControllerManager(pchild);
            }
        }
    }

    unsigned int third = aFlags;
    if (arUpdateData->FadeNodeDepth == 1)
    {
        arUpdateData->RenderObjects = 0;
        NiNode_UpdateSelectedDownwardPass(actor, arUpdateData, third);
        if (((unsigned char)(arUpdateData->Flags >> 1) & 1) == 0)
        {
            unsigned int count = arUpdateData->RenderObjects;
            if (count == actor->kGeomArray_iSize &&
                ((unsigned char)(actor->m_uFlags >> 29) & 1) == 0)
            {
                BSFadeNode_MergeWorldBounds(actor);
            }
            else if (count != 0)
            {
                BSFadeNode_ComputeGeomArray(actor);
            }
            else
            {
                BSFadeNode_ClearGeomArray(actor);
                BSFadeNode_MergeWorldBounds(actor);
            }
        }
    }
    else
    {
        NiNode_UpdateSelectedDownwardPass(actor, arUpdateData, third);
    }

    if (arUpdateData->FadeNodeDepth == 1)
    {
        if (((unsigned char)(arUpdateData->Flags >> 0x15) & 1) != 0)
            actor->m_uFlags |= 0x200000000ull;
        else
            actor->m_uFlags &= 0xfffffffdffffffffull;
        arUpdateData->Flags &= 0xffdfffff;
    }
    --arUpdateData->FadeNodeDepth;
}
}   // namespace ns_BSFadeNode_UpdateSelectedDownwardPass

// @f4 0x1427d1c20  bsshader/BSFadeNode.cpp:977
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSFadeNode_ShouldUpdate {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiCamera: m_fLODAdjust at 0x194; the world translation at 0xa0 from its use)
class NiCamera
{
public:
    char cData00[0xa0];
    NiPoint3 m_kWorld_m_Translate;     // 0xa0
    char cDataAC[0x194 - 0xac];
    float m_fLODAdjust;           // 0x194
};

extern float BSFadeNode_pfFadeOutMultiplierA[];   // the fade distance divisor of each fade type
extern float BSFadeNode_fDistanceMultiplier;     // the far distance multiplier

// src: PC_PDB_2019 (BSFadeNode: fFarDistSqr at 0x19c; the NiAVObject members before it from their use)
class BSFadeNode
{
public:
    bool ShouldUpdate(NiCamera* apCamera, float afDistMult);
    bool GetFlag(unsigned int auiBit) const { return (m_uFlags >> auiBit) & 1; }

    char cData00[0xa0];
    NiPoint3 m_kWorld_m_Translate;     // 0xa0
    char cDataAC[0x108 - 0xac];
    unsigned __int64 m_uFlags;     // 0x108
    char cData110[0x11c - 0x110];
    unsigned char eMultType;     // 0x11c
    char cData11D[0x19c - 0x11d];
    float fFarDistSqr;            // 0x19c
};

// The square root of a squared length.
inline float SquareRoot(float afValue)
{
    return sqrtf(afValue);
}

// src: PC_PDB_2019 0x1427d1c20
bool BSFadeNode::ShouldUpdate(NiCamera* apCamera, float afDistMult)
{
    if (!GetFlag(15))
    {
        float fLODAdjust = apCamera->m_fLODAdjust;
        switch (eMultType)
        {
        case 3:
        case 6:
        case 9:
            fLODAdjust /= BSFadeNode_pfFadeOutMultiplierA[eMultType];
            break;
        }
        const NiPoint3 kDiff = m_kWorld_m_Translate - apCamera->m_kWorld_m_Translate;
        const float fRawDistance = SquareRoot(kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z) * afDistMult;
        const float fDistance = fRawDistance > 0.0f ? fRawDistance : 0.0f;
        if (BSFadeNode_fDistanceMultiplier * fFarDistSqr >= fDistance * fLODAdjust)
            return true;
        return false;
    }
    return true;
}
}   // namespace ns_BSFadeNode_ShouldUpdate
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1427d1cf0  bsshader/BSFadeNode.cpp:802
extern int32_t BSFadeNode_iMinNearDistance_uValue_str;

struct Object
{
    uint8_t pad0[0x198u];
    float fNearDistSqr;
    float fFarDistSqr;
    void BSFadeNode_SetRange(float afNearDist, float afFarDist);
};

void Object::BSFadeNode_SetRange(float afNearDist, float afFarDist)
{
    float minDist = (float)BSFadeNode_iMinNearDistance_uValue_str;

    if (afNearDist < minDist)
    {
        float farLimit = 2.0f * minDist;

        this->fNearDistSqr = minDist;

        if (afFarDist < farLimit)
            this->fFarDistSqr = farLimit;
        else
            this->fFarDistSqr = afFarDist;
    }
    else
    {
        this->fNearDistSqr = afNearDist;
        this->fFarDistSqr = afFarDist;
    }
}

// @f4 0x1427d1d50  bsshader/BSFadeNode.cpp:1025
namespace ns_BSFadeNode_CheckFadeRadius {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
  NiPoint3 operator-(const NiPoint3 &o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};

class NiUpdateData {
public:
  NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
  float fTime;
  NiCamera* pCamera;
  unsigned int Flags, RenderObjects, FadeNodeDepth;
};

class NiAVObject {};

class NiCamera {
public:
  char transform[0xa0];
  NiPoint3 m_kWorld_m_Translate;
  char projection[0x194 - 0xac];
  float m_fLODAdjust;
};

extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData);

extern bool BSFadeNode_bFadeEnabled;
extern float BSFadeNode_pfFadeOutMultiplierA[];
extern float BSFadeNode_fFadeOutAlphaThreshold, BSFadeNode_fDistanceMultiplier;
extern int BSFadeNode_iFadeCounter;

class BSFadeNode : public NiAVObject {
public:
  char transform[0xa0];
  NiPoint3 m_kWorld_m_Translate;
  char worldBound[0xbc - 0xac];
  float fWorldRadius;
  char previousTransform[0x108 - 0xc0];
  struct ObjectFlags {
    unsigned __int64 Flags;
    operator unsigned __int64() const { return Flags; }
    void operator|=(unsigned __int64 mask) { Flags |= mask; }
    void operator&=(unsigned __int64 mask) { Flags &= mask; }
  } m_uFlags;
  char userData[0x11c - 0x110];
  unsigned char eMultType;
  char nodeData[0x198 - 0x11d];
  float fNearDistSqr;
  float fFarDistSqr;
  float fCurrentFade;
  float fCurrentDecalFade;
  float fBoundRadius;
  float fTimeSinceUpdate;
  int iFrameCounter;
  float fPreviousMaxA;

  bool flag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  bool CheckFadeRadius(NiCamera *apCamera);
};

// src: PC_PDB_2019 0x1427d1d50
bool BSFadeNode::CheckFadeRadius(NiCamera *apCamera) {
  if (BSFadeNode_bFadeEnabled && !flag(15)) {
    if (fBoundRadius == 0.0f) {
      NiUpdateData upd;
      NiAVObject_Update(this, upd);
    }
    unsigned char type = eMultType;
    float fLODAdjust = apCamera->m_fLODAdjust;
    NiPoint3 kDiff = m_kWorld_m_Translate - apCamera->m_kWorld_m_Translate;
    float fmult = 1.0f;
    if (type >= 1 && type <= 10)
      fmult = BSFadeNode_pfFadeOutMultiplierA[type];
    if (type == 6) {
      fCurrentFade = 0.0f;
      fCurrentDecalFade = 0.0f;
      fPreviousMaxA = 1.0f;
      m_uFlags &= ~(1ull << 37);
    }
    fBoundRadius = fWorldRadius;
    type = eMultType;
    if (type == 1 || (type >= 4 && type <= 6))
      goto frame;
    if (fmult > 0.0f) {
      float fDist = kDiff.Length();
      float fScale = fLODAdjust / fmult;
      if (fDist < 0.0f)
        fDist = 0.0f;
      fDist *= fScale;
      float ftestNearDist = BSFadeNode_fDistanceMultiplier * fNearDistSqr;
      float ftestFarDist = BSFadeNode_fDistanceMultiplier * fFarDistSqr;
      if (fDist > ftestFarDist)
        goto fail;
      if (fDist > ftestNearDist) {
        float fFadePercent = 1.0f - (fDist - ftestNearDist) / (ftestFarDist - ftestNearDist);
        if (fFadePercent < BSFadeNode_fFadeOutAlphaThreshold)
          goto fail;
      }
    }
  }
  fPreviousMaxA = 1.0f;
  fCurrentDecalFade = 1.0f;
  fCurrentFade = 1.0f;
  m_uFlags |= 1ull << 37;
  return true;
frame:
  iFrameCounter = BSFadeNode_iFadeCounter;
fail:
  return false;
}
}   // namespace ns_BSFadeNode_CheckFadeRadius

// @f4 0x1427d2470  bsshader/BSFadeNode.cpp:1240
extern float fMeshLODLevel1FadeDist_uValue_str;
extern float BSFadeNode_fMeshLODLevel1Fade[];

void BSFadeNode_SetMeshLODLevel1Fade(float afFade, int aeType)
{
    float* slot = &BSFadeNode_fMeshLODLevel1Fade[aeType];
    if (afFade == -1.0f)
        afFade = fMeshLODLevel1FadeDist_uValue_str;
    *slot = afFade;
}

// @f4 0x1427d24a0  bsshader/BSFadeNode.cpp:1248
extern float fMeshLODLevel2FadeDist_uValue_str;
extern float BSFadeNode_fMeshLODLevel2Fade[];

void BSFadeNode_SetMeshLODLevel2Fade(float afFade, int aeType)
{
    float* slot = &BSFadeNode_fMeshLODLevel2Fade[aeType];
    if (afFade == -1.0f)
        afFade = fMeshLODLevel2FadeDist_uValue_str;
    *slot = afFade;
}

// @f4 0x1427d2530  bsshader/BSFadeNode.cpp:1257
extern "C" float fMeshLODFadeTimeDefault_uValue_str;
extern "C" float BSFadeNode_fMeshLODFadeTime;

extern "C" void BSFadeNode_SetMeshLODFadeTime(float afTime)
{
    float v = afTime;
    if (v == -1.0f) {
        v = fMeshLODFadeTimeDefault_uValue_str;
    }
    BSFadeNode_fMeshLODFadeTime = v;
    if (!(v > 0.0f)) {
        BSFadeNode_fMeshLODFadeTime = 0.001f;
    }
}

// @f4 0x1427d2710  bsshader/BSFadeNode.cpp:1295
namespace ns_BSFadeNode_ComputeFadeAmount {
extern float BSFadeNode_pfFadeOutMultiplierA[];   // fade distance multiplier per fade type
extern bool BSFadeNode_bFadeEnabled;      // fading enabled
extern float BSFadeNode_fDistanceMultiplier;     // fade distance scale
extern float BSFadeNode_fFadeDistanceOverride;     // forced fade value (-1 when unset)

// src: PC_PDB_2019 (BSFadeNode: a NiNode that fades with distance; the NiNode part is not declared here)
// src: Gamebryo (NiTFlags: a flag word with bit helpers)
class NiTFlags
{
public:
    void SetBit(bool abSet, uint64_t auiMask)
    {
        if (abSet)
            Flags |= auiMask;
        else
            Flags &= ~auiMask;
    }

    uint64_t Flags;
};

class BSFadeNode
{
public:
    struct FadeUpdateData
    {
        NiPoint3 Pos;         // 0x00
        float fFadeAdjust;    // 0x0c
    };

protected:
    float ComputeFadeAmount(const FadeUpdateData& arData, float& afDist);

    char cData000[0xb0];
    NiPoint3 m_kWorldBound_m_kCenter;  // 0xb0 (NiAVObject world bound)
    char cData0bc[0x108 - 0xbc];
    NiTFlags m_uFlags;             // 0x108
    char cData110[0x11c - 0x110];
    uint8_t eMultType;          // 0x11c
    char cData11d[0x198 - 0x11d];
    float fNearDistSqr;          // 0x198
    float fFarDistSqr;           // 0x19c
    float fCurrentFade;          // 0x1a0
    float fCurrentDecalFade;     // 0x1a4
    char cData1a8[0x1b4 - 0x1a8];
    float fPreviousMaxA;         // 0x1b4
    float fCurrentShaderLODLevel;    // 0x1b8
    float fPreviousShaderLODLevel;   // 0x1bc
};

// src: PC_PDB_2019 0x1427d2710
float BSFadeNode::ComputeFadeAmount(const FadeUpdateData& arData, float& afDist)
{
    const float fmult = BSFadeNode_pfFadeOutMultiplierA[eMultType];
    float ffadeadjust;
    if (fmult > 0.0f)
        ffadeadjust = arData.fFadeAdjust / fmult;
    else
    {
        ffadeadjust = 0.2f;
        if (eMultType != 6)
        {
            fPreviousMaxA = 1.0f;
            fCurrentDecalFade = 1.0f;
            fCurrentFade = 1.0f;
            m_uFlags.SetBit(true, 0x2000000000ULL);
        }
    }

    const float fDX = m_kWorldBound_m_kCenter.x - arData.Pos.x;
    const float fDY = m_kWorldBound_m_kCenter.y - arData.Pos.y;
    const float fDZ = m_kWorldBound_m_kCenter.z - arData.Pos.z;
    float fadjustedDist = sqrtf(fDY * fDY + fDX * fDX + fDZ * fDZ);
    afDist = fadjustedDist;

    fadjustedDist *= ffadeadjust;
    float fFade = 1.0f;
    const float ftestnear = BSFadeNode_fDistanceMultiplier * fNearDistSqr;
    if (fadjustedDist > ftestnear && BSFadeNode_bFadeEnabled)
        fFade = 1.0f - (fadjustedDist - ftestnear) / (BSFadeNode_fDistanceMultiplier * fFarDistSqr - ftestnear);

    fPreviousShaderLODLevel = fCurrentShaderLODLevel;
    fCurrentShaderLODLevel = fadjustedDist * (1.0f / 7200.0f);
    if (BSFadeNode_fFadeDistanceOverride != -1.0f)
        fCurrentShaderLODLevel = BSFadeNode_fFadeDistanceOverride;
    return fFade;
}
}   // namespace ns_BSFadeNode_ComputeFadeAmount

// @f4 0x1427d32d0  bsshader/BSFadeNode.h:296

struct TargetStruct
{
    uint8_t unk00[0x1a0];
    float fCurrentFade;
};

extern "C" bool BSFadeNode_QFading(TargetStruct* self)
{
    if (self->fCurrentFade > 0.0f && self->fCurrentFade < 1.0f)
    {
        return true;
    }

    return false;
}
