// Functions of gamebryo/corelibs/nianimation/NiLinPosKey in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "NiPoint3.h"

// @f4 0x141c4f150  gamebryo/corelibs/nianimation/NiLinPosKey.cpp:139
namespace ns_NiLinPosKey_CreateFromStream {
// src: PC_PDB_2019 0x141c4f150
// NiLinPosKey::CreateFromStream: stream factory for linear position keys; allocates the key array and lets each key
// load itself from the stream.

class NiStream;

// src: PC_PDB_2019
class NiAnimationKey {
public:
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    static void* operator new[](unsigned __int64 uiSize)
    {
        return MemoryManager::Instance().Allocate(uiSize, 0, false);
    }
    static void operator delete[](void*) {}

    float m_fTime;
};

// src: PC_PDB_2019
class NiPosKey : public NiAnimationKey {
public:
    float m_Pos[3];

protected:
    void LoadBinary(NiStream& stream);
};

// src: PC_PDB_2019
class NiLinPosKey : public NiPosKey {
public:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
};

NiAnimationKey* NiLinPosKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiLinPosKey* pkLinPosKeys = new NiLinPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
        pkLinPosKeys[ui].LoadBinary(stream);
    return pkLinPosKeys;
}
}   // namespace ns_NiLinPosKey_CreateFromStream

// @f4 0x141c4f2d0  gamebryo/corelibs/nianimation/NiLinPosKey.cpp:52
// src: PDB 1.10.155 name NiLinPosKey::CreateArray.

struct Elem {
    void* operator new[](size_t bytes)
    {
        return MemoryManager::Instance().Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[3];

    Elem() : value(0xbf800000U) {}
    ~Elem() {}
};

// Allocates an array of 16-byte elements initialized to -1.0f using MemoryManager.
Elem* NiLinPosKey_CreateArray(uint32_t count)
{
    return new Elem[count];
}

// @f4 0x141c4f3d0  gamebryo/corelibs/nianimation/NiLinPosKey.cpp:95
namespace ns_NiLinPosKey_Insert {
// src: PC_PDB_2019 0x141c4f3d0
// NiLinPosKey::Insert: inserts a linear position key at fTime, growing the key array by one and filling the new key
// with the default interpolated position.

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
class NiPosKey : public NiAnimationKey {
public:
    NiPosKey() {}

    void SetPos(const NiPoint3& kPos) { m_Pos = kPos; }

    NiPoint3 m_Pos;

protected:
    static NiPoint3 GenInterpDefault(float fTime, NiPosKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned char ucSize);
};

// src: PC_PDB_2019
class NiLinPosKey : public NiPosKey {
protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

bool NiLinPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiLinPosKey* pkLinPosKeys = (NiLinPosKey*)pkKeys;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkLinPosKeys, uiNumKeys, uiInsertAt, sizeof(NiLinPosKey)))
    {
        NiLinPosKey* pkNewKeys = new NiLinPosKey[uiNumKeys + 1];
        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiLinPosKey);
        NiMemcpy(pkNewKeys, uiDestSize, pkLinPosKeys, uiInsertAt * sizeof(NiLinPosKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinPosKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], uiDestSize, &pkLinPosKeys[uiInsertAt], uiDestSize);
        }

        NiPoint3 kPt = GenInterpDefault(fTime, pkLinPosKeys, LINKEY, uiNumKeys, sizeof(NiLinPosKey));

        NiLinPosKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->SetPos(kPt);

        uiNumKeys++;
        delete[] pkLinPosKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}
}   // namespace ns_NiLinPosKey_Insert
