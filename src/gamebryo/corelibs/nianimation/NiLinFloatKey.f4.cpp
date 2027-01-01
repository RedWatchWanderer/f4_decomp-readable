// Functions of gamebryo/corelibs/nianimation/NiLinFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "types/NiStream.h"

// @f4 0x141c4eb60  gamebryo/corelibs/nianimation/NiLinFloatKey.cpp:128
namespace ns_NiLinFloatKey_CreateFromStream {
class NiAnimationKey
{
public:
    float m_fTime;
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() throw() {}
};

class NiFloatKey : public NiAnimationKey
{
public:
    float m_fValue;
    NiFloatKey() : NiAnimationKey() {}
protected:
    void LoadBinary(NiStream& stream);
};

class NiLinFloatKey : public NiFloatKey
{
public:
    static void* operator new[](size_t uiSize)
    {
        return MemoryManager::Instance().Allocate(uiSize, 0, false);
    }

protected:
    // src: PC_PDB_2019 0x141c4eb60
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
};

NiAnimationKey* NiLinFloatKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiLinFloatKey* pkLinFloatKeys = new NiLinFloatKey[uiNumKeys];
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        pkLinFloatKeys[i].LoadBinary(stream);
    return pkLinFloatKeys;
}
}   // namespace ns_NiLinFloatKey_CreateFromStream

// @f4 0x141c4ece0  gamebryo/corelibs/nianimation/NiLinFloatKey.cpp:72
// src: PDB 1.10.155 name NiLinFloatKey::CreateArray.

struct Elem {
    void* operator new[](size_t bytes)
    {
        return MemoryManager::Instance().Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[1];

    Elem() : value(0xbf800000U) {}
    ~Elem() {}
};

// Allocates an array of 8-byte elements initialized to -1.0f using MemoryManager.
Elem* NiLinFloatKey_CreateArray(uint32_t count)
{
    return new Elem[count];
}

// @f4 0x141c4ede0  gamebryo/corelibs/nianimation/NiLinFloatKey.cpp:84
namespace ns_NiLinFloatKey_Insert {
// src: PC_PDB_2019 0x141c4ede0
// NiLinFloatKey::Insert: inserts a linear float key at fTime, growing the key array by one and filling the new key
// with the default interpolated value.

// Gamebryo's checked memcpy.  src: PC_PDB_2019
inline void NiMemcpy(void* pvDest, size_t uiDestSize, const void* pvSrc, size_t uiCount)
{
    memcpy_s(pvDest, uiDestSize, pvSrc, uiCount);
}

// src: PC_PDB_2019
class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };

    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    static void* operator new[](unsigned __int64 uiSize)
    {
        return MemoryManager::Instance().Allocate(uiSize, 0, false);
    }
    static void operator delete[](void* pvMem)
    {
        MemoryManager::Instance().Deallocate(pvMem, false);
    }

    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
        unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;
};

// src: PC_PDB_2019
class NiFloatKey : public NiAnimationKey {
public:
    NiFloatKey() {}

    void SetValue(float fValue) { m_fValue = fValue; }

    float m_fValue;

protected:
    static float GenInterpDefault(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned char ucSize);
};

// src: PC_PDB_2019
class NiLinFloatKey : public NiFloatKey {
protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

bool NiLinFloatKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiLinFloatKey* pkLinFloatKeys = (NiLinFloatKey*)pkKeys;
    unsigned int uiInsertAt = 0;
    if (OkayToInsert(fTime, pkLinFloatKeys, uiNumKeys, uiInsertAt, sizeof(NiLinFloatKey)))
    {
        NiLinFloatKey* pkNewKeys = new NiLinFloatKey[uiNumKeys + 1];
        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiLinFloatKey);
        NiMemcpy(pkNewKeys, uiDestSize, pkLinFloatKeys, uiInsertAt * sizeof(NiLinFloatKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinFloatKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], uiDestSize, &pkLinFloatKeys[uiInsertAt], uiDestSize);
        }

        float f = GenInterpDefault(fTime, pkLinFloatKeys, LINKEY, uiNumKeys, sizeof(NiLinFloatKey));

        NiLinFloatKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->SetValue(f);

        uiNumKeys++;
        delete[] pkLinFloatKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}
}   // namespace ns_NiLinFloatKey_Insert
