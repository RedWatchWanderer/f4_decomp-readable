// Functions of Scaleform/render/Render_ShapeMeshProvider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stddef.h>
#include <stdarg.h>
#include <new>
#include <string.h>
#include <atomic>

// @f4 0x1421d0580
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Render_ShapeMeshProvider {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Render_ShapeMeshProvider(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Render_ShapeMeshProvider

// @f4 0x1421d0f60
namespace ns_Scaleform_Render_ComputeBoundsFillAndStrokes {
namespace Scaleform { namespace Render {

enum BoundEdges { BoundEdges_Fill = 0 };

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
    Rect() : x1(1e30f), y1(1e30f), x2(-1e30f), y2(-1e30f) {}
};

template <class T>
class Matrix2x4 { public: T m[2][4]; };

struct StrokeGenerator;
struct ToleranceParams;

class ShapeDataInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned GetPathCount() const;
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Rewind() const;
};

template <class Matrix>
void ExpandBoundsToFill(const ShapeDataInterface& shape, const Matrix& trans, Rect<float>* bounds, BoundEdges edges);

template <class Matrix>
void ExpandBoundsToStrokes(const ShapeDataInterface& shape, const Matrix& trans, StrokeGenerator* gen, const ToleranceParams& tol, Rect<float>* bounds);

// src: PC_PDB_2019 0x1421d0f60
template <class Matrix>
Rect<float> ComputeBoundsFillAndStrokes(const ShapeDataInterface& shape, const Matrix& trans, StrokeGenerator* gen, const ToleranceParams& tol, BoundEdges edgesToCheck)
{
    Rect<float> bounds;
    ExpandBoundsToFill(shape, trans, &bounds, edgesToCheck);
    if (shape.GetPathCount())
    {
        shape.Rewind();
        ExpandBoundsToStrokes(shape, trans, gen, tol, &bounds);
    }
    return bounds;
}

template Rect<float> ComputeBoundsFillAndStrokes<Matrix2x4<float> >(const ShapeDataInterface&, const Matrix2x4<float>&, StrokeGenerator*, const ToleranceParams&, BoundEdges);

} }
}   // namespace ns_Scaleform_Render_ComputeBoundsFillAndStrokes

// @f4 0x1421d1000
namespace ns_Scaleform_Render_ComputeBoundsFillAndStrokesSimplified {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    unsigned int m8; // +0x8
    unsigned int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};

void Scaleform_Render_ExpandBoundsToFill_Scaleform_Render_Matrix2x4_float(void*, void*, Object*);
void Scaleform_Render_ExpandBoundsToStrokesSimplified(void*, void*, void*);

void* Scaleform_Render_ComputeBoundsFillAndStrokesSimplified(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = 0x7149f2ca;
    apArg1->m4 = 0x7149f2ca;
    apArg1->m8 = 0xf149f2ca;
    apArg1->mc = 0xf149f2ca;
    Scaleform_Render_ExpandBoundsToFill_Scaleform_Render_Matrix2x4_float(apArg2, apArg3, apArg1);
    if (apArg2->vf3() != 0)
    {
        apArg2->vf7();
        Scaleform_Render_ExpandBoundsToStrokesSimplified(apArg2, apArg3, apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ComputeBoundsFillAndStrokesSimplified

// @f4 0x1421d1230
namespace ns_Scaleform_Render_ComputeBoundsRoundStrokeSorter {
// src: PC_PDB_2019 0x1421d1230 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Min, Max); forced inline because the library declares them so
        template <typename T>
        __forceinline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }

        template <typename T>
        __forceinline const T Max(const T a, const T b)
        {
            return (b < a) ? a : b;
        }
    }

    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        struct ShapePosInfo;
        class ShapeDataInterface;

        template <class T>
        class Matrix2x4;

        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, ExpandToPoint, IsNormal)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

            void SetRect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }

            inline Rect<T>& ExpandToPoint(T x, T y);
            bool IsNormal() const { return (this->x2 >= this->x1) && (this->y2 >= this->y1); }
        };

        template <class T>
        inline Rect<T>& Rect<T>::ExpandToPoint(T x, T y)
        {
            this->x1 = Alg::Min<T>(this->x1, x);
            this->y1 = Alg::Min<T>(this->y1, y);
            this->x2 = Alg::Max<T>(this->x2, x);
            this->y2 = Alg::Max<T>(this->y2, y);
            return *this;
        }

        // src: PDB 1.10.155 (members, GetSize, operator[]): pages of 1 << Shift elements
        template <class T, unsigned int Shift, unsigned int PoolGrowth>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }
            const T& operator[](unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        namespace Math2D
        {
            // src: PDB 1.10.155 (enumerators)
            enum SegmentType
            {
                Seg_MoveTo = 0,
                Seg_LineTo = 1,
                Seg_QuadTo = 2,
                Seg_CubicTo = 3,
                Seg_EndPath = 4
            };

            // src: PDB 1.10.155 (helpers and their parameters)
            // the parameter of the quadratic's turning point in one coordinate, or -1 when it has none
            inline float QuadCurveExtremum(float x1, float x2, float x3)
            {
                float denominator = 2 * x2 - x1 - x3;
                return (denominator == 0) ? -1 : (x2 - x1) / denominator;
            }

            // the point at parameter t on a quadratic curve (de Casteljau)
            inline void PointOnQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, float* x,
                                         float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                *x = ax + t * (bx - ax);
                *y = ay + t * (by - ay);
            }

            // the point at parameter t on a cubic curve (de Casteljau)
            inline void PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                                          float t, float* x, float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                float cx = x3 + t * (x4 - x3);
                float cy = y3 + t * (y4 - y3);

                float abx = ax + t * (bx - ax);
                float aby = ay + t * (by - ay);
                float bcx = bx + t * (cx - bx);
                float bcy = by + t * (cy - by);

                *x = abx + t * (bcx - abx);
                *y = aby + t * (bcy - aby);
            }

            // the parameters of the cubic's turning points in one coordinate (-1 where there is none): the roots of
            // its derivative, a quadratic; a nearly vanishing leading term leaves the linear case
            inline void CubicCurveExtremum(float x1, float x2, float x3, float x4, float* t1, float* t2)
            {
                float cubic = x4 - 3 * x3 + 3 * x2 - x1;
                float quadratic = x3 - 2 * x2 + x1;
                float linear = x2 - x1;
                float discriminant;
                float epsilon = 0.001f;
                *t1 = -1;
                *t2 = -1;

                if (fabsf(cubic) > epsilon)
                {
                    discriminant = quadratic * quadratic - cubic * linear;
                    if (discriminant > 0)
                    {
                        discriminant = sqrtf(discriminant);
                        *t1 = -(quadratic - discriminant) / cubic;
                        *t2 = -(quadratic + discriminant) / cubic;
                    }
                    else if (discriminant == 0)
                    {
                        *t1 = -quadratic / cubic;
                    }
                }
                else
                {
                    if (fabsf(quadratic) > epsilon)
                        *t1 = -linear / (2 * quadratic);
                }
            }
        }

        // src: PDB 1.10.155 (members, accessors): the sorted stroke paths; a path's vertex count keeps flags in its top
        // bits, and a vertex index past the count wraps to the path's start
        class StrokeSorter
        {
        public:
            struct VertexType
            {
                float x;
                float y;
                float Dist;
                unsigned char segType;
                bool snapX;
                bool snapY;
            };

            struct PathType
            {
                unsigned int start;
                unsigned int numVer;
            };

            unsigned int GetPathCount() const { return (unsigned int)OutPaths.GetSize(); }

            unsigned int GetVertexCount(unsigned int pathIndex) const { return OutPaths[pathIndex].numVer & 0x0FFFFFFF; }

            const VertexType& GetVertex(unsigned int pathIndex, unsigned int vertexIndex) const
            {
                const PathType& path = OutPaths[pathIndex];
                unsigned int count = path.numVer & 0x0FFFFFFF;
                return OutVertices[path.start + ((vertexIndex < count) ? vertexIndex : vertexIndex - count)];
            }

            uint8_t unknown000[0x78];
            ArrayPaged<VertexType, 4, 16> OutVertices;
            ArrayPaged<PathType, 4, 16> OutPaths;
            unsigned int LastVertex;
        };

        // src: PDB 1.10.155 (member)
        struct StrokeGenerator
        {
            uint8_t unknown000[0xa8];
            StrokeSorter mStrokeSorter;
        };

        template <class Transformer>
        ShapePathType AddStrokeToSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned int strokeStyleIdx,
                                        const Transformer& trans, StrokeGenerator* gen);

        // The bounds of a stroke with round joins and caps: the bounds of its sorted paths (curves by their end points
        // and turning points) grown by half the stroke width.
        template <class Transformer>
        Rect<float> ComputeBoundsRoundStrokeSorter(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                   unsigned int strokeStyleIdx, const Transformer& trans, float scaledWidth,
                                                   StrokeGenerator* gen);

        template <>
        Rect<float> ComputeBoundsRoundStrokeSorter<Matrix2x4<float> >(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                                    unsigned int strokeStyleIdx,
                                                                    const Matrix2x4<float>& trans, float scaledWidth,
                                                                    StrokeGenerator* gen)
        {
            Rect<float> box(1e30f, 1e30f, -1e30f, -1e30f);
            AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);

            unsigned int pathIndex, vertexIndex;
            for (pathIndex = 0; pathIndex < gen->mStrokeSorter.GetPathCount(); ++pathIndex)
            {
                unsigned int count = gen->mStrokeSorter.GetVertexCount(pathIndex);
                float previousX = 0;
                float previousY = 0;
                for (vertexIndex = 0; vertexIndex < count;)
                {
                    const StrokeSorter::VertexType& point1 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);

                    if (point1.segType == Math2D::Seg_MoveTo || point1.segType == Math2D::Seg_LineTo)
                    {
                        box.ExpandToPoint(previousX = point1.x, previousY = point1.y);
                    }
                    else if (point1.segType == Math2D::Seg_QuadTo)
                    {
                        const StrokeSorter::VertexType& point2 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);
                        float px, py, param;
                        param = Math2D::QuadCurveExtremum(previousX, point1.x, point2.x);
                        if (param > 0 && param < 1)
                        {
                            Math2D::PointOnQuadCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, param, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        param = Math2D::QuadCurveExtremum(previousY, point1.y, point2.y);
                        if (param > 0 && param < 1)
                        {
                            Math2D::PointOnQuadCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, param, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        box.ExpandToPoint(point2.x, point2.y);
                        previousX = point2.x;
                        previousY = point2.y;
                    }
                    else if (point1.segType == Math2D::Seg_CubicTo)
                    {
                        const StrokeSorter::VertexType& point2 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);
                        const StrokeSorter::VertexType& point3 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);

                        float px, py, t1, t2;
                        Math2D::CubicCurveExtremum(previousX, point1.x, point2.x, point3.x, &t1, &t2);
                        if (t1 > 0 && t1 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t1, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        if (t2 > 0 && t2 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t2, &px, &py);
                            box.ExpandToPoint(px, py);
                        }

                        Math2D::CubicCurveExtremum(previousY, point1.y, point2.y, point3.y, &t1, &t2);
                        if (t1 > 0 && t1 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t1, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        if (t2 > 0 && t2 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t2, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        box.ExpandToPoint(point3.x, point3.y);
                        previousX = point3.x;
                        previousY = point3.y;
                    }
                }
            }

            if (box.IsNormal())
            {
                scaledWidth /= 2;
                box.x1 -= scaledWidth;
                box.y1 -= scaledWidth;
                box.x2 += scaledWidth;
                box.y2 += scaledWidth;
            }
            return box;
        }
    }
}
}   // namespace ns_Scaleform_Render_ComputeBoundsRoundStrokeSorter

// @f4 0x1421d2860
namespace ns_Scaleform_Render_ExpandBoundsToPath_Scaleform_Render_Matrix2x4_float {
// src: PC_PDB_2019 0x1421d2860 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Min, Max); forced inline because the library declares them so
        template <typename T>
        __forceinline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }

        template <typename T>
        __forceinline const T Max(const T a, const T b)
        {
            return (b < a) ? a : b;
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        struct ShapePosInfo;

        // src: PDB 1.10.155 (members)
        template <class T>
        struct Matrix2x4Data
        {
            T M[2][4];
        };

        // src: PDB 1.10.155 (base, Transform)
        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            inline void Transform(T* x, T* y) const;
        };

        // the point through the matrix: rotation and scale, then translation
        template <class T>
        inline void Matrix2x4<T>::Transform(T* x, T* y) const
        {
            T originalX = *x;
            T originalY = *y;
            *x = this->M[0][0] * originalX + this->M[0][1] * originalY + this->M[0][3];
            *y = this->M[1][0] * originalX + this->M[1][1] * originalY + this->M[1][3];
        }

        // src: PDB 1.10.155 (enumerators)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_MaxCoord = 6
        };

        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (slots 0 to 9)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned int GetFillStyleCount() const = 0;
            virtual unsigned int GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned int idx, FillStyleType* p) const = 0;
            virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const = 0;
            virtual unsigned int GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned int* styles) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
        };
        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, constructor, ExpandToPoint)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }

            inline Rect<T>& ExpandToPoint(T x, T y);
        };

        template <class T>
        inline Rect<T>& Rect<T>::ExpandToPoint(T x, T y)
        {
            this->x1 = Alg::Min<T>(this->x1, x);
            this->y1 = Alg::Min<T>(this->y1, y);
            this->x2 = Alg::Max<T>(this->x2, x);
            this->y2 = Alg::Max<T>(this->y2, y);
            return *this;
        }

        namespace Math2D
        {
            // src: PDB 1.10.155 (enumerators)
            enum SegmentType
            {
                Seg_MoveTo = 0,
                Seg_LineTo = 1,
                Seg_QuadTo = 2,
                Seg_CubicTo = 3,
                Seg_EndPath = 4
            };

            // src: PDB 1.10.155 (helpers and their parameters)
            // the parameter of the quadratic's turning point in one coordinate, or -1 when it has none
            inline float QuadCurveExtremum(float x1, float x2, float x3)
            {
                float denominator = 2 * x2 - x1 - x3;
                return (denominator == 0) ? -1 : (x2 - x1) / denominator;
            }

            // the point at parameter t on a quadratic curve (de Casteljau)
            inline void PointOnQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, float* x,
                                         float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                *x = ax + t * (bx - ax);
                *y = ay + t * (by - ay);
            }

            // the point at parameter t on a cubic curve (de Casteljau)
            inline void PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                                          float t, float* x, float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                float cx = x3 + t * (x4 - x3);
                float cy = y3 + t * (y4 - y3);

                float abx = ax + t * (bx - ax);
                float aby = ay + t * (by - ay);
                float bcx = bx + t * (cx - bx);
                float bcy = by + t * (cy - by);

                *x = abx + t * (bcx - abx);
                *y = aby + t * (bcy - aby);
            }

            // the parameters of the cubic's turning points in one coordinate (-1 where there is none): the roots of
            // its derivative, a quadratic; a nearly vanishing leading term leaves the linear case
            inline void CubicCurveExtremum(float x1, float x2, float x3, float x4, float* t1, float* t2)
            {
                float cubic = x4 - 3 * x3 + 3 * x2 - x1;
                float quadratic = x3 - 2 * x2 + x1;
                float linear = x2 - x1;
                float discriminant;
                float epsilon = 0.001f;
                *t1 = -1;
                *t2 = -1;

                if (fabsf(cubic) > epsilon)
                {
                    discriminant = quadratic * quadratic - cubic * linear;
                    if (discriminant > 0)
                    {
                        discriminant = sqrtf(discriminant);
                        *t1 = -(quadratic - discriminant) / cubic;
                        *t2 = -(quadratic + discriminant) / cubic;
                    }
                    else if (discriminant == 0)
                    {
                        *t1 = -quadratic / cubic;
                    }
                }
                else
                {
                    if (fabsf(quadratic) > epsilon)
                        *t1 = -linear / (2 * quadratic);
                }
            }
        }

        template <class Transformer>
        void ExpandBoundsToPath(const ShapeDataInterface& shape, const Transformer& trans, ShapePosInfo* pos, float* coord,
                                Rect<float>* bounds);

        // Grows bounds to one path of the shape, read from pos on and transformed: its points, and the turning points
        // of its curves.
        template <>
        void ExpandBoundsToPath<Matrix2x4<float> >(const ShapeDataInterface& shape, const Matrix2x4<float>& trans,
                                                   ShapePosInfo* pos, float* coord, Rect<float>* bounds)
        {
            trans.Transform(&coord[0], &coord[1]);
            bounds->ExpandToPoint(coord[0], coord[1]);
            float previousX = coord[0];
            float previousY = coord[1];

            PathEdgeType edgeKind;
            while ((edgeKind = shape.ReadEdge(pos, coord)) != Edge_EndPath)
            {
                if (edgeKind == Edge_LineTo)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    bounds->ExpandToPoint(coord[0], coord[1]);
                    previousX = coord[0];
                    previousY = coord[1];
                }
                else if (edgeKind == Edge_QuadTo)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    trans.Transform(&coord[2], &coord[3]);

                    float px, py, param;
                    param = Math2D::QuadCurveExtremum(previousX, coord[0], coord[2]);
                    if (param > 0 && param < 1)
                    {
                        Math2D::PointOnQuadCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], param, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    param = Math2D::QuadCurveExtremum(previousY, coord[1], coord[3]);
                    if (param > 0 && param < 1)
                    {
                        Math2D::PointOnQuadCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], param, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    bounds->ExpandToPoint(coord[2], coord[3]);
                    previousX = coord[2];
                    previousY = coord[3];
                }
                else if (edgeKind == Edge_CubicTo)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    trans.Transform(&coord[2], &coord[3]);
                    // the game's code transforms coord[3] and coord[4] here (as the library does), not the last point
                    trans.Transform(&coord[3], &coord[4]);

                    float px, py, t1, t2;

                    Math2D::CubicCurveExtremum(previousX, coord[0], coord[2], coord[4], &t1, &t2);
                    if (t1 > 0 && t1 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t1, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    if (t2 > 0 && t2 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t2, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }

                    Math2D::CubicCurveExtremum(previousY, coord[1], coord[3], coord[5], &t1, &t2);
                    if (t1 > 0 && t1 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t1, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    if (t2 > 0 && t2 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t2, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }

                    bounds->ExpandToPoint(coord[4], coord[5]);
                    previousX = coord[4];
                    previousY = coord[5];
                }
            }
        }    }
}
}   // namespace ns_Scaleform_Render_ExpandBoundsToPath_Scaleform_Render_Matrix2x4_float

