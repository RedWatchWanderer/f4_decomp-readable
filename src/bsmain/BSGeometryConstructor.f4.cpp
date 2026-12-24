// Functions of bsmain/BSGeometryConstructor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x141ce2a50
namespace ns_BSGeometryConstructor_AddOrientedWireBox {
// src: PC_PDB_2019 0x141ce2a50
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 NiPoint3_ZERO_2; // NiPoint3::ZERO
class NiColorA;
class NiMatrix3;

class BSShapeConstructor
{
public:
    BSShapeConstructor() {}
    virtual ~BSShapeConstructor();
};

class BSOrientedBoxConstructor : public BSShapeConstructor
{
public:
    BSOrientedBoxConstructor(const NiPoint3& arLeftVertex, const NiPoint3& arRightVertex, float afDepth, float afHeight)
        : kLeftVertex(arLeftVertex), kRightVertex(arRightVertex), fDepth(afDepth), fHeight(afHeight) {}
    NiPoint3 kLeftVertex;
    NiPoint3 kRightVertex;
    float fDepth;
    float fHeight;
};

class BSGeometryConstructor
{
public:
    void AddWireShape(BSShapeConstructor& arShape, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
    void AddOrientedWireBox(const NiPoint3& arLeftVertex, const NiPoint3& arRightVertex, float afDepth, float afHeight, const NiColorA& arColor, const NiMatrix3& arOrientation);
};

void BSGeometryConstructor::AddOrientedWireBox(const NiPoint3& arLeftVertex, const NiPoint3& arRightVertex, float afDepth, float afHeight, const NiColorA& arColor, const NiMatrix3& arOrientation)
{
    BSOrientedBoxConstructor orientedBoxConstructor(arLeftVertex, arRightVertex, afDepth, afHeight);
    AddWireShape(orientedBoxConstructor, NiPoint3_ZERO_2, arColor, arOrientation);
}
}   // namespace ns_BSGeometryConstructor_AddOrientedWireBox

// @f4 0x141ce2c00
namespace ns_BSGeometryConstructor_AddWireArrow_NiPoint3_NiPoint3_float_NiColorA_NiMatrix3 {
// src: PC_PDB_2019 0x141ce2c00

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& kPt) const { return NiPoint3(x - kPt.x, y - kPt.y, z - kPt.z); }

    float x;
    float y;
    float z;
};

class NiColorA;
class NiMatrix3;

class BSShapeConstructor {
public:
    virtual ~BSShapeConstructor();
};

// Builds an arrow of the given head size along a direction.
class BSArrowConstructor : public BSShapeConstructor {
public:
    BSArrowConstructor(float afSize, const NiPoint3& arDirection) : fSize(afSize), kDirection(arDirection) {}

    float fSize;
    NiPoint3 kDirection;
};

class BSGeometryConstructor {
public:
    void AddWireShape(BSShapeConstructor& arShape, const NiPoint3& arPosition, const NiColorA& arColor,
                      const NiMatrix3& arOrientation);
    void AddWireArrow(const NiPoint3& arStart, const NiPoint3& arEnd, float afSize, const NiColorA& arColor,
                      const NiMatrix3& arOrientation);
};

// Adds a wire arrow from the start point to the end point.
void BSGeometryConstructor::AddWireArrow(const NiPoint3& arStart, const NiPoint3& arEnd, float afSize,
                                         const NiColorA& arColor, const NiMatrix3& arOrientation)
{
    BSArrowConstructor kArrow(afSize, arEnd - arStart);
    AddWireShape(kArrow, arStart, arColor, arOrientation);
}
}   // namespace ns_BSGeometryConstructor_AddWireArrow_NiPoint3_NiPoint3_float_NiColorA_NiMatrix3

// @f4 0x141ce2e00
namespace ns_BSGeometryConstructor_AddDisk_float_NiPoint3_NiColorA_NiMatrix3 {
class NiPoint3;
class NiColorA;
class NiMatrix3;

class BSShapeConstructor
{
public:
    BSShapeConstructor() {}
    virtual ~BSShapeConstructor();
};

extern float DEG_360_BSGeometryConstructor;

class BSDiskConstructor : public BSShapeConstructor
{
public:
    BSDiskConstructor(float afRadius) : fRadius(afRadius), fInnerRadius(0.0f), fThickness(DEG_360_BSGeometryConstructor), uiSegments(0x24) {}

