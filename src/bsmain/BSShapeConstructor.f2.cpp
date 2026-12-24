// Functions of bsmain/BSShapeConstructor in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <math.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x141d048a0
namespace ns_BSOrientedBoxConstructor_CreateTriangleData {
struct NiPoint3
{
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z)
    {
    }
    NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z)
    {
    }
    NiPoint3 &operator=(const NiPoint3 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3 &v) const
    {
        return NiPoint3(x - v.x, y - v.y, z - v.z);
    }
    NiPoint3 operator+(const NiPoint3 &v) const
    {
        return NiPoint3(x + v.x, y + v.y, z + v.z);
    }
    NiPoint3 operator*(float s) const
    {
        return NiPoint3(x * s, y * s, z * s);
    }
    float dot(const NiPoint3 &v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
    NiPoint3 cross(const NiPoint3 &v) const
    {
        return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }
    float unitize()
    {
        float length = sqrtf(dot(*this));
        if (length > 1.0e-6f)
        {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        }
        else
        {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return length;
    }
};

class ScrapHeap;
template <class T, class Allocator> struct BSTArray : Allocator, BSTArrayBase
{
    T &operator[](unsigned i)
    {
        return static_cast<T *>(this->data)[i];
    }
    void setSize(unsigned count)
    {
        if (size != count && count > this->capacity)
        {
            bool resized;
            if (this->capacity == 0)
                resized = this->Allocate(count, sizeof(T));
            else
                resized = this->Reallocate(count, size, 0, 0, sizeof(T));
            if (!resized)
                return;
        }
        size = count;
    }
};

typedef BSTArray<NiPoint3, BSScrapArrayAllocator> ShapePoints;
typedef BSTArray<unsigned short, BSScrapArrayAllocator> ShapeIndices;
typedef BSTArray<bool, BSScrapArrayAllocator> ShapeEdges;

// src: RTTI for BSShapeConstructor and BSOrientedBoxConstructor.
class BSShapeConstructor
{
  public:
    virtual ~BSShapeConstructor();
};
class BSOrientedBoxConstructor : public BSShapeConstructor
{
  public:
    virtual bool CreateTriangleData(ShapePoints &points, void *attributes, ShapeIndices &indices) const;
    NiPoint3 start, end;
    float halfWidth, height;
    virtual bool CreateWireData(ShapePoints &points, void *attributes, ShapeEdges &edges) const;
};

bool BSOrientedBoxConstructor::CreateTriangleData(ShapePoints &points, void *, ShapeIndices &indices) const
{
    points.setSize(8);
    indices.setSize(36);
    NiPoint3 up(0.0f, 0.0f, 1.0f);
    NiPoint3 side = (start - end).cross(up);
    side.z = 0.0f;
    side.unitize();
    side = side * halfWidth;
    NiPoint3 lift(0.0f, 0.0f, height);
    points[0] = end - side + lift;
    points[1] = end + side + lift;
    points[2] = end - side;
    points[3] = end + side;
    points[4] = start - side + lift;
    points[5] = start + side + lift;
    points[6] = start - side;
    points[7] = start + side;

    indices[0] = 4;
    indices[1] = 6;
    indices[2] = 0;
    indices[3] = 0;
    indices[4] = 6;
    indices[5] = 2;

    indices[6] = 1;
    indices[7] = 3;
    indices[8] = 5;
    indices[9] = 5;
    indices[10] = 3;
    indices[11] = 7;

    indices[12] = 5;
    indices[13] = 7;
    indices[14] = 4;
    indices[15] = 4;
    indices[16] = 7;
    indices[17] = 6;

    indices[18] = 0;
    indices[19] = 2;
    indices[20] = 1;
    indices[21] = 1;
    indices[22] = 2;
    indices[23] = 3;

    indices[24] = 5;
    indices[25] = 4;
    indices[26] = 1;
    indices[27] = 1;
    indices[28] = 4;
    indices[29] = 0;

    indices[30] = 6;
    indices[31] = 7;
    indices[32] = 2;
    indices[33] = 2;
    indices[34] = 7;
    indices[35] = 3;
    return true;
}
}   // namespace ns_BSOrientedBoxConstructor_CreateTriangleData

