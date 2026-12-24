// Functions of Scaleform/gfx/GFx_FontResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x142304dd0
namespace ns_Scaleform_Alg_QuickSortSliced_GFx_FontResource {
namespace {
struct Range {
    uint16_t Index;
    uint16_t Length;
};

struct RangeLess {
    bool operator()(const Range& a, const Range& b) const { return a.Index < b.Index; }
};

template <class T>
struct Array {
    T* Data;
    uint64_t Size;
    uint64_t Policy;
    T& operator[](int64_t i) { return Data[i]; }
};

inline void Swap(Range& a, Range& b)
{
    Range tmp = a;
    a = b;
    b = tmp;
}
}

void Scaleform_Alg_QuickSortSliced_GFx_FontResource(Array<Range>& arr, uint64_t start, uint64_t end, RangeLess less)
{
    const int64_t Threshold = 9;
    if (end - start < 2)
        return;

    int64_t stack[80];
    int64_t* top = stack;
    int64_t base = (int64_t)start;
    int64_t limit = (int64_t)end;

    for (;;) {
        int64_t len = limit - base;
        int64_t i, j, pivot;
        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i]))
                Swap(arr[j], arr[i]);
            if (less(arr[base], arr[i]))
                Swap(arr[base], arr[i]);
            if (less(arr[j], arr[base]))
                Swap(arr[j], arr[base]);

            for (;;) {
                do i++; while (less(arr[i], arr[base]));
                do j--; while (less(arr[base], arr[j]));
                if (i > j)
                    break;
                Swap(arr[i], arr[j]);
            }
            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;
            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base)
                        break;
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}
}   // namespace ns_Scaleform_Alg_QuickSortSliced_GFx_FontResource

// @f4 0x14230efa0
namespace ns_Scaleform_GFx_PathDataDecoder_ReadEdge_GFx_FontResource {
extern "C" {
extern const uint8_t Scaleform_GFx_PathDataDecoder_Sizes[16];
}

struct PathData {
    uint64_t pad[4];
    uint8_t** pages;
    const uint8_t& ValueAt(size_t idx) const { return pages[idx >> 12][idx & 0xfff]; }
};

struct PathDataDecoder {
    const PathData* pData;

    uint32_t ReadRawEdge(uint32_t pos, uint8_t* data) const {
        *data++ = pData->ValueAt(pos++);
        uint32_t nb = Scaleform_GFx_PathDataDecoder_Sizes[data[-1] & 0xf];
        for (uint32_t i = 0; i < nb; ++i) {
            *data++ = pData->ValueAt(pos++);
        }
        return nb + 1;
    }

