// Functions of bsmain/BSParentVelocityModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "types/NiPSysModifier.h"
#include "types/BSParentVelocityModifier.h"

// @f4 0x141cfc030  bsmain/BSParentVelocityModifier.cpp:232
// src: PC_PDB_2019 0x141cfc030
// Parent-velocity particle modifier equality: the base modifier comparison
// must pass, then the damping values must be equal.




bool BSParentVelocityModifier::IsEqual(NiObject* apObject)
{
    bool bres = NiPSysModifier::IsEqual(apObject);
    if (bres)
        bres = static_cast<BSParentVelocityModifier*>(apObject)->fDamping == fDamping;
    return bres;
}

// @f4 0x141cfc210  bsmain/BSParentVelocityModifier.cpp:78
namespace ns_BSParentVelocityModifier_Update {
struct NiPoint3 {
  float x, y, z;
  void operator=(const NiPoint3 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3 &b) : x(b.x), y(b.y), z(b.z) {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator+(const NiPoint3 &b) const {
    return NiPoint3(x + b.x, y + b.y, z + b.z);
  }
  NiPoint3 operator-(const NiPoint3 &b) const {
    return NiPoint3(x - b.x, y - b.y, z - b.z);
  }
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  NiPoint3 operator/(float k) const {
    float inv = 1.0f / k;
    return NiPoint3(x * inv, y * inv, z * inv);
  }
  bool operator==(const NiPoint3 &b) const {
    return x == b.x && y == b.y && z == b.z;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct NiNode {
  char sceneData[160];
  NiPoint3 m_kWorld_m_Translate;
};
struct NiParticleSystem {
  char objectData[40];
  NiNode *m_pkParent;
};
struct NiParticleInfo {
  NiPoint3 m_kVelocity;
  char state[20];
};
struct NiPSysData {
  char header[20];
  unsigned short m_usActive;
  char simulation[122];
  NiParticleInfo *m_pkParticleInfo;
};
struct BSParentVelocityModifier;
struct VelocityModifierMethods {
  void *inherited[42];
  void (*HandleReset)(BSParentVelocityModifier *);
};
struct BSParentVelocityModifier {
  VelocityModifierMethods *methods;
  char baseData[24];
  NiParticleSystem *emitter;
  char modifierData[8];
  float deltaTime, lastTime, scale;
  NiPoint3 lastPosition, lastVelocity;
};

bool BSParentVelocityModifier_Update(BSParentVelocityModifier *self, float afTime,
                   NiPSysData *apData) {
  if (apData->m_usActive) {
    NiNode *pParent = self->emitter->m_pkParent;
    if (!pParent) {
      self->methods->HandleReset(self);
      return true;
    }
    if (self->lastPosition == NiPoint3_ZERO) {
      self->lastVelocity = NiPoint3_ZERO;
      self->lastTime = afTime;
      self->lastPosition = pParent->m_kWorld_m_Translate;
    }
    unsigned I = apData->m_usActive;
    NiPoint3 pntCurrent = pParent->m_kWorld_m_Translate;
    float deltaTime = afTime - self->lastTime;
    if (deltaTime != 0.0f) {
      NiPoint3 offset = (pntCurrent - self->lastPosition) * self->scale;
      NiPoint3 currentVel = offset / deltaTime;
      NiPoint3 deltaVel = currentVel - self->lastVelocity;
      if (!(deltaVel == NiPoint3_ZERO)) {
        NiParticleInfo *pcurrentParticle = apData->m_pkParticleInfo;
        while (I--) {
          pcurrentParticle->m_kVelocity = pcurrentParticle->m_kVelocity + deltaVel;
          ++pcurrentParticle;
        }
      }
      self->lastVelocity = currentVel;
    }
    self->deltaTime = deltaTime;
    self->lastTime = afTime;
    self->lastPosition = pntCurrent;
  }
  return true;
}
}   // namespace ns_BSParentVelocityModifier_Update
