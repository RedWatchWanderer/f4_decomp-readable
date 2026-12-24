// Functions of bshavok/BSPistonController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141dce550
namespace ns_BSPistonController_ctor_NiAVObject_NiAVObject_BSConnectPoint_Parent {
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &rhs) {
    Set(rhs.x, rhs.y, rhs.z, rhs.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 entry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};

extern const NiTransform NiTransform_IDENTITY;

struct NiNode;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  char objectData[0x20];
  NiNode *parent;
  NiTransform local;
};
struct NiNode : NiAVObject {
  char worldAndBounds[0x128 - 0x70];
  NiAVObject **children;
};

struct PistonDispatch;
extern const PistonDispatch BSPistonController_vftable;
struct NiCollisionObject {
  const PistonDispatch *dispatch;
  unsigned refCount;
  NiAVObject *attachedObject;
  void NiCollisionObject_ctor_NiAVObject(NiAVObject *object);
};
struct PistonTarget;
struct PistonContext;

// src: RTTI for BSPistonController and the NiCollisionObject constructor
struct BSPistonController : NiCollisionObject {
  PistonTarget *target;
  PistonContext *context;
  float firstLength, secondLength;
  bool hasLengths;

  BSPistonController(NiAVObject *object, PistonTarget *target,
                     PistonContext *context);
};

BSPistonController::BSPistonController(NiAVObject *object, PistonTarget *target,
                                       PistonContext *context) {
  NiCollisionObject_ctor_NiAVObject(object);
  dispatch = &BSPistonController_vftable;
  this->target = target;
  this->context = context;
  firstLength = secondLength = 0.0f;
  hasLengths = false;
  if (!object)
    return;
  NiNode *node = object->IsNode();
  if (!node)
    return;
  if (NiNode *parent = object->parent) {
    parent->local.rotate = object->local.rotate;
    parent->local.translate = object->local.translate;
    parent->local.scale = object->local.scale;
    object->local = NiTransform_IDENTITY;
  }
  NiAVObject *first = node->children[0];
  if (!first)
    return;
  NiNode *firstNode = first->IsNode();
  if (!firstNode)
    return;
  NiAVObject *second = firstNode->children[0];
  if (second) {
    secondLength = fabsf(second->local.translate.x);
    firstLength = fabsf(first->local.translate.x);
    hasLengths = true;
  }
}
}   // namespace ns_BSPistonController_ctor_NiAVObject_NiAVObject_BSConnectPoint_Parent