// @f4 0x1421d3f20
namespace ns_Scaleform_Render_HitTestFillAndStrokes_Scaleform_Render_TransformerBase {
struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual int unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

bool Scaleform_Render_HitTestFill_Scaleform_Render_TransformerBase(Object* object);
bool Scaleform_Render_HitTestShapeStrokes_Scaleform_Render_TransformerBase(Object* object, void* arg, float a, float b, uint64_t p1, uint64_t p2);

bool Scaleform_Render_HitTestFillAndStrokes_Scaleform_Render_TransformerBase(Object* object, void* arg, float a, float b, uint64_t p1, uint64_t p2)
{
    if (Scaleform_Render_HitTestFill_Scaleform_Render_TransformerBase(object))
        return true;

    if (object->unk18() != 0) {
        object->unk38();
        return Scaleform_Render_HitTestShapeStrokes_Scaleform_Render_TransformerBase(object, arg, a, b, p1, p2);
    }

    return false;
}
}   // namespace ns_Scaleform_Render_HitTestFillAndStrokes_Scaleform_Render_TransformerBase

// @f4 0x1421d43d0
namespace ns_Scaleform_Render_HitTestRoundJoinStroke_Scaleform_Render_TransformerBase {
namespace Scaleform {
namespace Render {
class ShapeDataInterface;
struct ShapePosInfo;
class TransformerBase;
struct ToleranceParams;
class VertexPath {
public:
  virtual ~VertexPath();
  virtual void Clear();
  virtual float GetLastX() const;
  virtual float GetLastY() const;
  virtual void AddVertex(float, float);
};
struct StrokeSorter {
  struct PathType {
    unsigned start, numVer;
    unsigned count() const { return numVer & 0x0fffffff; }
  };
  struct VertexType {
    float x, y, Dist;
    unsigned char segType, snapX, snapY;
  };
  template <class T> struct Paged {
    void *pHeap;
    size_t Size, NumPages, MaxPages;
    T **Pages;
    const T &operator[](size_t i) const { return Pages[i >> 4][i & 15]; }
  };
  char sourcePathsAndSortOrder[120];
  Paged<VertexType> OutVertices;
  Paged<PathType> OutPaths;
  void *LastVertex;
  const VertexType &vertex(unsigned p, unsigned i) const {
    const PathType &path = OutPaths[p];
    unsigned n = path.count();
    if (i >= n)
      i -= n;
    return OutVertices[path.start + i];
  }
};
struct StrokeGenerator {
  char heapsAndStroker[168];
  StrokeSorter mStrokeSorter;
  VertexPath mPath;
};
extern int AddStrokeToSorter(const ShapeDataInterface &, ShapePosInfo *, unsigned,
                         const TransformerBase &, StrokeGenerator *);
extern void TessellateQuadCurve(VertexPath *, const ToleranceParams &, float, float,
                          float, float);
extern void TessellateCubicCurve(VertexPath *, const ToleranceParams &, float, float,
                          float, float, float, float);
extern bool HitTestRoundStroke(const VertexPath &, float, float, float);
template <class T>
bool HitTestRoundJoinStroke(const ShapeDataInterface &, ShapePosInfo *,
                            unsigned, const T &, float, float, float,
                            StrokeGenerator *, const ToleranceParams &);
// src: PC_PDB_2019 0x1421d43d0
template <>
bool HitTestRoundJoinStroke<TransformerBase>(
    const ShapeDataInterface &shape, ShapePosInfo *pos, unsigned strokeStyleIdx,
    const TransformerBase &trans, float scaledWidth, float x, float y,
    StrokeGenerator *gen, const ToleranceParams &tol) {
  AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);
  StrokeSorter &sorter = gen->mStrokeSorter;
  for (unsigned p = 0; p < (unsigned)sorter.OutPaths.Size; ++p) {
    unsigned count = sorter.OutPaths[p].count();
    gen->mPath.Clear();
    for (unsigned i = 0; i < count;) {
      const StrokeSorter::VertexType &v = sorter.vertex(p, i++);
      if (v.segType >= 2) {
        if (v.segType == 2) {
          const StrokeSorter::VertexType &end = sorter.vertex(p, i++);
          TessellateQuadCurve(&gen->mPath, tol, v.x, v.y, end.x, end.y);
        }
      } else
        gen->mPath.AddVertex(v.x, v.y);
      if (v.segType == 3) {
        const StrokeSorter::VertexType &c = sorter.vertex(p, i++);
        const StrokeSorter::VertexType &end = sorter.vertex(p, i++);
        TessellateCubicCurve(&gen->mPath, tol, v.x, v.y, c.x, c.y, end.x, end.y);
      }
    }
    if (HitTestRoundStroke(gen->mPath, scaledWidth, x, y))
      return true;
  }
  return false;
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_HitTestRoundJoinStroke_Scaleform_Render_TransformerBase

// @f4 0x1421d4ec0
namespace ns_Scaleform_Ptr_Scaleform_Render_DashArray_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_DashArray_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DashArray_ctor

// @f4 0x1421d4f10
namespace ns_Scaleform_Ptr_Scaleform_Render_MorphShapeData_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_MorphShapeData_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MorphShapeData_ctor

// @f4 0x1421d4f60
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Render_ShapeMeshProvider_2 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Render_ShapeMeshProvider_2(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Render_ShapeMeshProvider_2

// @f4 0x1421d4fa0
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Scaleform_Render_ShapeDataInterface {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Scaleform_Render_ShapeDataInterface(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Scaleform_Render_ShapeDataInterface

// @f4 0x1421d51b0
namespace ns_Scaleform_Render_MorphInterpolator_ctor {
struct Object;
struct Object2;

struct Object
{
    void* volatile m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
    float m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
    int m38;
    int m3c;
    int m40;
    int m44;
    int m48;
    int m4c;
    int m50;
    int m54;
    int m58;
    int m5c;
    int m60;
    int m64;
    int m68;
    int m6c;
    int m70;
    int m74;
    int m78;
    int m7c;
    int m80;
    int m84;
    int m88;
    int m8c;
    int m90;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
};

extern void* Scaleform_RefCountImplCore_vftable;
extern void* Scaleform_Render_MorphInterpolator_vftable;
void Scaleform_RefCountImpl_AddRef(void*);

Object* Scaleform_Render_MorphInterpolator_ctor(Object* apArg1, void* apArg2, void* apArg3, float apArg4, Object2* apArg5)
{
    apArg1->m0 = &Scaleform_RefCountImplCore_vftable;
    (&apArg1->m0)[0] = &Scaleform_Render_MorphInterpolator_vftable;
    (&apArg1->m8)[0] = 1;
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2);
    }
    apArg1->m10 = apArg2;
    if (apArg3 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg3);
    }
    apArg1->m18 = apArg3;
    (&apArg1->m20)[0] = apArg4;
    apArg1->m24 = apArg5->m0;
    apArg1->m28 = apArg5->m4;
    apArg1->m2c = apArg5->m8;
    apArg1->m30 = apArg5->mc;
    apArg1->m34 = apArg5->m10;
    apArg1->m38 = apArg5->m14;
    apArg1->m3c = apArg5->m18;
    apArg1->m40 = apArg5->m1c;
    apArg1->m44 = apArg5->m20;
    apArg1->m48 = apArg5->m24;
    apArg1->m4c = apArg5->m28;
    apArg1->m50 = apArg5->m2c;
    apArg1->m54 = apArg5->m30;
    apArg1->m58 = apArg5->m34;
    apArg1->m5c = apArg5->m0;
    apArg1->m60 = apArg5->m4;
    apArg1->m64 = apArg5->m8;
    apArg1->m68 = apArg5->mc;
    apArg1->m6c = apArg5->m10;
    apArg1->m70 = apArg5->m14;
    apArg1->m74 = apArg5->m18;
    apArg1->m78 = apArg5->m1c;
    apArg1->m7c = apArg5->m20;
    apArg1->m80 = apArg5->m24;
    apArg1->m84 = apArg5->m28;
    apArg1->m88 = apArg5->m2c;
    apArg1->m8c = apArg5->m30;
    apArg1->m90 = apArg5->m34;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_ctor

// @f4 0x1421d55a0
namespace ns_Scaleform_Render_StrokeStyleType_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

struct CopyTarget
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
};

CopyTarget* Scaleform_Render_StrokeStyleType_ctor(CopyTarget* destination, const CopyTarget* source)
{
    destination->unk00 = source->unk00;
    destination->unk04 = source->unk04;
    destination->unk08 = source->unk08;
    destination->unk0c = source->unk0c;
    destination->unk10 = source->unk10;

    if (source->unk18 != nullptr)
        Scaleform_RefCountImpl_AddRef(source->unk18);
    destination->unk18 = source->unk18;

    if (source->unk20 != nullptr)
        Scaleform_RefCountImpl_AddRef(source->unk20);
    destination->unk20 = source->unk20;

    return destination;
}
}   // namespace ns_Scaleform_Render_StrokeStyleType_ctor

// @f4 0x1421d57b0
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_dtor {
struct Object2
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* ptr);
};

extern Object2* Scaleform_Memory_pGlobalHeap;

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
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
    uint64_t unkA0;
    void* unkA8;
};

void Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_dtor(Object* object)
{
    void* buffer = object->unkA8;
    void* inlineBuffer = &object->unk18;

    if (buffer != inlineBuffer)
        Scaleform_Memory_pGlobalHeap->unk60(buffer);

    object->unkA8 = inlineBuffer;
    object->unk08 = 0;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_dtor

// @f4 0x1421d5810
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_dtor {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ArrayStaticBuffPOD
{
    void* pHeap;
    uint64_t Size;
    uint64_t Reserved;
    uint32_t Static[16];
    uint32_t* Data;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_dtor(ArrayStaticBuffPOD* const object)
{
    uint32_t* current = object->Data;
    uint32_t* head = object->Static;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->Data = head;
        object->Size = 0;
    }
    else
    {
        object->Data = head;
        object->Size = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_dtor

// @f4 0x1421d5870
namespace ns_Scaleform_ArrayStaticBuffPOD_dtor_Render_ShapeMeshProvider {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    void* unknown018;
    uint8_t unknown020[0x1f8];
    void* unknown218;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern "C" Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_dtor_Render_ShapeMeshProvider(Object* object)
{
    void* current = object->unknown218;
    void* head = &object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown218 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown218 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_dtor_Render_ShapeMeshProvider

// @f4 0x1421d58d0
namespace ns_Scaleform_ArrayStaticBuffPOD_dtor_Render_ShapeMeshProvider_2 {
struct Object2
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* ptr);
};

extern Object2* Scaleform_Memory_pGlobalHeap;

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t inlineBuffer[0x300];
    void* buffer;
};

void Scaleform_ArrayStaticBuffPOD_dtor_Render_ShapeMeshProvider_2(Object* object)
{
    void* buffer = object->buffer;
    void* inlineBuffer = &object->inlineBuffer[0];

    if (buffer != inlineBuffer)
        Scaleform_Memory_pGlobalHeap->unk60(buffer);

    object->buffer = inlineBuffer;
    object->unk08 = 0;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_dtor_Render_ShapeMeshProvider_2

// @f4 0x1421d5990
namespace ns_Scaleform_Render_ShapeDataFloatTempl_dtor_Render_ShapeMeshProvider {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned char m30; // +0x30
};

void Scaleform_ArrayDataBase_dtor_AS3_All_2(void*);
void Scaleform_ArrayDataBase_dtor_AS3_All_6(void*);
void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_Render_ShapeDataFloatTempl_dtor_Render_ShapeMeshProvider(Object* apArg1)
{
    Scaleform_ArrayDataBase_dtor_AS3_All_6(&apArg1->m30);
    Scaleform_ArrayDataBase_dtor_AS3_All_2(&apArg1->m18);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_dtor_Render_ShapeMeshProvider

// @f4 0x1421d5a20
namespace ns_Scaleform_Render_MeshProvider_KeySupport_dtor {
extern uint8_t Scaleform_Render_MeshProvider_KeySupport_vftable;
extern uint8_t Scaleform_Render_MeshProvider_KeySupport_vftable_2;
extern uint8_t Scaleform_Render_MeshProvider_vftable;

void Scaleform_Render_MeshKeySetHandle_releaseCache(void* p);
void Scaleform_RefCountImplCore_dtor(void* p);

struct Object {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

void Scaleform_Render_MeshProvider_KeySupport_dtor(Object* object)
{
    object->vtable = &Scaleform_Render_MeshProvider_KeySupport_vftable;
    object->unk10 = &Scaleform_Render_MeshProvider_KeySupport_vftable_2;
    Scaleform_Render_MeshKeySetHandle_releaseCache(&object->unk18);
    object->unk10 = &Scaleform_Render_MeshProvider_vftable;
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_Render_MeshProvider_KeySupport_dtor

// @f4 0x1421d5a70
namespace ns_Scaleform_Render_MorphInterpolator_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Render_MorphInterpolator_dtor(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_dtor

// @f4 0x1421d5b50
namespace ns_Scaleform_Render_Scale9GridTess_dtor {
struct Object
{
    uint8_t unknown000[0x190];
    void* unknown190;
    uint8_t unknown198[0x8];
    uint8_t unknown1a0;
    uint8_t unknown1a1[0x8f];
    void* unknown230;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Scale9GridTess_dtor(Object* object)
{
    void* current = object->unknown230;
    void* head = &object->unknown1a0;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown230 = head;
        object->unknown190 = 0;
    }
    else
    {
        object->unknown230 = head;
        object->unknown190 = 0;
    }
}
}   // namespace ns_Scaleform_Render_Scale9GridTess_dtor

// @f4 0x1421d5bc0
namespace ns_Scaleform_Render_ShapeMeshProvider_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    void* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
    void* m60; // +0x60
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_MeshProvider_vftable[];
extern unsigned char Scaleform_Render_MeshProvider_KeySupport_vftable[];
extern unsigned char Scaleform_Render_MeshProvider_KeySupport_vftable_2[];
extern unsigned char Scaleform_Render_ShapeMeshProvider_vftable[];
extern unsigned char Scaleform_Render_ShapeMeshProvider_vftable_2[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_Render_MeshKeySetHandle_releaseCache(void*);

void Scaleform_Render_ShapeMeshProvider_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_Render_ShapeMeshProvider_vftable;
    apArg1->m10 = Scaleform_Render_ShapeMeshProvider_vftable_2;
    if (apArg1->m60 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m60);
    }
    if (apArg1->m58 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m58);
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m40);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m28);
    apArg1->m0 = Scaleform_Render_MeshProvider_KeySupport_vftable;
    apArg1->m10 = Scaleform_Render_MeshProvider_KeySupport_vftable_2;
    Scaleform_Render_MeshKeySetHandle_releaseCache(&apArg1->m18);
    apArg1->m10 = Scaleform_Render_MeshProvider_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_dtor

// @f4 0x1421d5c70
namespace ns_Scaleform_Ptr_Scaleform_Render_MorphShapeData_operator_assign {
// src: PC_PDB_2019 0x1421d5c70
namespace Scaleform
{
	class Unnamed;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MorphShapeData_operator_assign

// @f4 0x1421d5cb0
namespace ns_Scaleform_Ptr_Scaleform_Render_Scale9GridInfo_operator_assign {
// src: PC_PDB_2019 0x1421d5cb0
namespace Scaleform
{
	class Unnamed;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Scale9GridInfo_operator_assign

// @f4 0x1421d5cf0
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_operator_assign {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_operator_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_operator_assign

// @f4 0x1421d5f44
namespace ns_Scaleform_Render_MeshProvider_KeySupport_vector_deleting_dtor {
namespace Scaleform {
namespace Render {

struct MeshProvider_KeySupportPrimaryBase {
    virtual ~MeshProvider_KeySupportPrimaryBase();
    char pad[0x8];
};

struct MeshProvider_KeySupportSecondaryBase {
    virtual ~MeshProvider_KeySupportSecondaryBase();
};

class MeshProvider_KeySupport : public MeshProvider_KeySupportPrimaryBase, public MeshProvider_KeySupportSecondaryBase {
public:
    // src: RTTI 0x1421d5f44
    virtual ~MeshProvider_KeySupport();
};

} // namespace Render
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::Render::MeshProvider_KeySupport>();
}   // namespace ns_Scaleform_Render_MeshProvider_KeySupport_vector_deleting_dtor

// @f4 0x1421d5f50
namespace ns_Scaleform_Render_MeshProvider_RCImpl_vector_deleting_dtor {
namespace Scaleform
{
    // src: reasoned from the reference count and the MeshProvider_KeySupport base symbols.
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();
        int RefCount;
    };

    template <class C, int Stat>
    class RefCountBase : public RefCountImpl
    {
    };

    namespace Render
    {
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
        };

        // src: PC_PDB_2019 0x1421d5f50
        // Destruction through MeshProvider adjusts to the complete object.
        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            virtual ~MeshProvider_RCImpl();
        };

        // src: reasoned from the construction of a reference-counted provider.
        template <class T>
        inline T* CreateProvider()
        {
            return new T;
        }

        template MeshProvider_RCImpl* CreateProvider<MeshProvider_RCImpl>();
    }
}
}   // namespace ns_Scaleform_Render_MeshProvider_RCImpl_vector_deleting_dtor

// @f4 0x1421d5f5c
namespace ns_Scaleform_Render_ShapeMeshProvider_vector_deleting_dtor {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_Render_ShapeMeshProvider_scalar_deleting_dtor();
    char pad[0x8];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_Render_ShapeMeshProvider_scalar_deleting_dtor();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1421d5f5c
    virtual void Scaleform_Render_ShapeMeshProvider_scalar_deleting_dtor();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_vector_deleting_dtor

// @f4 0x1421d5f70
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_ShapeMeshProvider {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Render_ShapeMeshProvider(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_ShapeMeshProvider

// @f4 0x1421d5fb0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_ShapeMeshProvider_2 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Render_ShapeMeshProvider_2(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_ShapeMeshProvider_2

// @f4 0x1421d5ff0
namespace ns_Scaleform_Render_ShapeDataFloatTempl_scalar_deleting_dtor_Render_ShapeMeshProvider {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned char m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_AS3_All_2(void*);
void Scaleform_ArrayDataBase_dtor_AS3_All_6(void*, int);
void Scaleform_RefCountImplCore_dtor(void*);

void* Scaleform_Render_ShapeDataFloatTempl_scalar_deleting_dtor_Render_ShapeMeshProvider(Object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_AS3_All_6(&apArg1->m30, apArg2);
    Scaleform_ArrayDataBase_dtor_AS3_All_2(&apArg1->m18);
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_scalar_deleting_dtor_Render_ShapeMeshProvider

// @f4 0x1421d6040
namespace ns_Scaleform_Render_TransformerWrapper_scalar_deleting_dtor_Render_ShapeMeshProvider {
void operator_delete_void(void *object);

extern void *Scaleform_Render_TransformerBase_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_Render_TransformerWrapper_scalar_deleting_dtor_Render_ShapeMeshProvider(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_TransformerBase_vftable;
    if (flags & 1)
        operator_delete_void(object);
    return object;
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_scalar_deleting_dtor_Render_ShapeMeshProvider

// @f4 0x1421d6070
namespace ns_Scaleform_Render_TransformerWrapper_scalar_deleting_dtor_Render_ShapeMeshProvider_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_TransformerBase_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_Render_TransformerWrapper_scalar_deleting_dtor_Render_ShapeMeshProvider_2(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_TransformerBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_scalar_deleting_dtor_Render_ShapeMeshProvider_2

// @f4 0x1421d60a0
namespace ns_Scaleform_Render_MeshProvider_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_MeshProvider_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_Render_MeshProvider_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_MeshProvider_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MeshProvider_scalar_deleting_dtor

// @f4 0x1421d60d0
namespace ns_Scaleform_Render_MeshProvider_KeySupport_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct MeshProviderKeySupport;
struct Object2;

struct MeshProviderKeySupport
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_MeshProvider_vftable[];
extern unsigned char Scaleform_Render_MeshProvider_KeySupport_vftable[];
extern unsigned char Scaleform_Render_MeshProvider_KeySupport_vftable_2[];
void* Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_Render_MeshKeySetHandle_releaseCache(void*, int);

// src: PC_PDB_2019 0x1421d60d0 (Scaleform::Render::MeshProvider_KeySupport vector deleting destructor)
void* MeshProviderKeySupport_VectorDeletingDestructor(MeshProviderKeySupport* self, int flags)
{
    self->m0 = Scaleform_Render_MeshProvider_KeySupport_vftable;
    self->m10 = Scaleform_Render_MeshProvider_KeySupport_vftable_2;
    Scaleform_Render_MeshKeySetHandle_releaseCache(&self->m18, flags);
    self->m10 = Scaleform_Render_MeshProvider_vftable;
    Scaleform_RefCountImplCore_dtor(self);
    if ((flags & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_MeshProvider_KeySupport_scalar_deleting_dtor

// @f4 0x1421d6140
namespace ns_Scaleform_Render_MeshProvider_RCImpl_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_MeshProvider_vftable[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* Scaleform_Render_MeshProvider_RCImpl_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m10 = Scaleform_Render_MeshProvider_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MeshProvider_RCImpl_scalar_deleting_dtor

// @f4 0x1421d6190
namespace ns_Scaleform_Render_MorphInterpolator_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Render_MorphInterpolator_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_scalar_deleting_dtor

// @f4 0x1421d61f0
namespace ns_Scaleform_Render_MorphShapeData_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_MorphShapeData_dtor(void*, int);

void* Scaleform_Render_MorphShapeData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_MorphShapeData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MorphShapeData_scalar_deleting_dtor

// @f4 0x1421d6230
namespace ns_Scaleform_Render_ShapeMeshProvider_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_ShapeMeshProvider_dtor(void*, int);

void* Scaleform_Render_ShapeMeshProvider_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_ShapeMeshProvider_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_scalar_deleting_dtor

// @f4 0x1421d6270
namespace ns_Scaleform_Render_TransformerBase_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_TransformerBase_vftable[];
void operator_delete_void(Object*, unsigned char);

void* Scaleform_Render_TransformerBase_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_TransformerBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_TransformerBase_scalar_deleting_dtor

// @f4 0x1421d62a0
namespace ns_Scaleform_Render_MeshProvider_AddRef {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_MeshProvider_AddRef() {
}
}   // namespace ns_Scaleform_Render_MeshProvider_AddRef

// @f4 0x1421d62b0
namespace ns_Scaleform_Render_MeshProvider_RCImpl_AddRef {
namespace Scaleform {

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    int RefCount;
    void AddRef();
};

template <class T, int Stat>
class RefCountBase : public RefCountVImpl {
};

namespace Render {

class MeshProvider {
public:
    virtual ~MeshProvider();
    virtual void AddRef() = 0;
};

class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider {
public:
    virtual void AddRef();
};

// src: PC_PDB_2019 0x1421d62b0
void MeshProvider_RCImpl::AddRef() {
    RefCountVImpl::AddRef();
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_MeshProvider_RCImpl_AddRef

// @f4 0x1421d62c0
namespace ns_Scaleform_Render_ShapeMeshProvider_AttachShape {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    void* m60; // +0x60
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void* vf14(void*, int, void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void* Scaleform_RefCountImpl_AddRef(void*, void*, void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_Render_MorphShapeData_ctor(void*, void*);
void Scaleform_Render_ShapeMeshProvider_acquireShapeData(void*);
void* Scaleform_Render_ShapeMeshProvider_createMorphData(void*);

void Scaleform_Render_ShapeMeshProvider_AttachShape(Object* apArg1, void* apArg2, void* apArg3)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2, apArg3);
    }
    if (apArg1->m58 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m58);
    }
    apArg1->m58 = apArg2;
    void* value9 = apArg2;
    {
        int tmp;
        if (apArg3 != 0)
        {
            tmp = 0x47;
            void* result3 = Scaleform_Memory_pGlobalHeap->vf14(apArg1, 0x118, &tmp);
            void* value6;
            if (result3 != 0)
            {
                void* result4 = Scaleform_Render_MorphShapeData_ctor(result3, apArg3);
                value6 = result4;
            }
            else
            {
                value6 = 0;
            }
            if (apArg1->m60 != 0)
            {
                Scaleform_RefCountImpl_Release(apArg1->m60);
            }
            apArg1->m60 = value6;
            Scaleform_Render_ShapeMeshProvider_createMorphData(apArg1);
            value9 = value6;
        }
    }
    Scaleform_Render_ShapeMeshProvider_acquireShapeData(apArg1);
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_AttachShape

// @f4 0x1421d6370
namespace ns_Scaleform_ArrayBase_Clear_Render_ShapeMeshProvider {
void Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(void* self, void* arg, uint64_t flags);

struct Container
{
    uint64_t unk00;
    uint64_t count;
    uint64_t unk10;
};

void Scaleform_ArrayBase_Clear_Render_ShapeMeshProvider(Container* self)
{
    if (self->count > 0 && (self->unk10 & ~(uint64_t)1) > 0)
        Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(self, self, 0);
    self->count = 0;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_Render_ShapeMeshProvider

// @f4 0x1421d63c0
namespace ns_Scaleform_ArrayBase_Clear_Render_ShapeMeshProvider_2 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_Render_ShapeMeshProvider_2(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_Render_ShapeMeshProvider_2

// @f4 0x1421d6420
namespace ns_Scaleform_ArrayBase_Clear_Render_ShapeMeshProvider_3 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_Render_ShapeMeshProvider_3(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_Render_ShapeMeshProvider_3

// @f4 0x1421d64a0
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_Clear {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    unsigned char m18; // +0x18
    uint8_t pad19[0x8f];
    void* ma8; // +0xa8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_Clear(Object* apArg1)
{
    if (apArg1->ma8 != &apArg1->m18)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->ma8);
        apArg1->ma8 = &apArg1->m18;
        apArg1->m8 = 0;
        return;
    }
    apArg1->ma8 = &apArg1->m18;
    apArg1->m8 = 0;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_Clear

// @f4 0x1421d6500
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_Clear {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ArrayStaticBuffPOD
{
    void* pHeap;
    uint64_t Size;
    uint64_t Reserved;
    uint32_t Static[16];
    uint32_t* Data;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_Clear(ArrayStaticBuffPOD* const object)
{
    uint32_t* current = object->Data;
    uint32_t* head = object->Static;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->Data = head;
        object->Size = 0;
    }
    else
    {
        object->Data = head;
        object->Size = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_Clear

// @f4 0x1421d6560
namespace ns_Scaleform_ArrayStaticBuffPOD_Clear_Render_ShapeMeshProvider {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    void* unknown018;
    uint8_t unknown020[0x1f8];
    void* unknown218;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern "C" Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Clear_Render_ShapeMeshProvider(Object* object)
{
    void* current = object->unknown218;
    void* head = &object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown218 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown218 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Clear_Render_ShapeMeshProvider

// @f4 0x1421d65c0
namespace ns_Scaleform_ArrayStaticBuffPOD_Clear_Render_ShapeMeshProvider_2 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    unsigned char m18; // +0x18
    uint8_t pad19[0x2ff];
    void* m318; // +0x318
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Clear_Render_ShapeMeshProvider_2(Object* apArg1)
{
    if (apArg1->m318 != &apArg1->m18)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m318);
        apArg1->m318 = &apArg1->m18;
        apArg1->m8 = 0;
        return;
    }
    apArg1->m318 = &apArg1->m18;
    apArg1->m8 = 0;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Clear_Render_ShapeMeshProvider_2

// @f4 0x1421d6620
namespace ns_Scaleform_Render_ShapeDataFloatTempl_Clear {
namespace Scaleform {

template<class T, int N> struct AllocatorLH {};
template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, int N, class P>
struct ArrayLH : ArrayDataBase<T, AllocatorLH<T, N>, P>
{
    void Clear() { this->ResizeNoConstruct(this, 0); }
};

template<class T, int N, class P>
struct ArrayLH_POD : ArrayDataBase<T, AllocatorLH_POD<T, N>, P>
{
    void Clear()
    {
        if (0 < this->Size && 0 < (this->Policy.Capacity >> 1))
            this->Reserve(this, 0);
        this->Size = 0;
    }
};

namespace Render {

struct FillStyleType { uint64_t Type; void* pFill; };
struct StrokeStyleType { uint64_t a; uint64_t b; };

class ShapeDataInterface
{
public:
    virtual void v00();
    virtual void v01();
    uint64_t RefCount;
};

template <class Container>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
    void Clear();

    uint32_t Status;                        // 0x10
    ArrayLH<FillStyleType, 2, ArrayDefaultPolicy> Fills;     // 0x18
    ArrayLH<StrokeStyleType, 2, ArrayDefaultPolicy> Strokes; // 0x30
    Container* Data;                        // 0x48
    uint32_t StartingPos;                   // 0x50
    float StartX;                           // 0x54
    float StartY;                           // 0x58
    float LastX;                            // 0x5c
    float LastY;                            // 0x60
};

// src: PC_PDB_2019 0x1421d6620
template<>
void ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::Clear()
{
    Status = 0;
    Fills.Clear();
    Strokes.Clear();
    Data->Clear();
    StartX = 0;
    StartY = 0;
    LastX = 0;
    LastY = 0;
}

}}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_Clear

// @f4 0x1421d66a0
namespace ns_Scaleform_Render_MeshGenerator_Clear {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    unsigned char m78; // +0x78
    uint8_t pad79[0x27];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x567];
    unsigned char m608; // +0x608
    uint8_t pad609[0x57];
    unsigned char m660; // +0x660
    uint8_t pad661[0xcf];
    unsigned char m730; // +0x730
    uint8_t pad731[0x29f];
    unsigned char m9d0; // +0x9d0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
};

void Scaleform_Render_LinearHeap_ClearAndRelease(void*);

void Scaleform_Render_MeshGenerator_Clear(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->ma0;
    sub->vf1();
    Object3* sub2 = (Object3*)&apArg1->m608;
    sub2->vf1();
    Object4* sub3 = (Object4*)&apArg1->m660;
    sub3->vf1();
    Object5* sub4 = (Object5*)&apArg1->m730;
    sub4->vf1();
    Object6* sub5 = (Object6*)&apArg1->m9d0;
    sub5->vf1();
    Scaleform_Render_LinearHeap_ClearAndRelease(apArg1);
    Scaleform_Render_LinearHeap_ClearAndRelease(&apArg1->m28);
    Scaleform_Render_LinearHeap_ClearAndRelease(&apArg1->m50);
    Scaleform_Render_LinearHeap_ClearAndRelease(&apArg1->m78);
}
}   // namespace ns_Scaleform_Render_MeshGenerator_Clear

// @f4 0x1421d6720
namespace ns_Scaleform_Render_BitSet_Clr {
struct BitSet_1421d9fd0;

struct BitSet_1421d6720 {
    uint32_t size;
    uint32_t* bits;
};
void Scaleform_Render_BitSet_resize(BitSet_1421d9fd0*,uint32_t);

void Scaleform_Render_BitSet_Clr(BitSet_1421d6720* set, uint32_t index)
{
    if (index >= set->size)
        Scaleform_Render_BitSet_resize((BitSet_1421d9fd0*)set, index + 1);

    uint32_t* word = &set->bits[index >> 5];
    *word &= ~(1u << (index & 0x1f));
}
}   // namespace ns_Scaleform_Render_BitSet_Clr

// @f4 0x1421d68f0
namespace ns_Scaleform_Render_Math2D_CubicCurveExtremum {
// src: PC_PDB_2019 0x1421d68f0 (function name)
// src: PDB 1.10.155 (parameter names)
namespace Scaleform
{
    namespace Render
    {
        namespace Math2D
        {
            // The parameters (in 0 .. 1 or beyond) where the cubic curve with coordinates x1 .. x4 has its extremes along
            // that axis: the roots of its derivative. Each of t1 and t2 is -1 when there is no such root; when the curve
            // is almost quadratic, only t1 is set.
            void CubicCurveExtremum(float x1, float x2, float x3, float x4, float* t1, float* t2)
            {
                float cubic = x4 - 3 * x3 + 3 * x2 - x1;
                float square = x3 - 2 * x2 + x1;
                float linear = x2 - x1;
                float discriminant;
                float tolerance = 0.001f;
                *t1 = -1;
                *t2 = -1;

                if (fabsf(cubic) > tolerance)
                {
                    discriminant = square * square - cubic * linear;
                    if (discriminant > 0)
                    {
                        // two roots: a loop or an S
                        discriminant = sqrtf(discriminant);
                        *t1 = -(square - discriminant) / cubic;
                        *t2 = -(square + discriminant) / cubic;
                    }
                    else if (discriminant == 0)
                    {
                        *t1 = -square / cubic;
                    }
                }
                else
                {
                    if (fabsf(square) > tolerance)
                    {
                        *t1 = -linear / (2 * square);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Math2D_CubicCurveExtremum

// @f4 0x1421d6a20
namespace ns_Scaleform_Render_ShapeDataFloatTempl_CubicTo {
struct ArrayData
{
    uint8_t* data; // +0x0
    uint64_t size; // +0x8
    uint64_t capacity; // +0x10
};

struct Encoder
{
    ArrayData* data; // +0x0
};

struct ShapeData
{
    uint8_t pad0[0x10];
    uint32_t status; // +0x10
    uint8_t pad14[0x34];
    ArrayData* Data; // +0x48
    uint32_t StartingPos; // +0x50
    float StartX; // +0x54
    float StartY; // +0x58
    float LastX; // +0x5c
    float LastY; // +0x60
};

extern "C" void Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(ArrayData*, ArrayData*, uint64_t);
extern "C" void Scaleform_Render_PathDataEncoder_WriteFloat_Render_ShapeMeshProvider(Encoder*, float);

void Scaleform_Render_ShapeDataFloatTempl_CubicTo(ShapeData* shape, float cx1, float cy1, float cx2, float cy2, float ax, float ay)
{
    ArrayData* data = shape->Data;
    ArrayData* __restrict rdata = data;
    Encoder encoder;
    (&encoder.data)[0] = rdata;
    uint64_t oldSize = rdata->size;
    uint64_t newSize = oldSize + 1;
    if (newSize < oldSize)
    {
        uint64_t cap = rdata->capacity >> 1;
        if (newSize >= cap)
        {
            goto reserveDone;
        }
        Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(rdata, rdata, newSize);
    }
    else
    {
        if (newSize <= rdata->capacity)
        {
            goto reserveDone;
        }
        uint64_t grown = newSize >> 2;
        grown += newSize;
        Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(rdata, rdata, grown);
    }
reserveDone:
    (&data->size)[0] = newSize;
    data->data[newSize - 1] = 5;
    Scaleform_Render_PathDataEncoder_WriteFloat_Render_ShapeMeshProvider(&encoder, cx1);
    Scaleform_Render_PathDataEncoder_WriteFloat_Render_ShapeMeshProvider(&encoder, cy1);
    Scaleform_Render_PathDataEncoder_WriteFloat_Render_ShapeMeshProvider(&encoder, cx2);
    Scaleform_Render_PathDataEncoder_WriteFloat_Render_ShapeMeshProvider(&encoder, cy2);
    Scaleform_Render_PathDataEncoder_WriteFloat_Render_ShapeMeshProvider(&encoder, ax);
    Scaleform_Render_PathDataEncoder_WriteFloat_Render_ShapeMeshProvider(&encoder, ay);
    shape->LastX = ax;
    shape->LastY = ay;
    shape->status = 4;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_CubicTo

// @f4 0x1421d6b50
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_StrokeStyleType_Destruct {
// StrokeStyleType and the pointer template live in Scaleform/Render/Render_ShapeMeshProvider.h.

namespace Scaleform
{

// Releases the object it is given (Scaleform::RefCountVImpl::Release).
extern "C" void Scaleform_RefCountImpl_Release(void* self);

namespace Render
{

class ComplexFill;
class DashArray;

// Reference-counted pointer; drops its reference when destroyed.
template<class T>
class Ptr
{
    T* pObject;

public:
    Ptr() : pObject(0) { }

    ~Ptr()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }
};

// Style of a stroked path.
struct StrokeStyleType
{
    float             Width;    // 0x00
    float             Units;    // 0x04
    unsigned int      Flags;    // 0x08
    float             Miter;    // 0x0C
    unsigned long     Color;    // 0x10
    Ptr<ComplexFill>  pFill;    // 0x18
    Ptr<DashArray>    pDashes;  // 0x20
};

} // namespace Render

// Builds and destroys array elements by moving raw memory.
template<class T>
class ConstructorMov
{
public:
    static void Destruct(T* p);
};

} // namespace Scaleform

// src: PC_PDB_2019 0x1421d6b50
template<>
void Scaleform::ConstructorMov<Scaleform::Render::StrokeStyleType>::Destruct(
    Scaleform::Render::StrokeStyleType* p)
{
    p->~StrokeStyleType();
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_StrokeStyleType_Destruct

// @f4 0x1421d6ba0
namespace ns_Scaleform_Render_ShapeDataFloatTempl_EndPath_Render_ShapeMeshProvider {
struct Object {
    uint8_t* data;
    uint64_t count;
    uint64_t capacity;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Object* buffer;
};
void Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(void*,void*,uint64_t);

void Scaleform_Render_ShapeDataFloatTempl_EndPath_Render_ShapeMeshProvider(Owner* owner)
{
    uint64_t newCount = owner->buffer->count;
    ++newCount;
    Object* buffer = owner->buffer;
    if (newCount < buffer->count) {
        if (newCount < (buffer->capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider((void*)buffer, (void*)buffer, newCount);
    } else {
        if (newCount > buffer->capacity)
            Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider((void*)buffer, (void*)buffer, newCount + (newCount >> 2));
    }
    buffer->count = newCount;
    buffer->data[newCount - 1] = 6;
    owner->unk10 = 5;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_EndPath_Render_ShapeMeshProvider

// @f4 0x1421d6c20
namespace ns_Scaleform_Render_ShapeDataFloatTempl_EndShape_Render_ShapeMeshProvider {
extern "C" void Scaleform_Render_ShapeDataFloatTempl_EndPath_Render_ShapeMeshProvider(void* self);
extern "C" void Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(void* array, void* oldData, unsigned __int64 capacity);

struct Array
{
    char* m_data;
    unsigned __int64 m_size;
    unsigned __int64 m_capacity;
};

struct Shape
{
    char m_pad10[0x10];
    unsigned int m_state;
    char m_pad48[0x34];
    Array* m_array;
};

// src: PC_PDB_2019 0x1421d6c20
void Scaleform_Render_ShapeDataFloatTempl_EndShape_Render_ShapeMeshProvider(Shape* self)
{
    unsigned int state = self->m_state;
    if (state == 6 || state == 0)
        return;
    if (state != 5)
        Scaleform_Render_ShapeDataFloatTempl_EndPath_Render_ShapeMeshProvider(self);

    unsigned __int64 size = self->m_array->m_size;
    ++size;
    Array* array = self->m_array;
    if (size < *(unsigned __int64*)((char*)array + 8))
    {
        unsigned __int64 half = array->m_capacity >> 1;
        if (size < half)
            Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(array, array, size);
    }
    else
    {
        if (size > array->m_capacity)
        {
            unsigned __int64 capacity = size + (size >> 2);
            Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(array, array, capacity);
        }
    }
    char* data = array->m_data;
    array->m_size = size;
    data[size - 1] = 7;
    self->m_state = 6;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_EndShape_Render_ShapeMeshProvider

// @f4 0x1421d6cb0
namespace ns_Scaleform_Render_MeshProvider_GetBounds {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_Render_MeshProvider_GetBounds(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_MeshProvider_GetBounds

// @f4 0x1421d6fa0
namespace ns_Scaleform_Render_MeshProvider_GetCorrectBounds {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_Render_MeshProvider_GetCorrectBounds(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_MeshProvider_GetCorrectBounds

// @f4 0x1421d73d0
namespace ns_Scaleform_Render_MeshProvider_GetFillCount {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_MeshProvider_GetFillCount();
};

int BGSActionData::Scaleform_Render_MeshProvider_GetFillCount() {
    return 0;
}
}   // namespace ns_Scaleform_Render_MeshProvider_GetFillCount

// @f4 0x1421d73e0
namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillCount {
struct Object {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t value;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object* entries;
};

uint32_t Scaleform_Render_ShapeMeshProvider_GetFillCount(Container* container, uint32_t index)
{
    return container->entries[index].unk08;
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillCount

// @f4 0x1421d73f0
namespace ns_Scaleform_Render_MeshProvider_GetFillData {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_MeshProvider_GetFillData() {
}
}   // namespace ns_Scaleform_Render_MeshProvider_GetFillData

// @f4 0x1421d7400
namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillData {
namespace Scaleform {
namespace Render {
class GradientData;
class Image;
struct VertexFormat;
extern "C" const VertexFormat Scaleform_Render_VertexXY16iCF32_Format;
extern "C" const VertexFormat Scaleform_Render_Image9GridVertex_Format;

struct ImageFillMode {
    unsigned char Mode;
    ImageFillMode(const ImageFillMode& mode) : Mode(mode.Mode) {}
};
enum FillType { Fill_Mask = 1, Fill_VColor = 3 };
enum PrimitiveFillType { PrimFill_UVTexture = 11 };
enum MeshGenFlags { MeshGen_Mask = 2, MeshGen_Scale9 = 8 };

class FillData {
    FillType Type;
    union {
        unsigned Color;
        Image* pImage;
        GradientData* pGradient;
    };

public:
    PrimitiveFillType PrimFill;
    ImageFillMode FillMode;
    const VertexFormat* pFormat;

    explicit FillData(FillType type);
    explicit FillData(GradientData* gradient);
    FillData(Image* image, ImageFillMode mode);

    FillData& operator=(const FillData& fill)
    {
        Type = fill.Type;
        Color = fill.Color;
        pImage = fill.pImage;
        pGradient = fill.pGradient;
        PrimFill = fill.PrimFill;
        FillMode = fill.FillMode;
        pFormat = fill.pFormat;
        return *this;
    }
};

enum ImageFormat : int;
template <class T> class Rect;
template <class T> class Size;
class ImageData;
class Palette;

class ImageBase {
public:
    virtual ~ImageBase();
    enum ImageType : int;
    typedef void (*CopyScanline)(unsigned char*, const unsigned char*, size_t, Palette*, void*);

    virtual void AddRef();
    virtual void Release();
    virtual ImageType GetImageType() const;
    virtual ImageFormat GetFormat() const;
    virtual Size<unsigned long> GetSize() const;
    virtual Rect<unsigned long> GetRect() const;
    virtual unsigned GetMipmapCount() const;
    virtual bool Decode(ImageData* data, CopyScanline copyScanline, void* argument) const;
    virtual Image* GetAsImage();
};

struct ComplexFill {
    char RefCountState[0x10];
    ImageBase* pImage;
    GradientData* pGradient;
    float ImageMatrix[2][4];
    ImageFillMode FillMode;
};

class RefCountVImpl {
    unsigned RefCount;
public:
    virtual ~RefCountVImpl();
};

class MeshProvider {
    char ProviderState[0x10];

public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual void GetData();
    virtual void OnEvict();
    virtual void GetIdentityBounds();
    virtual void GetBounds();
    virtual void GetCorrectBounds();
    virtual bool HitTestShape();
    virtual unsigned GetLayerCount() const;
    virtual unsigned GetFillCount(unsigned layer, unsigned flags) const;
    virtual void GetFillData(FillData* data, unsigned layer, unsigned fill, unsigned flags);
};

class ShapeMeshProvider : public RefCountVImpl, public MeshProvider {
    struct DrawLayer {
        unsigned StartPos;
        unsigned FillToStyleTable;
        unsigned FillCount;
        unsigned StrokeStyle;
        unsigned Image9GridType;
    };

    ComplexFill* getComplexFill(unsigned layer, unsigned fill, unsigned* style) const;
    DrawLayer* DrawLayers;

public:
    virtual void GetFillData(FillData* data, unsigned layer, unsigned fill, unsigned flags);
};

// src: PC_PDB_2019 0x1421d7400
void ShapeMeshProvider::GetFillData(FillData* data, unsigned layer, unsigned fill, unsigned flags)
{
    if (flags & MeshGen_Mask) {
        *data = FillData(Fill_Mask);
        data->pFormat = &Scaleform_Render_VertexXY16iCF32_Format;
    } else {
        ComplexFill* complex = getComplexFill(layer, fill, nullptr);
        if (complex) {
            if (complex->pGradient) {
                *data = FillData(complex->pGradient);
            } else {
                ImageBase* image = complex->pImage;
                *data = FillData(image->GetAsImage(), complex->FillMode);
                if (DrawLayers[layer].Image9GridType && (flags & MeshGen_Scale9)) {
                    data->PrimFill = PrimFill_UVTexture;
                    data->pFormat = &Scaleform_Render_Image9GridVertex_Format;
                }
            }
        } else {
            *data = FillData(Fill_VColor);
        }
    }
}
}
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillData

// @f4 0x1421d7570
namespace ns_Scaleform_Render_MeshProvider_GetFillMatrix {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_MeshProvider_GetFillMatrix() {
}
}   // namespace ns_Scaleform_Render_MeshProvider_GetFillMatrix

// @f4 0x1421d7920
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetFillStyle_Render_ShapeMeshProvider {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

struct FillStyleType
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* unknown008;
};

struct ShapeData
{
    uint8_t unknown000[0x18];
    FillStyleType* fills;
};

void Scaleform_Render_ShapeDataFloatTempl_GetFillStyle_Render_ShapeMeshProvider(const ShapeData* object, uint32_t index, FillStyleType* style)
{
    FillStyleType* source = &object->fills[index - 1];
    style->unknown000 = source->unknown000;
    if (source->unknown008)
        Scaleform_RefCountImpl_AddRef(source->unknown008);
    if (style->unknown008)
        Scaleform_RefCountImpl_Release(style->unknown008);
    style->unknown008 = source->unknown008;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetFillStyle_Render_ShapeMeshProvider

// @f4 0x1421d7970
namespace ns_Scaleform_Render_MorphInterpolator_GetFillStyle {
struct Provider
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint32_t arg, void* out) = 0;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    Provider* unk10;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    Provider* unk10;
    Holder* unk18;
    float unk20;
};

struct ResultSlot
{
    uint32_t unk00;
    uint64_t unk08;
};

struct WorkState
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

struct QueryValue
{
    uint32_t unk00;
};

struct InputValue
{
    uint32_t unk00;
};

extern uint32_t* Scaleform_Render_Color_Blend(uint32_t* out, uint32_t* in, uint32_t* state, float value);
extern void Scaleform_RefCountImpl_Release(void* ptr);

void Scaleform_Render_MorphInterpolator_GetFillStyle(Context* context, uint32_t arg, ResultSlot* result)
{
    context->unk10->unk20(arg, result);

    if (context->unk18 != 0 && context->unk20 != 0.0f)
    {
        WorkState state;
        state.unk10 = 0;

        context->unk18->unk10->unk20(arg, &state.unk08);

        if (result->unk08 == 0)
        {
            QueryValue queriedValue;
            queriedValue.unk00 = state.unk08;
            InputValue inputValue;
            inputValue.unk00 = result->unk00;
            result->unk00 = *Scaleform_Render_Color_Blend(reinterpret_cast<uint32_t*>(&state), reinterpret_cast<uint32_t*>(&inputValue), reinterpret_cast<uint32_t*>(&queriedValue), context->unk20);
        }

        if (state.unk10 != 0)
            Scaleform_RefCountImpl_Release(state.unk10);
    }
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_GetFillStyle

// @f4 0x1421d7a20
namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillStyle {
struct Target;

struct ResultState {
    ResultState() : cleanup(0) {}
    uint32_t value;
    uint32_t unk04;
    void* cleanup;
};

struct InnerObject {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void query(int index, ResultState* state);
};

struct MiddleObject {
    uint64_t unk00;
    uint64_t unk08;
    InnerObject* inner;
};

struct PrimaryObject {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void apply(int index, Target* target, float value);
};

struct Target {
    uint32_t value;
    uint32_t unk04;
    uint64_t field08;
};

struct Owner {
    uint8_t unk00[0x58];
    PrimaryObject* primary;
    MiddleObject* middle;
};

extern uint32_t* Scaleform_Render_Color_Blend(uint32_t* out, uint32_t* in, uint32_t* state, float value);
extern void Scaleform_RefCountImpl_Release(void* ptr);

void Scaleform_Render_ShapeMeshProvider_GetFillStyle(Owner* owner, int index, Target* target, float value)
{
    owner->primary->apply(index, target, value);

    if (owner->middle != 0 && value != 0.0f) {
        ResultState state;
        owner->middle->inner->query(index, &state);

        if (target->field08 == 0) {
            uint32_t stateValue = state.value;
            uint32_t in = target->value;
            uint32_t out;
            target->value = *Scaleform_Render_Color_Blend(&out, &in, &stateValue, value);
        }

        if (state.cleanup != 0)
            Scaleform_RefCountImpl_Release(state.cleanup);
    }
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillStyle

// @f4 0x1421d7ad0
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetFillStyleCount_Render_ShapeMeshProvider {
struct Obj
{
    char pad[32];
    int f;
    int Scaleform_Render_ShapeDataFloatTempl_GetFillStyleCount_Render_ShapeMeshProvider();
};

int Obj::Scaleform_Render_ShapeDataFloatTempl_GetFillStyleCount_Render_ShapeMeshProvider()
{
    return f;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetFillStyleCount_Render_ShapeMeshProvider

// @f4 0x1421d7ae0
namespace ns_Scaleform_Render_MorphInterpolator_GetFillStyleCount {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void Scaleform_Render_MorphInterpolator_GetFillStyleCount(Object* apArg1)
{
    apArg1->m10->vf2();
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_GetFillStyleCount

// @f4 0x1421d7af0
namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillStyleCount {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void Scaleform_Render_ShapeMeshProvider_GetFillStyleCount(Object* apArg1)
{
    apArg1->m58->vf2();
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillStyleCount

// @f4 0x1421d7b00
namespace ns_Scaleform_Render_MeshProvider_GetIdentityBounds {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t Scaleform_Render_Matrix2x4_float_Identity[];

uint64_t Scaleform_Render_MeshProvider_GetIdentityBounds(int64_t *argument1,uint64_t argument2)
{
  ((Callback3V)(*(uint64_t *)(*argument1 + 0x30)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(Scaleform_Render_Matrix2x4_float_Identity));
  return argument2;
}
}   // namespace ns_Scaleform_Render_MeshProvider_GetIdentityBounds

// @f4 0x1421d7b20
namespace ns_Scaleform_Render_ShapeMeshProvider_GetIdentityBounds {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};


Object2* Scaleform_Render_ShapeMeshProvider_GetIdentityBounds(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m60;
    apArg2->m4 = apArg1->m64;
    apArg2->m8 = apArg1->m68;
    apArg2->mc = apArg1->m6c;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetIdentityBounds

// @f4 0x1421d7b40
namespace ns_Scaleform_Render_Scale9GridTess_GetIndexCount {
namespace Scaleform
{
namespace Render
{

struct ArrayStaticBuffPOD
{
    void *Data;
    unsigned int Size;
    unsigned int Capacity;
};

struct Scale9GridTess // src: PDB 1.10.155
{
    char Vertices[0x180];
    unsigned int VerCount;
    unsigned int Reserved;
    ArrayStaticBuffPOD Indices;

    unsigned int GetIndexCount() const; // src: PC_PDB_2019 0x1421d7b40
};

unsigned int Scale9GridTess::GetIndexCount() const // src: PC_PDB_2019 0x1421d7b40
{
    return Indices.Size;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Scale9GridTess_GetIndexCount

// @f4 0x1421d7b50
namespace ns_Scaleform_Render_Scale9GridTess_GetIndices {
struct Object;

struct Object
{
    uint8_t pad0[0x230];
    void* m230; // +0x230
};


void* Scaleform_Render_Scale9GridTess_GetIndices(Object* apArg1)
{
    return apArg1->m230;
}
}   // namespace ns_Scaleform_Render_Scale9GridTess_GetIndices

// @f4 0x1421d7b60
namespace ns_Scaleform_Render_Matrix2x4_float_GetInverse {
void Scaleform_Render_Matrix2x4_float_SetInverse(void* self, void* arg);

struct Transform {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

Transform* Scaleform_Render_Matrix2x4_float_GetInverse(void* arg, Transform* self)
{
    self->unk00 = 0x3f800000;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk1c = 0;
    *(uint64_t*)&self->unk14 = 0x3f800000;
    Scaleform_Render_Matrix2x4_float_SetInverse(self, arg);
    return self;
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_GetInverse

// @f4 0x1421d7bb0
namespace ns_Scaleform_Render_MeshProvider_GetLayerCount {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_MeshProvider_GetLayerCount()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_MeshProvider_GetLayerCount

// @f4 0x1421d7bc0
namespace ns_Scaleform_Render_ShapeMeshProvider_GetLayerCount {
struct Obj
{
    char pad[32];
    int f;
};

int Scaleform_Render_ShapeMeshProvider_GetLayerCount(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetLayerCount

// @f4 0x1421d7bd0
namespace ns_Scaleform_Render_ShapeMeshProvider_GetLayerStartPos {
struct Table {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t* rows;
};

uint32_t Scaleform_Render_ShapeMeshProvider_GetLayerStartPos(Table* table, uint32_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return table->rows[scaled];
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetLayerStartPos

// @f4 0x1421d7be0
namespace ns_Scaleform_Render_ShapeMeshProvider_GetLayerStroke {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{
class ShapeMeshProvider
{
public:
    unsigned int GetLayerStroke(unsigned int layer) const;

    unsigned char unknown000[0x28];
    unsigned int* strokes;
};
}
}

unsigned int Scaleform::Render::ShapeMeshProvider::GetLayerStroke(unsigned int layer) const
{
    uint64_t index = (uint64_t)layer * 5;
    return strokes[index + 3];
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetLayerStroke

// @f4 0x1421d7bf0
namespace ns_Scaleform_Render_LinearHeap_GetMemoryHeap {
struct Obj
{
    void* f;
    void* Scaleform_Render_LinearHeap_GetMemoryHeap();
};

void* Obj::Scaleform_Render_LinearHeap_GetMemoryHeap()
{
    return f;
}
}   // namespace ns_Scaleform_Render_LinearHeap_GetMemoryHeap

// @f4 0x1421d7c00
namespace ns_Scaleform_Render_Renderer2DImpl_GetMeshGen {
struct Obj
{
    char pad[88];
    char f;
};

void* Scaleform_Render_Renderer2DImpl_GetMeshGen(Obj* p)
{
    return &p->f;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_GetMeshGen

// @f4 0x1421d7c10
namespace ns_Scaleform_Render_MeshBase_GetMorphRatio {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    float m90; // +0x90
};


float Scaleform_Render_MeshBase_GetMorphRatio(Object* apArg1)
{
    return apArg1->m90;
}
}   // namespace ns_Scaleform_Render_MeshBase_GetMorphRatio

// @f4 0x1421d7c20
namespace ns_Scaleform_Render_VertexPath_GetNumVertices {
// Scaleform_Render_VertexPath_GetNumVertices: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_Render_VertexPath_GetNumVertices(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_Scaleform_Render_VertexPath_GetNumVertices

// @f4 0x1421d7c30
namespace ns_Scaleform_Render_StrokeSorter_GetPathCount {
// src: PC_PDB_2019 0x1421d7c30

namespace Scaleform
{
    namespace Render
    {
        // The header of a paged array: the page table, the element count and the capacity.
        struct PagedArray
        {
            void** m_pPageTable;
            unsigned int Size;
            unsigned int Capacity;
        };

        // The stroke sorter's path arrays; only the output path count is read here.
        class StrokeSorter
        {
        public:
            unsigned int GetPathCount() const;

        private:
            uint8_t m_reserved[0xa0];
            PagedArray OutPaths;
        };

        // src: PC_PDB_2019 0x1421d7c30
        unsigned int StrokeSorter::GetPathCount() const
        {
            return OutPaths.Size;
        }
    }
}
}   // namespace ns_Scaleform_Render_StrokeSorter_GetPathCount

// @f4 0x1421d7c40
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_Render_ComplexFill_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_Render_ComplexFill_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_GetPtr

// @f4 0x1421d7c50
namespace ns_Scaleform_Ptr_Scaleform_Render_DashArray_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_Render_DashArray_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_Render_DashArray_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DashArray_GetPtr

// @f4 0x1421d7c60
namespace ns_Scaleform_Ptr_Scaleform_Render_MorphShapeData_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_Render_MorphShapeData_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_Render_MorphShapeData_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MorphShapeData_GetPtr

// @f4 0x1421d7c70
namespace ns_Scaleform_Ptr_Scaleform_Render_GradientData_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_Render_GradientData_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_Render_GradientData_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_GradientData_GetPtr

// @f4 0x1421d7c80
namespace ns_Scaleform_Ptr_Scaleform_Render_Image_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_Render_Image_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_Render_Image_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Image_GetPtr

// @f4 0x1421d7c90
namespace ns_Scaleform_Render_MeshBase_GetRenderer {
struct Obj
{
    char pad[80];
    __int64 f;
};

__int64 Scaleform_Render_MeshBase_GetRenderer(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_Render_MeshBase_GetRenderer

// @f4 0x1421d7ca0
namespace ns_Scaleform_Render_MeshBase_GetScale9Grid {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 value;
};
unsigned __int64 Scaleform_Render_MeshBase_GetScale9Grid(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_Render_MeshBase_GetScale9Grid

// @f4 0x1421d7cb0
namespace ns_Scaleform_Render_Matrix2x4_float_GetScale {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    uint8_t pad8[0x8];
    float m10; // +0x10
    float m14; // +0x14
};

void sqrtf_2(float, float, float, float);

void Scaleform_Render_Matrix2x4_float_GetScale(Object* apArg1)
{
    sqrtf_2((((apArg1->m14 * 0.70710677f) + (apArg1->m10 * 0.70710677f)) * ((apArg1->m14 * 0.70710677f) + (apArg1->m10 * 0.70710677f))) + (((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f)) * ((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f))), apArg1->m10 * 0.70710677f, 0.70710677f, ((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f)) * ((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f)));
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_GetScale

// @f4 0x1421d7d00
namespace ns_Scaleform_Render_TransformerWrapper_GetScale_Render_ShapeMeshProvider {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_Render_Scale9GridInfo_GetScale(void*);

void Scaleform_Render_TransformerWrapper_GetScale_Render_ShapeMeshProvider(Object* apArg1)
{
    Scaleform_Render_Scale9GridInfo_GetScale(apArg1->m8);
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_GetScale_Render_ShapeMeshProvider

// @f4 0x1421d7d10
namespace ns_Scaleform_Render_TransformerWrapper_GetScale_Render_ShapeMeshProvider_2 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    float m0; // +0x0
    float m4; // +0x4
    uint8_t pad8[0x8];
    float m10; // +0x10
    float m14; // +0x14
};

void sqrtf_2(float, float, float, float);

void Scaleform_Render_TransformerWrapper_GetScale_Render_ShapeMeshProvider_2(Object* apArg1)
{
    sqrtf_2((((apArg1->m8->m14 * 0.70710677f) + (apArg1->m8->m10 * 0.70710677f)) * ((apArg1->m8->m14 * 0.70710677f) + (apArg1->m8->m10 * 0.70710677f))) + (((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f)) * ((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f))), apArg1->m8->m10 * 0.70710677f, 0.70710677f, ((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f)) * ((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f)));
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_GetScale_Render_ShapeMeshProvider_2

// @f4 0x1421d7d60
namespace ns_Scaleform_ArrayBase_GetSize_Render_ShapeMeshProvider {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_Render_ShapeMeshProvider();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_Render_ShapeMeshProvider()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_Render_ShapeMeshProvider

// @f4 0x1421d7d70
namespace ns_Scaleform_ArrayBase_GetSize_Render_ShapeMeshProvider_2 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_Render_ShapeMeshProvider_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_Render_ShapeMeshProvider_2()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_Render_ShapeMeshProvider_2

// @f4 0x1421d7d80
namespace ns_Scaleform_ArrayBase_GetSize_Render_ShapeMeshProvider_3 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_Render_ShapeMeshProvider_3();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_Render_ShapeMeshProvider_3()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_Render_ShapeMeshProvider_3

// @f4 0x1421d7d90
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Render_ShapeMeshProvider {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_ArrayPaged_GetSize_Render_ShapeMeshProvider();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_ArrayPaged_GetSize_Render_ShapeMeshProvider()
{
    return form;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Render_ShapeMeshProvider

// @f4 0x1421d7da0
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Render_ShapeMeshProvider_2 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_ArrayPaged_GetSize_Render_ShapeMeshProvider_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_ArrayPaged_GetSize_Render_ShapeMeshProvider_2()
{
    return form;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Render_ShapeMeshProvider_2

// @f4 0x1421d7db0
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_GetSize {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_GetSize()
{
    return form;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_GetSize

// @f4 0x1421d7dc0
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_GetSize {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_GetSize()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_GetSize

// @f4 0x1421d7dd0
namespace ns_Scaleform_ArrayStaticBuffPOD_GetSize_Render_ShapeMeshProvider {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayStaticBuffPOD_GetSize_Render_ShapeMeshProvider();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayStaticBuffPOD_GetSize_Render_ShapeMeshProvider()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_GetSize_Render_ShapeMeshProvider

// @f4 0x1421d7de0
namespace ns_Scaleform_ArrayStaticBuffPOD_GetSize_Render_ShapeMeshProvider_2 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayStaticBuffPOD_GetSize_Render_ShapeMeshProvider_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayStaticBuffPOD_GetSize_Render_ShapeMeshProvider_2()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_GetSize_Render_ShapeMeshProvider_2

// @f4 0x1421d7df0
namespace ns_Scaleform_Render_Tessellator_GetSrcVertexCount {
struct Obj
{
    char pad[120];
    int f;
};

int Scaleform_Render_Tessellator_GetSrcVertexCount(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_Render_Tessellator_GetSrcVertexCount

// @f4 0x1421d7e00
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStartingPos_Render_ShapeMeshProvider {
struct Obj
{
    char pad[80];
    int f;
    int Scaleform_Render_ShapeDataFloatTempl_GetStartingPos_Render_ShapeMeshProvider();
};

int Obj::Scaleform_Render_ShapeDataFloatTempl_GetStartingPos_Render_ShapeMeshProvider()
{
    return f;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStartingPos_Render_ShapeMeshProvider

// @f4 0x1421d7ec0
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyle_Render_ShapeMeshProvider {
// src: PC_PDB_2019 0x1421d7ec0
// Scaleform::Render::ShapeDataFloatTempl<
//     Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle
// Copies the indexed stroke style into the caller's slot.

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <class T, int N, class Policy>
class Array
{
};

template <class T, int N, class Policy>
class ArrayLH_POD
{
public:
	T* m_pData;        // 0x0
	int m_size;        // 0x8
	int m_capacity;    // 0xc
	int m_allocFlags;  // 0x10
};

namespace Render
{

class FillStyleType
{
};

struct StrokeStyleType
{
public:
	StrokeStyleType& operator=(StrokeStyleType const& other);

	char m_data[40];
};

// Shared state of a shape data object.
class ShapeDataInterface
{
public:
	virtual ~ShapeDataInterface();

	int m_refCount;   // 0x8
	int m_flags;      // 0xc
};

template <class T>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
	virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const;

	int Status;                                                                 // 0x10
	Scaleform::ArrayLH_POD<FillStyleType, 2, Scaleform::ArrayDefaultPolicy> Fills;  // 0x18
	Scaleform::ArrayLH_POD<StrokeStyleType, 2, Scaleform::ArrayDefaultPolicy> Strokes;  // 0x30
};

template <class T>
void ShapeDataFloatTempl<T>::GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const
{
	*p = Strokes.m_pData[idx - 1];
}

}   // namespace Render
}   // namespace Scaleform

template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle(unsigned int idx, Scaleform::Render::StrokeStyleType* p) const;
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyle_Render_ShapeMeshProvider

// @f4 0x1421d80a0
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyleCount_Render_ShapeMeshProvider {
struct Obj
{
    char pad[56];
    int f;
    int Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyleCount_Render_ShapeMeshProvider();
};

int Obj::Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyleCount_Render_ShapeMeshProvider()
{
    return f;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyleCount_Render_ShapeMeshProvider

// @f4 0x1421d80b0
namespace ns_Scaleform_Render_MorphInterpolator_GetStrokeStyleCount {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void Scaleform_Render_MorphInterpolator_GetStrokeStyleCount(Object* apArg1)
{
    apArg1->m10->vf3();
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_GetStrokeStyleCount

// @f4 0x1421d80c0
namespace ns_Scaleform_Render_ShapeMeshProvider_GetStrokeStyleCount {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void Scaleform_Render_ShapeMeshProvider_GetStrokeStyleCount(Object* apArg1)
{
    apArg1->m58->vf3();
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetStrokeStyleCount

// @f4 0x1421d80d0
namespace ns_Scaleform_Render_ShapeMeshProvider_GetStyleByFillIdx {
uint32_t Scaleform_Render_ShapeMeshProvider_GetStyleByFillIdx(int64_t argument1,uint64_t argument2,int argument3)
{
  return *(uint32_t *)
          (*(int64_t *)(argument1 + 0x40) +
          (uint64_t)
          (uint32_t)(*(int *)(*(int64_t *)(argument1 + 0x28) + 4 + (argument2 & 0xffffffff) * 0x14) +
                argument3) * 4);
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetStyleByFillIdx

// @f4 0x1421d80f0
namespace ns_Scaleform_Render_StrokeSorter_GetVertex {
namespace Scaleform {
namespace Render {
template <class T, unsigned PageShift, unsigned InitialPageCount>
class ArrayPaged {
public:
    const T& operator[](size_t index) const
    {
        return Pages[index >> PageShift][index & ((1u << PageShift) - 1)];
    }

private:
    void* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

class StrokeSorter {
public:
    struct VertexType {
        float x;
        float y;
        unsigned int Dist;
        unsigned int SegType;
    };

    const VertexType& GetVertex(unsigned int pathIdx, unsigned int vertexIdx) const;

private:
    struct PathType {
        unsigned int Start;
        unsigned int CountAndFlags;

        unsigned int GetCount() const { return CountAndFlags & 0x0fffffffu; }
    };

    unsigned char sourceGeometry[0x78];
    ArrayPaged<VertexType, 4, 16> OutVertices;
    ArrayPaged<PathType, 4, 16> OutPaths;
};

// src: PC_PDB_2019 0x1421d80f0
const StrokeSorter::VertexType& StrokeSorter::GetVertex(unsigned int pathIdx,
                                                       unsigned int vertexIdx) const
{
    const PathType& path = OutPaths[pathIdx];
    const unsigned int count = path.GetCount();
    if (vertexIdx >= count)
        vertexIdx -= count;
    return OutVertices[path.Start + vertexIdx];
}
}
}
}   // namespace ns_Scaleform_Render_StrokeSorter_GetVertex

// @f4 0x1421d8140
namespace ns_Scaleform_Render_VertexPath_GetVertex {
int64_t Scaleform_Render_VertexPath_GetVertex(int64_t argument1,uint32_t argument2)
{
  return *(int64_t *)(*(int64_t *)(argument1 + 0x28) + (uint64_t)(argument2 >> 4) * 8) +
         (uint64_t)(argument2 & 0xf) * 8;
}
}   // namespace ns_Scaleform_Render_VertexPath_GetVertex

// @f4 0x1421d8160
namespace ns_Scaleform_Render_Scale9GridTess_GetVertexCount {
// src: PC_PDB_2019 0x1421d8160

namespace Scaleform
{
    namespace Render
    {
        // The nine-grid tessellator; only the vertex count is read here.
        class Scale9GridTess
        {
        public:
            unsigned int GetVertexCount() const;

        private:
            uint8_t m_vertices[0x180];
            unsigned int VerCount;
        };

        // src: PC_PDB_2019 0x1421d8160
        unsigned int Scale9GridTess::GetVertexCount() const
        {
            return VerCount;
        }
    }
}
}   // namespace ns_Scaleform_Render_Scale9GridTess_GetVertexCount

// @f4 0x1421d8170
namespace ns_Scaleform_Render_StrokeSorter_GetVertexCount_u_int {
uint32_t Scaleform_Render_StrokeSorter_GetVertexCount_u_int(int64_t argument1,uint32_t argument2)
{
  return *(uint32_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0xc0) + (uint64_t)(argument2 >> 4) * 8) + 4
                  + (uint64_t)(argument2 & 0xf) * 8) & 0xfffffff;
}
}   // namespace ns_Scaleform_Render_StrokeSorter_GetVertexCount_u_int

// @f4 0x1421d81a0
namespace ns_Scaleform_Render_Scale9GridTess_GetVertices {
// src: PC_PDB_2019 0x1421d81a0

namespace Scaleform { namespace Render {

struct Image9GridVertex
{
    float x;
    float y;
    float u;
    float v;
};

struct Scale9GridTess
{
    Image9GridVertex Vertices[24];  // 0x000, 384 bytes
    unsigned int VerCount;          // 0x180
    unsigned int unk184;            // 0x184
    unsigned short Indices[72];     // 0x188
    unsigned int unk230;            // 0x230
    unsigned int unk234;            // 0x234
    unsigned int unk238;            // 0x238

    Image9GridVertex* GetVertices();
};

Image9GridVertex* Scale9GridTess::GetVertices()
{
    return &Vertices[0];
}

} }
}   // namespace ns_Scaleform_Render_Scale9GridTess_GetVertices

// @f4 0x1421d81b0
namespace ns_Scaleform_Render_MeshBase_GetViewMatrix {
namespace Scaleform { namespace Render {
template<class T> class Matrix2x4 { public: T data[2][4]; };
class MeshBase { public: unsigned __int64 prefix[14]; Matrix2x4<float> ViewMatrix; const Matrix2x4<float>& GetViewMatrix() const; };
// src: PC_PDB_2019 0x1421d81b0
const Matrix2x4<float>& MeshBase::GetViewMatrix() const { return ViewMatrix; }
} }
}   // namespace ns_Scaleform_Render_MeshBase_GetViewMatrix

// @f4 0x1421d81c0
namespace ns_Scaleform_Render_ImageFillMode_GetWrapMode {
// src: PC_PDB_2019 0x1421d81c0

namespace Scaleform
{
namespace Render
{

enum WrapMode
{
    WrapMode_Stretch = 0,
    WrapMode_Repeat  = 1
};

struct ImageFillMode
{
    WrapMode GetWrapMode() const;

    unsigned char Fill;   // 0x00
};

WrapMode ImageFillMode::GetWrapMode() const
{
    return (WrapMode)(Fill & WrapMode_Repeat);
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace ns_Scaleform_Render_ImageFillMode_GetWrapMode

// @f4 0x1421d81d0
namespace ns_Scaleform_Render_TransformerWrapper_GetXScale_Render_ShapeMeshProvider {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_Render_Scale9GridInfo_GetXScale(void*);

void Scaleform_Render_TransformerWrapper_GetXScale_Render_ShapeMeshProvider(Object* apArg1)
{
    Scaleform_Render_Scale9GridInfo_GetXScale(apArg1->m8);
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_GetXScale_Render_ShapeMeshProvider

// @f4 0x1421d81e0
namespace ns_Scaleform_Render_TransformerWrapper_GetXScale_Render_ShapeMeshProvider_2 {
struct Vec2Holder
{
    float x;
    float y;
    float z;
    float w;
    float v;
};

struct Holder
{
    void* unk00;
    Vec2Holder* vec;
};

float Scaleform_Render_TransformerWrapper_GetXScale_Render_ShapeMeshProvider_2(Holder* holder)
{
    Vec2Holder* v = holder->vec;
    return sqrtf(v->x * v->x + v->v * v->v);
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_GetXScale_Render_ShapeMeshProvider_2

// @f4 0x1421d8200
namespace ns_Scaleform_Render_TransformerWrapper_GetYScale_Render_ShapeMeshProvider {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_Render_Scale9GridInfo_GetYScale(void*);

void Scaleform_Render_TransformerWrapper_GetYScale_Render_ShapeMeshProvider(Object* apArg1)
{
    Scaleform_Render_Scale9GridInfo_GetYScale(apArg1->m8);
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_GetYScale_Render_ShapeMeshProvider

// @f4 0x1421d8210
namespace ns_Scaleform_Render_TransformerWrapper_GetYScale_Render_ShapeMeshProvider_2 {
struct Vec2Holder
{
    float unk00;
    float x;
    float unk08;
    float unk0c;
    float unk10;
    float y;
};

struct Holder
{
    void* unk00;
    Vec2Holder* vec;
};

float Scaleform_Render_TransformerWrapper_GetYScale_Render_ShapeMeshProvider_2(Holder* holder)
{
    Vec2Holder* vec = holder->vec;
    return sqrtf(vec->x * vec->x + vec->y * vec->y);
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_GetYScale_Render_ShapeMeshProvider_2

// @f4 0x1421d8230
namespace ns_Scaleform_Render_MeshProvider_HitTestShape {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_MeshProvider_HitTestShape()
{
    return false;
}
}   // namespace ns_Scaleform_Render_MeshProvider_HitTestShape

// @f4 0x1421d8240
namespace ns_Scaleform_Render_ShapeMeshProvider_HitTestShape_Render_ShapeMeshProvider {
extern float real_3f800000;
extern uint64_t Scaleform_Render_TransformerWrapper_vftable;
extern uint64_t Scaleform_Render_TransformerWrapper_vftable_2;
extern uint64_t Scaleform_Render_TransformerBase_vftable;

struct ShapeData {
    virtual uint32_t unk00();
    virtual uint32_t unk08();
    virtual uint32_t unk10();
    virtual uint32_t unk18();
    virtual uint32_t unk20();
    virtual uint32_t unk28();
    virtual uint32_t readPos(void* matrix);
};

struct Provider {
    uint8_t unk00[0x58];
    ShapeData* shapeData;
    void* morphData;
    bool HitTestShape(void* matrix, float x, float y, float morphRatio, void* gen, const void* tol, void* s9g) const;
};

struct ShapePosInfo {
    uint32_t value;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

struct Transformer {
    virtual uint32_t unk00();
    virtual uint32_t unk08();
    virtual uint32_t unk10();
    virtual uint32_t hasStrokes();
    virtual uint32_t unk20();
    virtual uint32_t unk28();
    virtual void unk30();
    virtual void generateStrokes();
    uint8_t unk08_data[8];
    void* firstRef;
    void* secondRef;
};

struct MorphHolder {
    float tolerance;
    uint8_t flag;
    uint8_t unk05[0x0b];
    uint8_t transformerStorage[0x20];
    uint8_t scale9Storage[0x80];
};

struct ShapeProxy {
    uint64_t tag;
    void* data;
};

void Scaleform_Render_MorphInterpolator_ctor(Transformer* transformer, ShapeData* shape,
                   void* morph, float morphRatio, const ShapePosInfo* pos);
bool Scaleform_Render_HitTestFill_Scaleform_Render_TransformerBase(Transformer* transformer, ShapeProxy* proxy,
                   float x, float y);
bool Scaleform_Render_HitTestShapeStrokes_Scaleform_Render_TransformerBase(Transformer* transformer, ShapeProxy* proxy,
                   float x, float y, void* gen, const void* tol);
bool Scaleform_Render_HitTestFill_Scaleform_Render_Matrix2x4_float(Transformer* transformer, void* matrix, float x, float y);
void Scaleform_RefCountImpl_Release(void* object);
void Scaleform_RefCountImplCore_dtor(void* object);

// src: PC_PDB_2019 0x1421d8240
// Scaleform::Render::ShapeMeshProvider::HitTestShape (class modeled as Provider)
bool Provider::HitTestShape(void* matrix, float x, float y,
                   float morphRatio, void* gen, const void* tol, void* s9g) const
{
    Provider* self = const_cast<Provider*>(this);
    uint32_t position = self->shapeData->readPos(matrix);

    MorphHolder holder;
    holder.tolerance = real_3f800000;
    Transformer* transformer =
        reinterpret_cast<Transformer*>(holder.transformerStorage);

    ShapePosInfo pos;
    pos.value = position;
    pos.unk04 = 0;
    pos.unk08 = 0;
    pos.unk0c = 0;
    pos.unk10 = 0;
    pos.unk14 = 0;
    pos.unk18 = 0;
    pos.unk1c = 0;
    pos.unk20 = 0;
    pos.unk24 = 0;
    pos.unk28 = 0;
    pos.unk2c = 0;
    holder.flag = 0;

    Scaleform_Render_MorphInterpolator_ctor(transformer, self->shapeData, self->morphData, morphRatio, &pos);

    ShapeProxy regular = { (uint64_t)&Scaleform_Render_TransformerWrapper_vftable, 0 };
    ShapeProxy morphed = { (uint64_t)&Scaleform_Render_TransformerWrapper_vftable_2, 0 };
    ShapeProxy* chosen;
    if (s9g) {
        morphed.data = s9g;
        chosen = &morphed;
    } else {
        regular.data = matrix;
        chosen = &regular;
    }

    bool result;
    if (gen) {
        if (Scaleform_Render_HitTestFill_Scaleform_Render_TransformerBase(transformer, chosen, x, y))
            result = true;
        else if (transformer->hasStrokes()) {
            transformer->generateStrokes();
            result = Scaleform_Render_HitTestShapeStrokes_Scaleform_Render_TransformerBase(transformer, chosen, x, y, gen, tol);
        } else {
            result = false;
        }
    } else {
        result = Scaleform_Render_HitTestFill_Scaleform_Render_Matrix2x4_float(transformer, matrix, x, y);
    }

    morphed.tag = (uint64_t)&Scaleform_Render_TransformerBase_vftable;
    regular.tag = (uint64_t)&Scaleform_Render_TransformerBase_vftable;
    if (transformer->secondRef)
        Scaleform_RefCountImpl_Release(transformer->secondRef);
    if (transformer->firstRef)
        Scaleform_RefCountImpl_Release(transformer->firstRef);
    Scaleform_RefCountImplCore_dtor(transformer);
    return result;
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_HitTestShape_Render_ShapeMeshProvider

// @f4 0x1421d83f0
namespace ns_Scaleform_Render_ShapeMeshProvider_HitTestShape_Render_ShapeMeshProvider_2 {
namespace Scaleform { namespace Render
{
    template<typename T>
    class Matrix2x4
    {
    public:
        T M[2][4];
    };

    typedef Matrix2x4<float> Matrix2F;

    struct StrokeGenerator;
    struct ToleranceParams;
    struct Scale9GridInfo;

    class MeshProvider
    {
    public:
        virtual ~MeshProvider();

        volatile int RefCount;
    };

    class ShapeHitTester
    {
    public:
        virtual bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                  StrokeGenerator* gen, const ToleranceParams* tol) const = 0;
    };

    class MeshProvider_KeySupport : public MeshProvider, public ShapeHitTester
    {
    public:
        uint64_t unk18;
        uint64_t unk20;
    };

    class ShapeMeshProvider : public MeshProvider_KeySupport
    {
    public:
        virtual bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                  StrokeGenerator* gen, const ToleranceParams* tol) const;

        bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                          StrokeGenerator* gen, const ToleranceParams* tol, Scale9GridInfo* s9g) const;
    };

    // The hit test without a scale-9 grid.
    // src: PC_PDB_2019 0x1421d83f0
    bool ShapeMeshProvider::HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                         StrokeGenerator* gen, const ToleranceParams* tol) const
    {
        return HitTestShape(m, x, y, morphRatio, gen, tol, 0);
    }
} }
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_HitTestShape_Render_ShapeMeshProvider_2

// @f4 0x1421d8430
namespace ns_Scaleform_Render_Matrix2x4_float_IsFreeRotation {
namespace Scaleform {
namespace Render {

template <class T>
struct Matrix2x4Data
{
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    bool IsFreeRotation(T epsilon) const;
};

template <class T>
struct Point
{
    T x, y;
};

template <class T>
inline T Abs(T v) { return (T)fabs(v); }

// src: PC_PDB_2019 0x1421d8430
template <>
bool Matrix2x4<float>::IsFreeRotation(float epsilon) const
{
    Point<float> p;
    p.x = M[0][1] * 0.0f + M[0][0] + 0.0f;
    p.y = M[1][1] * 0.0f + M[1][0] + 0.0f;
    return Abs(p.x) > epsilon && Abs(p.y) > epsilon;
}
}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_IsFreeRotation

// @f4 0x1421d8490
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_StrokeStyleType_IsMovable {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_Render_StrokeStyleType_IsMovable()
{
    return true;
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_StrokeStyleType_IsMovable

// @f4 0x1421d84a0
namespace ns_Scaleform_ConstructorPOD_IsMovable_Render_ShapeMeshProvider {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorPOD_IsMovable_Render_ShapeMeshProvider()
{
    return true;
}
}   // namespace ns_Scaleform_ConstructorPOD_IsMovable_Render_ShapeMeshProvider

// @f4 0x1421d84b0
namespace ns_Scaleform_Render_MeshProvider_IsValid {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_MeshProvider_IsValid()
{
    return true;
}
}   // namespace ns_Scaleform_Render_MeshProvider_IsValid

// @f4 0x1421d84c0
namespace ns_Scaleform_Render_ShapeDataFloatTempl_LineTo_Render_ShapeMeshProvider {
struct ArrayData
{
    uint8_t* data;
    uint64_t size;
    uint64_t capacity;
};

struct Encoder
{
    ArrayData* data;
};

struct ShapeData
{
    uint8_t pad0[0x10];
    uint32_t status;
    uint8_t pad14[0x34];
    ArrayData* Data;
    uint32_t StartingPos;
    float StartX;
    float StartY;
    float LastX;
    float LastY;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(ArrayData*, ArrayData*, uint64_t);
extern "C" void Scaleform_Render_PathDataEncoder_WriteFloat_Render_ShapeMeshProvider(Encoder*, float);

void Scaleform_Render_ShapeDataFloatTempl_LineTo_Render_ShapeMeshProvider(ShapeData* shape, float x, float y)
{
    ArrayData* data = shape->Data;
    ArrayData* __restrict rdata = data;
    Encoder encoder;
    (&encoder.data)[0] = rdata;
    uint64_t oldSize = rdata->size;
    uint64_t newSize = oldSize + 1;
    if (newSize < oldSize)
    {
        uint64_t cap = rdata->capacity >> 1;
        if (newSize >= cap)
        {
            goto reserveDone;
        }
        Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(rdata, rdata, newSize);
    }
    else
    {
        if (newSize <= rdata->capacity)
        {
            goto reserveDone;
        }
        uint64_t grown = newSize >> 2;
        grown += newSize;
        Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(rdata, rdata, grown);
    }
reserveDone:
    uint8_t* bytes = data->data;
    (&data->size)[0] = newSize;
    bytes[newSize - 1] = 3;
    Scaleform_Render_PathDataEncoder_WriteFloat_Render_ShapeMeshProvider(&encoder, x);
    Scaleform_Render_PathDataEncoder_WriteFloat_Render_ShapeMeshProvider(&encoder, y);
    shape->status = 4;
    shape->LastX = x;
    shape->LastY = y;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_LineTo_Render_ShapeMeshProvider

// @f4 0x1421d8580
namespace ns_Scaleform_Log_LogWarning {
struct LogInfo
{
    uint32_t unknown000;
};

struct Logger
{
    virtual void unknown000();
    virtual void unknown008(LogInfo* info, const char* format, va_list args);
};

void Scaleform_Log_LogWarning(Logger* object, const char* format, ...)
{
    LogInfo info;
    info.unknown000 = 0x21000;
    va_list args;
    va_start(args, format);
    object->unknown008(&info, format, args);
}
}   // namespace ns_Scaleform_Log_LogWarning

// @f4 0x1421d85c0
namespace ns_Scaleform_Render_ShapeDataFloatTempl_MoveTo_Render_ShapeMeshProvider {
// src: PC_PDB_2019 0x1421d85c0 (function name)
// src: PDB 1.10.155 (class, struct and member names and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        size_t GetCapacity() const { return Capacity; }

        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, allocator of plain-data elements)
    template <class T, int StatTag>
    struct AllocatorLH_POD
    {
        static void Construct(T* dest, const T& source) { *dest = source; }
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy; Reserve is a kept out-of-line copy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, PushBack)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef T ValueType;

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (class template, member Data, PushBack)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        void PushBack(const typename ArrayDataT::ValueType& val) { Data.PushBack(val); }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, member Data; WriteFloat is a kept out-of-line copy)
        template <class ContT>
        class PathDataEncoder
        {
        public:
            PathDataEncoder(ContT& data) : Data(&data) {}

            void WriteChar(char v) { Data->PushBack(unsigned char(v)); }
            void WriteFloat(float v)
            {
                const unsigned char* p = (const unsigned char*)&v;
                Data->PushBack(p[0]);
                Data->PushBack(p[1]);
                Data->PushBack(p[2]);
                Data->PushBack(p[3]);
            }

        private:
            ContT* Data;
        };

        // src: PDB 1.10.155 (class template, members Status, Data, StartX, StartY, LastX, LastY; gaps named by offset)
        template <class ContT>
        class ShapeDataFloatTempl
        {
            enum DataStatus
            {
                Status_MoveTo = 3
            };

            enum DataTags
            {
                Tag_MoveTo = 2
            };

        public:
            void MoveTo(float x, float y);

            unsigned char unknown000[0x10];
            DataStatus Status;
            unsigned char unknown014[0x34];
            ContT* Data;
            unsigned char unknown050[4];
            float StartX, StartY;
            float LastX, LastY;
        };

        template <>
        void ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::MoveTo(float x, float y)
        {
            PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > encoder(*Data);
            encoder.WriteChar(Tag_MoveTo);
            encoder.WriteFloat(x);
            encoder.WriteFloat(y);
            Status = Status_MoveTo;
            StartX = x; StartY = y;
            LastX = x; LastY = y;
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_MoveTo_Render_ShapeMeshProvider

// @f4 0x1421d8680
namespace ns_Scaleform_Render_MeshProvider_OnEvict {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_MeshProvider_OnEvict() {
}
}   // namespace ns_Scaleform_Render_MeshProvider_OnEvict

// @f4 0x1421d8690
namespace ns_Scaleform_Render_ShapeMeshProvider_OnEvict {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ShapeMeshProvider_OnEvict() {
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_OnEvict

// @f4 0x1421d86a0
namespace ns_Scaleform_Render_Math2D_PointOnCubicCurve {
namespace Scaleform
{
    namespace Render
    {
        namespace Math2D
        {
            void PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float t, float* x, float* y);
        }
    }
}

// The point at parameter t on the cubic curve (de Casteljau).
// src: PC_PDB_2019 0x1421d86a0
void Scaleform::Render::Math2D::PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float t, float* x, float* y)
{
    float x12 = x1 + t * (x2 - x1);
    float y12 = y1 + t * (y2 - y1);
    float x23 = x2 + t * (x3 - x2);
    float y23 = y2 + t * (y3 - y2);
    float x34 = x3 + t * (x4 - x3);
    float y34 = y3 + t * (y4 - y3);
    float x123 = x12 + t * (x23 - x12);
    float y123 = y12 + t * (y23 - y12);
    float x234 = x23 + t * (x34 - x23);
    float y234 = y23 + t * (y34 - y23);
    *x = x123 + t * (x234 - x123);
    *y = y123 + t * (y234 - y123);
}
}   // namespace ns_Scaleform_Render_Math2D_PointOnCubicCurve

// @f4 0x1421d87d0
namespace ns_Scaleform_Render_Math2D_PointOnQuadCurve {
namespace Scaleform { namespace Render { namespace Math2D {
    void PointOnQuadCurve(float, float, float, float, float, float, float, float*, float*);
}}}

// src: PC_PDB_2019 0x1421d87d0 (function name)
// src: PDB 1.10.155 (parameter names)
void Scaleform::Render::Math2D::PointOnQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, float* x, float* y)
{
    float amount;
    float scale;

    amount = (x2 - x1) * t + x1;
    scale = (y2 - y1) * t + y1;
    *x = ((x3 - x2) * t + x2 - amount) * t + amount;
    *y = ((y3 - y2) * t + y2 - scale) * t + scale;
}
}   // namespace ns_Scaleform_Render_Math2D_PointOnQuadCurve

// @f4 0x1421d8860
namespace ns_Scaleform_ArrayBase_PushBack_u_char_Render_ShapeMeshProvider {
namespace Scaleform {
typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }
    UPInt Capacity;
};
template <class T, int SID>
struct AllocatorLH_POD {
    static void Construct(void* p, const T& source) { *static_cast<T*>(p) = source; }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template <class ArrayDataT>
class ArrayBase {
public:
    typedef typename ArrayDataT::ValueType ValueType;
    void PushBack(const ValueType& val);
    ArrayDataT Data;
};
}

using namespace Scaleform;
typedef ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy> UByteData;

// src: PC_PDB_2019 0x1421d8860
template <>
void ArrayBase<UByteData>::PushBack(const unsigned char& val) {
    Data.PushBack(val);
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_u_char_Render_ShapeMeshProvider

// @f4 0x1421d88d0
namespace ns_Scaleform_ArrayBase_PushBack_u_int_Render_ShapeMeshProvider {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d88d0
template <>
void ArrayBase<ArrayData<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy> >::PushBack(unsigned int const& val)
{
    Data.PushBack(val);
}
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_u_int_Render_ShapeMeshProvider

// @f4 0x1421d8950
namespace ns_Scaleform_ArrayData_PushBack_u_char_Render_ShapeMeshProvider {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d8950
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::PushBack(unsigned char const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_u_char_Render_ShapeMeshProvider

// @f4 0x1421d89c0
namespace ns_Scaleform_ArrayData_PushBack_u_int_Render_ShapeMeshProvider {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d89c0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy>::PushBack(unsigned int const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_u_int_Render_ShapeMeshProvider

// @f4 0x1421d8a30
namespace ns_Scaleform_ArrayData_PushBack_Scaleform_Render_ShapeMeshProvider_DrawLayerType {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace Render {
class ShapeMeshProvider
{
public:
    enum I9gType : int;

    struct DrawLayerType
    {
        unsigned int StartPos;
        unsigned int StartFill;
        unsigned int FillCount;
        unsigned int StrokeStyle;
        Scaleform::Render::ShapeMeshProvider::I9gType Image9GridType;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d8a30
template <>
void ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, ArrayDefaultPolicy>::PushBack(Scaleform::Render::ShapeMeshProvider::DrawLayerType const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Scaleform_Render_ShapeMeshProvider_DrawLayerType

// @f4 0x1421d8ac0
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_PushBack {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    uint32_t StaticBuff[16];
    uint32_t* Data;

    void PushBack(const uint32_t& val);
};

// src: PC_PDB_2019 0x1421d8ac0
void ArrayStaticBuffPOD::PushBack(const uint32_t& val) {
    if (Size < 16) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 16) {
        Reserved *= 2;
        uint32_t* newData;
        if (pHeap) {
            newData = static_cast<uint32_t*>(pHeap->Alloc(Reserved * sizeof(uint32_t), 0));
        } else {
            newData = static_cast<uint32_t*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(uint32_t), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<uint32_t*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(uint32_t)));
    }
    Data[Size++] = val;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_PushBack

// @f4 0x1421d8bf0
namespace ns_Scaleform_ArrayStaticBuffPOD_PushBack_Scaleform_Render_VertexOutput_Fill {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Elem { uint64_t a, b, c, d; };

struct ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    Elem StaticBuff[16];
    Elem* Data;

    void PushBack(const Elem& val);
};

// src: PC_PDB_2019 0x1421d8bf0
void ArrayStaticBuffPOD::PushBack(const Elem& val) {
    if (Size < 16) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 16) {
        Reserved *= 2;
        Elem* newData;
        if (pHeap) {
            newData = static_cast<Elem*>(pHeap->Alloc(Reserved * sizeof(Elem), 0));
        } else {
            newData = static_cast<Elem*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(Elem), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<Elem*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(Elem)));
    }
    Data[Size++] = val;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_PushBack_Scaleform_Render_VertexOutput_Fill

// @f4 0x1421d8d70
namespace ns_Scaleform_ArrayStaticBuffPOD_PushBack_Scaleform_Render_ShapeMeshProvider_TmpPathInfoType {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Elem { uint32_t a, b, c, d, e, f; };

typedef Elem ElemT;
struct ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    ElemT StaticBuff[32];
    ElemT* Data;

    void PushBack(const ElemT& val);
};

// src: PC_PDB_2019 0x1421d8d70
void ArrayStaticBuffPOD::PushBack(const ElemT& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        ElemT* newData;
        if (pHeap) {
            newData = static_cast<ElemT*>(pHeap->Alloc(Reserved * sizeof(ElemT), 0));
        } else {
            newData = static_cast<ElemT*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(ElemT), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<ElemT*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(ElemT)));
    }
    Data[Size++] = val;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_PushBack_Scaleform_Render_ShapeMeshProvider_TmpPathInfoType

// @f4 0x1421d8f50
namespace ns_Scaleform_Render_ShapeDataFloatTempl_QuadTo {
// src: PC_PDB_2019 0x1421d8f50 (function name)
// src: PDB 1.10.155 (class, struct and member names and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        size_t GetCapacity() const { return Capacity; }

        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, allocator of plain-data elements)
    template <class T, int StatTag>
    struct AllocatorLH_POD
    {
        static void Construct(T* dest, const T& source) { *dest = source; }
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy; Reserve is a kept out-of-line copy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, PushBack)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef T ValueType;

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (class template, member Data, PushBack)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        void PushBack(const typename ArrayDataT::ValueType& val) { Data.PushBack(val); }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, member Data; WriteFloat is a kept out-of-line copy)
        template <class ContT>
        class PathDataEncoder
        {
        public:
            PathDataEncoder(ContT& data) : Data(&data) {}

            void WriteChar(char v) { Data->PushBack(unsigned char(v)); }
            void WriteFloat(float v)
            {
                const unsigned char* p = (const unsigned char*)&v;
                Data->PushBack(p[0]);
                Data->PushBack(p[1]);
                Data->PushBack(p[2]);
                Data->PushBack(p[3]);
            }

        private:
            ContT* Data;
        };

        // src: PDB 1.10.155 (class template, members Status, Data, StartX, StartY, LastX, LastY; gaps named by offset)
        template <class ContT>
        class ShapeDataFloatTempl
        {
            enum DataStatus
            {
                Status_EdgeTo = 4
            };

            enum DataTags
            {
                Tag_QuadTo = 4
            };

        public:
            void QuadTo(float cx, float cy, float ax, float ay);

            unsigned char unknown000[0x10];
            DataStatus Status;
            unsigned char unknown014[0x34];
            ContT* Data;
            unsigned char unknown050[4];
            float StartX, StartY;
            float LastX, LastY;
        };

        template <>
        void ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::QuadTo(float cx, float cy, float ax, float ay)
        {
            PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > encoder(*Data);
            encoder.WriteChar(Tag_QuadTo);
            encoder.WriteFloat(cx);
            encoder.WriteFloat(cy);
            encoder.WriteFloat(ax);
            encoder.WriteFloat(ay);
            Status = Status_EdgeTo;
            LastX = ax; LastY = ay;
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_QuadTo

// @f4 0x1421d9050
namespace ns_Scaleform_Render_ShapeDataFloatTempl_ReadEdge_Render_ShapeMeshProvider {
// src: PC_PDB_2019 0x1421d9050
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadEdge(ShapePosInfo*, float*) const,
// from Scaleform/Render/Render_ShapeMeshProvider.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the light-heap arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Light-heap array of plain data: pointer, size, capacity policy.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

// Light-heap array used for the style tables; only its size matters here.
template<class T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    ArrayDefaultPolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};

enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

private:
    const ContainerType* pData;
};

// Float-backed shape data. The byte container is owned by the caller and
// referenced through Data; the style tables follow the interface subobject.
template<class ContainerType>
class ShapeDataFloatTempl
{
    enum DataTags
    {
        Tag_NewLayer = 0,
        Tag_NewPath  = 1,
        Tag_MoveTo   = 2,
        Tag_LineTo   = 3,
        Tag_QuadTo   = 4,
        Tag_CubicTo  = 5,
        Tag_EndPath  = 6,
        Tag_EndShape = 7
    };

public:
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;

private:
    UPInt      RefCount;
    int        Status;
    int        Unused14;
    ArrayLH<FillStyleType>   Fills;
    ArrayLH<StrokeStyleType> Strokes;
    ContainerType*           Data;
    unsigned   StartingPos;
    float      StartX, StartY;
    float      LastX, LastY;
};

//------------------------------------------------------------------------
template<class ContainerType>
PathEdgeType ShapeDataFloatTempl<ContainerType>::ReadEdge(
    ShapePosInfo* pos, float* coord) const
{
    PathEdgeType ret = Edge_EndPath;
    PathDataDecoder<ContainerType> decoder(*Data);
    char tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    if (tag != Tag_EndPath)
    {
        ret = Edge_LineTo;
        coord[0] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        coord[1] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        if (tag == Tag_QuadTo || tag == Tag_CubicTo)
        {
            ret = Edge_QuadTo;
            coord[2] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
            coord[3] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        }
        if (tag == Tag_CubicTo)
        {
            ret = Edge_CubicTo;
            coord[4] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
            coord[5] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        }
    }
    return ret;
}

template class ShapeDataFloatTempl<
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_ReadEdge_Render_ShapeMeshProvider

// @f4 0x1421d9400
namespace ns_Scaleform_Render_ShapeDataFloatTempl_ReadPathInfo_Render_ShapeMeshProvider {
// src: PC_PDB_2019 0x1421d9400
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadPathInfo(ShapePosInfo*, float*, unsigned*)
// const, from Scaleform/Render/Render_ShapeMeshProvider.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the light-heap arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Light-heap array of plain data: pointer, size, capacity policy.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

// Light-heap array used for the style tables; only its size matters here.
template<class T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    ArrayDefaultPolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;

        case 1:
            t  = t >> 2;
            *v = t | (pData->ValueAt(pos+1) << 6);
            return 2;

        case 2:
            t  = t >> 2;
            t  = t | (pData->ValueAt(pos+1) << 6);
            *v = t | (pData->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (pData->ValueAt(pos+1) << 6);
        t  = t | (pData->ValueAt(pos+2) << 14);
        *v = t | (pData->ValueAt(pos+3) << 22);
        return 4;
    }

private:
    const ContainerType* pData;
};

// Float-backed shape data. The byte container is owned by the caller and
// referenced through Data; the style tables follow the interface subobject.
template<class ContainerType>
class ShapeDataFloatTempl
{
    enum DataTags
    {
        Tag_NewLayer = 0,
        Tag_NewPath  = 1,
        Tag_MoveTo   = 2,
        Tag_LineTo   = 3,
        Tag_QuadTo   = 4,
        Tag_CubicTo  = 5,
        Tag_EndPath  = 6,
        Tag_EndShape = 7
    };

public:
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord,
                                       unsigned* styles) const;

private:
    UPInt      RefCount;
    int        Status;
    int        Unused14;
    ArrayLH<FillStyleType>   Fills;
    ArrayLH<StrokeStyleType> Strokes;
    ContainerType*           Data;
    unsigned   StartingPos;
    float      StartX, StartY;
    float      LastX, LastY;
};

//------------------------------------------------------------------------
template<class ContainerType>
ShapePathType ShapeDataFloatTempl<ContainerType>::ReadPathInfo(
    ShapePosInfo* pos, float* coord, unsigned* styles) const
{
    if (pos->Pos >= Data->GetSize())
        return Shape_EndShape;

    ShapePathType ret = Shape_NewPath;
    PathDataDecoder<ContainerType> decoder(*Data);
    char tag = decoder.ReadChar(pos->Pos); ++pos->Pos;

    if (tag == Tag_EndShape)
        return Shape_EndShape;

    if (tag == Tag_NewLayer)
    {
        ret = Shape_NewLayer;
        tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    }

    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[0]);
    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[1]);
    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[2]);
    tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    coord[0] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
    coord[1] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
    return ret;
}

template class ShapeDataFloatTempl<
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_ReadPathInfo_Render_ShapeMeshProvider

// @f4 0x1421d9870
namespace ns_Scaleform_Render_MeshProvider_Release {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_MeshProvider_Release() {
}
}   // namespace ns_Scaleform_Render_MeshProvider_Release

// @f4 0x1421d9880
namespace ns_Scaleform_Render_MeshProvider_RCImpl_Release {
namespace Scaleform {

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    int RefCount;
    void Release();
};

template <class T, int Stat>
class RefCountBase : public RefCountVImpl {
};

namespace Render {

class MeshProvider {
public:
    virtual ~MeshProvider();
    virtual void Release() = 0;
};

class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider {
public:
    virtual void Release();
};

// src: PC_PDB_2019 0x1421d9880
void MeshProvider_RCImpl::Release() {
    RefCountVImpl::Release();
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_MeshProvider_RCImpl_Release

// @f4 0x1421d9890
namespace ns_Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d9890
template <>
void ArrayDataBase<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<unsigned char, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (unsigned char*)Allocator::Realloc(Data, sizeof(unsigned char) * newCapacity);
        } else {
            Data = (unsigned char*)Allocator::Alloc(pheapAddr, sizeof(unsigned char) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider

// @f4 0x1421d9930
namespace ns_Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider_2 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d9930
template <>
void ArrayDataBase<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<unsigned int, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (unsigned int*)Allocator::Realloc(Data, sizeof(unsigned int) * newCapacity);
        } else {
            Data = (unsigned int*)Allocator::Alloc(pheapAddr, sizeof(unsigned int) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider_2

// @f4 0x1421d99d0
namespace ns_Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider_3 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace Render {
class ShapeMeshProvider
{
public:
    enum I9gType : int;

    struct DrawLayerType
    {
        unsigned int StartPos;
        unsigned int StartFill;
        unsigned int FillCount;
        unsigned int StrokeStyle;
        Scaleform::Render::ShapeMeshProvider::I9gType Image9GridType;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d99d0
template <>
void ArrayDataBase<Scaleform::Render::ShapeMeshProvider::DrawLayerType, AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::ShapeMeshProvider::DrawLayerType*)Allocator::Realloc(Data, sizeof(Scaleform::Render::ShapeMeshProvider::DrawLayerType) * newCapacity);
        } else {
            Data = (Scaleform::Render::ShapeMeshProvider::DrawLayerType*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::ShapeMeshProvider::DrawLayerType) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider_3

// @f4 0x1421d9a70
namespace ns_Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider_4 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
struct ComplexFill;

struct DashArray;

struct StrokeStyleType
{
    float Width;
    float Units;
    unsigned int Flags;
    float Miter;
    unsigned long Color;
    Scaleform::Ptr<Scaleform::Render::ComplexFill> pFill;
    Scaleform::Ptr<Scaleform::Render::DashArray> pDashes;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d9a70
template <>
void ArrayDataBase<Scaleform::Render::StrokeStyleType, AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::StrokeStyleType, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::StrokeStyleType*)Allocator::Realloc(Data, sizeof(Scaleform::Render::StrokeStyleType) * newCapacity);
        } else {
            Data = (Scaleform::Render::StrokeStyleType*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::StrokeStyleType) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider_4

// @f4 0x1421d9b20
namespace ns_Scaleform_ArrayData_Resize_Render_ShapeMeshProvider {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d9b20
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_Render_ShapeMeshProvider

// @f4 0x1421d9ba0
namespace ns_Scaleform_ArrayData_Resize_Render_ShapeMeshProvider_2 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d9ba0
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_Render_ShapeMeshProvider_2

// @f4 0x1421d9c20
namespace ns_Scaleform_ArrayData_Resize_Render_ShapeMeshProvider_3 {
namespace Scaleform {

template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace Render {
namespace ShapeMeshProvider {
struct DrawLayerType { uint32_t a; uint32_t b; };
}
}

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw()
    {
        if (newSize < Size)
        {
            if (newSize < (Policy.Capacity >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.Capacity)
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, class A, class P>
struct ArrayData : ArrayDataBase<T, A, P>
{
    void Resize(uint64_t newSize);
};

// src: PC_PDB_2019 0x1421d9c20
template<>
void ArrayData<Render::ShapeMeshProvider::DrawLayerType, AllocatorLH_POD<Render::ShapeMeshProvider::DrawLayerType, 2>, ArrayDefaultPolicy>::Resize(uint64_t newSize)
{
    ResizeNoConstruct(this, newSize);
}

}
}   // namespace ns_Scaleform_ArrayData_Resize_Render_ShapeMeshProvider_3

// @f4 0x1421d9ca0
namespace ns_Scaleform_ArrayData_Resize_Render_ShapeMeshProvider_4 {
struct Element
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

struct Object
{
    Element* elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_2(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_Render_ShapeMeshProvider_2(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_2(object, object, count);
    if (count > oldCount)
    {
        Element* element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                element->unknown008 = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_Render_ShapeMeshProvider_4

// @f4 0x1421d9d10
namespace ns_Scaleform_ArrayData_Resize_Render_ShapeMeshProvider_5 {
struct Element
{
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint64_t unknown020;
};

struct ElementArray
{
    Element* elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_ShapeMeshProvider(ElementArray* array, ElementArray* other, uint64_t count);

void Scaleform_ArrayData_Resize_Render_ShapeMeshProvider_3(ElementArray* array, uint64_t count)
{
    uint64_t oldCount = array->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Render_ShapeMeshProvider(array, array, count);
    if (count <= oldCount)
        return;
    Element* element = array->elements + oldCount;
    uint64_t remaining = count - oldCount;
    while (remaining != 0)
    {
        if (element)
        {
            element->unknown018 = 0;
            element->unknown020 = 0;
        }
        ++element;
        --remaining;
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_Render_ShapeMeshProvider_5

// @f4 0x1421d9d80
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_ShapeMeshProvider {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_ShapeMeshProvider

// @f4 0x1421d9de0
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_ShapeMeshProvider_2 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider_2(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider_2(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider_2(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_ShapeMeshProvider_2

// @f4 0x1421d9e40
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_ShapeMeshProvider_3 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider_3(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider_3(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider_3(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_ShapeMeshProvider_3

// @f4 0x1421d9f60
namespace ns_Scaleform_Render_MorphInterpolator_Rewind {
struct Object;

struct Object
{
    uint8_t pad0[0x24];
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    int m7c; // +0x7c
    int m80; // +0x80
    int m84; // +0x84
    int m88; // +0x88
    int m8c; // +0x8c
    int m90; // +0x90
};


int Scaleform_Render_MorphInterpolator_Rewind(Object* apArg1)
{
    apArg1->m24 = apArg1->m5c;
    apArg1->m28 = apArg1->m60;
    apArg1->m2c = apArg1->m64;
    apArg1->m30 = apArg1->m68;
    apArg1->m34 = apArg1->m6c;
    apArg1->m38 = apArg1->m70;
    apArg1->m3c = apArg1->m74;
    apArg1->m40 = apArg1->m78;
    apArg1->m44 = apArg1->m7c;
    apArg1->m48 = apArg1->m80;
    apArg1->m4c = apArg1->m84;
    apArg1->m50 = apArg1->m88;
    apArg1->m54 = apArg1->m8c;
    apArg1->m58 = apArg1->m90;
    return apArg1->m90;
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_Rewind

// @f4 0x1421d9fd0
namespace ns_Scaleform_Render_BitSet_Set {
struct BitSet {
    uint32_t size;
    uint32_t* bits;
};

void Scaleform_Render_BitSet_resize(BitSet* set, uint32_t newSize);

void Scaleform_Render_BitSet_Set(BitSet* set, uint32_t index)
{
    if (index >= set->size)
        Scaleform_Render_BitSet_resize(set, index + 1);

    uint32_t* word = &set->bits[index >> 5];
    *word |= 1u << (index & 0x1f);
}
}   // namespace ns_Scaleform_Render_BitSet_Set

// @f4 0x1421da280
namespace ns_Scaleform_Render_Matrix2x4_float_SetRectToParl {
namespace Scaleform { namespace Render
{
    template<typename T>
    class Matrix2x4Data
    {
    public:
        T M[2][4];
    };

    template<typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        Matrix2x4& SetParlToParl(const T* srcParl, const T* dstParl);

        // The rectangle as a parallelogram: its corners (x1,y1), (x2,y1) and (x2,y2).
        // src: PC_PDB_2019 0x1421da280
        Matrix2x4& SetRectToParl(T x1, T y1, T x2, T y2, const T* parl)
        {
            T src[6] = { x1, y1, x2, y1, x2, y2 };
            return SetParlToParl(src, parl);
        }
    };

    template Matrix2x4<float>& Matrix2x4<float>::SetRectToParl(float x1, float y1, float x2, float y2, const float* parl);
} }
}   // namespace ns_Scaleform_Render_Matrix2x4_float_SetRectToParl

// @f4 0x1421da320
namespace ns_Scaleform_Render_MorphInterpolator_SkipPathData {
// virtual void Scaleform::Render::MorphInterpolator::SkipPathData(Scaleform::Render::ShapePosInfo* pos1) const
// src: PC_PDB_2019 0x1421da320
namespace Scaleform { namespace Render {

struct ShapePosInfo;

class ShapeDataInterface
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void SkipPathData(ShapePosInfo* pos) const;
};

class MorphShapeData
{
public:
    char pad[0x48];
    ShapeDataInterface Shape1;
    char pad2[0xb0 - 0x50];
    ShapeDataInterface Shape2;
};

class MorphInterpolator : public ShapeDataInterface
{
public:
    char pad[8];
    ShapeDataInterface* pShape;
    MorphShapeData* pMorph;
    unsigned int pad2;
    ShapePosInfo* Pos2() const { return (ShapePosInfo*)((char*)this + 0x24); }
    virtual void SkipPathData(ShapePosInfo* pos1) const;
};

// src: PC_PDB_2019 0x1421da320
void MorphInterpolator::SkipPathData(ShapePosInfo* pos1) const
{
    if (pMorph == 0)
    {
        pShape->SkipPathData(pos1);
        return;
    }
    pMorph->Shape1.SkipPathData(pos1);
    pMorph->Shape2.SkipPathData(Pos2());
}

}}
}   // namespace ns_Scaleform_Render_MorphInterpolator_SkipPathData

// @f4 0x1421da370
namespace ns_Scaleform_Render_ShapeDataFloatTempl_StartLayer_Render_ShapeMeshProvider {
struct Object {
    char* data;
    uint64_t count;
    uint64_t capacity;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t dirty;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Object* buffer;
};
void Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(void*,void*,uint64_t);

void Scaleform_Render_ShapeDataFloatTempl_StartLayer(Owner* owner)
{
    uint64_t newCount = owner->buffer->count + 1;
    Object* buffer = owner->buffer;

    if (newCount < buffer->count) {
        if (newCount < buffer->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider((void*)buffer, (void*)buffer, newCount);
    } else if (newCount > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider((void*)buffer, (void*)buffer, newCount + newCount / 4);
    }

    char* data = buffer->data;
    buffer->count = newCount;
    data[newCount - 1] = 0;
    owner->dirty = 1;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_StartLayer_Render_ShapeMeshProvider

// @f4 0x1421da3f0
namespace ns_Scaleform_Render_ShapeDataFloatTempl_StartPath_Render_ShapeMeshProvider {
namespace Scaleform
{

struct ArrayDefaultPolicy
{
    size_t Capacity;
    size_t GetMinCapacity() const { return Capacity >> 1; }
    size_t GetCapacity() const { return Capacity; }
};

template <typename T, int SID>
struct AllocatorLH_POD
{
};

template <typename T, typename Allocator, typename SizePolicy>
class ArrayDataBase
{
public:
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, size_t newCapacity);

    T* ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < Policy.GetMinCapacity())
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        T* data = Data;
        Size = newSize;
        return data;
    }
};

template <typename T, unsigned int SID, typename SizePolicy>
class ArrayLH_POD
{
public:
    ArrayDataBase<T, AllocatorLH_POD<T, SID>, SizePolicy> Data;

    void PushBack(const T& val)
    {
        size_t newSize = Data.Size + 1;
        T* elements = Data.ResizeNoConstruct(this, newSize);
        elements[newSize - 1] = val;
    }
};

namespace Render
{

struct FillStyleType;
struct StrokeStyleType;

template <typename ContainerType>
class PathDataEncoder
{
public:
    ContainerType* Data;

    PathDataEncoder(ContainerType* data) : Data(data) {}

    void WriteUInt8(unsigned char v) { Data->PushBack(v); }
    unsigned int WriteUInt30(unsigned int v);
};

class ShapeDataInterface
{
public:
    void* vftable;
    size_t refCount;
};

template <typename ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
    enum DataStatus
    {
        Status_Clean = 0,
        Status_Layer = 1,
        Status_Path = 2
    };

    DataStatus Status;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Fills;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Strokes;
    ContainerType* Data;
    unsigned int StartingPos;
    float StartX;
    float StartY;
    float LastX;
    float LastY;

    void StartLayer();
    void StartPath(unsigned int leftStyle, unsigned int rightStyle, unsigned int strokeStyle);
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421da3f0
void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::StartPath(
    unsigned int leftStyle, unsigned int rightStyle, unsigned int strokeStyle)
{
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>* data = Data;
    PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > encoder(data);
    if (Status == Status_Clean)
        StartLayer();

    data->PushBack(1);
    encoder.WriteUInt30(leftStyle);
    encoder.WriteUInt30(rightStyle);
    encoder.WriteUInt30(strokeStyle);
    Status = Status_Path;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_StartPath_Render_ShapeMeshProvider

// @f4 0x1421da550
namespace ns_Scaleform_Render_TransformerWrapper_Transform_Render_ShapeMeshProvider {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_Render_Scale9GridInfo_Transform(void*);

void Scaleform_Render_TransformerWrapper_Transform_Render_ShapeMeshProvider(Object* apArg1)
{
    Scaleform_Render_Scale9GridInfo_Transform(apArg1->m8);
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_Transform_Render_ShapeMeshProvider

// @f4 0x1421da560
namespace ns_Scaleform_Render_TransformerWrapper_Transform_Render_ShapeMeshProvider_2 {
void Scaleform_Render_TransformerWrapper_Transform_Render_ShapeMeshProvider_2(int64_t argument1,float *argument2,float *argument3)
{
  float value1;
  float value2;
  float *value3;

  value3 = *(float **)(argument1 + 8);
  value1 = *argument2;
  value2 = *argument3;
  *argument2 = value2 * value3[1] + value1 * *value3 + value3[3];
  *argument3 = value2 * value3[5] + value1 * value3[4] + value3[7];
  return;
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_Transform_Render_ShapeMeshProvider_2

// @f4 0x1421da5b0
namespace ns_Scaleform_ArrayBase_ValueAt_Render_ShapeMeshProvider {
// A view over a byte table: the table pointer sits at offset 0.
class ByteTable {
public:
    unsigned char Scaleform_ArrayBase_ValueAt_Render_ShapeMeshProvider(size_t index);

    unsigned char* entries;
};

// Returns the byte at the given index in the table.
unsigned char ByteTable::Scaleform_ArrayBase_ValueAt_Render_ShapeMeshProvider(size_t index)
{
    return entries[index];
}
}   // namespace ns_Scaleform_ArrayBase_ValueAt_Render_ShapeMeshProvider

// @f4 0x1421da5c0
namespace ns_Scaleform_Render_PathDataEncoder_WriteChar_Render_ShapeMeshProvider {
namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 capacity;  // +0
};

template<class T, class P>
struct ArrayDataBase {
    T* data;                 // +0
    unsigned __int64 size;   // +8
    P policy;                // +0x10
};

template<class T, int N, class P>
struct ArrayLH_POD {
    ArrayDataBase<T, P> Data;  // +0
};

namespace Render {

template<class T>
struct PathDataEncoder {
    T* Data;  // +0
    void WriteChar(char v);
};

}  // namespace Render
}  // namespace Scaleform

extern "C" void Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(void* dataArray, void* owner, unsigned __int64 newCapacity);

// src: PC_PDB_2019 0x1421da5c0
void Scaleform::Render::PathDataEncoder<
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>
>::WriteChar(char v) {
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* data = Data;
    unsigned __int64 newSize = data->Data.size + 1;
    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (newSize < data->Data.size) {
        if (newSize < (data->Data.policy.capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(&data->Data, data, newSize);
    } else {
        if (newSize > data->Data.policy.capacity)
            Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(&data->Data, data, newSize + (newSize >> 2));
    }

    unsigned char* buffer = data->Data.data;
    data->Data.size = newSize;
    buffer[newSize - 1] = (unsigned char)v;
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteChar_Render_ShapeMeshProvider

// @f4 0x1421da630
namespace ns_Scaleform_Render_PathDataEncoder_WriteFloat_Render_ShapeMeshProvider {
// src: PC_PDB_2019 0x1421da630 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* owner, unsigned __int64 capacity);

        // grows by a quarter, gives memory back once under half full
        void ResizeNoConstruct(const void* owner, unsigned __int64 newCount)
        {
            const unsigned __int64 current = Size;
            if (newCount < current)
            {
                if (newCount < (Policy.GetCapacity() >> 1))
                {
                    Reserve(owner, newCount);
                }
            }
            else if (newCount > Policy.GetCapacity())
            {
                Reserve(owner, newCount + (newCount >> 2));
            }
            Size = newCount;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, ValueType, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        typedef T ValueType;

        void PushBack(const T& item)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, item);
        }
    };

    // src: PDB 1.10.155 (member, PushBack)
    template <class Storage>
    class ArrayBase
    {
    public:
        typedef typename Storage::ValueType ValueType;

        void PushBack(const ValueType& item) { Data.PushBack(item); }

        Storage Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteFloat)
        template <>
        class PathDataEncoder<ArrayLH_POD<unsigned char, 2> > : public PathDataPackerTypes
        {
        public:
            void WriteFloat(float v);

            ArrayLH_POD<unsigned char, 2>* Data;
        };

        void PathDataEncoder<ArrayLH_POD<unsigned char, 2> >::WriteFloat(float v)
        {
            // the float goes out as its four raw bytes, in memory order
            const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&v);
            Data->PushBack(bytes[0]);
            Data->PushBack(bytes[1]);
            Data->PushBack(bytes[2]);
            Data->PushBack(bytes[3]);
        }
    }
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteFloat_Render_ShapeMeshProvider

// @f4 0x1421da790
namespace ns_Scaleform_Render_PathDataEncoder_WriteUInt30_Render_ShapeMeshProvider {
namespace Scaleform {
struct ArrayDefaultPolicy {
  size_t Capacity;
};
template <int Stat> struct AllocatorBaseLH {};
template <class T> struct ConstructorPOD {
  static void Construct(void *dst, const T &val) {
    *static_cast<T *>(dst) = val;
  }
};
template <class T, int Stat>
struct AllocatorLH_POD : AllocatorBaseLH<Stat>, ConstructorPOD<T> {};
template <class T, class Allocator, class SizePolicy> struct ArrayDataBase {
public:
  T *Data;
  size_t Size;
  SizePolicy Policy;
  size_t GetSize() const { return Size; }
  void Reserve(const void *, size_t);
  void ResizeNoConstruct(const void *heap, size_t newSize) {
    if (newSize < Size) {
      if (newSize < (Policy.Capacity >> 1))
        Reserve(heap, newSize);
    } else if (newSize > Policy.Capacity) {
      Reserve(heap, newSize + (newSize >> 2));
    }
    Size = newSize;
  }
};
template <class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
  typedef T ValueType;
  void PushBack(const T &val) {
    this->ResizeNoConstruct(this, this->GetSize() + 1);
    T *const &data = this->Data;
    Allocator::Construct(&data[this->GetSize() - 1], val);
  }
};
template <class D> class ArrayBase {
  D Data;

public:
  void PushBack(const typename D::ValueType &val) { Data.PushBack(val); }
};
template <class T, int Stat, class Policy>
class ArrayLH_POD
    : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Stat>, Policy>> {};
namespace Render {
template <class Container> class PathDataEncoder {
  Container *Data;

public:
  unsigned WriteUInt30(unsigned);
};
typedef ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> PathBytes;
template <>
// src: PC_PDB_2019 0x1421da790
unsigned PathDataEncoder<PathBytes>::WriteUInt30(unsigned v) {
  if (v <= 0x3fu) {
    Data->PushBack(static_cast<unsigned char>(v << 2));
    return 1;
  }
  if (v <= 0x3fffu) {
    Data->PushBack(static_cast<unsigned char>((v << 2) | 1));
    Data->PushBack(static_cast<unsigned char>(v >> 6));
    return 2;
  }
  if (v <= 0x3fffffu) {
    Data->PushBack(static_cast<unsigned char>((v << 2) | 2));
    Data->PushBack(static_cast<unsigned char>(v >> 6));
    Data->PushBack(static_cast<unsigned char>(v >> 14));
    return 3;
  }
  Data->PushBack(static_cast<unsigned char>((v << 2) | 3));
  Data->PushBack(static_cast<unsigned char>(v >> 6));
  Data->PushBack(static_cast<unsigned char>(v >> 14));
  Data->PushBack(static_cast<unsigned char>(v >> 22));
  return 4;
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteUInt30_Render_ShapeMeshProvider

// @f4 0x1421dbe30
namespace ns_Scaleform_Render_ShapeMeshProvider_addStroke_Render_ShapeMeshProvider {
namespace Scaleform {
namespace Render {
struct ToleranceParams;
class TransformerBase;
class TessBase {
public:
  virtual ~TessBase();
  virtual void Clear();
  virtual float GetLastX() const;
  virtual float GetLastY() const;
  virtual void AddVertex(float, float);
  virtual void ClosePath();
  virtual void FinalizePath(unsigned, unsigned, bool, bool);
};
struct StrokeSorter {
  struct VertexType {
    float x, y, Dist;
    unsigned char segType;
    bool snapX, snapY;
  };
  struct PathType {
    unsigned start, numVer;
  };
  template <class T> struct Pages {
    void *pHeap;
    unsigned long long size, numPages, maxPages;
    T **pages;
    const T &operator[](unsigned long long i) const {
      return pages[i >> 4][i & 15];
    }
  };
  char sourceAndSortedPaths[120];
  Pages<VertexType> OutVertices;
  Pages<PathType> OutPaths;
  const VertexType &GetVertex(unsigned path, unsigned index) const {
    const PathType &p = OutPaths[path];
    unsigned n = p.numVer & 0xfffffff;
    if (index >= n)
      index -= n;
    return OutVertices[p.start + index];
  }
};
class Stroker : public TessBase { public: void GenerateStroke(TessBase*); };
struct MeshGenerator {
  char generatorState[0xa0];
  TessBase tess;
  char tessellationState[0x560];
  Stroker stroker;
  char strokeState[0x50];
  StrokeSorter mStrokeSorter;
};
void TessellateCubicCurve(TessBase *, const ToleranceParams &, float, float,
                          float, float, float, float);
void TessellateQuadCurve(TessBase *, const ToleranceParams *, float, float,
                         float, float);
class ShapeMeshProvider {
  void addToStrokeSorter(MeshGenerator *, const ToleranceParams &,
                         const TransformerBase *, unsigned, unsigned, float,
                         float);
  void addStroke(MeshGenerator *, const ToleranceParams &,
                 const TransformerBase *, unsigned, unsigned, float, float);
};
// src: PC_PDB_2019 0x1421dbe30
void ShapeMeshProvider::addStroke(MeshGenerator *gen,
                                  const ToleranceParams &param,
                                  const TransformerBase *tr, unsigned startPos,
                                  unsigned strokeStyleIdx, float snapOffset,
                                  float morphRatio) {
  addToStrokeSorter(gen, param, tr, startPos, strokeStyleIdx, snapOffset,
                    morphRatio);
  Stroker *stroker = &gen->stroker;
  stroker->Clear();
  StrokeSorter &sorter = gen->mStrokeSorter;
  for (unsigned i = 0; i < unsigned(sorter.OutPaths.size); ++i) {
    unsigned n = sorter.OutPaths[i].numVer & 0xfffffff;
    for (unsigned j = 0; j < n;) {
      const StrokeSorter::VertexType &v = sorter.GetVertex(i, j++);
      switch (v.segType) {
      case 1:
        stroker->AddVertex(v.x, v.y);
        break;
      case 2: {
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateQuadCurve(stroker, &param, v.x, v.y, end.x, end.y);
        break;
      }
      case 3: {
        const StrokeSorter::VertexType &control = sorter.GetVertex(i, j++);
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateCubicCurve(stroker, param, v.x, v.y, control.x, control.y,
                             end.x, end.y);
        break;
      }
      }
    }
    stroker->GenerateStroke(&gen->tess);
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_addStroke_Render_ShapeMeshProvider

// @f4 0x1421dc090
namespace ns_Scaleform_Render_ShapeMeshProvider_addStroke_Render_ShapeMeshProvider_2 {
namespace Scaleform {
namespace Render {
struct ToleranceParams;
class TransformerBase;
class TessBase {
public:
  virtual ~TessBase();
  virtual void Clear() = 0;
  virtual float GetLastX() const = 0;
  virtual float GetLastY() const = 0;
  virtual void AddVertex(float, float) = 0;
  virtual void ClosePath() = 0;
  virtual void FinalizePath(unsigned, unsigned, bool, bool) = 0;
};
struct StrokeSorter {
  struct VertexType {
    float x, y, Dist;
    unsigned char segType;
    bool snapX, snapY;
  };
  struct PathType {
    unsigned start, numVer;
  };
  template <class T> struct Pages {
    void *pHeap;
    unsigned long long size, numPages, maxPages;
    T **pages;
    const T &operator[](unsigned long long i) const {
      return pages[i >> 4][i & 15];
    }
  };
  char sourceAndSortedPaths[120];
  Pages<VertexType> OutVertices;
  Pages<PathType> OutPaths;
  const VertexType &GetVertex(unsigned path, unsigned index) const {
    const PathType &p = OutPaths[path];
    unsigned n = p.numVer & 0xfffffff;
    if (index >= n)
      index -= n;
    return OutVertices[p.start + index];
  }
};
struct MeshGenerator {
  char tessellationState[0x660];
  StrokeSorter mStrokeSorter;
};
void TessellateCubicCurve(TessBase *, const ToleranceParams &, float, float,
                          float, float, float, float);
void TessellateQuadCurve(TessBase *, const ToleranceParams *, float, float,
                         float, float);
class ShapeMeshProvider {
  void addToStrokeSorter(MeshGenerator *, const ToleranceParams &,
                         const TransformerBase *, unsigned, unsigned, float,
                         float);
  void addStroke(MeshGenerator *, TessBase *, const ToleranceParams &,
                 const TransformerBase *, unsigned, unsigned, float, float);
};
// src: PC_PDB_2019 0x1421dc090
void ShapeMeshProvider::addStroke(MeshGenerator *gen, TessBase *stroker,
                                  const ToleranceParams &param,
                                  const TransformerBase *tr, unsigned startPos,
                                  unsigned strokeStyleIdx, float snapOffset,
                                  float morphRatio) {
  addToStrokeSorter(gen, param, tr, startPos, strokeStyleIdx, snapOffset,
                    morphRatio);
  stroker->Clear();
  StrokeSorter &sorter = gen->mStrokeSorter;
  for (unsigned i = 0; i < unsigned(sorter.OutPaths.size); ++i) {
    unsigned n = sorter.OutPaths[i].numVer & 0xfffffff;
    for (unsigned j = 0; j < n;) {
      const StrokeSorter::VertexType &v = sorter.GetVertex(i, j++);
      switch (v.segType) {
      case 1:
        stroker->AddVertex(v.x, v.y);
        break;
      case 2: {
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateQuadCurve(stroker, &param, v.x, v.y, end.x, end.y);
        break;
      }
      case 3: {
        const StrokeSorter::VertexType &control = sorter.GetVertex(i, j++);
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateCubicCurve(stroker, param, v.x, v.y, control.x, control.y,
                             end.x, end.y);
        break;
      }
      }
    }
    stroker->FinalizePath(0, 0, false, false);
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_addStroke_Render_ShapeMeshProvider_2

// @f4 0x1421de410
namespace ns_Scaleform_Render_fillStyleIsComplex {
struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(int flag, void* out);
};

void Scaleform_RefCountImpl_Release(void* ptr);

bool Scaleform_Render_fillStyleIsComplex(Object* object, int flag)
{
    if (flag != 0)
    {
        struct Holder
        {
            void* unk00;
            void* ptr;
        };

        Holder holder;
        holder.ptr = 0;
        object->unk20(flag, &holder);

        void* ptr = holder.ptr;
        bool result = ptr != 0;
        if (ptr != 0)
            Scaleform_RefCountImpl_Release(ptr);
        return result;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_fillStyleIsComplex

// @f4 0x1421deb70
namespace ns_Scaleform_Render_ShapeMeshProvider_perceiveImage9GridLayers {
struct Object {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Object* entries;
    uint64_t count;
};

bool Scaleform_Render_ShapeMeshProvider_checkI9gLayer(Container* container, Object* entry);

void Scaleform_Render_ShapeMeshProvider_perceiveImage9GridLayers(Container* container)
{
    for (uint64_t i = 0; i < container->count; ++i) {
        Object* entry = &container->entries[i];
        if (entry->unk0c == 0) {
            if (Scaleform_Render_ShapeMeshProvider_checkI9gLayer(container, entry))
                entry->unk10 = 1;
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_perceiveImage9GridLayers

// @f4 0x1421debe0
namespace ns_Scaleform_Render_BitSet_resize {
namespace Scaleform
{

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
    virtual void* Realloc(void* oldPtr, size_t newSize);
};

namespace Render
{

class BitSet
{
public:
    void resize(unsigned int newSize);

    unsigned int Size;      // 0x00
    unsigned long Local;    // 0x04
    unsigned long* pData;   // 0x08
    MemoryHeap* pHeap;      // 0x10
};

// src: PC_PDB_2019 0x1421debe0
void BitSet::resize(unsigned int newSize)
{
    unsigned int oldWords = (Size + 31) >> 5;
    unsigned int newWords = (newSize + 31) >> 5;
    if (newWords < oldWords * 2)
        newWords = oldWords * 2;
    if (newWords > oldWords)
    {
        if (pData == &Local)
        {
            pData = (unsigned long*)pHeap->Alloc((size_t)newWords * 4, 0);
            pData[0] = Local;
        }
        else
        {
            pData = (unsigned long*)pHeap->Realloc(pData, (size_t)newWords * 4);
        }
        memset(pData + oldWords, 0, (size_t)(newWords - oldWords) * 4);
        Size = newWords << 5;
    }
}

}
}
}   // namespace ns_Scaleform_Render_BitSet_resize

// @f4 0x142b1ae90
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_ShapeMeshProvider {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_Render_ShapeMeshProvider()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_ShapeMeshProvider