// @f4 0x141d04cf0
namespace ns_BSOrientedBoxConstructor_CreateWireData {
struct NiPoint3
{
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z)
    {
    }
    NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z)
    {
    }
    NiPoint3 &operator=(const NiPoint3 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3 &v) const
    {
        return NiPoint3(x - v.x, y - v.y, z - v.z);
    }
    NiPoint3 operator+(const NiPoint3 &v) const
    {
        return NiPoint3(x + v.x, y + v.y, z + v.z);
    }
    NiPoint3 operator*(float s) const
    {
        return NiPoint3(x * s, y * s, z * s);
    }
    float dot(const NiPoint3 &v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
    NiPoint3 cross(const NiPoint3 &v) const
    {
        return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }
    float unitize()
    {
        float length = sqrtf(dot(*this));
        if (length > 1.0e-6f)
        {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        }
        else
        {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return length;
    }
};

class ScrapHeap;
template <class T, class Allocator> struct BSTArray : Allocator, BSTArrayBase
{
    T &operator[](unsigned i)
    {
        return static_cast<T *>(this->data)[i];
    }
    void setSize(unsigned count)
    {
        if (size != count && count > this->capacity)
        {
            bool resized;
            if (this->capacity == 0)
                resized = this->Allocate(count, sizeof(T));
            else
                resized = this->Reallocate(count, size, 0, 0, sizeof(T));
            if (!resized)
                return;
        }
        size = count;
    }
};

typedef BSTArray<NiPoint3, BSScrapArrayAllocator> ShapePoints;
typedef BSTArray<unsigned short, BSScrapArrayAllocator> ShapeIndices;
typedef BSTArray<bool, BSScrapArrayAllocator> ShapeEdges;

// src: RTTI for BSShapeConstructor and BSOrientedBoxConstructor.
class BSShapeConstructor
{
  public:
    virtual ~BSShapeConstructor();
};
class BSOrientedBoxConstructor : public BSShapeConstructor
{
  public:
    virtual bool CreateTriangleData(ShapePoints &points, void *attributes, ShapeIndices &indices) const;
    NiPoint3 start, end;
    float halfWidth, height;
    virtual bool CreateWireData(ShapePoints &points, void *attributes, ShapeEdges &edges) const;
};

bool BSOrientedBoxConstructor::CreateWireData(ShapePoints &points, void *, ShapeEdges &edges) const
{
    NiPoint3 up(0.0f, 0.0f, 1.0f);
    NiPoint3 side = (start - end).cross(up);
    side.z = 0.0f;
    side.unitize();
    side = side * halfWidth;
    NiPoint3 lift(0.0f, 0.0f, height);
    points.setSize(16);
    edges.setSize(16);

    // Trace the top and bottom outlines, then the remaining vertical edges.
    points[0] = start + side + lift;
    points[1] = end + side + lift;
    points[2] = end - side + lift;
    points[3] = start - side + lift;
    points[4] = points[0];
    points[5] = start + side;
    points[6] = start - side;
    points[7] = end - side;
    points[8] = end + side;
    points[9] = points[5];
    points[10] = points[3];
    points[11] = points[6];
    points[12] = points[1];
    points[13] = points[8];
    points[14] = points[2];
    points[15] = points[7];

    edges[0] = true;
    edges[1] = true;
    edges[2] = true;
    edges[3] = true;
    edges[4] = true;
    edges[5] = true;
    edges[6] = true;
    edges[7] = true;
    edges[8] = true;
    edges[9] = false;
    edges[10] = true;
    edges[11] = false;
    edges[12] = true;
    edges[13] = false;
    edges[14] = true;
    edges[15] = false;
    return true;
}
}   // namespace ns_BSOrientedBoxConstructor_CreateWireData

// @f4 0x141d05210
namespace ns_BSSphereConstructor_CreateVertexArray {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
    NiPoint3 &operator*=(float f) {
        x *= f;
        y *= f;
        z *= f;
        return *this;
    }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    float Unitize() {
        float fLength = Length();
        if (fLength > 1e-6f) {
            float fRecip = 1.0f / fLength;
            x *= fRecip;
            y *= fRecip;
            z *= fRecip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            fLength = 0.0f;
        }
        return fLength;
    }
};

extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *self, void *arFunctor, unsigned int auiAllocSize, unsigned int auiNewAllocSize,
                          unsigned int auiElemSize);

