// Functions of Havok/common/base/reflection/hkClassMember in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <algorithm>

// @f4 0x1417c5180
namespace ns_hkClassMember_getClassMemberTypeProperties {
// src: PC_PDB_2019 0x1417c5180

class hkClassMember {
public:
    enum Type {
        TYPE_VOID = 0
    };

    struct TypeProperties {
        unsigned char m_type;
        char m_pad[7];
        const char* m_name;
        short m_size;
        short m_align;
    };

    static TypeProperties const& getClassMemberTypeProperties(Type type);
};

extern hkClassMember::TypeProperties ClassMemberProperties[];

hkClassMember::TypeProperties const& hkClassMember::getClassMemberTypeProperties(Type type) {
    return ClassMemberProperties[type];
}
}   // namespace ns_hkClassMember_getClassMemberTypeProperties

// @f4 0x1417c51a0
namespace ns_isSimpleType {
// src: PC_PDB_2019 0x1417c51a0
bool isSimpleType(int type)
{
    return type == 0 || type == 1 || type == 2 || type == 3 || type == 4 ||
           type == 5 || type == 6 || type == 7 || type == 8 || type == 9 ||
           type == 10 || type == 11 || type == 12 || type == 13 || type == 14 ||
           type == 15 || type == 16 || type == 17 || type == 18 || type == 19 ||
           type == 28 || type == 29 || type == 30 || type == 32 || type == 33;
}
}   // namespace ns_isSimpleType

// @f4 0x1417c51d0
namespace ns_getSimpleTypeName {
extern void* ClassMemberProperties;
void hkStringBuf_operator_assign_char(void* buffer, void* name);
void hkStringBuf_printf(void* buffer, const char* format, void* name, int index);

void getSimpleTypeName(int index, int kind, void* buffer)
{
    if (kind == 0)
    {
        void* name = ((void**)&ClassMemberProperties)[index * 3 + 1];
        return hkStringBuf_operator_assign_char(buffer, name);
    }

    void* name = ((void**)&ClassMemberProperties)[index * 3 + 1];
    return hkStringBuf_printf(buffer, "%s[%i]", name, kind);
}
}   // namespace ns_getSimpleTypeName

// @f4 0x1417c5220
namespace ns_hkEnum_hkClassMember_Type_unsigned_char_ctor_hkClassMember_Type {
namespace hkClassMember {
enum Type : int {
    TYPE_VOID,
    TYPE_BOOL,
    TYPE_CHAR,
    TYPE_INT
};
}

// src: PC_PDB_2019 0x1417c5220
struct hkEnumByte {
    unsigned char m_storage;
};

// hkEnum<hkClassMember::Type, unsigned char>::hkEnum(hkClassMember::Type e)
hkEnumByte* hkEnum_hkClassMember_Type_unsigned_char_ctor_hkClassMember_Type(hkEnumByte* self, hkClassMember::Type e) {
    self->m_storage = static_cast<unsigned char>(e);
    return self;
}
}   // namespace ns_hkEnum_hkClassMember_Type_unsigned_char_ctor_hkClassMember_Type

// @f4 0x1417c5230
namespace ns_hkFlags_hkClassMember_FlagValues_unsigned_short_allAreSet {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Flags {
    uint16_t unknown000;
};

bool hkFlags_hkClassMember_FlagValues_unsigned_short_allAreSet(const Flags* object, uint16_t mask)
{
    return (object->unknown000 & mask) == mask;
}
}   // namespace ns_hkFlags_hkClassMember_FlagValues_unsigned_short_allAreSet

// @f4 0x1417c5240
namespace ns_hkFlags_hkClassMember_FlagValues_unsigned_short_anyIsSet {
// Tests a 16-bit flag word against a mask: returns the bits of aMask that are set.
uint32_t hkFlags_hkClassMember_FlagValues_unsigned_short_anyIsSet(const uint16_t* apFlags, uint16_t aMask)
{
    return *apFlags & aMask;
}
}   // namespace ns_hkFlags_hkClassMember_FlagValues_unsigned_short_anyIsSet

// @f4 0x1417c5250
namespace ns_hkClassMember_getFlags {
template<class Enum, class Storage> class hkFlags { public: Storage value; };
class hkClassMember { public:
 enum FlagValues { FLAG_NONE = 0 };
 const char* m_name; const void* m_class; const void* m_enum;
 unsigned char m_type, m_subtype; short m_cArraySize;
 hkFlags<FlagValues,unsigned short> m_flags; unsigned short m_offset;
 const hkFlags<FlagValues,unsigned short>& getFlags() const;
};
// src: PC_PDB_2019 0x1417c5250
const hkFlags<hkClassMember::FlagValues,unsigned short>& hkClassMember::getFlags() const { return m_flags; }
}   // namespace ns_hkClassMember_getFlags
