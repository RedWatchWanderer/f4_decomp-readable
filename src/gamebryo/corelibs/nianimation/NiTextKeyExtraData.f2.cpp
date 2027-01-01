// Functions of gamebryo/corelibs/nianimation/NiTextKeyExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c46c00  gamebryo/corelibs/nianimation/NiTextKeyExtraData.cpp:99
struct NiTextKey
{
    float    m_fTime; // 0x00
    uint64_t m_kText; // 0x08, a BSFixedString
};

// src: RTTI
class NiTextKeyExtraData
{
public:
    bool NiObject_IsEqual(NiTextKeyExtraData* other); // base class IsEqual
    bool IsEqual(NiTextKeyExtraData* other);

    uint8_t            unk00[0x18];
    uint32_t           m_uiNumKeys; // 0x18
    NiTextKey* m_pKeys;     // 0x20
};

// IsEqual: the same number of keys, with the same times and texts.
bool NiTextKeyExtraData::IsEqual(NiTextKeyExtraData* pObject)
{
    if (!pObject)
    {
        return false;
    }
    if (!NiObject_IsEqual(pObject))
    {
        return false;
    }
    if (m_uiNumKeys != pObject->m_uiNumKeys)
    {
        return false;
    }
    for (uint32_t uiI = 0; uiI < m_uiNumKeys; ++uiI)
    {
        if (m_pKeys[uiI].m_fTime != pObject->m_pKeys[uiI].m_fTime || m_pKeys[uiI].m_kText != pObject->m_pKeys[uiI].m_kText)
        {
            return false;
        }
    }
    return true;
}
