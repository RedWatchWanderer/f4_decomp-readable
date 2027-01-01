// Functions of gamebryo/corelibs/nianimation/NiFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>

// @f4 0x141c2d170  gamebryo/corelibs/nianimation/NiFloatKey.cpp:104
struct Obj
{
    char pad00[4];
    float value;    // 4
    bool NiFloatKey_Equal(const Obj* other) const;
};

bool NiAnimationKey_Equal(const Obj* a, const Obj* b);

bool Obj::NiFloatKey_Equal(const Obj* key1) const
{
    if (!NiAnimationKey_Equal(this, key1))
        return false;
    return value == key1->value;
}

// @f4 0x141c2d1d0  gamebryo/corelibs/nianimation/NiFloatKey.cpp:41
// src: PC_PDB_2019 0x141c2d1d0

class NiAnimationKey {
public:
	enum KeyType {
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

class NiFloatKey : public NiAnimationKey {
public:
	static float GenInterp(float fTime, NiFloatKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);

	NiFloatKey* GetKeyAt(unsigned int uiIndex, unsigned char ucSize)
	{
		return (NiFloatKey*)((char*)this + uiIndex * ucSize);
	}

	float m_fValue;
};

typedef void (*NiFloatKeyInterpFunction)(float fTime, NiFloatKey* pkKey0, NiFloatKey* pkKey1, float* pfResult);
extern NiFloatKeyInterpFunction NiAnimationKey_ms_interps[];

float NiFloatKey::GenInterp(float fTime, NiFloatKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize)
{
	if (uiNumKeys == 1 || fTime == -FLT_MAX)
		return pkKeys->m_fValue;

	unsigned int uiNumKeysM1 = uiNumKeys - 1;
	unsigned int uiLastIdxCopy = uiLastIdx;
	float fLastTime = pkKeys->GetKeyAt(uiLastIdxCopy, ucSize)->m_fTime;
	if (fTime < fLastTime) {
		uiLastIdxCopy = 0;
		fLastTime = pkKeys->m_fTime;
	}

	unsigned int uiNextIdx = uiLastIdxCopy + 1;
	float fNextTime = 0.0f;
	while (uiNextIdx <= uiNumKeysM1) {
		fNextTime = pkKeys->GetKeyAt(uiNextIdx, ucSize)->m_fTime;
		if (fTime <= fNextTime)
			break;
		fLastTime = fNextTime;
		++uiNextIdx;
		++uiLastIdxCopy;
	}

	float fReturn;
	if (uiNextIdx < uiNumKeys) {
		float fNormTime = (fTime - fLastTime) / (fNextTime - fLastTime);
		NiAnimationKey_ms_interps[eType](fNormTime, pkKeys->GetKeyAt(uiLastIdxCopy, ucSize), pkKeys->GetKeyAt(uiNextIdx, ucSize), &fReturn);
	} else {
		fReturn = pkKeys->GetKeyAt(uiLastIdxCopy, ucSize)->m_fValue;
	}
	uiLastIdx = uiLastIdxCopy;
	return fReturn;
}

// @f4 0x141c2d3a0  gamebryo/corelibs/nianimation/NiFloatKey.cpp:123
struct KeyF { float time; float value; };
float NiFloatKey_GenInterp(unsigned lo, const char* table, int a, unsigned count, unsigned* tmp, uint8_t stride);
extern float NiFloatKey_ms_fDefault;

float NiFloatKey_GenInterpDefault(float fTime, const char* pkKeys, int eType, unsigned uiNumKeys, uint8_t ucSize)
{
    if (uiNumKeys != 0) {
        const KeyF* first = (const KeyF*)pkKeys;
        if (fTime < first->time)
            return first->value;
        unsigned last = (uiNumKeys - 1) * ucSize;
        const KeyF* end = (const KeyF*)(pkKeys + last);
        if (fTime > end->time)
            return end->value;
        unsigned uiLastIdx = 0;
        return NiFloatKey_GenInterp(last, pkKeys, eType, uiNumKeys, &uiLastIdx, ucSize);
    }
    return NiFloatKey_ms_fDefault;
}
