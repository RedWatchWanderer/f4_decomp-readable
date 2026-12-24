// Functions of Havok/common/serialize/util/hkStructureLayout in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417fa130
namespace ns_computeMemberSize {
// Havok: the size in bytes of one class member under a target platform's layout rules.

// src: PC_PDB_2019 (class name)
class hkClass {
public:
    // src: PC_PDB_2019 0x1414ffa80
    int getObjectSize() const;
};

// src: PC_PDB_2019 (class name)
class hkClassMember {
public:
    // src: Havok SDK (enum hkClassMember::Type)
    enum Type {
        TYPE_VOID,
        TYPE_BOOL,
        TYPE_CHAR,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_INT64,
        TYPE_UINT64,
        TYPE_REAL,
        TYPE_VECTOR4,
        TYPE_QUATERNION,
        TYPE_MATRIX3,
        TYPE_ROTATION,
        TYPE_QSTRANSFORM,
        TYPE_MATRIX4,
        TYPE_TRANSFORM,
        TYPE_ZERO,
        TYPE_POINTER,
        TYPE_FUNCTIONPOINTER,
        TYPE_ARRAY,
        TYPE_INPLACEARRAY,
        TYPE_ENUM,
        TYPE_STRUCT,
        TYPE_SIMPLEARRAY,
        TYPE_HOMOGENEOUSARRAY,
        TYPE_VARIANT,
        TYPE_CSTRING,
        TYPE_ULONG,
        TYPE_FLAGS,
        TYPE_HALF,
        TYPE_STRINGPTR,
        TYPE_RELARRAY,
        TYPE_MAX
    };

    // src: PC_PDB_2019 0x1417c4730
    int getSizeInBytes() const;
    // src: PC_PDB_2019 0x1417c4ce0
    int getCstyleArraySize() const;

    // src: Havok SDK
    Type getSubType() const { return static_cast<Type>(m_subtype); }

    const char* m_name;     // src: Havok SDK
    const hkClass* m_class; // src: Havok SDK
    void* m_enum;           // src: Havok SDK
    uint8_t m_type;         // src: Havok SDK
    uint8_t m_subtype;      // src: Havok SDK
    int16_t m_cArraySize;   // src: Havok SDK
    uint16_t m_flags;       // src: Havok SDK
    uint16_t m_offset;      // src: Havok SDK
    const void* m_attributes;  // src: Havok SDK
};

// The struct class of a struct member (hkClassMember::getStructClass in the Havok SDK).
const hkClass& hkClassMember_getStructClass(const hkClassMember* member);

// src: PC_PDB_2019 (class name)
class hkStructureLayout {
public:
    // src: Havok SDK
    struct LayoutRules {
        uint8_t m_bytesInPointer;
        uint8_t m_littleEndian;
        uint8_t m_reusePaddingOptimization;
        uint8_t m_emptyBaseClassOptimization;
    };
};

// src: PC_PDB_2019 (class name)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;  // src: Havok SDK
    int16_t m_referenceCount;    // src: Havok SDK
};

class hkStreamWriter;

// src: PC_PDB_2019 (class name)
class hkOstream : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x14174d030
    hkOstream& operator<<(const char* text);

    hkStreamWriter* m_writer;  // src: Havok SDK
};

// src: PC_PDB_2019 (class name)
class hkErrStream : public hkOstream {
public:
    // src: PC_PDB_2019 0x1416de070
    hkErrStream(void* buffer, int bufferSize);
    // src: PC_PDB_2019 0x1416de130
    virtual ~hkErrStream();
};

// src: PC_PDB_2019 (class name)
class hkError {
public:
    // src: PC_PDB_2019 0x1416de030
    static int messageError(int id, const char* description, const char* file, int line);
};

// src: a string in the executable ("structureLayout::getMemberSize()")
int getMemberSize(const hkClassMember& member, const hkStructureLayout::LayoutRules& rules, hkClassMember::Type type)
{
    int size = 0;
    switch (type) {
        case hkClassMember::TYPE_BOOL:
        case hkClassMember::TYPE_CHAR:
        case hkClassMember::TYPE_INT8:
        case hkClassMember::TYPE_UINT8:
        case hkClassMember::TYPE_INT16:
        case hkClassMember::TYPE_UINT16:
        case hkClassMember::TYPE_INT32:
        case hkClassMember::TYPE_UINT32:
        case hkClassMember::TYPE_INT64:
        case hkClassMember::TYPE_UINT64:
        case hkClassMember::TYPE_REAL:
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
        case hkClassMember::TYPE_ENUM:
        case hkClassMember::TYPE_FLAGS:
        case hkClassMember::TYPE_HALF:
            size = member.getSizeInBytes();
            break;
        case hkClassMember::TYPE_POINTER:
        case hkClassMember::TYPE_FUNCTIONPOINTER:
        case hkClassMember::TYPE_CSTRING:
        case hkClassMember::TYPE_ULONG:
        case hkClassMember::TYPE_STRINGPTR:
            size = rules.m_bytesInPointer;
            size *= member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
            break;
        case hkClassMember::TYPE_VARIANT:
            size = 2 * rules.m_bytesInPointer;
            break;
        case hkClassMember::TYPE_RELARRAY:
            size = sizeof(int);
            break;
        case hkClassMember::TYPE_ARRAY:
            size = sizeof(int);
            // the capacity, then the pointer and size of a simple array
        case hkClassMember::TYPE_SIMPLEARRAY:
            size += rules.m_bytesInPointer + sizeof(int);
            break;
        case hkClassMember::TYPE_STRUCT:
            size = hkClassMember_getStructClass(&member).getObjectSize();
            size *= member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
            break;
        case hkClassMember::TYPE_ZERO:
            size = getMemberSize(member, rules, member.getSubType());
            break;
        case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            size = 2 * rules.m_bytesInPointer + sizeof(int);
            break;
        case hkClassMember::TYPE_INPLACEARRAY:
            break;
        default: {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unknown class member type in structureLayout::getMemberSize().";
            if (hkError::messageError(0x50a18b58, assertBuf, "Util\\hkStructureLayout.cpp", 211)) {
                __debugbreak();
            }
            break;
        }
    }
    return size;
}
}   // namespace ns_computeMemberSize