    // Decodes a variable-length encoded GFx path edge into integer coordinates.
    // src: PC_PDB_2019 0x14230efa0
    uint32_t ReadEdge(uint32_t idx, int32_t* edge) const;
};

uint32_t PathDataDecoder::ReadEdge(uint32_t idx, int32_t* edge) const {
    uint8_t buf[16];
    uint32_t nb = ReadRawEdge(idx, buf);
    switch (buf[0] & 0xf) {
    case 0:
        edge[0] = 0;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1]) << 4);
        break;
    case 1:
        edge[0] = 0;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2]) << 12);
        break;
    case 2:
        edge[0] = 1;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1]) << 4);
        break;
    case 3:
        edge[0] = 1;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2]) << 12);
        break;
    case 4:
        edge[0] = 2;
        edge[1] = ((buf[0] >> 2) | (static_cast<int8_t>(buf[1] << 6))) >> 2;
        edge[2] = static_cast<int8_t>(buf[1]) >> 2;
        break;
    case 5:
        edge[0] = 2;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1] << 2) << 2);
        edge[2] = (buf[1] >> 6) | (static_cast<int8_t>(buf[2]) << 2);
        break;
    case 6:
        edge[0] = 2;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 6) << 6);
        edge[2] = (buf[2] >> 2) | (static_cast<int8_t>(buf[3]) << 6);
        break;
    case 7:
        edge[0] = 2;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 2) << 10);
        edge[2] = (buf[2] >> 6) | (buf[3] << 2) | (static_cast<int8_t>(buf[4]) << 10);
        break;
    case 8:
        edge[0] = 3;
        edge[1] = ((buf[0] >> 1) | (static_cast<int8_t>(buf[1] << 7))) >> 3;
        edge[2] = static_cast<int8_t>(buf[1] << 2) >> 3;
        edge[3] = ((buf[1] >> 3) | (static_cast<int8_t>(buf[2] << 5))) >> 3;
        edge[4] = static_cast<int8_t>(buf[2]) >> 3;
        break;
    case 9:
        edge[0] = 3;
        edge[1] = ((buf[0] >> 3) | (static_cast<int8_t>(buf[1] << 5))) >> 1;
        edge[2] = ((buf[1] >> 2) | (static_cast<int8_t>(buf[2] << 6))) >> 1;
        edge[3] = ((buf[2] >> 1) | (static_cast<int8_t>(buf[3] << 7))) >> 1;
        edge[4] = static_cast<int8_t>(buf[3]) >> 1;
        break;
    case 10:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1] << 3) << 1);
        edge[2] = (buf[1] >> 5) | (static_cast<int8_t>(buf[2] << 2) << 1);
        edge[3] = (buf[2] >> 6) | (static_cast<int8_t>(buf[3] << 1) << 1);
        edge[4] = (buf[3] >> 7) | (static_cast<int8_t>(buf[4]) << 1);
        break;
    case 11:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1] << 1) << 3);
        edge[2] = (buf[1] >> 7) | (buf[2] << 1) | (static_cast<int8_t>(buf[3] << 6) << 3);
        edge[3] = (buf[3] >> 2) | (static_cast<int8_t>(buf[4] << 3) << 3);
        edge[4] = (buf[4] >> 5) | (static_cast<int8_t>(buf[5]) << 3);
        break;
    case 12:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 7) << 5);
        edge[2] = (buf[2] >> 1) | (static_cast<int8_t>(buf[3] << 2) << 5);
        edge[3] = (buf[3] >> 6) | (buf[4] << 2) | (static_cast<int8_t>(buf[5] << 5) << 5);
        edge[4] = (buf[5] >> 3) | (static_cast<int8_t>(buf[6]) << 5);
        break;
    case 13:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 5) << 7);
        edge[2] = (buf[2] >> 3) | (buf[3] << 5) | (static_cast<int8_t>(buf[4] << 6) << 7);
        edge[3] = (buf[4] >> 2) | (buf[5] << 6) | (static_cast<int8_t>(buf[6] << 7) << 7);
        edge[4] = (buf[6] >> 1) | (static_cast<int8_t>(buf[7]) << 7);
        break;
    case 14:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 3) << 9);
        edge[2] = (buf[2] >> 5) | (buf[3] << 3) | (static_cast<int8_t>(buf[4] << 2) << 9);
        edge[3] = (buf[4] >> 6) | (buf[5] << 2) | (static_cast<int8_t>(buf[6] << 1) << 9);
        edge[4] = (buf[6] >> 7) | (buf[7] << 1) | (static_cast<int8_t>(buf[8]) << 9);
        break;
    case 15:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 1) << 11);
        edge[2] = (buf[2] >> 7) | (buf[3] << 1) | (buf[4] << 9) | (static_cast<int8_t>(buf[5] << 6) << 11);
        edge[3] = (buf[5] >> 2) | (buf[6] << 6) | (static_cast<int8_t>(buf[7] << 3) << 11);
        edge[4] = (buf[7] >> 5) | (buf[8] << 3) | (static_cast<int8_t>(buf[9]) << 11);
        break;
    }
    return nb;
}
}   // namespace ns_Scaleform_GFx_PathDataDecoder_ReadEdge_GFx_FontResource

// @f4 0x14230f5f0
namespace ns_Scaleform_GFx_PathDataDecoder_ReadEdge_GFx_FontResource_2 {
extern "C" {
extern const uint8_t Scaleform_GFx_PathDataDecoder_Sizes_2[16];
}

struct PathData {
    const uint8_t* data;
    const uint8_t& ValueAt(size_t idx) const { return data[idx]; }
};

struct PathDataDecoder {
    const PathData* pData;

    uint32_t ReadRawEdge(uint32_t pos, uint8_t* data) const {
        *data++ = pData->ValueAt(pos++);
        uint32_t nb = Scaleform_GFx_PathDataDecoder_Sizes_2[data[-1] & 0xf];
        for (uint32_t i = 0; i < nb; ++i) {
            *data++ = pData->ValueAt(pos++);
        }
        return nb + 1;
    }

