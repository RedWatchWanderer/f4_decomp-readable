#include "f4_common.h"
#include <string.h>

template <unsigned N>
class BSStaticStringT
{
public:
    char m_pBuffer[24];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(const char* apSrc, size_t auiMaxLen = 0)
    {
        size_t len = auiMaxLen ? auiMaxLen : strlen(apSrc);
        size_t needed = len + 1;
        if (needed > sMaxLen)
        {
            pString = m_pBuffer;
            sMaxLen = N;
            if (needed > N)
            {
                needed = N;
            }
        }
        if (needed <= len)
        {
            len = needed - 1;
        }
        if (!pString)
        {
            return false;
        }
        if (sMaxLen >= 1)
        {
            size_t room = sMaxLen < len ? sMaxLen : len;
            if (apSrc + len > pString && pString + room > apSrc)
            {
                memmove_s(pString, room, apSrc, len);
            }
            else
            {
                memcpy_s(pString, room, apSrc, len);
            }
            pString[len] = 0;
            sLen = static_cast<unsigned short>(len <= 0xffff ? len : 0xffff);
        }
        else
        {
            sLen = 0;
        }
        return true;
    }

    BSStaticStringT& operator=(const char* apSrc)
    {
        Set(apSrc);
        return *this;
    }
};

static inline char HexDigit(int aiValue)
{
    unsigned char nibble = static_cast<unsigned char>(aiValue & 0xf);
    return static_cast<char>(nibble < 10 ? nibble + '0' : nibble + '7');
}

namespace HackingGame
{
    static inline char HexDigit(int aiValue)
    {
        unsigned char nibble = static_cast<unsigned char>(aiValue & 0xf);
        return static_cast<char>(nibble < 10 ? nibble + '0' : nibble + '7');
    }

    template <unsigned N>
    void MakeHexString(unsigned __int64 auiMemAddress, BSStaticStringT<N>& arStringOUT);

    // src: PC_PDB_2019 0x140bd06a0
    template <>
    void MakeHexString<21>(unsigned __int64 auiMemAddress, BSStaticStringT<21>& arStringOUT)
    {
        char tempBuf[7] = "0x";
        for (int i = 0; i < 4; ++i)
        {
            tempBuf[5 - i] = HexDigit(static_cast<int>(auiMemAddress & 0xffff) >> (4 * i));
        }
        tempBuf[6] = 0;
        arStringOUT = tempBuf;
    }
}
