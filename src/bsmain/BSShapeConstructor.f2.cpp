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
#include "shared/BSShapeConstructor.h"
#include "shared/NiColorA.h"

// @f4 0x141d048a0  bsmain/BSShapeConstructor.cpp:151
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

class BSOrientedBoxConstructor : public BSShapeConstructor
{
  public:
    virtual bool CreateTriangleData(ShapePoints &points, void *attributes, ShapeIndices &indices) const;
    NiPoint3 LeftVertex, RightVertex;
    float fDepth, fHeight;
    virtual bool CreateWireData(ShapePoints &points, void *attributes, ShapeEdges &edges) const;
};

bool BSOrientedBoxConstructor::CreateTriangleData(ShapePoints &arVertexArray, void *, ShapeIndices &arIndicesArray) const
{
    arVertexArray.setSize(8);
    arIndicesArray.setSize(36);
    NiPoint3 up(0.0f, 0.0f, 1.0f);
    NiPoint3 perpVector = (LeftVertex - RightVertex).cross(up);
    perpVector.z = 0.0f;
    perpVector.unitize();
    perpVector = perpVector * fDepth;
    NiPoint3 heightVector(0.0f, 0.0f, fHeight);
    arVertexArray[0] = RightVertex - perpVector + heightVector;
    arVertexArray[1] = RightVertex + perpVector + heightVector;
    arVertexArray[2] = RightVertex - perpVector;
    arVertexArray[3] = RightVertex + perpVector;
    arVertexArray[4] = LeftVertex - perpVector + heightVector;
    arVertexArray[5] = LeftVertex + perpVector + heightVector;
    arVertexArray[6] = LeftVertex - perpVector;
    arVertexArray[7] = LeftVertex + perpVector;

    arIndicesArray[0] = 4;
    arIndicesArray[1] = 6;
    arIndicesArray[2] = 0;
    arIndicesArray[3] = 0;
    arIndicesArray[4] = 6;
    arIndicesArray[5] = 2;

    arIndicesArray[6] = 1;
    arIndicesArray[7] = 3;
    arIndicesArray[8] = 5;
    arIndicesArray[9] = 5;
    arIndicesArray[10] = 3;
    arIndicesArray[11] = 7;

    arIndicesArray[12] = 5;
    arIndicesArray[13] = 7;
    arIndicesArray[14] = 4;
    arIndicesArray[15] = 4;
    arIndicesArray[16] = 7;
    arIndicesArray[17] = 6;

    arIndicesArray[18] = 0;
    arIndicesArray[19] = 2;
    arIndicesArray[20] = 1;
    arIndicesArray[21] = 1;
    arIndicesArray[22] = 2;
    arIndicesArray[23] = 3;

    arIndicesArray[24] = 5;
    arIndicesArray[25] = 4;
    arIndicesArray[26] = 1;
    arIndicesArray[27] = 1;
    arIndicesArray[28] = 4;
    arIndicesArray[29] = 0;

    arIndicesArray[30] = 6;
    arIndicesArray[31] = 7;
    arIndicesArray[32] = 2;
    arIndicesArray[33] = 2;
    arIndicesArray[34] = 7;
    arIndicesArray[35] = 3;
    return true;
}
}   // namespace ns_BSOrientedBoxConstructor_CreateTriangleData

// @f4 0x141d04cf0  bsmain/BSShapeConstructor.cpp:197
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

class BSOrientedBoxConstructor : public BSShapeConstructor
{
  public:
    virtual bool CreateTriangleData(ShapePoints &points, void *attributes, ShapeIndices &indices) const;
    NiPoint3 LeftVertex, RightVertex;
    float fDepth, fHeight;
    virtual bool CreateWireData(ShapePoints &points, void *attributes, ShapeEdges &edges) const;
};

