// Functions of Scaleform/render/Render_GlyphCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142433730
namespace ns_Scaleform_Render_Matrix2x4_float_AppendShearing {
extern "C" float tanf_2(float);

void* Scaleform_Render_Matrix2x4_float_Append(void* obj, const void* matrix);

namespace Scaleform
{
namespace Render
{

class Matrix2x4Float
{
public:
    Matrix2x4Float& AppendShearing(float sh, float sv);
};

}
}

// src: PC_PDB_2019 0x142433730
Scaleform::Render::Matrix2x4Float& Scaleform::Render::Matrix2x4Float::AppendShearing(float sh, float sv)
{
    float shear[8];
    shear[0] = 1.0f;
    shear[1] = tanf_2(sv);
    shear[2] = 0.0f;
    shear[3] = 0.0f;
    shear[4] = tanf_2(sh);
    shear[5] = 1.0f;
    shear[6] = 0.0f;
    shear[7] = 0.0f;
    return *(Scaleform::Render::Matrix2x4Float*)Scaleform_Render_Matrix2x4_float_Append(this, shear);
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_AppendShearing

// @f4 0x142436040
namespace ns_Scaleform_Render_PathDataDecoder_ReadEdge_Render_GlyphCache {
namespace Scaleform
{

struct ArrayDefaultPolicy;

// The array's storage, flattened from its data base class.
// src: PC_PDB_2019 Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy>
// src: PC_PDB_2019 Scaleform::ArrayDataBase<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,2>,Scaleform::ArrayDefaultPolicy>
template <class T, int SID = 2, class Allocator = ArrayDefaultPolicy>
class ArrayLH_POD
{
public:
    const T& operator[](unsigned __int64 index) const { return Data[index]; }

    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
};

namespace Render
{

class PathDataPackerTypes
{
};

// src: PC_PDB_2019 Scaleform::Render::PathDataDecoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >
template <class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    unsigned ReadRawEdge_142436040(unsigned pos, unsigned char* raw) const;

    const ContainerType* Data;
};

} // namespace Render
} // namespace Scaleform

using namespace Scaleform;
using namespace Scaleform::Render;

// Extra byte count for each of the sixteen edge encodings.
extern const unsigned char Scaleform_Render_PathDataDecoder_Sizes_2[16];

// Copies one packed edge (a header byte plus its extra bytes) into raw
// and returns the number of bytes it occupies. Its real name is ReadRawEdge.
// src: PC_PDB_2019 0x142436a90
template <class ContainerType>
inline unsigned PathDataDecoder<ContainerType>::ReadRawEdge_142436040(unsigned pos, unsigned char* raw) const
{
    *raw++ = (*Data)[pos++];
    unsigned nb = Scaleform_Render_PathDataDecoder_Sizes_2[raw[-1] & 0xF];
    for (unsigned i = 0; i < nb; ++i)
    {
        *raw++ = (*Data)[pos++];
    }
    return nb + 1;
}

// PathDataDecoder<ArrayLH_POD<unsigned char, 2> >::ReadEdge: unpacks the edge at pos
// into data (edge kind, then its coordinates) and returns its packed size.
// src: PC_PDB_2019 0x142436040
unsigned Scaleform_Render_PathDataDecoder_ReadEdge(const PathDataDecoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >* decoder, unsigned pos,
                       int* data)
{
    unsigned char buff[16];
    unsigned nb = decoder->ReadRawEdge_142436040(pos, buff);

    switch (buff[0] & 0xF)
    {
    case 0:
        data[0] = 0;
        data[1] = (buff[0] >> 4) | ((signed char)buff[1] << 4);
        break;

    case 1:
        data[0] = 0;
        data[1] = (((((signed char)buff[3] << 8) | (signed char)buff[2]) << 8 | buff[1]) << 4) | (buff[0] >> 4);
        break;

    case 2:
        data[0] = 1;
        data[1] = (buff[0] >> 4) | ((signed char)buff[1] << 4);
        break;

    case 3:
        data[0] = 1;
        data[1] = (((((signed char)buff[3] << 8) | (signed char)buff[2]) << 8 | buff[1]) << 4) | (buff[0] >> 4);
        break;

    case 4:
        data[0] = 2;
        data[1] = ((buff[0] >> 2) | (signed char)(buff[1] << 6)) >> 2;
        data[2] = (signed char)buff[1] >> 2;
        break;

    case 5:
        data[0] = 2;
        data[1] = ((signed char)(buff[1] << 2) << 2) | (buff[0] >> 4);
        data[2] = (buff[1] >> 6) | ((signed char)buff[2] << 2);
        break;

    case 6:
        data[0] = 2;
        data[1] = ((((signed char)(buff[2] << 6) << 2) | buff[1]) << 4) | (buff[0] >> 4);
        data[2] = (buff[2] >> 2) | ((signed char)buff[3] << 6);
        break;

    case 7:
        data[0] = 2;
        data[1] = (((((((signed char)(buff[4] << 6) << 2) | buff[3]) << 8) | buff[2]) << 8 | buff[1]) << 4) |
                  (buff[0] >> 4);
        data[2] = (((((signed char)buff[7] << 8) | buff[6]) << 8 | buff[5]) << 6) | (buff[4] >> 2);
        break;

    case 8:
        data[0] = 3;
        data[1] = ((buff[0] >> 1) | (signed char)(buff[1] << 7)) >> 3;
        data[2] = (signed char)(buff[1] << 2) >> 3;
        data[3] = ((buff[1] >> 3) | (signed char)(buff[2] << 5)) >> 3;
        data[4] = (signed char)buff[2] >> 3;
        break;

    case 9:
        data[0] = 3;
        data[1] = ((buff[0] >> 3) | (signed char)(buff[1] << 5)) >> 1;
        data[2] = ((buff[1] >> 2) | (signed char)(buff[2] << 6)) >> 1;
        data[3] = ((buff[2] >> 1) | (signed char)(buff[3] << 7)) >> 1;
        data[4] = (signed char)buff[3] >> 1;
        break;

    case 10:
        data[0] = 3;
        data[1] = ((signed char)(buff[1] << 3) << 1) | (buff[0] >> 4);
        data[2] = ((signed char)(buff[2] << 2) << 1) | (buff[1] >> 5);
        data[3] = ((signed char)(buff[3] << 1) << 1) | (buff[2] >> 6);
        data[4] = (buff[3] >> 7) | ((signed char)buff[4] << 1);
        break;

    case 11:
        data[0] = 3;
        data[1] = ((signed char)(buff[1] << 1) << 3) | (buff[0] >> 4);
        data[2] = ((((signed char)(buff[3] << 6) << 2) | buff[2]) << 1) | (buff[1] >> 7);
        data[3] = ((signed char)(buff[4] << 3) << 3) | (buff[3] >> 2);
        data[4] = (buff[4] >> 5) | ((signed char)buff[5] << 3);
        break;

    case 12:
        data[0] = 3;
        data[1] = ((((signed char)(buff[2] << 7) << 1) | buff[1]) << 4) | (buff[0] >> 4);
        data[2] = ((signed char)(buff[3] << 2) << 5) | (buff[2] >> 1);
        data[3] = ((((signed char)(buff[5] << 5) << 3) | buff[4]) << 2) | (buff[3] >> 6);
        data[4] = (buff[5] >> 3) | ((signed char)buff[6] << 5);
        break;

    case 13:
        data[0] = 3;
        data[1] = ((((signed char)(buff[2] << 5) << 3) | buff[1]) << 4) | (buff[0] >> 4);
        data[2] = ((((signed char)(buff[4] << 6) << 2) | buff[3]) << 5) | (buff[2] >> 3);
        data[3] = ((((signed char)(buff[6] << 7) << 1) | buff[5]) << 6) | (buff[4] >> 2);
        data[4] = (buff[6] >> 1) | ((signed char)buff[7] << 7);
        break;

    case 14:
        data[0] = 3;
        data[1] = (((((((signed char)(buff[4] << 5) << 3) | buff[3]) << 8) | buff[2]) << 8 | buff[1]) << 4) |
                  (buff[0] >> 4);
        data[2] = (((((((signed char)(buff[8] << 6) << 2) | buff[7]) << 8) | buff[6]) << 8 | buff[5]) << 5) |
                  (buff[4] >> 3);
        data[3] = (((((((signed char)(buff[12] << 7) << 1) | buff[11]) << 8) | buff[10]) << 8 | buff[9]) << 6) |
                  (buff[8] >> 2);
        data[4] = (((((signed char)buff[15] << 8) | buff[14]) << 8 | buff[13]) << 7) | (buff[12] >> 1);
        break;

    case 15:
        data[0] = 4;
        break;
    }
    return nb;
}
}   // namespace ns_Scaleform_Render_PathDataDecoder_ReadEdge_Render_GlyphCache

// @f4 0x1424376b0
namespace ns_Scaleform_Render_GlyphCache_addShapeAutoFit {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::addShapeAutoFit
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphFitter.h, Render_ToleranceParams.h, Render_ShapeDataDefs.h
// src: PC_PDB_2019 0x1424376b0

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef short SInt16;
typedef unsigned char UByte;
typedef float CoordType;

class LinearHeapStub { public: char pad[40]; };

template<class T> class ArrayUnsafe
{
public:
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Array[i]; }
          T& operator [] (UPInt i)       { return Array[i]; }
    void* pHeap;
    UPInt Size;
    T*    Array;
};

template<class T, int PageShift, int PtrPoolInc> class ArrayPaged
{
public:
    enum { PageSize = 1 << PageShift, PageMask = PageSize - 1 };
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
    void* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

struct ToleranceParams
{
    float      Epsilon;
    float      CurveTolerance;
    float      CollinearityTolerance;
    float      IntersectionEpsilon;
    float      FillLowerScale;
    float      FillUpperScale;
    float      FillAliasedLowerScale;
    float      FillAliasedUpperScale;
    float      StrokeLowerScale;
    float      StrokeUpperScale;
    float      HintedStrokeLowerScale;
    float      HintedStrokeUpperScale;
    float      Scale9LowerScale;
    float      Scale9UpperScale;
    float      EdgeAAScale;
    float      MorphTolerance;
    float      MinDet3D;
    float      MinScale3D;

    ToleranceParams() :
        Epsilon(1e-5f),
        CurveTolerance(1.0f),
        CollinearityTolerance(1.0f),
        IntersectionEpsilon(1e-3f),
        FillLowerScale(0.7071f),
        FillUpperScale(1.4142f),
        FillAliasedLowerScale(0.5f),
        FillAliasedUpperScale(2.0f),
        StrokeLowerScale(0.99f),
        StrokeUpperScale(1.01f),
        HintedStrokeLowerScale(0.999f),
        HintedStrokeUpperScale(1.001f),
        Scale9LowerScale(0.995f),
        Scale9UpperScale(1.005f),
        EdgeAAScale(0.95f),
        MorphTolerance(0.0001f),
        MinDet3D(0.001f),
        MinScale3D(0.05f)
    {}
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

    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};

enum ShapePathType { Shape_EndShape = 0, Shape_NewPath = 1, Shape_NewLayer = 2 };
enum PathEdgeType { Edge_EndPath = 0, Edge_LineTo = 1, Edge_QuadTo = 2, Edge_CubicTo = 3, Edge_MaxCoord = 6 };

class ShapeDataInterface
{
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned GetStartingPos() const;
    virtual void v7();
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};

class TessBase
{
public:
    virtual ~TessBase();
    virtual void Clear();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void ClosePath();
};

void TessellateQuadCurve(TessBase* con, const ToleranceParams* param,
                         float x1, float y1, float x2, float y2);

class GlyphFitter : public TessBase
{
public:
    struct VertexType { SInt16 x, y; };
    struct ContourType { unsigned StartVertex; unsigned NumVertices; };

    void SetNominalFontHeight(int height) { NominalFontHeight = height; }
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
    void FitGlyph(int heightInPixels, int widthInPixels, int lowerCaseTop, int upperCaseTop);
    int  GetUnitsPerPixelY() const { return UnitsPerPixelY; }
    UPInt GetNumContours() const { return Contours.GetSize(); }
    const ContourType& GetContour(unsigned i) const { return Contours[i]; }
    const VertexType& GetVertex(const ContourType& c, unsigned i) const
    {
        return Vertices[c.StartVertex + i];
    }
    void SnapVertex(VertexType& v)
    {
        int i;
        i = v.y - MinY;
        if(i >= 0 && i < (int)LerpRampY.GetSize())
        {
            v.y = LerpRampY[i] + MinY;
        }
        i = v.x - MinX;
        if(i >= 0 && i < (int)LerpRampX.GetSize())
        {
            v.x = LerpRampX[i] + MinX;
        }
    }

    int                             NominalFontHeight;
    LinearHeapStub                  LHeap;
    ArrayPaged<ContourType, 2, 4>   Contours;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayUnsafe<UByte>              Events;
    ArrayPaged<VertexType, 4, 16>   LerpPairs;
    ArrayUnsafe<SInt16>             LerpRampX;
    ArrayUnsafe<SInt16>             LerpRampY;
    SInt16                          MinX;
    SInt16                          MinY;
    SInt16                          MaxX;
    SInt16                          MaxY;
    int                             Direction;
    int                             UnitsPerPixelX;
    int                             UnitsPerPixelY;
    int                             SnappedHeight;
    float                           StartX;
    float                           StartY;
    float                           LastXf;
    float                           LastYf;
};

class Rasterizer
{
public:
    virtual ~Rasterizer();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void ClosePath();
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
    char pad[712];
};

class GlyphCache
{
public:
    void addShapeAutoFit(const ShapeDataInterface* shape, unsigned nomHeight,
                         int lowerCaseTop, int upperCaseTop,
                         float screenSize, float stretch);

    char        pad0[5048];
    GlyphFitter Fitter;
    Rasterizer  Ras;
};

// src: PC_PDB_2019 0x1424376b0
void GlyphCache::addShapeAutoFit(const ShapeDataInterface* shape, unsigned nomHeight,
                                 int lowerCaseTop, int upperCaseTop,
                                 float screenSize, float stretch)
{
    Fitter.Clear();

    if (shape->IsEmpty())
        return;

    int nominalSize = int(screenSize * 64);
    if (nominalSize > 2048)
        nominalSize = 2048;

    Fitter.SetNominalFontHeight(nominalSize);
    float scale = float(nominalSize) / float(nomHeight);

    float tolerance = 0.5f * float(nominalSize) / screenSize;

    ToleranceParams param;
    param.CurveTolerance *= tolerance;
    param.CollinearityTolerance *= tolerance;

    ShapePosInfo pos(shape->GetStartingPos());
    ShapePathType pathType;
    PathEdgeType pathEdge;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    while((pathType = shape->ReadPathInfo(&pos, coord, styles)) != Shape_EndShape)
    {
        if (!first && pathType == Shape_NewLayer)
            break;
        first = false;

        if (styles[0] != styles[1])
        {
            coord[0] *=  scale;
            coord[1] *= -scale;
            Fitter.MoveTo(coord[0], coord[1]);
            while((pathEdge = shape->ReadEdge(&pos, coord)) != Edge_EndPath)
            {
                if (pathEdge == Edge_LineTo)
                {
                    coord[0] *=  scale;
                    coord[1] *= -scale;
                    Fitter.LineTo(coord[0], coord[1]);
                }
                else
                {
                    coord[0] *=  scale;
                    coord[1] *= -scale;
                    coord[2] *=  scale;
                    coord[3] *= -scale;
                    TessellateQuadCurve(&Fitter, &param, coord[0], coord[1], coord[2], coord[3]);
                }
            }
            Fitter.ClosePath();
        }
        else
        {
            shape->SkipPathData(&pos);
        }
    }

    Fitter.FitGlyph(int(screenSize), 0, int(lowerCaseTop * scale), int(upperCaseTop * scale));

    scale = 1.0f / Fitter.GetUnitsPerPixelY();

    unsigned i, j;
    for(i = 0; i < Fitter.GetNumContours(); ++i)
    {
        const GlyphFitter::ContourType& c = Fitter.GetContour(i);
        if(c.NumVertices > 2)
        {
            GlyphFitter::VertexType v = Fitter.GetVertex(c, 0);
            Fitter.SnapVertex(v);

            Ras.MoveTo(v.x * scale * stretch, -v.y * scale);
            for(j = 1; j < c.NumVertices; ++j)
            {
                v = Fitter.GetVertex(c, j);
                Fitter.SnapVertex(v);
                Ras.LineTo(v.x * scale * stretch, -v.y * scale);
            }
            Ras.ClosePath();
        }
    }
    Fitter.Clear();
}

}}
}   // namespace ns_Scaleform_Render_GlyphCache_addShapeAutoFit