template <class T> class BSScrapArray : public BSScrapArrayAllocator {
    BSTArrayBase elements;
    struct Functor {
        const void **vtable;
        BSScrapArrayAllocator *allocator;
    };

public:
    unsigned size() const { return elements.size; }
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
    T *begin() {
        T *p = 0;
        if (elements.size)
            p = static_cast<T *>(data);
        return p;
    }
    T *end() {
        if (!elements.size)
            return 0;
        return static_cast<T *>(data) + elements.size;
    }
    void reserve(unsigned count) {
        Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
        BSTArrayBase_SetAllocSize(&elements, &f, capacity, count, sizeof(T));
    }
    void setSize(unsigned count) {
        if (elements.size != count && count > capacity) {
            bool resized;
            if (capacity == 0)
                resized = Allocate(count, sizeof(T));
            else
                resized = Reallocate(count, elements.size, 0, 0, sizeof(T));
            if (!resized)
                return;
        }
        elements.size = count;
    }
    template <class U> unsigned append(U value, bool checkIndex) {
        Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
        unsigned index = elements.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
                                                   sizeof(T));
        f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (!checkIndex || index != ~0u)
            new (static_cast<T *>(data) + index) T(static_cast<T>(value));
        return index;
    }
};

class BSShapeConstructor {
public:
    virtual ~BSShapeConstructor();
};

class BSSphereConstructor : public BSShapeConstructor {
public:
    void CreateVertexArray(BSScrapArray<NiPoint3> &arVertexArray);
    float fRadius;
    unsigned int uiIterations;
};

// src: PC_PDB_2019 0x141d05210
void BSSphereConstructor::CreateVertexArray(BSScrapArray<NiPoint3> &arVertexArray)
{
    const float f = 1.0f / sqrtf(2.0f);
    const float nf = -f;
    unsigned iterations = uiIterations;
    if (!iterations) {
        if (fRadius >= 64.0f)
            iterations = 3;
        else
            iterations = fRadius >= 4.0f ? 2 : 1;
    }
    arVertexArray.reserve(24 << (2 * iterations));
    arVertexArray.setSize(24);
    arVertexArray[0] = NiPoint3(0.0f, 0.0f, 1.0f);
    arVertexArray[1] = NiPoint3(f, nf, 0.0f);
    arVertexArray[2] = NiPoint3(f, f, 0.0f);
    arVertexArray[3] = NiPoint3(0.0f, 0.0f, 1.0f);
    arVertexArray[4] = NiPoint3(f, f, 0.0f);
    arVertexArray[5] = NiPoint3(nf, f, 0.0f);
    arVertexArray[6] = NiPoint3(0.0f, 0.0f, 1.0f);
    arVertexArray[7] = NiPoint3(nf, f, 0.0f);
    arVertexArray[8] = NiPoint3(nf, nf, 0.0f);
    arVertexArray[9] = NiPoint3(0.0f, 0.0f, 1.0f);
    arVertexArray[10] = NiPoint3(nf, nf, 0.0f);
    arVertexArray[11] = NiPoint3(f, nf, 0.0f);
    arVertexArray[12] = NiPoint3(0.0f, 0.0f, -1.0f);
    arVertexArray[13] = NiPoint3(f, f, 0.0f);
    arVertexArray[14] = NiPoint3(f, nf, 0.0f);
    arVertexArray[15] = NiPoint3(0.0f, 0.0f, -1.0f);
    arVertexArray[16] = NiPoint3(nf, f, 0.0f);
    arVertexArray[17] = NiPoint3(f, f, 0.0f);
    arVertexArray[18] = NiPoint3(0.0f, 0.0f, -1.0f);
    arVertexArray[19] = NiPoint3(nf, nf, 0.0f);
    arVertexArray[20] = NiPoint3(nf, f, 0.0f);
    arVertexArray[21] = NiPoint3(0.0f, 0.0f, -1.0f);
    arVertexArray[22] = NiPoint3(f, nf, 0.0f);
    arVertexArray[23] = NiPoint3(nf, nf, 0.0f);
    for (unsigned i = 0; i < iterations; ++i) {
        const unsigned count = arVertexArray.size();
        for (unsigned j = 0; j < count; j += 3) {
            NiPoint3 v0 = arVertexArray[j];
            NiPoint3 v1 = arVertexArray[j + 1];
            NiPoint3 v2 = arVertexArray[j + 2];
            NiPoint3 m01 = (v0 + v1) * 0.5f;
            NiPoint3 m12 = (v1 + v2) * 0.5f;
            NiPoint3 m20 = (v2 + v0) * 0.5f;
            m01.Unitize();
            m12.Unitize();
            m20.Unitize();
            arVertexArray.append(v0, true);
            arVertexArray.append(m01, true);
            arVertexArray.append(m20, true);
            arVertexArray.append(m01, true);
            arVertexArray.append(v1, true);
            arVertexArray.append(m12, true);
            arVertexArray.append(m12, true);
            arVertexArray.append(v2, true);
            arVertexArray.append(m20, true);
            arVertexArray[j] = m01;
            arVertexArray[j + 1] = m12;
            arVertexArray[j + 2] = m20;
        }
    }
    for (NiPoint3 *p = arVertexArray.begin(), *e = arVertexArray.end(); p != e; ++p)
        *p *= fRadius;
}
}   // namespace ns_BSSphereConstructor_CreateVertexArray