    // Decodes a variable-length encoded GFx path edge into integer coordinates.
    // src: PC_PDB_2019 0x14230f5f0
    uint32_t ReadEdge(uint32_t idx, int32_t* edge) const;
};

uint32_t PathDataDecoder::ReadEdge(uint32_t idx, int32_t* edge) const {
    uint8_t buf[16];
    uint32_t nb = ReadRawEdge(idx, buf);
    switch (buf[0] & 0xf) {
    case 0:
        edge[0] = 0;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1]) << 4);
        break;
    case 1:
        edge[0] = 0;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2]) << 12);
        break;
    case 2:
        edge[0] = 1;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1]) << 4);
        break;
    case 3:
        edge[0] = 1;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2]) << 12);
        break;
    case 4:
        edge[0] = 2;
        edge[1] = ((buf[0] >> 2) | (static_cast<int8_t>(buf[1] << 6))) >> 2;
        edge[2] = static_cast<int8_t>(buf[1]) >> 2;
        break;
    case 5:
        edge[0] = 2;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1] << 2) << 2);
        edge[2] = (buf[1] >> 6) | (static_cast<int8_t>(buf[2]) << 2);
        break;
    case 6:
        edge[0] = 2;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 6) << 6);
        edge[2] = (buf[2] >> 2) | (static_cast<int8_t>(buf[3]) << 6);
        break;
    case 7:
        edge[0] = 2;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 2) << 10);
        edge[2] = (buf[2] >> 6) | (buf[3] << 2) | (static_cast<int8_t>(buf[4]) << 10);
        break;
    case 8:
        edge[0] = 3;
        edge[1] = ((buf[0] >> 1) | (static_cast<int8_t>(buf[1] << 7))) >> 3;
        edge[2] = static_cast<int8_t>(buf[1] << 2) >> 3;
        edge[3] = ((buf[1] >> 3) | (static_cast<int8_t>(buf[2] << 5))) >> 3;
        edge[4] = static_cast<int8_t>(buf[2]) >> 3;
        break;
    case 9:
        edge[0] = 3;
        edge[1] = ((buf[0] >> 3) | (static_cast<int8_t>(buf[1] << 5))) >> 1;
        edge[2] = ((buf[1] >> 2) | (static_cast<int8_t>(buf[2] << 6))) >> 1;
        edge[3] = ((buf[2] >> 1) | (static_cast<int8_t>(buf[3] << 7))) >> 1;
        edge[4] = static_cast<int8_t>(buf[3]) >> 1;
        break;
    case 10:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1] << 3) << 1);
        edge[2] = (buf[1] >> 5) | (static_cast<int8_t>(buf[2] << 2) << 1);
        edge[3] = (buf[2] >> 6) | (static_cast<int8_t>(buf[3] << 1) << 1);
        edge[4] = (buf[3] >> 7) | (static_cast<int8_t>(buf[4]) << 1);
        break;
    case 11:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1] << 1) << 3);
        edge[2] = (buf[1] >> 7) | (buf[2] << 1) | (static_cast<int8_t>(buf[3] << 6) << 3);
        edge[3] = (buf[3] >> 2) | (static_cast<int8_t>(buf[4] << 3) << 3);
        edge[4] = (buf[4] >> 5) | (static_cast<int8_t>(buf[5]) << 3);
        break;
    case 12:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 7) << 5);
        edge[2] = (buf[2] >> 1) | (static_cast<int8_t>(buf[3] << 2) << 5);
        edge[3] = (buf[3] >> 6) | (buf[4] << 2) | (static_cast<int8_t>(buf[5] << 5) << 5);
        edge[4] = (buf[5] >> 3) | (static_cast<int8_t>(buf[6]) << 5);
        break;
    case 13:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 5) << 7);
        edge[2] = (buf[2] >> 3) | (buf[3] << 5) | (static_cast<int8_t>(buf[4] << 6) << 7);
        edge[3] = (buf[4] >> 2) | (buf[5] << 6) | (static_cast<int8_t>(buf[6] << 7) << 7);
        edge[4] = (buf[6] >> 1) | (static_cast<int8_t>(buf[7]) << 7);
        break;
    case 14:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 3) << 9);
        edge[2] = (buf[2] >> 5) | (buf[3] << 3) | (static_cast<int8_t>(buf[4] << 2) << 9);
        edge[3] = (buf[4] >> 6) | (buf[5] << 2) | (static_cast<int8_t>(buf[6] << 1) << 9);
        edge[4] = (buf[6] >> 7) | (buf[7] << 1) | (static_cast<int8_t>(buf[8]) << 9);
        break;
    case 15:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 1) << 11);
        edge[2] = (buf[2] >> 7) | (buf[3] << 1) | (buf[4] << 9) | (static_cast<int8_t>(buf[5] << 6) << 11);
        edge[3] = (buf[5] >> 2) | (buf[6] << 6) | (static_cast<int8_t>(buf[7] << 3) << 11);
        edge[4] = (buf[7] >> 5) | (buf[8] << 3) | (static_cast<int8_t>(buf[9]) << 11);
        break;
    }
    return nb;
}
}   // namespace ns_Scaleform_GFx_PathDataDecoder_ReadEdge_GFx_FontResource_2