// @f4 0x142437c00
namespace ns_Scaleform_Render_GlyphCache_addShapeToRasterizer {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::addShapeToRasterizer
// src: PC_PDB_2019 0x142437c00

namespace Scaleform { namespace Render {

struct ToleranceParams
{
    float Epsilon;
    float CurveTolerance;
    float CollinearityTolerance;
    float IntersectionEpsilon;
    float FillLowerScale;
    float FillUpperScale;
    float FillAliasedLowerScale;
    float FillAliasedUpperScale;
    float StrokeLowerScale;
    float StrokeUpperScale;
    float HintedStrokeLowerScale;
    float HintedStrokeUpperScale;
    float Scale9LowerScale;
    float Scale9UpperScale;
    float EdgeAAScale;
    float MorphTolerance;
    float MinDet3D;
    float MinScale3D;

    ToleranceParams() :
        Epsilon(1e-5f),
        CurveTolerance(1.0f),
        CollinearityTolerance(1.0f),
        IntersectionEpsilon(1e-3f),
        FillLowerScale(0.7071f),
        FillUpperScale(1.4142f),
        FillAliasedLowerScale(0.5f),
        FillAliasedUpperScale(2.0f),
        StrokeLowerScale(0.99f),
        StrokeUpperScale(1.01f),
        HintedStrokeLowerScale(0.999f),
        HintedStrokeUpperScale(1.001f),
        Scale9LowerScale(0.995f),
        Scale9UpperScale(1.005f),
        EdgeAAScale(0.95f),
        MorphTolerance(0.0001f),
        MinDet3D(0.001f),
        MinScale3D(0.05f)
    {}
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

    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};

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
    Edge_EndPath = 0,