// @f4 0x141d05bf0
namespace ns_BSCylinderConstructor_CreateTriangleData {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};
class NiColorA;
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *, void *, unsigned, unsigned, unsigned);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
  BSTArrayBase elements;
  struct Functor {
    const void **vtable;
    BSScrapArrayAllocator *allocator;
  };

public:
  void reserve(unsigned count) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_SetAllocSize(&elements, &f, capacity, count, sizeof(T));
  }
  template <class U> unsigned append(U value, bool checkIndex) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index = elements.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (!checkIndex || index != ~0u)
      new (static_cast<T *>(data) + index) T(static_cast<T>(value));
    return index;
  }
};
extern const float TWOPI_BSShapeConstructor;
class BSCylinderConstructor {
public:
  virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &,
                                  BSScrapArray<NiColorA> &,
                                  BSScrapArray<unsigned short> &);
  float fTopRadius, fBottomRadius, fHeight;
  unsigned uiSlices;
  bool bTube;
};
// src: PC_PDB_2019 0x141d05bf0
bool BSCylinderConstructor::CreateTriangleData(
    BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray,
    BSScrapArray<unsigned short> &arIndicesArray) {
  float halfHeight = 0.5f * fHeight;
  float increment = TWOPI_BSShapeConstructor / uiSlices;
  arVertexArray.reserve(2 * (uiSlices + 1));
  arIndicesArray.reserve(6 * (uiSlices + 1));
  for (unsigned i = 0; i < uiSlices; ++i) {
    float angle = i * increment;
    float s = sinf(angle);
    float c = cosf(angle);
    arVertexArray.append(NiPoint3(fBottomRadius * s, fBottomRadius * c, -halfHeight), true);
    arVertexArray.append(NiPoint3(fTopRadius * s, fTopRadius * c, halfHeight), true);
  }
  unsigned bottomCenter = ~0u, topCenter = ~0u;
  if (fBottomRadius > 0.f && !bTube)
    bottomCenter = arVertexArray.append(NiPoint3(0, 0, -halfHeight), true);
  if (fTopRadius > 0.f && !bTube)
    topCenter = arVertexArray.append(NiPoint3(0, 0, halfHeight), true);
  for (unsigned i = 0; i < uiSlices; ++i) {
    unsigned bottom = i << 1;
    unsigned top = 2 * i + 1;
    unsigned nextBottom = 0, nextTop = 1;
    if (i < uiSlices - 1) {
      nextBottom = bottom + 2;
      nextTop = top + 2;
    }
    arIndicesArray.append(bottom, false);
    arIndicesArray.append(top, false);
    arIndicesArray.append(nextBottom, false);
    arIndicesArray.append(nextTop, false);
    arIndicesArray.append(nextBottom, false);
    arIndicesArray.append(top, false);
    if (bottomCenter != ~0u) {
      arIndicesArray.append(nextBottom, false);
      arIndicesArray.append(bottomCenter, false);
      arIndicesArray.append(bottom, false);
    }
    if (topCenter != ~0u) {
      arIndicesArray.append(top, false);
      arIndicesArray.append(topCenter, false);
      arIndicesArray.append(nextTop, false);
    }
  }
  return true;
}
}   // namespace ns_BSCylinderConstructor_CreateTriangleData

// @f4 0x141d062e0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSCylinderConstructor_CreateWireData {
#define NIPOINT3_SPECIAL_MEMBERS

