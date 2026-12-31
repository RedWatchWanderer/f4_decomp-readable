// Functions of gamebryo/corelibs/nianimation/NiBoolKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c4d1d0  gamebryo/corelibs/nianimation/NiBoolKey.cpp:44
// src: PC_PDB_2019 0x141c4d1d0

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

	float GetTime() const { return m_fTime; }
};

typedef void (*NiBoolInterpFunction)(float fTime, const NiAnimationKey* pkKey0, const NiAnimationKey* pkKey1, void* pvResult);

extern NiBoolInterpFunction NiAnimationKey_ms_interps_30[];

class NiBoolKey : public NiAnimationKey {
public:
	bool m_bBool;

	static bool GenInterp(float fTime, NiBoolKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
	                      unsigned char ucSize);

	static const NiAnimationKey* GetKeyAt(const NiBoolKey* pkKeys, unsigned int uiIndex, unsigned char ucSize)
	{
		return reinterpret_cast<const NiAnimationKey*>(reinterpret_cast<const char*>(pkKeys) + uiIndex * ucSize);
	}
};
bool NiBoolKey::GenInterp(float fTime, NiBoolKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
                          unsigned char ucSize)
{
	if (uiNumKeys == 1 || fTime == -3.402823466e+38f)
		return pkKeys->m_bBool;

	unsigned int uiLastIdxCopy = uiLastIdx;
	float fLastTime = GetKeyAt(pkKeys, uiLastIdxCopy, ucSize)->GetTime();
	if (!(fTime >= fLastTime)) {
		fLastTime = pkKeys->GetTime();
		uiLastIdxCopy = 0;
	}

	unsigned int uiNextIdx = uiLastIdxCopy + 1;
	float fNextTime = 0.0f;
	while (uiNextIdx < uiNumKeys) {
		fNextTime = GetKeyAt(pkKeys, uiNextIdx, ucSize)->GetTime();
		if (!(fTime > fNextTime))
			break;
		fLastTime = fNextTime;
		++uiNextIdx;
		++uiLastIdxCopy;
	}
	if (uiNextIdx >= uiNumKeys)
		uiNextIdx = uiNumKeys - 1;

	NiBoolInterpFunction interp = NiAnimationKey_ms_interps_30[eType];
	float fNormTime = 1.0f;
	if (fNextTime != fLastTime)
		fNormTime = (fTime - fLastTime) / (fNextTime - fLastTime);

	bool kResult;
	interp(fNormTime, GetKeyAt(pkKeys, uiLastIdxCopy, ucSize), GetKeyAt(pkKeys, uiNextIdx, ucSize), &kResult);
	uiLastIdx = uiLastIdxCopy;
	return kResult;
}
