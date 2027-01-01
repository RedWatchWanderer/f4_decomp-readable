// Functions of gamebryo/corelibs/nianimation/NiColorKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "shared/NiAnimationKey.h"

// @f4 0x141c2d7e0  gamebryo/corelibs/nianimation/NiColorKey.cpp:128

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    bool operator==(const NiColorA& q) const
    {
        return r == q.r &&
               g == q.g &&
               b == q.b &&
               a == q.a;
    }
};

class NiColorKey : public NiAnimationKey
{
public:
    NiColorA m_color;

protected:
    // src: PC_PDB_2019 0x141c2d7e0
    static bool Equal(NiAnimationKey const& key0, NiAnimationKey const& key1);
};

bool NiColorKey::Equal(NiAnimationKey const& key0, NiAnimationKey const& key1)
{
    if (!NiAnimationKey::Equal(key0, key1))
        return false;

    const NiColorKey& colKey0 = (const NiColorKey&)key0;
    const NiColorKey& colKey1 = (const NiColorKey&)key1;

    return colKey0.m_color == colKey1.m_color;
}

// @f4 0x141c2d860  gamebryo/corelibs/nianimation/NiColorKey.cpp:42
struct KeyColor {
  float r, g, b, a;
  KeyColor() : r(0), g(0), b(0), a(0) {}
  KeyColor &operator=(const KeyColor &color) {
    r = color.r;
    g = color.g;
    b = color.b;
    a = color.a;
    return *this;
  }
};
struct ColorKey {
  float m_fTime;
  KeyColor m_Color;
  const ColorKey *at(unsigned index, unsigned char stride) const {
    return reinterpret_cast<const ColorKey *>(
        reinterpret_cast<const unsigned char *>(this) + index * stride);
  }
};
typedef void (*ColorInterpolation)(float, const ColorKey *, const ColorKey *,
                                   KeyColor &);
extern ColorInterpolation NiAnimationKey_ms_interps_18[];

KeyColor NiColorKey_GenInterp(float fTime, const ColorKey *pkKeys, int eType,
                       unsigned uiNumKeys, unsigned &uiLastIdx,
                       unsigned char ucSize) {
  if (uiNumKeys == 1 || fTime == -FLT_MAX)
    return pkKeys->m_Color;
  unsigned uiLastIdxCopy = uiLastIdx;
  float fLastTime = pkKeys->at(uiLastIdxCopy, ucSize)->m_fTime;
  if (fTime < fLastTime) {
    uiLastIdxCopy = 0;
    fLastTime = pkKeys->m_fTime;
  }
  float fNextTime = 0.0f;
  unsigned uiNextIdx = uiLastIdxCopy + 1;
  for (; uiNextIdx < uiNumKeys; ++uiNextIdx) {
    fNextTime = pkKeys->at(uiNextIdx, ucSize)->m_fTime;
    if (fTime <= fNextTime)
      break;
    fLastTime = fNextTime;
    ++uiLastIdxCopy;
  }
  if (uiNextIdx >= uiNumKeys)
    uiNextIdx = uiNumKeys - 1;
  ColorInterpolation interp = NiAnimationKey_ms_interps_18[eType];
  float fNormTime = 1.0f;
  if (fNextTime != fLastTime)
    fNormTime = (fTime - fLastTime) / (fNextTime - fLastTime);

  KeyColor kResult;
  interp(fNormTime, pkKeys->at(uiLastIdxCopy, ucSize), pkKeys->at(uiNextIdx, ucSize),
              kResult);
  uiLastIdx = uiLastIdxCopy;
  return kResult;
}

// @f4 0x141c2da80  gamebryo/corelibs/nianimation/NiColorKey.cpp:106
namespace ns_NiColorKey_GenInterpDefault {
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    float m_fTime;
};

class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}

    float r;
    float g;
    float b;
    float a;
};

extern NiColorA NiColorKey_ms_kDefault;

class NiColorKey : public NiAnimationKey
{
public:
    NiColorA m_Color;

    NiColorKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return (NiColorKey*)((uint8_t*)this + uiIndex * ucKeySize);
    }

    static NiColorA GenInterp(float fTime, NiColorKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);

protected:
    static NiColorA GenInterpDefault(float fTime, NiColorKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned char ucSize);
};

// src: PC_PDB_2019 0x141c2da80
NiColorA NiColorKey::GenInterpDefault(float fTime, NiColorKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys)
    {
        if (fTime < pkKeys->GetKeyAt(0, ucSize)->m_fTime)
            return pkKeys->GetKeyAt(0, ucSize)->m_Color;

        if (fTime > pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->m_fTime)
            return pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->m_Color;

        unsigned int uiLastIdx = 0;
        return GenInterp(fTime, pkKeys, eType, uiNumKeys, uiLastIdx, ucSize);
    }

    return NiColorKey_ms_kDefault;
}
}   // namespace ns_NiColorKey_GenInterpDefault
