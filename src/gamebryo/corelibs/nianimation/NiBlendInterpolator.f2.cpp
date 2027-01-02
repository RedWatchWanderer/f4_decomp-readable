// Functions of gamebryo/corelibs/nianimation/NiBlendInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include <cmath>
#include "NiPointer.h"
#include "types/NiInterpolator.h"
#include "shared/bscoremath.h"

// @f4 0x141c29f70  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:882
namespace ns_NiBlendInterpolator_IsEqual {

struct InterpArrayItem { char data[0x20]; };

bool NiInterpolator_IsEqual(void* self, void* other);
bool NiBlendInterpolator_InterpArrayItem_IsEqual(InterpArrayItem* a, InterpArrayItem* b);

struct NiBlendInterpolator
{
    char pad00[0x18];
    uint8_t m_uFlags;                    // 0x18
    uint8_t m_ucArraySize;                  // 0x19
    uint8_t m_ucInterpCount;                    // 0x1a
    uint8_t m_ucSingleIdx;                    // 0x1b
    uint8_t m_cHighPriority;                    // 0x1c
    uint8_t m_cNextHighPriority;                    // 0x1d
    char pad1e[2];
    InterpArrayItem* m_pkInterpArray;          // 0x20
    NiObject* m_pkSingleInterpolator;     // 0x28
    float m_fWeightThreshold;                      // 0x30
    float m_fSingleTime;                      // 0x34

    bool NiBlendInterpolator_IsEqual(NiBlendInterpolator* other);
};

bool NiBlendInterpolator::NiBlendInterpolator_IsEqual(NiBlendInterpolator* pkObject)
{
    if (!NiInterpolator_IsEqual(this, pkObject))
        return false;
    if (m_ucArraySize != pkObject->m_ucArraySize)
        return false;
    for (uint8_t us = 0; us < m_ucArraySize; ++us)
    {
        if (!NiBlendInterpolator_InterpArrayItem_IsEqual(&m_pkInterpArray[us], &pkObject->m_pkInterpArray[us]))
            return false;
    }
    if (m_uFlags == pkObject->m_uFlags && m_fWeightThreshold == pkObject->m_fWeightThreshold && m_ucInterpCount == pkObject->m_ucInterpCount && m_ucSingleIdx == pkObject->m_ucSingleIdx
        && (!m_pkSingleInterpolator || m_pkSingleInterpolator->IsEqual(pkObject->m_pkSingleInterpolator)) && m_pkSingleInterpolator == pkObject->m_pkSingleInterpolator
        && m_fSingleTime == pkObject->m_fSingleTime && m_cHighPriority == pkObject->m_cHighPriority && m_cNextHighPriority == pkObject->m_cNextHighPriority)
    {
        return true;
    }
    return false;
}
}   // namespace ns_NiBlendInterpolator_IsEqual

// @f4 0x141c2a4c0  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:339

struct BlendItem {
  void *m_spInterpolator;
  float m_fWeight, m_fNormalizedWeight;
  signed char m_cPriority;
  float m_fEaseSpinner, m_fUpdateTime;
};

struct BlendInterpolator {
  void *vtable;
  unsigned m_uiRefCount;
  void *interpolationState;
  unsigned char m_uFlags, m_ucArraySize, m_ucInterpCount, m_ucSingleIdx;
  signed char m_cHighPriority, m_cNextHighPriority;
  BlendItem *m_pkInterpArray;
  void *m_pkSingleInterpolator;
  float m_fWeightThreshold, m_fSingleTime;
  float m_fHighSumOfWeights, m_fNextHighSumOfWeights, m_fHighEaseSpinner;
};

extern void NiBlendInterpolator_ComputeNormalizedWeightsFor2(BlendInterpolator *blend);

