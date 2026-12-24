// Functions of Scaleform/render/Render_Scale9Grid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <immintrin.h>
#include <stdint.h>

// @f4 0x14236d0a0
namespace ns_Scaleform_Render_Scale9GridTess_cmpCodes {
bool Scaleform_Render_Scale9GridTess_cmpCodes(const unsigned* left, const unsigned* right)
{
    return *left < *right;
}
}   // namespace ns_Scaleform_Render_Scale9GridTess_cmpCodes

// @f4 0x14236d0b0
namespace ns_Scaleform_Render_Scale9GridTess_cmpSlopes {
// Same code as 0x142377440 (matched). Original name unknown.

struct FloatKey
{
	void* unk00;
	float m_key;

	bool Scaleform_Render_Scale9GridTess_cmpSlopes(const FloatKey& a_other) const;
};

bool FloatKey::Scaleform_Render_Scale9GridTess_cmpSlopes(const FloatKey& a_other) const
{
	return a_other.m_key > m_key;
}
}   // namespace ns_Scaleform_Render_Scale9GridTess_cmpSlopes

// @f4 0x14236d110
namespace ns_Scaleform_Render_Scale9GridTess_tessellateArea {
extern "C" {
void Scaleform_Alg_QuickSortSliced_Render_Scale9Grid(void* vertices, unsigned __int64 first, unsigned __int64 last, void (*compare)());
void Scaleform_Render_Scale9GridTess_cmpSlopes();
}

namespace Scaleform {

template<class T, int StaticSize, int SID>
struct ArrayStaticBuffPOD
{
    void* pHeap;
    unsigned __int64 Size;
    unsigned __int64 Reserved;
    T Static[StaticSize];
    T* Data;

    const T& operator[](unsigned __int64 i) const { return Data[i]; }
    T& operator[](unsigned __int64 i) { return Data[i]; }
    const T& At(unsigned __int64 i) const { return Data[i]; }
    T& At(unsigned __int64 i) { return Data[i]; }
    T ValueAt(unsigned __int64 i) const { return Data[i]; }
    unsigned __int64 GetSize() const { return Size; }
    void CutAt(unsigned __int64 size) { if (size < Size) Size = size; }
    void PushBack(const T& val);
private:
    ArrayStaticBuffPOD(const ArrayStaticBuffPOD<T, StaticSize, SID>&);
    const ArrayStaticBuffPOD<T, StaticSize, SID>& operator=(const ArrayStaticBuffPOD<T, StaticSize, SID>&);
};

namespace Render {

struct Image9GridVertex
{
    float x;
    float y;
    float u;
    float v;
};

namespace Math2D {

inline float SlopeRatio(float x1, float y1, float x2, float y2)
{
    float bx = x2 - x1;
    float by = y2 - y1;
    float den = ((float)(bx*bx + by*by) * 2);
    if (den == 0)
    {
        return 0;
    }
    float a = (bx*bx) / den;
    if (bx < 0) a = -a;
    if (by > 0) a = 1-a;
    return a - 0.5f;
}

}

struct Scale9GridTess
{
    struct TmpVertexType
    {
        unsigned AreaCode;
        unsigned VerIdx;
        float Slope;
    };

    typedef ArrayStaticBuffPOD<TmpVertexType, 72, 2> TmpVertices;

    Image9GridVertex Vertices[24];
    unsigned VerCount;
    ArrayStaticBuffPOD<unsigned short, 72, 2> Indices;
};

// Scale9GridTess::tessellateArea  // src: PC_PDB_2019 0x14236d110
void Scaleform_Render_Scale9GridTess_tessellateArea(Scale9GridTess *self, Scale9GridTess::TmpVertices& ver, unsigned i1, unsigned i2)
{
    if (i1+3 <= i2)
    {
        unsigned i;
        float cx = 0;
        float cy = 0;

        // Compute the center.
        for (i = i1; i < i2; ++i)
        {
            Scale9GridTess::TmpVertexType& v = ver[i];
            cx += self->Vertices[v.VerIdx].x;
            cy += self->Vertices[v.VerIdx].y;
        }
        cx /= (i2-i1);
        cy /= (i2-i1);

        // Compute the slope ratios.
        for (i = i1; i < i2; ++i)
        {
            Scale9GridTess::TmpVertexType& v = ver[i];
            v.Slope = Math2D::SlopeRatio(cx, cy, self->Vertices[v.VerIdx].x, self->Vertices[v.VerIdx].y);
        }

        // Sort the vertices in the counter-clockwise direction.
        Scaleform_Alg_QuickSortSliced_Render_Scale9Grid(&ver, i1, i2, &Scaleform_Render_Scale9GridTess_cmpSlopes);

        // Add indices so they form a triangle fan.
        for(i = i1+2; i < i2; ++i)
        {
            unsigned short index = (unsigned short)ver[i1].VerIdx;
            self->Indices.PushBack(index);
            index = (unsigned short)ver[i-1].VerIdx;
            self->Indices.PushBack(index);
            index = (unsigned short)ver[i].VerIdx;
            self->Indices.PushBack(index);
        }
    }
}

}}
}   // namespace ns_Scaleform_Render_Scale9GridTess_tessellateArea

// @f4 0x14236d610
namespace ns_Scaleform_Render_Scale9GridTess_transformVertex {
// Which of the nine resizing matrices belongs to each clip code.
extern const unsigned char codeToMtx_Render_Scale9Grid_2[16];

namespace Scaleform {
namespace Render {

template <typename T>
class Matrix2x4 {
public:
    void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }

    T M[2][4];
};

typedef Matrix2x4<float> Matrix2F;

template <typename T>
struct Rect {
    T x1;
    T y1;
    T x2;
    T y2;
};

// The data of a nine-slice scaled shape.
struct Scale9GridInfo {
    char unk00[0x70];
    Rect<float> ResizingRect;
    Matrix2F ShapeMatrix;
    Matrix2F ResizingMatrices[9];
};

struct Image9GridVertex {
    float x;
    float y;
};

class Scale9GridTess {
private:
    void transformVertex(const Scale9GridInfo& s9g, Image9GridVertex& v) const;
};

// src: PC_PDB_2019 0x14236d610
void Scale9GridTess::transformVertex(const Scale9GridInfo& s9g, Image9GridVertex& v) const
{
    unsigned code = ((v.y < s9g.ResizingRect.y1) << 3) | ((v.x < s9g.ResizingRect.x1) << 2) | ((v.y > s9g.ResizingRect.y2) << 1) |
                    (v.x > s9g.ResizingRect.x2);
    s9g.ResizingMatrices[codeToMtx_Render_Scale9Grid_2[code]].Transform(&v.x, &v.y);
    s9g.ShapeMatrix.Transform(&v.x, &v.y);
}

}
}
}   // namespace ns_Scaleform_Render_Scale9GridTess_transformVertex
