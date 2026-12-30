// Functions of bsmain/BSParentVelocityModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "types/NiPSysModifier.h"
#include "types/BSParentVelocityModifier.h"

// @f4 0x141cfc030
// src: PC_PDB_2019 0x141cfc030
// Parent-velocity particle modifier equality: the base modifier comparison
// must pass, then the damping values must be equal.




bool BSParentVelocityModifier::IsEqual(NiObject* pkObject)
{
    bool bResult = NiPSysModifier::IsEqual(pkObject);
    if (bResult)
        bResult = static_cast<BSParentVelocityModifier*>(pkObject)->fDamping == fDamping;
    return bResult;
}

// @f4 0x141cfc210
namespace ns_BSParentVelocityModifier_Update {
struct Point {
  float x, y, z;
  void operator=(const Point &other) {
    x = other.x;
    y = other.y;
    z = other.z;
  }
  Point() {}
  Point(const Point &b) : x(b.x), y(b.y), z(b.z) {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point operator+(const Point &b) const {
    return Point(x + b.x, y + b.y, z + b.z);
  }
  Point operator-(const Point &b) const {
    return Point(x - b.x, y - b.y, z - b.z);
  }
  Point operator*(float k) const { return Point(x * k, y * k, z * k); }
  Point operator/(float k) const {
    float inv = 1.0f / k;
    return Point(x * inv, y * inv, z * inv);
  }
  bool operator==(const Point &b) const {
    return x == b.x && y == b.y && z == b.z;
  }
};
extern const Point NiPoint3_ZERO;
struct ParentNode {
  char sceneData[160];
  Point position;
};
struct Emitter {
  char objectData[40];
  ParentNode *parent;
};
struct Particle {
  Point velocity;
  char state[20];
};
struct Particles {
  char header[20];
  unsigned short count;
  char simulation[122];
  Particle *data;
};
struct BSParentVelocityModifier;
struct VelocityModifierMethods {
  void *inherited[42];
  void (*reset)(BSParentVelocityModifier *);
};
struct BSParentVelocityModifier {
  VelocityModifierMethods *methods;
  char baseData[24];
  Emitter *emitter;
  char modifierData[8];
  float deltaTime, lastTime, scale;
  Point lastPosition, lastVelocity;
};

bool BSParentVelocityModifier_Update(BSParentVelocityModifier *self, float time,
                   Particles *particles) {
  if (particles->count) {
    ParentNode *parent = self->emitter->parent;
    if (!parent) {
      self->methods->reset(self);
      return true;
    }
    if (self->lastPosition == NiPoint3_ZERO) {
      self->lastVelocity = NiPoint3_ZERO;
      self->lastTime = time;
      self->lastPosition = parent->position;
    }
    unsigned count = particles->count;
    Point position = parent->position;
    float elapsed = time - self->lastTime;
    if (elapsed != 0.0f) {
      Point offset = (position - self->lastPosition) * self->scale;
      Point velocity = offset / elapsed;
      Point change = velocity - self->lastVelocity;
      if (!(change == NiPoint3_ZERO)) {
        Particle *particle = particles->data;
        while (count--) {
          particle->velocity = particle->velocity + change;
          ++particle;
        }
      }
      self->lastVelocity = velocity;
    }
    self->deltaTime = elapsed;
    self->lastTime = time;
    self->lastPosition = position;
  }
  return true;
}
}   // namespace ns_BSParentVelocityModifier_Update
