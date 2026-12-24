// Functions of bsshader/BSShaderUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x14281f670
namespace ns_BSShaderUtil_GenerateBox {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct NiColorA {
    float r, g, b, a;
    NiColorA() : r(0), g(0), b(0), a(0) {}
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
inline MemoryManager* meshHeap() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
    void* destructor;
    void (*deleteThis)(NiProperty*);
    void* inherited[40];
    void (*attach)(NiProperty*, BSTriShape*);
};
struct NiObjectNET {
    const NiPropertyMethods* methods;
    long refCount;
    const char* name;
    struct NiTimeController* controllers;
    struct NiExtraDataContainer* extra;
};
struct NiProperty : NiObjectNET {};
struct BSEffectShaderProperty : NiProperty {};
template<class T, class Owner> struct NiTFlags {
    T flags;
    explicit NiTFlags(T value) : flags(value) {}
    NiTFlags& operator=(const NiTFlags& rhs) {
        flags = rhs.flags;
        return *this;
    }
};
struct NiAlphaProperty : NiProperty {
    NiTFlags<unsigned short, NiProperty> flags;
    signed char threshold;
};
extern const NiPropertyMethods NiAlphaProperty_vftable;
extern void NiObjectNET_ctor(NiProperty*);
extern BSEffectShaderProperty* BSEffectShaderProperty_ctor(void*);
extern void BSShaderProperty_SetFlag(BSEffectShaderProperty*, unsigned, bool);

struct BSTriShapeMethods {
    void* inherited[42];
    void (*attach)(BSTriShape*, NiProperty*);
};
struct BSTriShape {
    const BSTriShapeMethods* methods;
    char geometryData[0x128];
    NiProperty* properties[2];
};
extern BSTriShape* BSGraphics_Utility_CreateTriShape(unsigned, const unsigned short*, unsigned, const NiPoint3*,
                               void*, void*, void*, void*, void*, const NiColorA*,
                               void*, void*, void*, void*, void*, bool);

BSTriShape* BSShaderUtil_GenerateBox(float width, float height, float depth, const NiColorA& color, bool flag) {
    width *= 0.5f;
    height *= 0.5f;
    depth *= 0.5f;
    NiPoint3 vertices[] = {
        NiPoint3(-width, height, depth),
        NiPoint3(width, height, depth),
        NiPoint3(width, -height, depth),
        NiPoint3(-width, -height, depth),
        NiPoint3(-width, height, -depth),
        NiPoint3(width, height, -depth),
        NiPoint3(width, -height, -depth),
        NiPoint3(-width, -height, -depth)
    };
    unsigned short indices[] = {
        0, 2, 1, 0, 3, 2,
        0, 7, 3, 0, 4, 7,
        1, 4, 0, 1, 5, 4,
        2, 5, 1, 2, 6, 5,
        3, 6, 2, 3, 7, 6,
        4, 6, 7, 4, 5, 6
    };
    NiColorA colors[] = {color, color, color, color, color, color, color, color};
    BSTriShape* mesh = BSGraphics_Utility_CreateTriShape(12, indices, 8, vertices, 0, 0, 0, 0, 0, colors, 0, 0, 0, 0, 0, false);
    NiAlphaProperty* alpha = static_cast<NiAlphaProperty*>(MemoryManager_Allocate(meshHeap(), sizeof(NiAlphaProperty), 0, false));
    if (alpha) {
        NiObjectNET_ctor(alpha);
        alpha->methods = &NiAlphaProperty_vftable;
        alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
        alpha->threshold = 0;
    } else {
        alpha = 0;
    }
    alpha->flags.flags |= 1;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e) | 12;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e0) | 0xe0;
    mesh->methods->attach(mesh, alpha);
    void* storage = MemoryManager_Allocate(meshHeap(), 0x88, 0, false);
    BSEffectShaderProperty* property = storage ? BSEffectShaderProperty_ctor(storage) : 0;
    BSShaderProperty_SetFlag(property, 3, true);
    BSShaderProperty_SetFlag(property, 31, true);
    BSShaderProperty_SetFlag(property, 32, false);
    if (flag) BSShaderProperty_SetFlag(property, 48, true);
    if (property) property->methods->attach(property, mesh);
    NiProperty* old = mesh->properties[1];
    if (old != property) {
        if (property) _InterlockedIncrement(&property->refCount);
        mesh->properties[1] = property;
        if (old && _InterlockedDecrement(&old->refCount) == 0) old->methods->deleteThis(old);
    }
    return mesh;
}
}   // namespace ns_BSShaderUtil_GenerateBox