    Edge_MaxCoord = 6
};

class ShapeDataInterface
{
public:
    virtual ~ShapeDataInterface();
    virtual bool     IsEmpty() const;
    virtual unsigned GetFillStyleCount() const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void     GetFillStyle(unsigned idx, void* p) const = 0;
    virtual void     GetStrokeStyle(unsigned idx, void* p) const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void     Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
    virtual PathEdgeType  ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
    virtual void     SkipPathData(ShapePosInfo* pos) const;
};

class TessBase
{
public:
    virtual ~TessBase();
};

void TessellateQuadCurve(TessBase* tess, const ToleranceParams* param,
                         float x2, float y2, float x3, float y3);

class Rasterizer : public TessBase
{
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void ClosePath();
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
};

class GlyphCache
{
public:
    void addShapeToRasterizer(const ShapeDataInterface* shape, float scaleX, float scaleY);

private:
    char       pad[0x14d8];
    Rasterizer Ras;
};

void GlyphCache::addShapeToRasterizer(const ShapeDataInterface* shape, float scaleX, float scaleY)
{
    if (shape->IsEmpty())
        return;

    ToleranceParams param;

    ShapePosInfo pos(shape->GetStartingPos());
    ShapePathType pathType;
    PathEdgeType pathEdge;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    while((pathType = shape->ReadPathInfo(&pos, coord, styles)) != Shape_EndShape)
    {
        if (!first && pathType == Shape_NewLayer)
            break;
        first = false;

        if (styles[0] != styles[1])
        {
            coord[0] *= scaleX;
            coord[1] *= scaleY;
            Ras.MoveTo(coord[0], coord[1]);
            while((pathEdge = shape->ReadEdge(&pos, coord)) != Edge_EndPath)
            {
                if (pathEdge == Edge_LineTo)
                {
                    coord[0] *= scaleX;
                    coord[1] *= scaleY;
                    Ras.LineTo(coord[0], coord[1]);
                }
                else
                {
                    coord[0] *= scaleX;
                    coord[1] *= scaleY;
                    coord[2] *= scaleX;
                    coord[3] *= scaleY;
                    TessellateQuadCurve(&Ras, &param, coord[0], coord[1], coord[2], coord[3]);
                }
            }
            Ras.ClosePath();
        }
        else
        {
            shape->SkipPathData(&pos);
        }
    }
}

}}
}   // namespace ns_Scaleform_Render_GlyphCache_addShapeToRasterizer
