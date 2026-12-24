// Functions of bsmain/BSTestObjects in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <math.h>
#include <string.h>

// @f4 0x141cdef00
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSTestObjects_CreateBox_float_2 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS


class NiColorA {
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}

    float r;
    float g;
    float b;
    float a;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pkObject) {
        T* pkOld = m_pObject;
        if (pkOld != pkObject) {
            if (pkObject)
                pkObject->IncRefCount();
            m_pObject = pkObject;
            if (pkOld)
                pkOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BSTriShape;

class NiProperty : public NiRefObject {
public:
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void SetupGeometry(BSTriShape* apGeometry);
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

class BSTriShape : public NiAVObject {
public:
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    NiPointer<NiProperty> m_spShaderProperty;
};

class BSShaderResourceManager {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual BSTriShape* CreateTriShape(uint32_t auiNumTriangles, uint32_t auiNumVertices,
                                       const NiPoint3* apVertices, const NiPoint2* apUVs,
                                       const NiColorA* apColors, uint16_t* apIndices);
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual NiProperty* CreateEffectShaderProperty(bool abFlag1, bool abFlag2);
};

extern BSShaderResourceManager* IRendererResourceManager_pInstance;
extern const uint16_t Box_BSTestObjects_BSTestObjects_CreateBox[36];

class BSTestObjects {
public:
    static NiAVObject* CreateBox(const NiPoint3& arLeftCorner, const NiPoint3& arRightCorner,
                                 float afForwardDepth, float afBackwardDepth,
                                 float afUpwardHeight, float afDownwardHeight,
                                 const NiColorA* apLeftColor, const NiColorA* apRightColor);
};

// src: PC_PDB_2019 0x141cdef00
NiAVObject* BSTestObjects::CreateBox(const NiPoint3& arLeftCorner, const NiPoint3& arRightCorner,
                                     float afForwardDepth, float afBackwardDepth,
                                     float afUpwardHeight, float afDownwardHeight,
                                     const NiColorA* apLeftColor, const NiColorA* apRightColor)
{
    NiPoint3 kForward = (arLeftCorner - arRightCorner).Cross(NiPoint3(0.0f, 0.0f, 1.0f));
    kForward.z = 0.0f;
    // Q14: addition order for length computation in unitization
    float fLength = sqrtf(kForward.y * kForward.y + kForward.x * kForward.x);
    if (fLength > 1e-06f) {
        float fRecip = 1.0f / fLength;
        kForward *= fRecip;
    } else {
        kForward = NiPoint3(0.0f, 0.0f, 0.0f);
    }

    NiPoint3 kForwardOffset = kForward * afForwardDepth;
    NiPoint3 kBackwardOffset = -afBackwardDepth * kForward;
    NiPoint3 kUpOffset(0.0f, 0.0f, afUpwardHeight);
    NiPoint3 kDownOffset(0.0f, 0.0f, -afDownwardHeight);

    NiPoint3 vertices[8];
    vertices[0] = arRightCorner + kBackwardOffset + kUpOffset;
    vertices[1] = arRightCorner + kForwardOffset + kUpOffset;
    vertices[2] = arRightCorner + kBackwardOffset + kDownOffset;
    vertices[3] = arRightCorner + kForwardOffset + kDownOffset;
    vertices[4] = arLeftCorner + kBackwardOffset + kUpOffset;
    vertices[5] = arLeftCorner + kForwardOffset + kUpOffset;
    vertices[6] = arLeftCorner + kBackwardOffset + kDownOffset;
    vertices[7] = arLeftCorner + kForwardOffset + kDownOffset;

    NiColorA colors[8];
    if (apLeftColor || apRightColor) {
        if (!apLeftColor || !apRightColor) {
            if (!apLeftColor)
                apLeftColor = apRightColor;
            else
                apRightColor = apLeftColor;
        }

        colors[0] = *apRightColor;
        colors[1] = *apRightColor;
        colors[2] = *apRightColor;
        colors[3] = *apRightColor;
        colors[4] = *apLeftColor;
        colors[5] = *apLeftColor;
        colors[6] = *apLeftColor;
        colors[7] = *apLeftColor;
    }

    uint16_t* pusIndices = static_cast<uint16_t*>(MemoryManager::Instance().Allocate(sizeof(Box_BSTestObjects_BSTestObjects_CreateBox), 0, false));
    memcpy(pusIndices, Box_BSTestObjects_BSTestObjects_CreateBox, sizeof(Box_BSTestObjects_BSTestObjects_CreateBox));

    BSTriShape* pkShape = IRendererResourceManager_pInstance->CreateTriShape(
        12, 8, vertices, 0, (apLeftColor || apRightColor) ? colors : 0, pusIndices);
    NiProperty* pkProp = IRendererResourceManager_pInstance->CreateEffectShaderProperty(false, false);
    if (pkProp)
        pkProp->SetupGeometry(pkShape);
    pkShape->m_spShaderProperty = pkProp;
    return pkShape;
}
}   // namespace ns_BSTestObjects_CreateBox_float_2
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141cdf350
namespace ns_BSTestObjects_CreateTexturedBox {
struct NiPoint3 {
  float x, y, z;

  NiPoint3() {}
  NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  NiPoint3 cross(const NiPoint3 &p) const {
    return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
  }
  void normalize() {
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 1.0e-6f)
      *this = *this * (1.0f / length);
    else
      *this = NiPoint3(0, 0, 0);
  }
};

struct NiPoint2 {
  float u, v;
  NiPoint2() {}
  NiPoint2(float x, float y) : u(x), v(y) {}
};

struct NiColorA {
  float r, g, b, a;
  NiColorA() : r(0), g(0), b(0), a(0) {}
};

extern const unsigned short Box_BSTestObjects_BSTestObjects_CreateTexturedBox[36];

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
  void *destructor;
  void (*deleteThis)(NiProperty *);
  void *inherited[40];
  void (*attach)(NiProperty *, BSTriShape *);
};
struct NiProperty {
  const NiPropertyMethods *methods;
  long refCount;
};
struct BSEffectShaderProperty : NiProperty {};

struct NiPropertyPtr {
  NiProperty *value;

  NiPropertyPtr &operator=(NiProperty *next) {
    NiProperty *old = value;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->refCount);
      value = next;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        old->methods->deleteThis(old);
    }
    return *this;
  }
};
struct BSTriShape {
  char geometryData[0x130];
  NiPropertyPtr properties[2];
};

