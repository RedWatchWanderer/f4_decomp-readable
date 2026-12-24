// Functions of gamebryo/corelibs/nimain/NiFloatsExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141bd1880
namespace ns_NiFloatsExtraData_IsEqual {
// Stand-in layouts for the NiMain base chain; only the members this function
// touches are named, at their recorded offsets. The vtable pointer sits at
// offset 0 of NiObject.
class NiFloatsExtraData : public NiExtraData
{
public:
    unsigned int m_uiSize;      // 0x18  number of stored floats
    float* m_pfValue;           // 0x20  the stored float array

    virtual bool IsEqual(NiObject* pObject);
};

// Compares count and contents of the float array against another extra-data
// object. A null array on only one side is a difference; both null compares
// equal once the counts are equal.
// src: PC_PDB_2019 0x141bd1880
bool NiFloatsExtraData::IsEqual(NiObject* pObject)
{
    NiFloatsExtraData* pkOther = (NiFloatsExtraData*)pObject;
    if (!pkOther)
        return false;

    if (m_uiSize != pkOther->m_uiSize)
        return false;

    if (m_pfValue && !pkOther->m_pfValue)
        return false;

    if (!m_pfValue && pkOther->m_pfValue)
        return false;

    if (m_pfValue)
    {
        for (unsigned int i = 0; i < m_uiSize; i++)
        {
            if (m_pfValue[i] != pkOther->m_pfValue[i])
                return false;
        }
    }
    return true;
}
}   // namespace ns_NiFloatsExtraData_IsEqual