// @f4 0x14281f9c0
namespace ns_BSShaderUtil_GenerateUnscaledBox {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};

struct NiColorA {
  float r, g, b, a;
  NiColorA() : r(0), g(0), b(0), a(0) {}
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
inline MemoryManager *meshHeap() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return &MemoryManager_Instance_cbuffer;
}

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
  void *destructor;
  void (*deleteThis)(NiProperty *);
  void *inherited[40];
  void (*attach)(NiProperty *, BSTriShape *);
};
struct NiObjectNET {
  const NiPropertyMethods *methods;
  long refCount;
  const char *name;
  struct NiTimeController *controllers;
  struct NiExtraDataContainer *extra;
};
struct NiProperty : NiObjectNET {};
struct BSEffectShaderProperty : NiProperty {};
template <class T, class Owner> struct NiTFlags {
  T flags;
  explicit NiTFlags(T value) : flags(value) {}
  NiTFlags &operator=(const NiTFlags &rhs) {
    flags = rhs.flags;
    return *this;
  }
};
struct NiAlphaProperty : NiProperty {
  NiTFlags<unsigned short, NiProperty> flags;
  signed char threshold;
};
extern const NiPropertyMethods NiAlphaProperty_vftable;
extern void NiObjectNET_ctor(NiProperty *);
extern BSEffectShaderProperty *BSEffectShaderProperty_ctor(void *);
extern void BSShaderProperty_SetFlag(BSEffectShaderProperty *, unsigned, bool);

struct BSTriShapeMethods {
  void *inherited[42];
  void (*attach)(BSTriShape *, NiProperty *);
};
class BSGeometry {};
struct BSTriShape : BSGeometry {
  const BSTriShapeMethods *methods;
  char geometryData[0x128];
  NiProperty *properties[2];
};
extern BSTriShape *BSGraphics_Utility_CreateTriShape(unsigned, const unsigned short *, unsigned,
                                 const NiPoint3 *, void *, void *, void *,
                                 void *, void *, const NiColorA *, void *,
                                 void *, void *, void *, void *, bool);

class BSShaderUtil {
public:
  static BSGeometry *GenerateUnscaledBox();
};
// src: PC_PDB_2019 0x14281f9c0
BSGeometry *BSShaderUtil::GenerateUnscaledBox() {
  NiPoint3 kpoints[] = {
      NiPoint3(1, 1, 1),   NiPoint3(1, 1, -1),   NiPoint3(1, -1, 1),
      NiPoint3(1, -1, -1), NiPoint3(-1, 1, 1),   NiPoint3(-1, 1, -1),
      NiPoint3(-1, -1, 1), NiPoint3(-1, -1, -1),
  };
  unsigned short ktriconn[] = {
      2, 3, 1, 2, 1, 0, 5, 7, 6, 5, 6, 4, 7, 2, 6, 7, 3, 2,
      4, 0, 5, 5, 0, 1, 6, 0, 4, 6, 2, 0, 3, 7, 1, 7, 5, 1,
  };
  BSTriShape *mesh = BSGraphics_Utility_CreateTriShape(12, ktriconn, 8, kpoints, 0, 0, 0, 0, 0, 0,
                                   0, 0, 0, 0, 0, false);
  NiAlphaProperty *alpha = static_cast<NiAlphaProperty *>(
      MemoryManager_Allocate(meshHeap(), sizeof(NiAlphaProperty), 0, false));
  if (alpha) {
    NiObjectNET_ctor(alpha);
    alpha->methods = &NiAlphaProperty_vftable;
    alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
    alpha->threshold = 0;
  } else {
    alpha = 0;
  }
  alpha->flags.flags |= 1;
  alpha->flags.flags = (alpha->flags.flags & ~0x1e) | 12;
  alpha->flags.flags = (alpha->flags.flags & ~0x1e0) | 0xe0;
  mesh->methods->attach(mesh, alpha);
  void *storage = MemoryManager_Allocate(meshHeap(), 0x88, 0, false);
  BSEffectShaderProperty *property = storage ? BSEffectShaderProperty_ctor(storage) : 0;
  BSShaderProperty_SetFlag(property, 3, true);
  BSShaderProperty_SetFlag(property, 31, true);
  BSShaderProperty_SetFlag(property, 32, false);
  if (property)
    property->methods->attach(property, mesh);
  NiProperty *old = mesh->properties[1];
  if (old != property) {
    if (property)
      _InterlockedIncrement(&property->refCount);
    mesh->properties[1] = property;
    if (old) {
      long remaining = _InterlockedDecrement(&old->refCount);
      if (!remaining)
        old->methods->deleteThis(old);
    }
  }
  return mesh;
}
}   // namespace ns_BSShaderUtil_GenerateUnscaledBox