void NiBlendInterpolator_ComputeNormalizedWeights(BlendInterpolator *blend) {
  if (!(blend->m_uFlags & 4))
    return;
  blend->m_uFlags &= ~4;
  if (blend->m_ucInterpCount == 1) {
    blend->m_pkInterpArray[blend->m_ucSingleIdx].m_fNormalizedWeight = 1.0f;
    return;
  }
  if (blend->m_ucInterpCount == 2) {
    NiBlendInterpolator_ComputeNormalizedWeightsFor2(blend);
    return;
  }
  if (blend->m_fHighSumOfWeights == -FLT_MAX) {
    blend->m_fHighSumOfWeights = 0.0f;
    blend->m_fNextHighSumOfWeights = 0.0f;
    blend->m_fHighEaseSpinner = 0.0f;
    for (unsigned char i = 0; i < blend->m_ucArraySize; ++i) {
      BlendItem &item = blend->m_pkInterpArray[i];
      if (!item.m_spInterpolator)
        continue;
      float fRealWeight = item.m_fWeight * item.m_fEaseSpinner;
      if (item.m_cPriority == blend->m_cHighPriority) {
        blend->m_fHighSumOfWeights += fRealWeight;
        if (item.m_fEaseSpinner > blend->m_fHighEaseSpinner)
          blend->m_fHighEaseSpinner = item.m_fEaseSpinner;
      } else if (item.m_cPriority == blend->m_cNextHighPriority) {
        blend->m_fNextHighSumOfWeights += fRealWeight;
      }
    }
  }
  float fOneMinusHighEaseSpinner = 1.0f - blend->m_fHighEaseSpinner;
  float fTotalSumOfWeights = blend->m_fHighEaseSpinner * blend->m_fHighSumOfWeights + fOneMinusHighEaseSpinner * blend->m_fNextHighSumOfWeights;
  float inverse = fTotalSumOfWeights > 0.0f ? 1.0f / fTotalSumOfWeights : 0.0f;
  for (unsigned char i = 0; i < blend->m_ucArraySize; ++i) {
    BlendItem &item = blend->m_pkInterpArray[i];
    if (!item.m_spInterpolator)
      continue;
    if (item.m_cPriority == blend->m_cHighPriority)
      item.m_fNormalizedWeight = item.m_fWeight * blend->m_fHighEaseSpinner * item.m_fEaseSpinner * inverse;
    else if (item.m_cPriority == blend->m_cNextHighPriority)
      item.m_fNormalizedWeight = fOneMinusHighEaseSpinner * item.m_fWeight * item.m_fEaseSpinner * inverse;
    else
      item.m_fNormalizedWeight = 0.0f;
  }
  if (blend->m_fWeightThreshold > 0.0f) {
    float fSumOfNormalizedWeights = 0.0f;
    for (unsigned char i = 0; i < blend->m_ucArraySize; ++i) {
      BlendItem &item = blend->m_pkInterpArray[i];
      if (item.m_spInterpolator && item.m_fNormalizedWeight != 0.0f) {
        if (item.m_fNormalizedWeight < blend->m_fWeightThreshold)
          item.m_fNormalizedWeight = 0.0f;
        fSumOfNormalizedWeights += item.m_fNormalizedWeight;
      }
    }
    if (fSumOfNormalizedWeights != 1.0f) {
      float scale = fSumOfNormalizedWeights > 0.0f ? 1.0f / fSumOfNormalizedWeights : 0.0f;
      for (unsigned char i = 0; i < blend->m_ucArraySize; ++i) {
        BlendItem &item = blend->m_pkInterpArray[i];
        if (item.m_fNormalizedWeight != 0.0f)
          item.m_fNormalizedWeight *= scale;
      }
    }
  }
  if (blend->m_uFlags & 2) {
    unsigned char ucHighIndex = 0xff;
    float fHighest = -1.0f;
    for (unsigned char i = 0; i < blend->m_ucArraySize; ++i) {
      if (blend->m_pkInterpArray[i].m_fNormalizedWeight > fHighest) {
        ucHighIndex = i;
        fHighest = blend->m_pkInterpArray[i].m_fNormalizedWeight;
      }
      blend->m_pkInterpArray[i].m_fNormalizedWeight = 0.0f;
    }
    blend->m_pkInterpArray[ucHighIndex].m_fNormalizedWeight = 1.0f;
  }
}

// @f4 0x141c2ad10  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:494