bool BSOrientedBoxConstructor::CreateWireData(ShapePoints &arVertexArray, void *, ShapeEdges &arBoolArray) const
{
    NiPoint3 up(0.0f, 0.0f, 1.0f);
    NiPoint3 side = (LeftVertex - RightVertex).cross(up);
    side.z = 0.0f;
    side.unitize();
    side = side * fDepth;
    NiPoint3 heightVector(0.0f, 0.0f, fHeight);
    arVertexArray.setSize(16);
    arBoolArray.setSize(16);

    // Trace the top and bottom outlines, then the remaining vertical edges.
    arVertexArray[0] = LeftVertex + side + heightVector;
    arVertexArray[1] = RightVertex + side + heightVector;
    arVertexArray[2] = RightVertex - side + heightVector;
    arVertexArray[3] = LeftVertex - side + heightVector;
    arVertexArray[4] = arVertexArray[0];
    arVertexArray[5] = LeftVertex + side;
    arVertexArray[6] = LeftVertex - side;
    arVertexArray[7] = RightVertex - side;
    arVertexArray[8] = RightVertex + side;
    arVertexArray[9] = arVertexArray[5];
    arVertexArray[10] = arVertexArray[3];
    arVertexArray[11] = arVertexArray[6];
    arVertexArray[12] = arVertexArray[1];
    arVertexArray[13] = arVertexArray[8];
    arVertexArray[14] = arVertexArray[2];
    arVertexArray[15] = arVertexArray[7];

    arBoolArray[0] = true;
    arBoolArray[1] = true;
    arBoolArray[2] = true;
    arBoolArray[3] = true;
    arBoolArray[4] = true;
    arBoolArray[5] = true;
    arBoolArray[6] = true;
    arBoolArray[7] = true;
    arBoolArray[8] = true;
    arBoolArray[9] = false;
    arBoolArray[10] = true;
    arBoolArray[11] = false;
    arBoolArray[12] = true;
    arBoolArray[13] = false;
    arBoolArray[14] = true;
    arBoolArray[15] = false;
    return true;
}
}   // namespace ns_BSOrientedBoxConstructor_CreateWireData

// @f4 0x141d05210  bsmain/BSShapeConstructor.cpp:261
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

class BSSphereConstructor : public BSShapeConstructor {
public:
    void CreateVertexArray(BSScrapArray<NiPoint3> &arVertexArray);
    float fRadius;
    unsigned int uiIterations;
};

// src: PC_PDB_2019 0x141d05210
void BSSphereConstructor::CreateVertexArray(BSScrapArray<NiPoint3> &arVertexArray)
{
    const float fsqrt2Recip = 1.0f / sqrtf(2.0f);
    const float nf = -fsqrt2Recip;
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
    arVertexArray[1] = NiPoint3(fsqrt2Recip, nf, 0.0f);
    arVertexArray[2] = NiPoint3(fsqrt2Recip, fsqrt2Recip, 0.0f);
    arVertexArray[3] = NiPoint3(0.0f, 0.0f, 1.0f);
    arVertexArray[4] = NiPoint3(fsqrt2Recip, fsqrt2Recip, 0.0f);
    arVertexArray[5] = NiPoint3(nf, fsqrt2Recip, 0.0f);
    arVertexArray[6] = NiPoint3(0.0f, 0.0f, 1.0f);
    arVertexArray[7] = NiPoint3(nf, fsqrt2Recip, 0.0f);
    arVertexArray[8] = NiPoint3(nf, nf, 0.0f);
    arVertexArray[9] = NiPoint3(0.0f, 0.0f, 1.0f);
    arVertexArray[10] = NiPoint3(nf, nf, 0.0f);
    arVertexArray[11] = NiPoint3(fsqrt2Recip, nf, 0.0f);
    arVertexArray[12] = NiPoint3(0.0f, 0.0f, -1.0f);
    arVertexArray[13] = NiPoint3(fsqrt2Recip, fsqrt2Recip, 0.0f);
    arVertexArray[14] = NiPoint3(fsqrt2Recip, nf, 0.0f);
    arVertexArray[15] = NiPoint3(0.0f, 0.0f, -1.0f);
    arVertexArray[16] = NiPoint3(nf, fsqrt2Recip, 0.0f);
    arVertexArray[17] = NiPoint3(fsqrt2Recip, fsqrt2Recip, 0.0f);
    arVertexArray[18] = NiPoint3(0.0f, 0.0f, -1.0f);
    arVertexArray[19] = NiPoint3(nf, nf, 0.0f);
    arVertexArray[20] = NiPoint3(nf, fsqrt2Recip, 0.0f);
    arVertexArray[21] = NiPoint3(0.0f, 0.0f, -1.0f);
    arVertexArray[22] = NiPoint3(fsqrt2Recip, nf, 0.0f);
    arVertexArray[23] = NiPoint3(nf, nf, 0.0f);
    for (unsigned i = 0; i < iterations; ++i) {
        const unsigned count = arVertexArray.size();
        for (unsigned j = 0; j < count; j += 3) {
            NiPoint3 p1 = arVertexArray[j];
            NiPoint3 p2 = arVertexArray[j + 1];
            NiPoint3 p3 = arVertexArray[j + 2];
            NiPoint3 midPoint1 = (p1 + p2) * 0.5f;
            NiPoint3 midPoint2 = (p2 + p3) * 0.5f;
            NiPoint3 midPoint3 = (p3 + p1) * 0.5f;
            midPoint1.Unitize();
            midPoint2.Unitize();
            midPoint3.Unitize();
            arVertexArray.append(p1, true);
            arVertexArray.append(midPoint1, true);
            arVertexArray.append(midPoint3, true);
            arVertexArray.append(midPoint1, true);
            arVertexArray.append(p2, true);
            arVertexArray.append(midPoint2, true);
            arVertexArray.append(midPoint2, true);
            arVertexArray.append(p3, true);
            arVertexArray.append(midPoint3, true);
            arVertexArray[j] = midPoint1;
            arVertexArray[j + 1] = midPoint2;
            arVertexArray[j + 2] = midPoint3;
        }
    }
    for (NiPoint3 *p = arVertexArray.begin(), *e = arVertexArray.end(); p != e; ++p)
        *p *= fRadius;
}
}   // namespace ns_BSSphereConstructor_CreateVertexArray

