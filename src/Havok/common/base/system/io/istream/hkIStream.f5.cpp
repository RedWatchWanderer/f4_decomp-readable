// Functions of Havok/common/base/system/io/istream/hkIStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417c9aa0
namespace ns_hkIstream_operator_shr_hkStringBuf {
class hkStreamReader : public hkReferencedObject
{
public:
    virtual int read(void* buf, int nbytes) = 0;
    virtual int readChar();
    virtual int skip(int nbytes);
    virtual int peek(void* buf, int nbytes);
};

class hkIstream : public hkReferencedObject
{
public:
    hkIstream& operator>>(hkStringBuf& str);

    hkRefPtr<hkStreamReader> m_streamReader;
};

void eatWhiteSpace(hkStreamReader& sr);

// src: PC_PDB_2019 0x1417c9aa0
hkIstream& hkIstream::operator>>(hkStringBuf& str)
{
    str.clear();
    hkArray<char>::Temp& arr = str.getArray();
    eatWhiteSpace(*m_streamReader);

    char buf[64];
    while (int n = m_streamReader->peek(buf, sizeof(buf)))
    {
        for (int i = 0; i < n; ++i)
        {
            char c = buf[i];
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
            {
                m_streamReader->skip(i);
                arr.append(buf, i);
                arr.pushBack('\0');
                return *this;
            }
        }
        m_streamReader->skip(n);
        arr.append(buf, n);
    }
    if (arr.getSize() == 0)
    {
        m_streamReader->skip(1);
    }
    arr.pushBack('\0');
    return *this;
}
}   // namespace ns_hkIstream_operator_shr_hkStringBuf
