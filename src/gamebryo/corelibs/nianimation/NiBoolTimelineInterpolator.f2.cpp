// Functions of gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObjectNET.h"
#include "NiPointer.h"

// @f4 0x141c34a60  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.cpp:37
// src: PC_PDB_2019 0x141c34a60 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members and the key types with their literal values)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

protected:
    float m_fTime;
};

// src: PDB 1.10.155 (base, members, GetBool, GetKeyAt, GenInterp and its parameters)
class NiBoolKey : public NiAnimationKey
{
public:
    bool GetBool() const { return m_bBool; }

    // the key uiIndex keys of ucKeySize bytes after this one
    NiBoolKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiBoolKey*)((char*)this + uiIndex * ucKeySize);
    }

    static bool GenInterp(float fTime, NiBoolKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys,
                          unsigned int& uiLastIdx, unsigned char ucSize);

private:
    bool m_bBool;
};

// src: PDB 1.10.155 (base, members, GetAnim)
class NiBoolData
{
public:
    NiBoolKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

private:
    uint8_t unknown000[0x10];
    unsigned int m_uiNumKeys;
    NiBoolKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

// src: PDB 1.10.155 (members, the virtual destructor, TimeHasChanged)
class NiInterpolator
{
public:
    virtual ~NiInterpolator();

    bool TimeHasChanged(float fTime) { return m_fLastTime != fTime; }

protected:
    uint8_t unknown008[0x8];
    float m_fLastTime;
};

// src: PDB 1.10.155 (base)
class NiKeyBasedInterpolator : public NiInterpolator
{
};

// NiInterpolator::INVALID_BOOL (src: PDB 1.10.155), a static member the shared map does not name
extern const unsigned char NiInterpolator_INVALID_BOOL;

// src: PDB 1.10.155 (base, members, GetKeys)
class NiBoolInterpolator : public NiKeyBasedInterpolator
{
public:
    NiBoolKey* GetKeys(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        if (m_spBoolData)
        {
            return m_spBoolData->GetAnim(uiNumKeys, eType, ucSize);
        }

        uiNumKeys = 0;
        eType = NiAnimationKey::NOINTERP;
        ucSize = 0;
        return 0;
    }

protected:
    unsigned char m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
    unsigned int m_uiLastIdx;
};

// src: PDB 1.10.155 (base, members, Update and its parameters)
class NiBoolTimelineInterpolator : public NiBoolInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);

private:
    unsigned int m_uiPreviousIdx;
    bool m_bPreviousValue;
};

// The boolean at fTime, from the keys when the time has moved on, otherwise the value kept from the last update. When
// the keys give the same value as last time, an opposite key passed over since the last update (wrapping round once
// after a loop) is reported instead, so that no event of the timeline is missed. False while the value is invalid.
bool NiBoolTimelineInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue)
{
    if (!TimeHasChanged(fTime))
    {
        if (m_bBoolValue == NiInterpolator_INVALID_BOOL)
        {
            bValue = false;
            return false;
        }
        bValue = (m_bBoolValue != 0);
        return true;
    }

    unsigned int uiNumKeys;
    unsigned char ucSize;
    NiAnimationKey::KeyType eType;
    NiBoolKey* pkKeys = GetKeys(uiNumKeys, eType, ucSize);
    if (uiNumKeys > 0)
    {
        m_uiPreviousIdx = m_uiLastIdx;
        bool bInterpValue = NiBoolKey::GenInterp(fTime, pkKeys, eType, uiNumKeys, m_uiLastIdx, ucSize);
        unsigned int uiCurrentIdx = m_uiLastIdx;
        bool bBoolValue = bInterpValue;

        if (bBoolValue == m_bPreviousValue)
        {
            bool bValueToFind = !bBoolValue;

            if (m_uiPreviousIdx != uiCurrentIdx && m_uiPreviousIdx + 1 > uiCurrentIdx)
            {
                // looped: from the previous key to the end, then from the start to the current key
                for (unsigned int i = m_uiPreviousIdx + 1; i < uiNumKeys; i++)
                {
                    if (pkKeys->GetKeyAt(i, ucSize)->GetBool() == bValueToFind)
                    {
                        bBoolValue = bValueToFind;
                        break;
                    }
                }

                if (bBoolValue != bValueToFind)
                {
                    for (unsigned int i = 0; i < uiCurrentIdx; i++)
                    {
                        if (pkKeys->GetKeyAt(i, ucSize)->GetBool() == bValueToFind)
                        {
                            bBoolValue = bValueToFind;
                            break;
                        }
                    }
                }
            }
            else
            {
                for (unsigned int i = m_uiPreviousIdx + 1; i < uiCurrentIdx && i < uiNumKeys; i++)
                {
                    if (pkKeys->GetKeyAt(i, ucSize)->GetBool() == bValueToFind)
                    {
                        bBoolValue = bValueToFind;
                        break;
                    }
                }
            }
        }

        m_bBoolValue = (bBoolValue != 0);
        m_bPreviousValue = bInterpValue;
    }

    if (m_bBoolValue == NiInterpolator_INVALID_BOOL)
    {
        bValue = false;
        return false;
    }

    bValue = (m_bBoolValue != 0);
    m_fLastTime = fTime;
    return true;
}