class NiColorA;

extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
  BSTArrayBase elements;
  struct Functor {
    const void **vtable;
    BSScrapArrayAllocator *allocator;
  };

public:
  void reserve(unsigned count) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    elements.SetAllocSize(
        reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        count, sizeof(T));
  }
  unsigned addUninitialized() {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index = elements.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    return index;
  }
  void append(const T &value) {
    unsigned index = addUninitialized();
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
template <> void BSScrapArray<NiPoint3>::append(const NiPoint3 &value) {
  unsigned index = addUninitialized();
  if (index != ~0u)
    new (static_cast<NiPoint3 *>(data) + index)
        NiPoint3(value.x, value.y, value.z);
}
extern const float TWOPI_BSShapeConstructor;
class BSCylinderConstructor {
public:
  virtual bool CreateWireData(BSScrapArray<NiPoint3> &,
                              BSScrapArray<NiColorA> &,
                              BSScrapArray<unsigned char> &);
  float fTopRadius, fBottomRadius, fHeight;
  unsigned uiSlices;
  bool bTube;
};
// src: PC_PDB_2019 0x141d062e0
bool BSCylinderConstructor::CreateWireData(
    BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray,
    BSScrapArray<unsigned char> &arBoolArray) {
  float ringAngle = TWOPI_BSShapeConstructor / uiSlices;
  unsigned spokes = uiSlices / 2;
  float spokeAngle = TWOPI_BSShapeConstructor / spokes;
  float height = fHeight;
  float heightInSegments = height * (1.0f / 256.0f);
  float rounded = float(int(heightInSegments));
  if (rounded - heightInSegments < 0.0f)
    rounded += 1.0f;
  unsigned segments = static_cast<unsigned>(rounded);
  float fraction = 1.0f / segments;
  float rise = fraction * height;
  arVertexArray.reserve(segments * (uiSlices + 1) + spokes * 2);
  arBoolArray.reserve(segments * (uiSlices + 1) + spokes * 2);
  for (unsigned ring = 0; ring <= segments; ++ring) {
    float radius =
        fBottomRadius + (fTopRadius - fBottomRadius) * ring * fraction;
    float height = ring * rise - 0.5f * fHeight;
    for (unsigned i = 0; i < uiSlices; ++i) {
      float angle = i * ringAngle;
      NiPoint3 vertex;
      vertex.z = height;
      vertex.y = radius * cosf(angle);
      vertex.x = radius * sinf(angle);
      arVertexArray.append(vertex);
      arBoolArray.append(1);
    }
    arVertexArray.append(NiPoint3(0, radius, height));
    arBoolArray.append(0);
  }
  for (unsigned i = 0; i < spokes; ++i) {
    float angle = i * spokeAngle;
    float s = sinf(angle), c = cosf(angle);
    NiPoint3 bottom;
    bottom.z = -0.5f * fHeight;
    bottom.y = c * fBottomRadius;
    bottom.x = s * fBottomRadius;
    arVertexArray.append(bottom);
    NiPoint3 top;
    top.z = 0.5f * fHeight;
    top.y = c * fTopRadius;
    top.x = s * fTopRadius;
    arVertexArray.append(top);
    arBoolArray.append(1);
    arBoolArray.append(0);
  }
  return true;
}
}   // namespace ns_BSCylinderConstructor_CreateWireData
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141d06850
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSCapsuleConstructor_CreateTriangleData {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141d06850 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
// Private stand-ins until include/ has these types.
class NiColorA;

// src: PDB 1.10.155 (constants the shared map does not name)
extern const float TWOPI_BSShapeConstructor;

// src: PDB 1.10.155 (bases, SetSize, operator[])
template <class T, class StoragePolicy>
class BSTArray : protected StoragePolicy, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int uiIndex) { return static_cast<T*>(StoragePolicy::QBuffer())[uiIndex]; }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (virtual slots 0 to 2)
class BSShapeConstructor
{
public:
    virtual ~BSShapeConstructor();
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                    BSScrapArray<unsigned short>& arIndicesArray) = 0;
    virtual bool CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                BSScrapArray<unsigned char>& arBoolArray) = 0;
};

