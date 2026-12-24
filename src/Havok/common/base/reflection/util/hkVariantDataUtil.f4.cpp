// Functions of Havok/common/base/reflection/util/hkVariantDataUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141932bc0
namespace ns_hkVariantDataUtil_newArray_hkTypeInfoRegistry_hkClassMember_Type_hkClass_void_int_int {
class hkClass;
class hkTypeInfoRegistry;

class hkClassMember
{
public:
    enum Type
    {
        TYPE_POINTER = 20,
        TYPE_STRUCT = 25,
        TYPE_VARIANT = 28,
        TYPE_STRINGPTR = 33
    };
};

struct hkVariant
{
    void* m_object;
    const hkClass* m_class;
};

class hkStringPtr
{
public:
    hkStringPtr();

    const char* m_stringAndFlag;
};

class hkVariantDataUtil
{
public:
    static void newArray(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* array, int size, int stride);
    static void newArray(const hkTypeInfoRegistry* infoReg, hkClassMember::Type type, const hkClass* cls, void* array, int size, int stride);
};

// Constructs size elements of a reflected member type in place (pointers and variants zeroed, string pointers
// constructed, structs through their class).
// src: PC_PDB_2019 0x141932bc0
void hkVariantDataUtil::newArray(const hkTypeInfoRegistry* infoReg, hkClassMember::Type type, const hkClass* cls, void* array, int size, int stride)
{
    char* cur = static_cast<char*>(array);
    switch (type)
    {
    case hkClassMember::TYPE_POINTER:
        for (int i = 0; i < size; i++, cur += stride)
            *reinterpret_cast<void**>(cur) = 0;
        break;
    case hkClassMember::TYPE_STRUCT:
        newArray(infoReg, *cls, array, size, stride);
        break;
    case hkClassMember::TYPE_VARIANT:
        for (int i = 0; i < size; i++, cur += stride)
        {
            hkVariant* v = reinterpret_cast<hkVariant*>(cur);
            v->m_class = 0;
            v->m_object = 0;
        }
        break;
    case hkClassMember::TYPE_STRINGPTR:
        for (int i = 0; i < size; i++, cur += stride)
            new (cur) hkStringPtr();
        break;
    default:
        break;
    }
}
}   // namespace ns_hkVariantDataUtil_newArray_hkTypeInfoRegistry_hkClassMember_Type_hkClass_void_int_int