struct BSShaderResourceManager;
struct BSShaderResourceManagerMethods {
  void *destructor;
  void *createMesh;
  BSTriShape *(*createShape)(BSShaderResourceManager *, unsigned, unsigned,
                             const NiPoint3 *, const NiPoint2 *,
                             const NiColorA *, unsigned short *);
  void *inherited[39];
  BSEffectShaderProperty *(*createEffectProperty)(BSShaderResourceManager *,
                                                  bool, bool);
};
struct BSShaderResourceManager {
  const BSShaderResourceManagerMethods *methods;
};
extern BSShaderResourceManager *IRendererResourceManager_pInstance;

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool);

BSTriShape *BSTestObjects_CreateTexturedBox(const NiPoint3 &end, const NiPoint3 &start,
                          float left, float right, float top, float bottom,
                          const NiColorA *endColor,
                          const NiColorA *startColor) {
  const NiPoint3 up(0, 0, 1);
  NiPoint3 side = (end - start).cross(up);
  side.z = 0;
  side.normalize();
  NiPoint3 leftOffset = side * left;
  NiPoint3 rightOffset = side * -right;
  const float lowerHeight = -bottom;
  NiPoint3 vertices[8];
  const NiPoint3 upperStartRightBase = start + rightOffset;
  vertices[0] = NiPoint3(upperStartRightBase.x, upperStartRightBase.y,
                         upperStartRightBase.z + top);
  const NiPoint3 upperStartLeftBase = start + leftOffset;
  vertices[1] = NiPoint3(upperStartLeftBase.x, upperStartLeftBase.y,
                         upperStartLeftBase.z + top);
  const NiPoint3 lowerStartRightBase = start + rightOffset;
  vertices[2] = NiPoint3(lowerStartRightBase.x, lowerStartRightBase.y,
                         lowerStartRightBase.z + lowerHeight);
  const NiPoint3 lowerStartLeftBase = start + leftOffset;
  vertices[3] = NiPoint3(lowerStartLeftBase.x, lowerStartLeftBase.y,
                         lowerStartLeftBase.z + lowerHeight);
  const NiPoint3 upperEndRightBase = end + rightOffset;
  vertices[4] = NiPoint3(upperEndRightBase.x, upperEndRightBase.y,
                         upperEndRightBase.z + top);
  const NiPoint3 upperEndLeftBase = end + leftOffset;
  vertices[5] = NiPoint3(upperEndLeftBase.x, upperEndLeftBase.y,
                         upperEndLeftBase.z + top);
  const NiPoint3 lowerEndRightBase = end + rightOffset;
  vertices[6] = NiPoint3(lowerEndRightBase.x, lowerEndRightBase.y,
                         lowerEndRightBase.z + lowerHeight);
  const NiPoint3 lowerEndLeftBase = end + leftOffset;
  vertices[7] = NiPoint3(lowerEndLeftBase.x, lowerEndLeftBase.y,
                         lowerEndLeftBase.z + lowerHeight);
  NiPoint2 uv[8];
  uv[0] = NiPoint2(0, 0);
  uv[1] = NiPoint2(0, 1);
  uv[2] = NiPoint2(1, 1);
  uv[3] = NiPoint2(1, 0);
  uv[4] = NiPoint2(1, 0);
  uv[5] = NiPoint2(1, 1);
  uv[6] = NiPoint2(0, 1);
  uv[7] = NiPoint2(0, 0);
  NiColorA colors[8];
  if (endColor || startColor) {
    if (endColor && !startColor)
      startColor = endColor;
    else if (!endColor && startColor)
      endColor = startColor;
    for (int i = 0; i < 4; ++i)
      colors[i] = *startColor;
    for (int i = 4; i < 8; ++i)
      colors[i] = *endColor;
  }

  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  unsigned short *indices = static_cast<unsigned short *>(
      MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Box_BSTestObjects_BSTestObjects_CreateTexturedBox), 0, false));
  memcpy(indices, Box_BSTestObjects_BSTestObjects_CreateTexturedBox, sizeof(Box_BSTestObjects_BSTestObjects_CreateTexturedBox));
  BSTriShape *mesh = IRendererResourceManager_pInstance->methods->createShape(
      IRendererResourceManager_pInstance, 12, 8, vertices, uv, endColor || startColor ? colors : 0,
      indices);
  BSEffectShaderProperty *property =
      IRendererResourceManager_pInstance->methods->createEffectProperty(IRendererResourceManager_pInstance, false, false);
  if (property)
    property->methods->attach(property, mesh);
  mesh->properties[1] = property;
  return mesh;
}
}   // namespace ns_BSTestObjects_CreateTexturedBox
