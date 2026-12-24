// Functions of Scaleform/render/Render_Gradients in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <string.h>

// @f4 0x142366790
namespace ns_Scaleform_Ptr_Scaleform_Render_GradientData_ctor_Scaleform_Render_GradientData {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_GradientData_ctor_Scaleform_Render_GradientData(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_GradientData_ctor_Scaleform_Render_GradientData(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_GradientData_ctor_Scaleform_Render_GradientData

// @f4 0x142366830
namespace ns_Scaleform_Render_GradientData_ctor {
extern "C" char Scaleform_RefCountImplCore_vftable;
extern "C" char Scaleform_Render_GradientData_vftable;

namespace Scaleform {
namespace Render {

struct GradientRecord;

enum GradientType {
    GRADIENT_Linear,
    GRADIENT_Radial
};

struct RefCountImplCore {
    void* volatile vtable;
    unsigned int refCount;
};

class GradientData : public RefCountImplCore {
public:
    GradientData(GradientType type, unsigned short recordCount, bool linearRgb);
    bool SetRecordCount(unsigned short recordCount, bool);

    bool LinearRGB;
    unsigned char Type;
    unsigned short RecordCount;
    GradientRecord* pRecords;
    float FocalRatio;
    const GradientData* pMorphTo;
};

// src: PC_PDB_2019 0x142366830
GradientData::GradientData(GradientType type, unsigned short recordCount, bool linearRgb)
{
    this->vtable = &Scaleform_RefCountImplCore_vftable;
    this->vtable = &Scaleform_Render_GradientData_vftable;
    this->Type = static_cast<unsigned char>(type);
    this->RecordCount = 0;
    this->pRecords = nullptr;
    this->FocalRatio = 0.0f;
    this->pMorphTo = nullptr;
    this->refCount = 1;
    this->LinearRGB = linearRgb;
    this->SetRecordCount(recordCount, false);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_GradientData_ctor

// @f4 0x142366960
namespace ns_Scaleform_Render_GradientRamp_ctor {
namespace Scaleform {
namespace Render {

union Color {
  unsigned Raw;
  struct {
    unsigned char Blue, Green, Red, Alpha;
  } Channels;
};

class GradientRecord {
public:
  unsigned char Ratio;
  Color ColorV;
};

class GradientRamp {
  unsigned char Ramp[1024];

public:
  GradientRamp(const GradientRecord *records, unsigned recordCount,
               float gamma);
};

struct RampColor {
  unsigned char red, green, blue, alpha;
};

struct LinearColor {
  unsigned short red, green, blue, alpha;

  static inline unsigned short linear(unsigned char channel, float gamma) {
    return (unsigned short)floorf(powf(channel / 255.0f, gamma) * 65535.0f +
                                  0.5f);
  }
  inline void set(const Color &color, float gamma) {
    unsigned short a = color.Channels.Alpha;
    red = linear(color.Channels.Red, gamma);
    green = linear(color.Channels.Green, gamma);
    blue = linear(color.Channels.Blue, gamma);
    alpha = (a << 8) | a;
  }
  static __forceinline int interpolate(unsigned short low, unsigned short high,
                                       int step, unsigned range,
                                       bool eightBit) {
    const int divisor = int(eightBit ? (range << 8) | range : range);
    return low + (high - low) * step / divisor;
  }
  static inline unsigned char encode(unsigned short channel,
                                     float inverseGamma) {
    return (unsigned char)floorf(
        powf(channel / 65535.0f, inverseGamma) * 255.0f + 0.5f);
  }
};

// src: PC_PDB_2019 0x142366960
GradientRamp::GradientRamp(const GradientRecord *records, unsigned recordCount,
                           float gamma) {
  GradientRecord fakeColor;
  if (!recordCount || !records) {
    fakeColor.Ratio = 0;
    fakeColor.ColorV.Raw = 0xff000000;
    recordCount = 1;
    records = &fakeColor;
  }
  RampColor c;
  c.red = records->ColorV.Channels.Red;
  c.green = records->ColorV.Channels.Green;
  c.blue = records->ColorV.Channels.Blue;
  c.alpha = records->ColorV.Channels.Alpha;
  if (recordCount > 1) {
    float inverseGamma = 1.0f / gamma;
    unsigned start = records->Ratio;
    unsigned end = 0;
    {
      RampColor *dst = reinterpret_cast<RampColor *>(&Ramp[0]);
      for (unsigned n = start; n; --n)
        *dst++ = c;
    }
    for (unsigned record = 1; record < recordCount; ++record) {
      const GradientRecord &from = records[record - 1];
      const GradientRecord &to = records[record];
      end = to.Ratio;
      if (end < start)
        end = start;
      LinearColor c1, c2;
      c1.set(from.ColorV, gamma);
      c2.set(to.ColorV, gamma);
      unsigned span = end - start;
      if (gamma == 1.0f) {
        for (unsigned firstPixel = start; start < end; ++start) {
          c.red = LinearColor::interpolate(
              c1.red, c2.red, int(start - firstPixel + 1), span, true);
          c.green = LinearColor::interpolate(
              c1.green, c2.green, int(start - firstPixel + 1), span, true);
          c.blue = LinearColor::interpolate(
              c1.blue, c2.blue, int(start - firstPixel + 1), span, true);
          c.alpha = LinearColor::interpolate(
              c1.alpha, c2.alpha, int(start - firstPixel + 1), span, true);
          *reinterpret_cast<RampColor *>(&Ramp[start * 4]) = c;
        }
      } else {
        for (unsigned firstPixel = start; start < end; ++start) {
          c.red = LinearColor::encode(
              LinearColor::interpolate(
                  c1.red, c2.red, int(start - firstPixel + 1), span, false),
              inverseGamma);
          c.green = LinearColor::encode(
              LinearColor::interpolate(
                  c1.green, c2.green, int(start - firstPixel + 1), span, false),
              inverseGamma);
          c.blue = LinearColor::encode(
              LinearColor::interpolate(
                  c1.blue, c2.blue, int(start - firstPixel + 1), span, false),
              inverseGamma);
          c.alpha = LinearColor::interpolate(
              c1.alpha, c2.alpha, int(start - firstPixel + 1), span, true);
          *reinterpret_cast<RampColor *>(&Ramp[start * 4]) = c;
        }
      }
      c.red = c2.red >> 8;
      c.green = c2.green >> 8;
      c.blue = c2.blue >> 8;
      c.alpha = c2.alpha >> 8;
    }
    if (end < 256) {
      RampColor *dst = reinterpret_cast<RampColor *>(&Ramp[end * 4]);
      for (; end < 256; ++end)
        *dst++ = c;
    }
  } else {
    RampColor *dst = reinterpret_cast<RampColor *>(&Ramp[0]);
    for (unsigned n = 256; n; --n)
      *dst++ = c;
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_GradientRamp_ctor

// @f4 0x142366f80
namespace ns_Scaleform_Render_GradientData_dtor {
uint64_t Scaleform_RefCountImplCore_dtor(uint64_t);
class DispatchInterface_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char Scaleform_Render_GradientData_vftable[];
extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_Render_GradientData_dtor(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_Render_GradientData_vftable);
    if (!(value61 == 0)) {
        const uint64_t value281 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value281);
        reinterpret_cast<DispatchInterface_26*>(value281)->Invoke(value61);
    }
    return Scaleform_RefCountImplCore_dtor(arg1);
}
}   // namespace ns_Scaleform_Render_GradientData_dtor

// @f4 0x142366fc0
namespace ns_Scaleform_Render_GradientImage_dtor {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

extern char Scaleform_Render_GradientImage_vftable[];
void Scaleform_Render_PrimitiveFillManager_removeGradient(unsigned __int64, Object*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_Render_Image_dtor(Object*);

void Scaleform_Render_GradientImage_dtor(Object* apThis)
{
	apThis->p0 = Scaleform_Render_GradientImage_vftable;
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	Scaleform_Render_PrimitiveFillManager_removeGradient(v0, apThis);
	}
	unsigned __int64 v1 = apThis->u30;
	if (v1)
	{
	Scaleform_RefCountImpl_Release(v1);
	}
	Scaleform_Render_Image_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_GradientImage_dtor

// @f4 0x142368000
namespace ns_Scaleform_Render_LineToMatrix2D {
namespace Scaleform {
namespace Render {

template <typename T>
class Matrix2x4Data {
public:
    T M[2][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() {
        this->M[0][0] = 1.0f;
        this->M[0][1] = 0.0f;
        this->M[0][2] = 0.0f;
        this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f;
        this->M[1][1] = 1.0f;
        this->M[1][2] = 0.0f;
        this->M[1][3] = 0.0f;
    }

    Matrix2x4<T>& SetParlToParl(const T* src, const T* dst);
};

// src: PC_PDB_2019 0x142368000
Matrix2x4<float> LineToMatrix2D(float x1, float y1, float x2, float y2) {
    Matrix2x4<float> m;
    float dx = (x2 - x1) * 0.5f;
    float dy = (y2 - y1) * 0.5f;
    float parl[6];
    parl[0] = x1 - dy;
    parl[1] = y1 + dx;
    parl[2] = x1 + dy;
    parl[3] = y1 - dx;
    parl[4] = x2 + dy;
    parl[5] = y2 - dx;
    float dst[6] = { 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f };
    m.SetParlToParl(parl, dst);
    return m;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_LineToMatrix2D

// @f4 0x1423680f0
namespace ns_Scaleform_Render_ParlToMatrix2D {
struct Localm38;
struct Object;

struct Localm38
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	float f18;
	float f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
};

#pragma pack(push, 1)
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)

void Scaleform_Render_Matrix2x4_float_SetParlToParl(float, void*, void*);

Object* Scaleform_Render_ParlToMatrix2D(Object* apThis, float afArg1, float afArg2, float afArg3, float afArg4, float afArg5, float afArg6)
{
	Localm38 kLocalm38;
	kLocalm38.f18 = afArg1;
	kLocalm38.f24 = afArg4;
	apThis->u0 = 0x3f800000;
	apThis->u8 = 0;
	apThis->u10 = 0;
	kLocalm38.f2c = afArg6;
	kLocalm38.f1c = afArg2;
	kLocalm38.f20 = afArg3;
	apThis->u14 = 0x3f800000;
	apThis->u1c = 0;
	kLocalm38.u0 = 0;
	kLocalm38.f28 = afArg5;
	kLocalm38.u8 = 0x3f800000;
	kLocalm38.u10 = 0x3f800000;
	kLocalm38.u14 = 0x3f800000;
	Scaleform_Render_Matrix2x4_float_SetParlToParl(afArg6, &kLocalm38.f18, &kLocalm38);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ParlToMatrix2D

// @f4 0x142368190
namespace ns_Scaleform_Render_GradientData_SetLerp {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Gradients.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142368190

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Alg {
template <typename T> inline T       Lerp(T a, T b, T f)
    { return (b - a) * f + a; }
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(const Color &c)                                              { SetColor(c); }
    inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
     static Color __stdcall Blend    (Color c1, Color c2, float factor);
    inline const Color&   operator =  (const Color &c)        { Raw = c.Raw; return *this; }
};
}}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class GradientRecord
{
public:
    GradientRecord(UByte r, Color c) : Ratio(r), ColorV(c) {}
    UByte   Ratio;
    Color   ColorV;
    GradientRecord LerpTo(const GradientRecord& r2, float ratio) const
    {
        return GradientRecord((UByte)Alg::Lerp((float)Ratio, (float)r2.Ratio, ratio), Color::Blend(ColorV, r2.ColorV, ratio));
    }
};
enum GradientType
{
    GradientLinear,
    GradientRadial,
    GradientFocalPoint
};
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
public:
    bool            SetRecordCount(UInt16 count, bool tmpHeap=false);
    UInt16          GetRecordCount() const      { return RecordCount; }
    float           GetFocalRatio() const       { return FocalRatio; }
    GradientType    GetGradientType() const     { return (GradientType)Type; }
    void            SetLerp(const GradientData* data1, const GradientData* data2, float morphRatio);
    const GradientRecord& At(unsigned index) const
    {
        return pRecords[index];
    }
private:
    bool                LinearRGB;
    UByte               Type;
    UInt16              RecordCount;
    GradientRecord*     pRecords;
    float               FocalRatio;
};
}}
namespace Scaleform { namespace Render {
void GradientData::SetLerp(const GradientData* data1, const GradientData* data2, float morphRatio)
{
    Type = (UByte)data1->GetGradientType();
    SetRecordCount(data1->GetRecordCount(), true);
    for(UInt16 i = 0; i < RecordCount; ++i)
        pRecords[i] = data1->At(i).LerpTo(data2->At(i), morphRatio);
    FocalRatio = Alg::Lerp(data1->GetFocalRatio(), data2->GetFocalRatio(), morphRatio);
}
}}
}   // namespace ns_Scaleform_Render_GradientData_SetLerp

// @f4 0x142368290
namespace ns_Scaleform_Render_Matrix2x4_float_SetParlToRect {
uint64_t Scaleform_Render_Matrix2x4_float_SetParlToParl(float, uint64_t, uint64_t);

uint64_t Scaleform_Render_Matrix2x4_float_SetParlToRect(uint64_t arg1, uint64_t arg2, float arg3, float arg4, float arg5, float arg6)
{
    struct LocalHelperState1 {
        float value1;
        float value2;
        float value3;
        float value4;
        float value5;
        float value6;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arg3;
    localState1.value3 = arg5;
    localState1.value5 = arg5;
    localState1.value6 = arg6;
    localState1.value2 = arg4;
    localState1.value4 = arg4;
    const uint64_t callResult1 = Scaleform_Render_Matrix2x4_float_SetParlToParl(arg6, arg2, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_SetParlToRect

// @f4 0x1423682d0
namespace ns_Scaleform_Render_GradientData_SetRecordCount {
class MemoryRouter
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void* Alloc(unsigned __int64 size, const int* pAlignment);
    virtual void V11();
    virtual void Free(void* p);
    virtual void V13();
    virtual void* AllocAutoHeap(const void* p, unsigned __int64 size, const int* pAlignment);
};

extern MemoryRouter* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
template <class T, int StatType>
class RefCountBase
{
public:
    virtual ~RefCountBase();

    volatile int RefCount;
    int pad0C;
};

namespace Render
{

struct GradientRecord
{
    uint8_t Byte0;
    uint8_t pad1[3];
    uint32_t Dword4;
};

class GradientData : public RefCountBase<GradientData, 257>
{
public:
    bool LinearRGB;               // 10
    uint8_t Type;                 // 11
    uint16_t RecordCount;         // 12
    uint32_t pad14;               // 14
    GradientRecord* pRecords;     // 18
    float FocalRatio;             // 20
    uint32_t pad24;               // 24
    const GradientData* pMorphTo; // 28

    bool SetRecordCount(unsigned short count, bool tmpHeap);
};

// src: PC_PDB_2019 0x1423682d0
bool GradientData::SetRecordCount(unsigned short count, bool tmpHeap)
{
    if (count == RecordCount)
        return true;

    GradientRecord* pNewRecords;
    if (tmpHeap)
    {
        pNewRecords = (GradientRecord*)Scaleform_Memory_pGlobalHeap->Alloc((unsigned __int64)count << 3, 0);
    }
    else
    {
        pNewRecords = (GradientRecord*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, (unsigned __int64)count << 3, 0);
    }

    if (!pNewRecords)
        return false;

    if (pRecords)
    {
        unsigned short oldCount = RecordCount;
        unsigned short copyCount = (count < oldCount) ? count : oldCount;
        unsigned int copyCount32 = copyCount;
        if (copyCount32)
        {
            GradientRecord* pDst = pNewRecords;
            __int64 negBase = -(__int64)pNewRecords;
            unsigned __int64 n = copyCount32;
            do
            {
                GradientRecord* pSrc = (GradientRecord*)((__int64)pRecords + (__int64)pDst + negBase);
                pDst->Byte0 = pSrc->Byte0;
                pDst->Dword4 = pSrc->Dword4;
                ++pDst;
            }
            while (--n);
        }

        Scaleform_Memory_pGlobalHeap->Free(pRecords);
    }

    pRecords = pNewRecords;
    RecordCount = count;
    return true;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_GradientData_SetRecordCount

// @f4 0x1423683d0
namespace ns_Scaleform_Render_GradientRamp_applyGammaDir_Scaleform_Render_Color_float {
extern "C" float powf_2(float base, float exponent);
extern "C" float floorf_2(float value);

static inline int64_t convertChannel(uint8_t value, float gamma)
{
    float normalized = (float)value / 255.0f;
    float corrected = powf_2(normalized, gamma) * 65535.0f + 0.5f;
    return (int64_t)floorf_2(corrected);
}

uint16_t* Scaleform_Render_GradientRamp_applyGammaDir_Scaleform_Render_Color_float(uint16_t* dst, const uint8_t* src, float gamma)
{
    uint8_t first = src[2];
    uint16_t alpha = src[3];
    dst[0] = (uint16_t)convertChannel(first, gamma);
    dst[1] = (uint16_t)convertChannel(src[1], gamma);
    dst[2] = (uint16_t)convertChannel(src[0], gamma);
    dst[3] = (alpha << 8) | alpha;
    return dst;
}
}   // namespace ns_Scaleform_Render_GradientRamp_applyGammaDir_Scaleform_Render_Color_float

// @f4 0x1423684d0
namespace ns_Scaleform_Render_GradientRamp_applyGammaDir_u_char_float {
// The input scale.  src: reasoned name
extern "C" float real_437f0000;

// The output scale.  src: reasoned name
extern "C" float real_477fff00;

// The rounding offset.  src: reasoned name
extern "C" float real_3f000000;

// Raises the base to the exponent.  src: CRT
extern "C" float powf(float aBase, float aExponent);

// Rounds down.  src: CRT
extern "C" float floorf(float aValue);

// Scales the byte through the power curve.
// src: reasoned name
long long Scaleform_Render_GradientRamp_applyGammaDir_u_char_float(unsigned char a1, float a2)
{
    float v = (float)a1 / real_437f0000;
    float p = powf(v, a2);
    return (long long)floorf(p * real_477fff00 + real_3f000000);
}
}   // namespace ns_Scaleform_Render_GradientRamp_applyGammaDir_u_char_float

// @f4 0x142368510
namespace ns_Scaleform_Render_GradientRamp_applyGammaInv {
// The input scale.  src: reasoned name
extern "C" float real_437f0000;

// The output scale.  src: reasoned name
extern "C" float real_477fff00;

// The rounding offset.  src: reasoned name
extern "C" float real_3f000000;

// Raises the base to the exponent.  src: CRT
extern "C" float powf(float aBase, float aExponent);

// Rounds down.  src: CRT
extern "C" float floorf(float aValue);

// Scales the byte through the power curve.
// src: reasoned name
long long Scaleform_Render_GradientRamp_applyGammaInv(unsigned short a1, float a2)
{
    float v = (float)a1 / real_477fff00;
    float p = powf(v, a2);
    return (long long)floorf(p * real_437f0000 + real_3f000000);
}
}   // namespace ns_Scaleform_Render_GradientRamp_applyGammaInv

// @f4 0x142368550
namespace ns_Scaleform_Render_GradientRamp_blendColors_Render_Gradients {
void Scaleform_Render_GradientRamp_blendColors(char *argument1,uint16_t *argument2,uint16_t *argument3,int argument4,uint32_t argument5)

{

  argument5 = argument5 | argument5 << 8;

  *argument1 = (char)((int)(((uint32_t)*argument3 - (uint32_t)*argument2) * argument4) / (int)argument5) +

             (char)*argument2;

  argument1[1] = (char)((int)(((uint32_t)argument3[1] - (uint32_t)argument2[1]) * argument4) / (int)argument5) +

               (char)argument2[1];

  argument1[2] = (char)((int)(((uint32_t)argument3[2] - (uint32_t)argument2[2]) * argument4) / (int)argument5) +

               (char)argument2[2];

  argument1[3] = (char)((int)(((uint32_t)argument3[3] - (uint32_t)argument2[3]) * argument4) / (int)argument5) +

               (char)argument2[3];

  return;

}
}   // namespace ns_Scaleform_Render_GradientRamp_blendColors_Render_Gradients

// @f4 0x142b317c0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_Gradients {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_Gradients