class NiBlendInterpolator : public NiInterpolator {
public:
	struct InterpArrayItem {
		NiInterpolator* m_spInterpolator;
		float m_fWeight;
		float m_fNormalizedWeight;
		char m_cPriority;
		float m_fEaseSpinner;
		float m_fUpdateTime;
	};

	unsigned char m_uFlags;
	unsigned char m_ucArraySize;
	unsigned char m_ucInterpCount;
	unsigned char m_ucSingleIdx;
	char m_cHighPriority;
	char m_cNextHighPriority;
	InterpArrayItem* m_pkInterpArray;
	NiInterpolator* m_pkSingleInterpolator;
	float m_fWeightThreshold;
	float m_fSingleTime;
	float m_fHighSumOfWeights;
	float m_fNextHighSumOfWeights;
	float m_fHighEaseSpinner;

	void ComputeNormalizedWeightsFor2();
};

// src: PC_PDB_2019 0x141c2ad10
void NiBlendInterpolator::ComputeNormalizedWeightsFor2()
{
	InterpArrayItem* pkItem1 = 0;
	InterpArrayItem* pkItem2 = 0;
	for (unsigned char uc = 0; uc < m_ucArraySize; uc++) {
		if (m_pkInterpArray[uc].m_spInterpolator != 0) {
			if (pkItem1 == 0) {
				pkItem1 = &m_pkInterpArray[uc];
			} else {
				pkItem2 = &m_pkInterpArray[uc];
				break;
			}
		}
	}

	float fInv;
	float fRealWeight1 = pkItem1->m_fEaseSpinner * pkItem1->m_fWeight;
	float fRealWeight2 = pkItem2->m_fEaseSpinner * pkItem2->m_fWeight;
	if (fRealWeight1 == 0.0f && fRealWeight2 == 0.0f) {
		pkItem1->m_fNormalizedWeight = 0.0f;
		pkItem2->m_fNormalizedWeight = 0.0f;
		return;
	}

	if (pkItem1->m_cPriority > pkItem2->m_cPriority) {
		if (pkItem1->m_fEaseSpinner == 1.0f) {
			pkItem1->m_fNormalizedWeight = 1.0f;
			pkItem2->m_fNormalizedWeight = 0.0f;
			return;
		}
		float fOneMinusEaseSpinner = 1.0f - pkItem1->m_fEaseSpinner;
		fInv = 1.0f / (fOneMinusEaseSpinner * fRealWeight2 + pkItem1->m_fEaseSpinner * fRealWeight1);
		pkItem1->m_fNormalizedWeight = fRealWeight1 * pkItem1->m_fEaseSpinner * fInv;
		pkItem2->m_fNormalizedWeight = fOneMinusEaseSpinner * fRealWeight2 * fInv;
	} else if (pkItem1->m_cPriority < pkItem2->m_cPriority) {
		if (pkItem2->m_fEaseSpinner == 1.0f) {
			pkItem1->m_fNormalizedWeight = 0.0f;
			pkItem2->m_fNormalizedWeight = 1.0f;
			return;
		}
		float fTerm1 = (1.0f - pkItem2->m_fEaseSpinner) * fRealWeight1;
		float fSum = pkItem2->m_fEaseSpinner * fRealWeight2 + fTerm1;
		fInv = 1.0f / fSum;
		pkItem1->m_fNormalizedWeight = fTerm1 * fInv;
		pkItem2->m_fNormalizedWeight = fRealWeight2 * pkItem2->m_fEaseSpinner * fInv;
	} else {
		fInv = 1.0f / (fRealWeight1 + fRealWeight2);
		pkItem1->m_fNormalizedWeight = fRealWeight1 * fInv;
		pkItem2->m_fNormalizedWeight = fRealWeight2 * fInv;
	}

	if (m_uFlags & 2) {
		if (pkItem1->m_fNormalizedWeight < pkItem2->m_fNormalizedWeight) {
			pkItem1->m_fNormalizedWeight = 0.0f;
			pkItem2->m_fNormalizedWeight = 1.0f;
		} else {
			pkItem1->m_fNormalizedWeight = 1.0f;
			pkItem2->m_fNormalizedWeight = 0.0f;
		}
	} else if (m_fWeightThreshold > 0.0f) {
		bool bReset = false;
		if (pkItem1->m_fNormalizedWeight < m_fWeightThreshold) {
			pkItem1->m_fNormalizedWeight = 0.0f;
			bReset = true;
		}
		if (pkItem2->m_fNormalizedWeight < m_fWeightThreshold) {
			pkItem2->m_fNormalizedWeight = 0.0f;
			bReset = true;
		}
		if (bReset) {
			pkItem2->m_fNormalizedWeight = 1.0f;
		}
	}
}

