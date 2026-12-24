// Functions of shared/facegen/BSFaceGenModelMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1406800f0
namespace ns_BSFaceGenModelMap_GetAt_char_BSFaceGenModel {
// BSFaceGenModelMap::GetAt (0x1406800f0): finds a cached face model by name and marks it used.

// A key string built for the lookup through the engine's BSFixedString constructor and destructor.
class KeyString : public BSFixedString
{
public:
    KeyString() {}
    ~KeyString() { BSFixedString_dtor(); }

    KeyString* BSFixedString_ctor_char(const char* apString);   // BSFixedString::BSFixedString(const char*), returns this
    void BSFixedString_dtor();                       // BSFixedString::~BSFixedString()
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile unsigned int uiWriterThread;
    volatile unsigned int uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& rhs)
    {
        T* pOld = m_pObject;
        if (pOld != rhs.m_pObject)
        {
            T* pNew = rhs.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


class BSFaceGenModel : public NiRefObject
{
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTScatterTable
{
public:
    typedef BSTScatterTableEntry<Key, Value> entry_type;

    __forceinline entry_type* FindImpl(const Key& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetValue(const Key& kKey, Value& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class BSFaceGenModelMap
{
public:
    // a map entry: the model, and when it was last handed out
    class Entry : public NiRefObject
    {
    public:
        NiPointer<BSFaceGenModel> spModel;          // 10
        volatile __int64 iLastAccessTime;           // 18

        void Touch() { _InterlockedCompareExchange64(&iLastAccessTime, GetTickCount64(), iLastAccessTime); }
    };

    virtual ~BSFaceGenModelMap();

    bool GetAt(const char* apcKey, NiPointer<BSFaceGenModel>& aspModel);
    __forceinline bool GetEntry(const BSFixedString& kName, NiPointer<Entry>& rspEntry) const
    {
        BSAutoReadLock kLocker(&Lock);
        return Map.GetValue(kName, rspEntry);
    }

    BSTScatterTable<BSFixedString, NiPointer<Entry> > Map;      // 08
    mutable BSReadWriteLock Lock;                               // 30
    bool bHasFaceGenData;                                       // 38
};

// src: PC_PDB_2019 0x1406800f0
bool BSFaceGenModelMap::GetAt(const char* apcKey, NiPointer<BSFaceGenModel>& aspModel)
{
    bool bResult = false;
    if (apcKey && *apcKey)
    {
        NiPointer<Entry> spEntry;
        bool bFound;
        {
            KeyString kKey;
            bFound = GetEntry(*kKey.BSFixedString_ctor_char(apcKey), spEntry);
        }
        if (bFound)
        {
            spEntry->Touch();
            aspModel = spEntry->spModel;
            bHasFaceGenData = true;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSFaceGenModelMap_GetAt_char_BSFaceGenModel