// @f4 0x141d05bf0  bsmain/BSShapeConstructor.cpp:318
namespace ns_BSCylinderConstructor_CreateTriangleData {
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
  float fhalfHeight = 0.5f * fHeight;
  float increment = TWOPI_BSShapeConstructor / uiSlices;
  arVertexArray.reserve(2 * (uiSlices + 1));
  arIndicesArray.reserve(6 * (uiSlices + 1));
  for (unsigned i = 0; i < uiSlices; ++i) {
    float angle = i * increment;
    float s = sinf(angle);
    float c = cosf(angle);
    arVertexArray.append(NiPoint3(fBottomRadius * s, fBottomRadius * c, -fhalfHeight), true);
    arVertexArray.append(NiPoint3(fTopRadius * s, fTopRadius * c, fhalfHeight), true);
  }
  unsigned uicenterBottomIndex = ~0u, uicenterTopIndex = ~0u;
  if (fBottomRadius > 0.f && !bTube)
    uicenterBottomIndex = arVertexArray.append(NiPoint3(0, 0, -fhalfHeight), true);
  if (fTopRadius > 0.f && !bTube)
    uicenterTopIndex = arVertexArray.append(NiPoint3(0, 0, fhalfHeight), true);
  for (unsigned i = 0; i < uiSlices; ++i) {
    unsigned bottom = i << 1;
    unsigned top = 2 * i + 1;
    unsigned uibottomVert2 = 0, uitopVert2 = 1;
    if (i < uiSlices - 1) {
      uibottomVert2 = bottom + 2;
      uitopVert2 = top + 2;
    }
    arIndicesArray.append(bottom, false);
    arIndicesArray.append(top, false);
    arIndicesArray.append(uibottomVert2, false);
    arIndicesArray.append(uitopVert2, false);
    arIndicesArray.append(uibottomVert2, false);
    arIndicesArray.append(top, false);
    if (uicenterBottomIndex != ~0u) {
      arIndicesArray.append(uibottomVert2, false);
      arIndicesArray.append(uicenterBottomIndex, false);
      arIndicesArray.append(bottom, false);
    }
    if (uicenterTopIndex != ~0u) {
      arIndicesArray.append(top, false);
      arIndicesArray.append(uicenterTopIndex, false);
      arIndicesArray.append(uitopVert2, false);
    }
  }
  return true;
}
}   // namespace ns_BSCylinderConstructor_CreateTriangleData