// src: PDB 1.10.155 (base, members, CreateTriangleData)
class BSCapsuleConstructor : public BSShapeConstructor
{
public:
    bool CreateTriangleData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                            BSScrapArray<unsigned short>& arIndicesArray);

    float fRadius;
    float fHeight;
    unsigned int uiSlices;
};

// The capsule's triangles. Four rings of uiSlices points: the bottom cap's ring at 45 degrees, the two circles where
// the side meets the caps, and the top cap's ring at 45 degrees; then the two poles. Each slice adds two triangles
// between neighbouring rings and one triangle to each pole; the last slice closes the rings onto their first points.
// The capsule has no colors.
bool BSCapsuleConstructor::CreateTriangleData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                              BSScrapArray<unsigned short>& arIndicesArray)
{
    unsigned int vertexCount = uiSlices * 4 + 2;
    arVertexArray.SetSize(vertexCount);
    arIndicesArray.SetSize(uiSlices * 24);

    float halfHeight = fHeight * 0.5f;
    NiPoint3 bottomPole(0.0f, 0.0f, -halfHeight);
    NiPoint3 bottomRing(0.0f, 0.0f, (1.0f - sqrtf(0.5f)) * fRadius - halfHeight);
    NiPoint3 bottomSide(0.0f, 0.0f, fRadius - halfHeight);
    NiPoint3 topSide(0.0f, 0.0f, halfHeight - fRadius);
    NiPoint3 topRing(0.0f, 0.0f, halfHeight - (1.0f - sqrtf(0.5f)) * fRadius);
    NiPoint3 topPole(0.0f, 0.0f, halfHeight);
    float angleStep = TWOPI_BSShapeConstructor / uiSlices;

    // Q14: the ring heights spell out sqrtf(0.5f); the named value is taken just before the loop that uses it
    float diagonal = sqrtf(0.5f);
    float angle = 0.0f;
    for (unsigned int i = 0; i < uiSlices; ++i)
    {
        float x = cosf(angle) * fRadius;
        float y = sinf(angle) * fRadius;
        angle += angleStep;

        NiPoint3 circle(x, y, 0.0f);
        arVertexArray[i] = bottomRing + circle * diagonal;
        arVertexArray[uiSlices + i] = bottomSide + circle;
        arVertexArray[uiSlices * 2 + i] = topSide + circle;
        arVertexArray[uiSlices * 3 + i] = topRing + circle * diagonal;
    }
    arVertexArray[vertexCount - 2] = bottomPole;
    arVertexArray[vertexCount - 1] = topPole;

    unsigned short slices = (unsigned short)uiSlices;
    unsigned int index = 0;
    for (unsigned short i = 0; i < uiSlices - 1; ++i)
    {
        for (unsigned short ring = 0; ring < 3; ++ring)
        {
            unsigned short lower = ring * slices + i;
            unsigned short upper = lower + slices;
            arIndicesArray[index++] = lower;
            arIndicesArray[index++] = lower + 1;
            arIndicesArray[index++] = upper + 1;
            arIndicesArray[index++] = lower;
            arIndicesArray[index++] = upper + 1;
            arIndicesArray[index++] = upper;
        }
        arIndicesArray[index++] = i + 1;
        arIndicesArray[index++] = i;
        arIndicesArray[index++] = vertexCount - 2;
        arIndicesArray[index++] = slices * 3 + i;
        arIndicesArray[index++] = slices * 3 + (i + 1);
        arIndicesArray[index++] = vertexCount - 1;
    }

    for (unsigned short ring = 0; ring < 3; ++ring)
    {
        unsigned short start = ring * slices;
        unsigned short last = start + slices - 1;
        arIndicesArray[index++] = last;
        arIndicesArray[index++] = start;
        arIndicesArray[index++] = start + slices;
        arIndicesArray[index++] = last;
        arIndicesArray[index++] = start + slices;
        arIndicesArray[index++] = last + slices;
    }
    arIndicesArray[index++] = 0;
    arIndicesArray[index++] = slices - 1;
    arIndicesArray[index++] = vertexCount - 2;
    arIndicesArray[index++] = slices * 4 - 1;
    arIndicesArray[index++] = slices * 3;
    arIndicesArray[index++] = vertexCount - 1;

    return true;
}

}   // namespace ns_BSCapsuleConstructor_CreateTriangleData
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141d06d30
namespace ns_BSCapsuleConstructor_CreateWireData {
// src: PC_PDB_2019 0x141d06d30 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
// Private stand-ins until include/ has these types.
class NiColorA;
class ScrapHeap;

// src: PDB 1.10.155 (members, constructors, assignment, operator*=)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }

