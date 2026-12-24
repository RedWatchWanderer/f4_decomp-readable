// Functions of gamebryo/corelibs/nimain/NiString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1429745c0
namespace ns_NiString_FromInt {
void NiFree(void* pvMem) throw();
int FormatTextBuffer(char* pcBuffer, size_t stBufferSize, const char* pcFormat, ...);

inline void NiMemcpy(void* pvDest, size_t stDestSize, const void* pvSrc, size_t stCount)
{
    memcpy_s(pvDest, stDestSize, pvSrc, stCount);
}

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const char* pcString)
    {
        m_kHandle = AllocateAndCopy(pcString);
        CalcLength();
    }
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    unsigned int Length() const
    {
        return (unsigned int)(m_kHandle == 0 ? 0 : GetLength(m_kHandle));
    }

    void SetAt(unsigned int ui, char c);
    static NiString FromInt(int iValue);
    void Concatenate(char ch);
    void ToUpper();
    void ToLower();
    NiString GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const;
    NiString Mid(unsigned int uiStart, unsigned int uiCount) const;
    NiString Left(unsigned int uiCount) const;
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHandle Allocate(size_t stCount);
    static StringHandle AllocateAndCopyHandle(StringHandle kHandle);
    static StringHandle AllocateAndCopy(const char* pcStr)
    {
        if (pcStr == 0)
            return 0;
        size_t stLength = strlen(pcStr);
        StringHandle kHandle = Allocate(stLength);
        if (kHandle == 0)
            return 0;
        NiMemcpy(kHandle, stLength + 1, pcStr, stLength + 1);
        GetRealBufferStart(kHandle)->m_cchStringLength = stLength;
        return kHandle;
    }
    static size_t GetRefCount(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_RefCount;
    }
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetRefCount(m_kHandle) > 1) || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(m_kHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    bool Resize(unsigned int uiDelta);
    void SetLength(size_t stLength)
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = stLength;
    }
    size_t GetBufferSize() const
    {
        return m_kHandle ? GetRealBufferStart(m_kHandle)->m_cbBufferSize - sizeof(StringHeader) : 0;
    }
    void CalcLength()
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

inline void NiStrncpy(char* pcDest, size_t stDestSize, const char* pcSrc, size_t stCount)
{
    strncpy_s(pcDest, stDestSize, pcSrc, stCount);
}

// src: PC_PDB_2019 0x1429745c0
NiString NiString::FromInt(int iValue)
{
    char acString[32];
    FormatTextBuffer(acString, 32, "%d", iValue);
    return NiString(acString);
}
}   // namespace ns_NiString_FromInt

// @f4 0x1429763f0
namespace ns_IsTrue {
void NiFree(void* apMemory);

// src: Gamebryo (NiString: a reference-counted string; its StringData header sits before the characters)
class NiString
{
public:
    typedef char* StringHandle;

    struct StringData
    {
        size_t m_cbBufferSize;   // 0x00
        size_t m_RefCount;       // 0x08
        size_t m_cbStringLength; // 0x10
    };

    NiString(const NiString& arString);
    ~NiString() { DecRefCount(m_kHandle); }

    __declspec(noalias) bool ToBool(bool& abValue);

protected:
    static StringData* GetRealBufferStart(const StringHandle& akHandle) { return reinterpret_cast<StringData*>(akHandle - sizeof(StringData)); }

    static void Deallocate(StringHandle& akHandle)
    {
        if (akHandle)
        {
            NiFree(GetRealBufferStart(akHandle));
            akHandle = 0;
        }
    }

    static void DecRefCount(StringHandle& akHandle)
    {
        if (!akHandle)
            return;
        StringData* pData = GetRealBufferStart(akHandle);
        _InterlockedDecrement64(reinterpret_cast<__int64*>(&pData->m_RefCount));
        if (pData->m_RefCount == 0)
            Deallocate(akHandle);
        akHandle = 0;
    }

    StringHandle m_kHandle;
};

// Whether the string reads as true.
// src: PC_PDB_2019 0x1429763f0
bool IsTrue(NiString strStr)
{
    bool bValue = false;
    if (strStr.ToBool(bValue))
        return bValue;
    return false;
}
}   // namespace ns_IsTrue
