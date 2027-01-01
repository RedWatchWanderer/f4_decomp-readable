#include "f4_common.h"
#include "MemoryManager.h"

inline void* operator new[](size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

inline void operator delete[](void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

class NiColorA
{
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}

    float r;
    float g;
    float b;
    float a;
};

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

    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    void SetTime(float fTime) { m_fTime = fTime; }

    static bool __cdecl OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned int& uiInsertAt,
                                     unsigned char ucKeySize);

    float m_fTime;
};

class NiColorKey : public NiAnimationKey
{
public:
    void SetColor(const NiColorA& kColor) { m_Color = kColor; }

protected:
    static NiColorA __cdecl GenInterpDefault(float fTime, NiColorKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                                             unsigned char ucKeySize);

    NiColorA m_Color;
};

class NiLinColorKey : public NiColorKey
{
protected:
    static bool __cdecl Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

// src: PC_PDB_2019 0x141c4e740
bool NiLinColorKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiLinColorKey* pkLinColorKeys = static_cast<NiLinColorKey*>(pkKeys);
    unsigned int uiInsertAt;
    if (NiAnimationKey::OkayToInsert(fTime, pkLinColorKeys, uiNumKeys, uiInsertAt, sizeof(NiLinColorKey)))
    {
        NiLinColorKey* pkNewKeys = new NiLinColorKey[uiNumKeys + 1];

        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiLinColorKey);
        memcpy_s(pkNewKeys, uiDestSize, pkLinColorKeys, uiInsertAt * sizeof(NiLinColorKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinColorKey);
            memcpy_s(&pkNewKeys[uiInsertAt + 1], uiDestSize, &pkLinColorKeys[uiInsertAt], uiDestSize);
        }

        NiColorA kColor = NiColorKey::GenInterpDefault(fTime, pkLinColorKeys, LINKEY, uiNumKeys, sizeof(NiLinColorKey));
        NiLinColorKey& kNewKey = pkNewKeys[uiInsertAt];
        kNewKey.SetTime(fTime);
        kNewKey.SetColor(kColor);
        uiNumKeys++;

        delete[] pkLinColorKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}