    NiPoint3& operator*=(float fScalar)
    {
        x *= fScalar;
        y *= fScalar;
        z *= fScalar;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO and TWOPI (src: PDB 1.10.155), a static member and a constant the shared map does not name
extern const NiPoint3 NiPoint3_ZERO;
extern const float TWOPI_BSShapeConstructor;

// src: PDB 1.10.155 (members, QBuffer)
class BSScrapArrayAllocator
{
public:
    void* QBuffer() const { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (bases, SetSize, operator[])
template <class T, class StoragePolicy>
class BSTArray : protected StoragePolicy, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int uiIndex) { return static_cast<T*>(StoragePolicy::QBuffer())[uiIndex]; }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (virtual slots 0 to 2)
class BSShapeConstructor
{
public:
    virtual ~BSShapeConstructor();
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                    BSScrapArray<unsigned short>& arIndexArray) = 0;
    virtual bool CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                BSScrapArray<unsigned char>& arBoolArray) = 0;
};

// src: PDB 1.10.155 (base, members, CreateWireData)
class BSCapsuleConstructor : public BSShapeConstructor
{
public:
    bool CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                        BSScrapArray<unsigned char>& arBoolArray);

    float fRadius;
    float fHeight;
    unsigned int uiSlices;
};

// The capsule's wire frame: four rings of uiSlices + 1 points each. The first two are the circles where the side
// meets the two end caps; the other two run up one side and down the other in the two upright planes, with the
// lower half of the turn moved to the bottom cap and the rest to the top. Each point's flag says whether a line goes
// on to the next one (not from the last point of a ring). The capsule has no colors.
bool BSCapsuleConstructor::CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                          BSScrapArray<unsigned char>& arBoolArray)
{
    unsigned int ringPoints = uiSlices + 1;
    float angleStep = TWOPI_BSShapeConstructor / uiSlices;
    unsigned int halfSlices = uiSlices / 2;
    arVertexArray.SetSize(ringPoints * 4);
    arBoolArray.SetSize(ringPoints * 4);

    float halfHeight = fHeight * 0.5f;
    float bottom = fRadius - halfHeight;
    float top = halfHeight - fRadius;

    for (unsigned int i = 0; i <= uiSlices; ++i)
    {
        bool lineToNext = i < uiSlices;
        float angle = i * angleStep;

        NiPoint3 circle = NiPoint3_ZERO;
        circle.x = sinf(angle);
        circle.y = cosf(angle);
        circle *= fRadius;

        arVertexArray[i] = circle + NiPoint3(0.0f, 0.0f, bottom);
        arBoolArray[i] = lineToNext;
        arVertexArray[ringPoints + i] = circle + NiPoint3(0.0f, 0.0f, top);
        arBoolArray[ringPoints + i] = lineToNext;

        circle.x += (i > halfSlices && i < uiSlices) ? bottom : top;
        arVertexArray[ringPoints * 2 + i] = NiPoint3(circle.z, circle.y, circle.x);
        arBoolArray[ringPoints * 2 + i] = lineToNext;
        arVertexArray[ringPoints * 3 + i] = NiPoint3(circle.y, circle.z, circle.x);
        arBoolArray[ringPoints * 3 + i] = lineToNext;
    }

    return true;
}
}   // namespace ns_BSCapsuleConstructor_CreateWireData

// @f4 0x141d07740
namespace ns_BSRingConstructor_CreateTriangleData {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};
class NiColorA;
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *, void *, unsigned, unsigned, unsigned);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
  BSTArrayBase elements;
  struct Functor {
    const void **vtable;
    BSScrapArrayAllocator *allocator;
  };