// @f4 0x142313670
namespace ns_Scaleform_GFx_FontResource_calcLowerUpperTop {
extern const char string_2565[];

namespace Scaleform {

class Log {
public:
    void LogWarning(const char* pfmt, ...);
};

namespace Render {

template <class T>
struct __declspec(align(16)) Rect {
    T x1;
    T y1;
    T x2;
    T y2;
};

typedef Rect<float> RectF;

class Font {
public:
    virtual ~Font();
    virtual const char* GetName() const;
    virtual int GetGlyphIndex(uint16_t code) const;
    virtual bool IsHintedVectorGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
    virtual bool IsHintedRasterGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
    virtual const void* GetPermanentFontData() const;
    virtual void GetGlyphShape(unsigned int glyphIndex, unsigned int glyphSize);
    virtual RectF& GetGlyphBounds(unsigned int glyphIndex, RectF* prect) const;

    uint64_t m_refCountAndPad08;
    uint64_t m_unk10;
    uint32_t m_unk18;
    uint32_t Flags;

    bool IsItalic() const { return (Flags & 1) != 0; }
    bool IsBold() const { return (Flags & 2) != 0; }
};

} // namespace Render

namespace GFx {

class FontResource {
private:
    void calcLowerUpperTop(Log* log);
    uint16_t calcTopBound(uint16_t code);

    uint64_t m_vtable;
    uint64_t m_refCountAndLib;
    uint64_t m_unk10;
    Render::Font* pFont;
    void* pBinding;
    uint64_t m_fontKey0;
    uint64_t m_fontKey1;
    int16_t LowerCaseTop;
    int16_t UpperCaseTop;
};

// src: PC_PDB_2019 0x142313670
void FontResource::calcLowerUpperTop(Log* log)
{
    if (pFont && LowerCaseTop == 0 && UpperCaseTop == 0) {
        char upperCaseCandidates[] = "HEFTUVWXZ";
        char lowerCaseCandidates[] = "zxvwy";

        for (char* p = upperCaseCandidates; *p; ++p) {
            uint16_t upperTop = calcTopBound(static_cast<unsigned char>(*p));
            if (upperTop != 0) {
                for (char* q = lowerCaseCandidates; *q; ++q) {
                    Render::RectF bounds = { 0.0f, 0.0f, 0.0f, 0.0f };
                    int glyphIndex = pFont->GetGlyphIndex(static_cast<unsigned char>(*q));
                    if (glyphIndex != -1) {
                        pFont->GetGlyphBounds(static_cast<unsigned int>(glyphIndex), &bounds);
                        uint16_t lowerTop = static_cast<uint16_t>(static_cast<uint32_t>(-bounds.y1));
                        if (lowerTop != 0) {
                            UpperCaseTop = static_cast<int16_t>(upperTop);
                            LowerCaseTop = static_cast<int16_t>(lowerTop);
                            return;
                        }
                    }
                }
                break;
            }
        }
    }

    if (log) {
        log->LogWarning(
            string_2565,
            pFont->GetName(),
            pFont->IsBold() ? " Bold" : "",
            pFont->IsItalic() ? " Italic" : "");
    }
    UpperCaseTop = -1;
    LowerCaseTop = -1;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_FontResource_calcLowerUpperTop

// @f4 0x142313810
namespace ns_Scaleform_GFx_FontResource_calcTopBound {
namespace Scaleform {
template <class T> struct __declspec(align(16)) Rect {
    T Coords[4];
    Rect() { Coords[0] = 0; Coords[1] = 0; Coords[2] = 0; Coords[3] = 0; }

};
namespace Render {
struct Font {
    virtual void slot0();
    virtual void slot1();
    virtual int GetGlyphIndex(unsigned short code);
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void GetGlyphBounds(unsigned int glyphIndex, Rect<float>* prect);
};
}
namespace GFx {
struct FontResource {
    char base[24];
    Render::Font* pFont;
    unsigned short calcTopBound(unsigned short code);
};

// src: PC_PDB_2019 0x142313810
unsigned short FontResource::calcTopBound(unsigned short code)
{
    Rect<float> bounds;
    int glyphIndex = pFont->GetGlyphIndex(code);
    if (glyphIndex != -1) {
        pFont->GetGlyphBounds(glyphIndex, &bounds);
        return (unsigned short)-bounds.Coords[1];
    }
    return 0;
}
}
}
}   // namespace ns_Scaleform_GFx_FontResource_calcTopBound