// @f4 0x141c2b090  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:770
namespace ns_NiBlendInterpolator_InterpArrayItem_IsEqual {
// src: PC_PDB_2019 0x141c2b090 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)



// src: PDB 1.10.155 (the nested InterpArrayItem: members, IsEqual and its parameter)
class NiBlendInterpolator
{
public:
    class InterpArrayItem
    {
    public:
        bool IsEqual(InterpArrayItem& kDest);

    private:
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };
};

// True when kDest blends an equal interpolator with the same weights, priority and ease spinner.
bool NiBlendInterpolator::InterpArrayItem::IsEqual(InterpArrayItem& kDest)
{
    // either both have an interpolator or neither does
    if ((m_spInterpolator && !kDest.m_spInterpolator) || (!m_spInterpolator && kDest.m_spInterpolator))
    {
        return false;
    }

    if (m_spInterpolator && !m_spInterpolator->IsEqual(kDest.m_spInterpolator))
    {
        return false;
    }

    if (m_fWeight != kDest.m_fWeight || m_fNormalizedWeight != kDest.m_fNormalizedWeight ||
        m_cPriority != kDest.m_cPriority || m_fEaseSpinner != kDest.m_fEaseSpinner)
    {
        return false;
    }

    return true;
}
}   // namespace ns_NiBlendInterpolator_InterpArrayItem_IsEqual

// @f4 0x141c2b120  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:979
namespace ns_NiBlendInterpolator_GetActiveTimeRangeImpl {
struct Interp;
void NiInterpolator_GetActiveTimeRange(Interp* interp, float* a, float* b, int flag);

struct InterpArrayItem
{
    Interp* m_spInterpolator;         // 0x00
    char pad[0x18];
};

struct NiBlendInterpolator
{
    char pad00[0x19];
    uint8_t m_ucArraySize;                    // 0x19
    uint8_t m_ucInterpCount;                     // 0x1a
    uint8_t m_ucSingleIdx;                  // 0x1b
    char pad1c[4];
    InterpArrayItem* m_pkInterpArray;            // 0x20
    Interp* m_pkSingleInterpolator;         // 0x28

    Interp* Get(uint8_t i) const
    {
        if (m_ucInterpCount == 1 && i == m_ucSingleIdx)
            return m_pkSingleInterpolator;
        return m_pkInterpArray[i].m_spInterpolator;
    }

    void NiBlendInterpolator_GetActiveTimeRangeImpl(float& start, float& end);
};

void NiBlendInterpolator::NiBlendInterpolator_GetActiveTimeRangeImpl(float& arBegin, float& arEnd)
{
    arBegin = 3.402823466e+38f;
    arEnd = -3.402823466e+38f;
    int n = m_ucArraySize;
    for (uint8_t curInterpolator = 0; curInterpolator < n; ++curInterpolator)
    {
        Interp* pinterpolator = Get(curInterpolator);
        if (pinterpolator)
        {
            float curBegin = 0.0f;
            float curEnd = 0.0f;
            NiInterpolator_GetActiveTimeRange(pinterpolator, &curBegin, &curEnd, 0);
            arBegin = arBegin < curBegin ? arBegin : curBegin;
            arEnd = BSMAX(arEnd, curEnd);
        }
    }
}
}   // namespace ns_NiBlendInterpolator_GetActiveTimeRangeImpl

// @f4 0x142af0ff0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBlendInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiBlendInterpolator()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBlendInterpolator = result;
}

// @f4 0x142af1010  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_NiBlendInterpolator;

void init_ISQRT_FACTOR_NiBlendInterpolator()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBlendInterpolator = result;
}