    float fRadius;
    float fInnerRadius;
    float fThickness;
    uint32_t uiSegments;
};

class BSGeometryConstructor
{
public:
    void AddDisk(float afRadius, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
    void AddShape(BSShapeConstructor& arShape, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
};

// src: PC_PDB_2019 0x141ce2e00
void BSGeometryConstructor::AddDisk(float afRadius, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation)
{
    BSDiskConstructor kDisk(afRadius);
    AddShape(kDisk, arCenter, arColor, arOrientation);
}
}   // namespace ns_BSGeometryConstructor_AddDisk_float_NiPoint3_NiColorA_NiMatrix3

// @f4 0x141ce2ee0
namespace ns_BSGeometryConstructor_AddShape {
class NiColorA
{
public:
    float red;
    float green;
    float blue;
    float alpha;
};

class NiMatrix3;
class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    unsigned int GetSize() const { return this->size; }
    bool SetSize(unsigned int count);
    T& operator[](size_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{};

class BSShapeConstructor
{
public:
    virtual ~BSShapeConstructor();
    virtual bool CreateData(BSScrapArray<NiPoint3>& vertices, BSScrapArray<NiColorA>& colors,
                            BSScrapArray<unsigned short>& indices);
};

class BSNiTriShapeConstructor
{
public:
    void AddTriangles(const BSScrapArray<NiPoint3>& vertices, const BSScrapArray<NiColorA>& colors,
                      const BSScrapArray<unsigned short>& indices);

private:
    unsigned char triangleData[0x28];
};

class BSGeometryConstructor
{
public:
    void AddShape(BSShapeConstructor& shape, const NiPoint3& position, const NiColorA& color,
                  const NiMatrix3& rotation);

protected:
    void TransformVertices(BSScrapArray<NiPoint3>& vertices, const NiPoint3& position, const NiMatrix3& rotation);

private:
    BSNiTriShapeConstructor triangles;
};

// src: PC_PDB_2019 0x141ce2ee0
void BSGeometryConstructor::AddShape(BSShapeConstructor& shape, const NiPoint3& position, const NiColorA& color,
                                     const NiMatrix3& rotation)
{
    BSScrapArray<NiPoint3> vertices;
    BSScrapArray<NiColorA> colors;
    BSScrapArray<unsigned short> indices;
    shape.CreateData(vertices, colors, indices);
    if (vertices.GetSize()) {
        TransformVertices(vertices, position, rotation);
        const unsigned int vertexCount = vertices.GetSize();
        if (colors.GetSize() != vertexCount) {
            colors.SetSize(vertexCount);
            for (unsigned int index = 0; index < vertexCount; ++index) {
                colors[index] = color;
            }
        }
        triangles.AddTriangles(vertices, colors, indices);
    }
}
}   // namespace ns_BSGeometryConstructor_AddShape

// @f4 0x141ce3060
namespace ns_BSGeometryConstructor_AddWireShape {
// Adds the wireframe of a shape, placed at a position with a rotation, in one colour.

// src: PC_PDB_2019 (class name)
class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

// src: PC_PDB_2019 (class name)
class NiMatrix3;

// src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : allocator(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    void* allocator;  // src: reasoned name
    void* data;
    uint32_t capacity;
};

// The out-of-line constructor and destructor of the array base (see BSTArray.h).
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayBase_ctor(this);
    }

    ~BSTArray()
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            if (size) {
                uint64_t remaining = size;
                do {
                    items->~T();
                    ++items;
                } while (--remaining);
            }
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    // src: PC_PDB_2019
    bool SetSize(uint32_t newSize);

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

// Builds the geometry of one kind of shape.  src: PC_PDB_2019 (class name)
class BSShapeConstructor {
public:
    // src: PC_PDB_2019 0x141d03be0
    virtual ~BSShapeConstructor();
    // src: reasoned name
    virtual void BuildTriangles(BSScrapArray<NiPoint3>& vertices, BSScrapArray<NiColorA>& colors, BSScrapArray<unsigned short>& indices);
    // src: reasoned name
    virtual void BuildLines(BSScrapArray<NiPoint3>& vertices, BSScrapArray<NiColorA>& colors, BSScrapArray<unsigned char>& flags);
};

// src: PC_PDB_2019 (class name)
class BSNiLinesConstructor {
public:
    // src: PC_PDB_2019 0x141d038b0
    void AddLines(const BSScrapArray<NiPoint3>& vertices, const BSScrapArray<NiColorA>& colors, const BSScrapArray<unsigned char>& flags);
};

// src: PC_PDB_2019 (class name)
class BSGeometryConstructor {
public:
    void AddWireShape(BSShapeConstructor& shape, const NiPoint3& position, const NiColorA& color, const NiMatrix3& rotation);

protected:
    // src: PC_PDB_2019 0x141ce43b0
    void TransformVertices(BSScrapArray<NiPoint3>& vertices, const NiPoint3& position, const NiMatrix3& rotation);

public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSNiLinesConstructor lines;  // src: reasoned name
};

// src: PC_PDB_2019 0x141ce3060
void BSGeometryConstructor::AddWireShape(BSShapeConstructor& shape, const NiPoint3& position, const NiColorA& color, const NiMatrix3& rotation)
{
    BSScrapArray<NiPoint3> vertices;
    BSScrapArray<NiColorA> colors;
    BSScrapArray<unsigned char> flags;
    shape.BuildLines(vertices, colors, flags);
    if (vertices.size) {
        TransformVertices(vertices, position, rotation);
        uint32_t count = vertices.size;
        if (colors.size != count) {
            colors.SetSize(count);
            for (uint32_t i = 0; i < count; ++i) {
                colors[i] = color;
            }
        }
        lines.AddLines(vertices, colors, flags);
    }
}
}   // namespace ns_BSGeometryConstructor_AddWireShape
