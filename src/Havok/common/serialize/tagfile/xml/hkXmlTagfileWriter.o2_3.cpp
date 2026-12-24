// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1417f0ce0
namespace ns_nameFromType {
extern char lambda_1472f570_operator_call_helper[];

int hkTypeManager_Type_getTupleSize();

struct HavokTypeInfo
{
    int m_type;
    unsigned char pad04[4];
    HavokTypeInfo* m_target;
};

namespace
{

// src: PC_PDB_2019 0x1417f0ce0
const char* nameFromType(const HavokTypeInfo& type)
{
    switch (type.m_type)
    {
    case 1:
        return "void";
    case 2:
        return "byte";
    case 4:
        return "int";
    case 3:
        return "real";
    case 5:
        return "string";
    case 7:
        return "ref";
    case 6:
        return "struct";
    case 9:
        if (type.m_target->m_type != 3)
            return nullptr;
        switch (hkTypeManager_Type_getTupleSize())
        {
        case 4:
            return "vec4";
        case 8:
            return "vec8";
        case 12:
            return "vec12";
        case 16:
            return "vec16";
        default:
            return nullptr;
        }
    default:
        return nullptr;
    }
}

}
}   // namespace ns_nameFromType

// @f4 0x1417f0de0
namespace ns_calcWrapMod {
// src: PC_PDB_2019 0x1417f0de0

namespace
{
    // The member types the XML tagfile writer can be handed.
    enum TagfileType
    {
        TYPE_BOOL = 1,
        TYPE_CHAR,
        TYPE_INT8,
        TYPE_INT16,
        TYPE_INT32,
        TYPE_INT64,
        TYPE_REAL
    };

    // How many values of a type fit on one line before the writer wraps.
    int calcWrapMod(const TagfileType& type)
    {
        switch (type)
        {
        case TYPE_BOOL:
            return 32;
        case TYPE_CHAR:
            return 16;
        case TYPE_INT8:
            return 8;
        case TYPE_INT16:
            return 8;
        case TYPE_INT32:
            return 1;
        case TYPE_INT64:
            return -1;
        case TYPE_REAL:
            return 1;
        }

        return 1;
    }
}
}   // namespace ns_calcWrapMod