// @f4 0x141d062e0  bsmain/BSShapeConstructor.cpp:394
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
  unsigned uiverticalSlices = uiSlices / 2;
  float spokeAngle = TWOPI_BSShapeConstructor / uiverticalSlices;
  float height = fHeight;
  float heightInSegments = height * (1.0f / 256.0f);
  float rounded = float(int(heightInSegments));
  if (rounded - heightInSegments < 0.0f)
    rounded += 1.0f;
  unsigned segments = static_cast<unsigned>(rounded);
  float fraction = 1.0f / segments;
  float rise = fraction * height;
  arVertexArray.reserve(segments * (uiSlices + 1) + uiverticalSlices * 2);
  arBoolArray.reserve(segments * (uiSlices + 1) + uiverticalSlices * 2);
  for (unsigned uilayer = 0; uilayer <= segments; ++uilayer) {
    float radius =
        fBottomRadius + (fTopRadius - fBottomRadius) * uilayer * fraction;
    float height = uilayer * rise - 0.5f * fHeight;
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
  for (unsigned i = 0; i < uiverticalSlices; ++i) {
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

// @f4 0x141d06850  bsmain/BSShapeConstructor.cpp:449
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
    unsigned int uivertexCount = uiSlices * 4 + 2;
    arVertexArray.SetSize(uivertexCount);
    arIndicesArray.SetSize(uiSlices * 24);

    float halfHeight = fHeight * 0.5f;
    NiPoint3 bottomPole(0.0f, 0.0f, -halfHeight);
    NiPoint3 bottomRing(0.0f, 0.0f, (1.0f - sqrtf(0.5f)) * fRadius - halfHeight);
    NiPoint3 bottomSegment(0.0f, 0.0f, fRadius - halfHeight);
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
        arVertexArray[uiSlices + i] = bottomSegment + circle;
        arVertexArray[uiSlices * 2 + i] = topSide + circle;
        arVertexArray[uiSlices * 3 + i] = topRing + circle * diagonal;
    }
    arVertexArray[uivertexCount - 2] = bottomPole;
    arVertexArray[uivertexCount - 1] = topPole;

    unsigned short usslices = (unsigned short)uiSlices;
    unsigned int uiindex = 0;
    for (unsigned short i = 0; i < uiSlices - 1; ++i)
    {
        for (unsigned short ring = 0; ring < 3; ++ring)
        {
            unsigned short lower = ring * usslices + i;
            unsigned short upper = lower + usslices;
            arIndicesArray[uiindex++] = lower;
            arIndicesArray[uiindex++] = lower + 1;
            arIndicesArray[uiindex++] = upper + 1;
            arIndicesArray[uiindex++] = lower;
            arIndicesArray[uiindex++] = upper + 1;
            arIndicesArray[uiindex++] = upper;
        }
        arIndicesArray[uiindex++] = i + 1;
        arIndicesArray[uiindex++] = i;
        arIndicesArray[uiindex++] = uivertexCount - 2;
        arIndicesArray[uiindex++] = usslices * 3 + i;
        arIndicesArray[uiindex++] = usslices * 3 + (i + 1);
        arIndicesArray[uiindex++] = uivertexCount - 1;
    }

    for (unsigned short ring = 0; ring < 3; ++ring)
    {
        unsigned short start = ring * usslices;
        unsigned short last = start + usslices - 1;
        arIndicesArray[uiindex++] = last;
        arIndicesArray[uiindex++] = start;
        arIndicesArray[uiindex++] = start + usslices;
        arIndicesArray[uiindex++] = last;
        arIndicesArray[uiindex++] = start + usslices;
        arIndicesArray[uiindex++] = last + usslices;
    }
    arIndicesArray[uiindex++] = 0;
    arIndicesArray[uiindex++] = usslices - 1;
    arIndicesArray[uiindex++] = uivertexCount - 2;
    arIndicesArray[uiindex++] = usslices * 4 - 1;
    arIndicesArray[uiindex++] = usslices * 3;
    arIndicesArray[uiindex++] = uivertexCount - 1;

    return true;
}

}   // namespace ns_BSCapsuleConstructor_CreateTriangleData
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141d06d30  bsmain/BSShapeConstructor.cpp:542
namespace ns_BSCapsuleConstructor_CreateWireData {
// src: PC_PDB_2019 0x141d06d30 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
// Private stand-ins until include/ has these types.
class ScrapHeap;


// NiPoint3::ZERO and TWOPI (src: PDB 1.10.155), a static member and a constant the shared map does not name
extern const NiPoint3 NiPoint3_ZERO;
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

    float fhalfHeight = fHeight * 0.5f;
    float bottom = fRadius - fhalfHeight;
    float top = fhalfHeight - fRadius;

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

// @f4 0x141d07740  bsmain/BSShapeConstructor.cpp:708
namespace ns_BSRingConstructor_CreateTriangleData {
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
    unsigned uibottomVert1 = i << 1;
    unsigned inner = 2 * i + 1;
    unsigned nextOuter = 0, nextInner = 1;
    if (i < uiSlices - 1) {
      nextOuter = uibottomVert1 + 2;
      nextInner = inner + 2;
    }
    arIndicesArray.append(uibottomVert1, false);
    arIndicesArray.append(inner, false);
    arIndicesArray.append(nextOuter, false);
    arIndicesArray.append(nextInner, false);
    arIndicesArray.append(nextOuter, false);
    arIndicesArray.append(inner, false);
  }
  return true;
}
}   // namespace ns_BSRingConstructor_CreateTriangleData

// @f4 0x141d08500  bsmain/BSShapeConstructor.cpp:832
namespace ns_BSDiskConstructor_CreateTriangleData {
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
    float fangle = i == first  ? fStartAngle
                  : i == last ? fEndAngle
                              : i * increment;
    float x = fRadius * sinf(fangle);
    float y = fRadius * cosf(fangle);
    arVertexArray.append(NiPoint3(x, y, 0), true);
  }
  unsigned center = arVertexArray.append(NiPoint3(0, 0, 0), true);
  unsigned uicount = last - first + 1;
  for (unsigned i = 0; i < uicount; ++i) {
    arIndicesArray.append(i + 1, false);
    arIndicesArray.append(i, false);
    arIndicesArray.append(center, false);
  }
  return true;
}
}   // namespace ns_BSDiskConstructor_CreateTriangleData