public:
  void reserve(unsigned count) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_SetAllocSize(&elements, &f, capacity, count, sizeof(T));
  }
  template <class U> unsigned append(U value, bool checkIndex) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index = elements.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (!checkIndex || index != ~0u)
      new (static_cast<T *>(data) + index) T(static_cast<T>(value));
    return index;
  }
};
extern const float TWOPI_BSShapeConstructor;
class BSRingConstructor {
public:
  virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &,
                                  BSScrapArray<NiColorA> &,
                                  BSScrapArray<unsigned short> &);
  float fOuterRadius, fInnerRadius;
  unsigned uiSlices;
};
// src: PC_PDB_2019 0x141d07740
bool BSRingConstructor::CreateTriangleData(
    BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray,
    BSScrapArray<unsigned short> &arIndicesArray) {
  float increment = TWOPI_BSShapeConstructor / uiSlices;
  arVertexArray.reserve(2 * (uiSlices + 1));
  arIndicesArray.reserve(6 * uiSlices);
  for (unsigned i = 0; i < uiSlices; ++i) {
    float angle = i * increment;
    float s = sinf(angle);
    float c = cosf(angle);
    arVertexArray.append(NiPoint3(fOuterRadius * s, fOuterRadius * c, 0), true);
    arVertexArray.append(NiPoint3(fInnerRadius * s, fInnerRadius * c, 0), true);
  }
  if (fOuterRadius > 0.f) arVertexArray.append(NiPoint3(0, 0, 0), true);
  if (fInnerRadius > 0.f) arVertexArray.append(NiPoint3(0, 0, 0), true);
  for (unsigned i = 0; i < uiSlices; ++i) {
    unsigned outer = i << 1;
    unsigned inner = 2 * i + 1;
    unsigned nextOuter = 0, nextInner = 1;
    if (i < uiSlices - 1) {
      nextOuter = outer + 2;
      nextInner = inner + 2;
    }
    arIndicesArray.append(outer, false);
    arIndicesArray.append(inner, false);
    arIndicesArray.append(nextOuter, false);
    arIndicesArray.append(nextInner, false);
    arIndicesArray.append(nextOuter, false);
    arIndicesArray.append(inner, false);
  }
  return true;
}
}   // namespace ns_BSRingConstructor_CreateTriangleData

// @f4 0x141d08500
namespace ns_BSDiskConstructor_CreateTriangleData {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};
class NiColorA;
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *, void *, unsigned, unsigned, unsigned);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
  BSTArrayBase elements;
  struct Functor {
    const void **vtable;
    BSScrapArrayAllocator *allocator;
  };

public:
  void reserve(unsigned count) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_SetAllocSize(&elements, &f, capacity, count, sizeof(T));
  }
  template <class U> unsigned append(U value, bool checkIndex) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index = elements.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (!checkIndex || index != ~0u)
      new (static_cast<T *>(data) + index) T(static_cast<T>(value));
    return index;
  }
};
extern const float TWOPI_BSShapeConstructor;
extern float DEG_360_BSShapeConstructor;
class BSDiskConstructor {
public:
  virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &,
                                  BSScrapArray<NiColorA> &,
                                  BSScrapArray<unsigned short> &);
  float fRadius, fStartAngle, fEndAngle;
  unsigned uiSlices;
};
// src: PC_PDB_2019 0x141d08500
bool BSDiskConstructor::CreateTriangleData(
    BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray,
    BSScrapArray<unsigned short> &arIndicesArray) {
  float increment = TWOPI_BSShapeConstructor / uiSlices;
  arVertexArray.reserve(uiSlices + 1);
  arIndicesArray.reserve(3 * uiSlices);
  float invTurn = 1.0f / DEG_360_BSShapeConstructor;
  float start = fStartAngle * uiSlices * invTurn;
  float lo = float(int(start));
  int first = int(start - lo < 0 ? lo - 1.0f : lo);
  float end = fEndAngle * uiSlices * invTurn;
  float hi = float(int(end));
  int last = int(hi - end < 0 ? hi + 1.0f : hi);
  if (fStartAngle >= fEndAngle)
    first -= uiSlices;
  for (int i = first; i <= last; ++i) {
    float angle = i == first  ? fStartAngle
                  : i == last ? fEndAngle
                              : i * increment;
    float x = fRadius * sinf(angle);
    float y = fRadius * cosf(angle);
    arVertexArray.append(NiPoint3(x, y, 0), true);
  }
  unsigned center = arVertexArray.append(NiPoint3(0, 0, 0), true);
  unsigned count = last - first + 1;
  for (unsigned i = 0; i < count; ++i) {
    arIndicesArray.append(i + 1, false);
    arIndicesArray.append(i, false);
    arIndicesArray.append(center, false);
  }
  return true;
}
}   // namespace ns_BSDiskConstructor_CreateTriangleData