// @f4 0x14281fc50
namespace ns_BSShaderUtil_MakePlanesForMinMaxBox {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}

    NiPoint3A& operator*=(__m128 scalar)
    {
        Vector() = _mm_mul_ps(Vector(), scalar);
        return *this;
    }

    NiPoint3A& operator+=(const NiPoint3A& other)
    {
        Vector() = _mm_add_ps(Vector(), other.Vector());
        return *this;
    }

private:
    // Only the first three lanes carry point coordinates.
    __m128& Vector() { return *reinterpret_cast<__m128*>(this); }
    const __m128& Vector() const { return *reinterpret_cast<const __m128*>(this); }
};

class NiMatrix3
{
public:
    float entry[3][4];

    NiPoint3A RotatePoint(const NiPoint3& point) const
    {
        NiPoint3A rotated;
        rotated.x = entry[0][0] * point.x + entry[1][0] * point.y + entry[2][0] * point.z;
        rotated.y = entry[0][1] * point.x + entry[1][1] * point.y + entry[2][1] * point.z;
        rotated.z = entry[0][2] * point.x + entry[1][2] * point.y + entry[2][2] * point.z;
        return rotated;
    }
};

class NiTransform
{
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiPoint3A operator*(const NiPoint3& point) const
    {
        NiPoint3A translation(translate);
        NiPoint3A rotated = rotate.RotatePoint(point);
        rotated *= _mm_set1_ps(scale);
        translation += rotated;
        return translation;
    }
};

class NiPlane
{
public:
    NiPlane(const NiPoint3& first, const NiPoint3& second, const NiPoint3& third);

    NiPlane& operator=(const NiPlane& other)
    {
        normal.x = other.normal.x;
        normal.y = other.normal.y;
        normal.z = other.normal.z;
        constant = other.constant;
        return *this;
    }

    NiPoint3 normal;
    float constant;
};

class NiFrustumPlanes
{
public:
    void SetPlane(unsigned index, const NiPlane& plane) { planes[index] = plane; }
    void EnableAllPlanes() { activePlanes = (1u << 6) - 1; }

private:
    NiPlane planes[6];
    unsigned activePlanes;
};

class BSShaderUtil
{
public:
    static void MakePlanesForMinMaxBox(NiFrustumPlanes& planes, NiPoint3 minimum, NiPoint3 maximum,
                                      NiTransform& transform);
};

// src: shared symbol map
void BSShaderUtil::MakePlanesForMinMaxBox(NiFrustumPlanes& planes, NiPoint3 minimum, NiPoint3 maximum,
                                         NiTransform& transform)
{
    const NiPoint3 worldMin = transform * minimum;
    const NiPoint3 worldMax = transform * maximum;

    planes.SetPlane(0, NiPlane(worldMin, NiPoint3(worldMax.x, worldMax.y, worldMin.z),
                               NiPoint3(worldMax.x, worldMin.y, worldMin.z)));
    planes.SetPlane(1, NiPlane(worldMax, NiPoint3(worldMin.x, worldMin.y, worldMax.z),
                               NiPoint3(worldMax.x, worldMin.y, worldMax.z)));
    planes.SetPlane(2, NiPlane(worldMin, NiPoint3(worldMin.x, worldMax.y, worldMax.z),
                               NiPoint3(worldMin.x, worldMax.y, worldMin.z)));
    planes.SetPlane(3, NiPlane(worldMax, NiPoint3(worldMax.x, worldMin.y, worldMin.z),
                               NiPoint3(worldMax.x, worldMax.y, worldMin.z)));
    planes.SetPlane(4, NiPlane(worldMax, NiPoint3(worldMin.x, worldMax.y, worldMin.z),
                               NiPoint3(worldMin.x, worldMax.y, worldMax.z)));
    // For the minimum-Y plane, the second point takes its Z from the maximum X.
    planes.SetPlane(5, NiPlane(worldMin, NiPoint3(worldMax.x, worldMin.y, worldMax.x),
                               NiPoint3(worldMin.x, worldMin.y, worldMax.z)));
    planes.EnableAllPlanes();
}
}   // namespace ns_BSShaderUtil_MakePlanesForMinMaxBox
