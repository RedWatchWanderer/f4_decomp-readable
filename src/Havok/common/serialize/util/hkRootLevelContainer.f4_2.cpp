// Functions of Havok/common/serialize/util/hkRootLevelContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141748d10
namespace ns_hkRootLevelContainer_NamedVariant_ctor_char_hkVariant {
struct hkVariant;

extern "C" void hkStringPtr_ctor_void(void* string);
extern "C" void hkStringPtr_operator_assign_char(void* string, const char* value);
extern "C" void hkRefVariant_ctor(void* variant, const hkVariant* value);
extern "C" const hkClass* hkRefVariant_getClass(const void* variant);
extern "C" const char* hkClass_getName(const hkClass* klass);

struct StringPtrStorage
{
    const char* m_stringAndFlag;

    StringPtrStorage()
    {
        hkStringPtr_ctor_void(this);
    }

    StringPtrStorage& operator=(const char* value)
    {
        hkStringPtr_operator_assign_char(this, value);
        return *this;
    }
};

struct RefVariantStorage
{
    void* m_object;

    RefVariantStorage() : m_object(0) {}
    RefVariantStorage(const hkVariant& value)
    {
        hkRefVariant_ctor(this, &value);
    }
    RefVariantStorage& operator=(const RefVariantStorage& other)
    {
        if (this != &other)
        {
            hkReferencedObject* object = static_cast<hkReferencedObject*>(other.m_object);
            if (object)
                object->addReference();
            hkReferencedObject* oldObject = static_cast<hkReferencedObject*>(m_object);
            if (oldObject)
                oldObject->removeReference();
            m_object = object;
        }
        return *this;
    }
    ~RefVariantStorage()
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(m_object);
        if (object)
            object->removeReference();
    }
    const hkClass* getClass() const
    {
        return hkRefVariant_getClass(this);
    }
};

// src: PC_PDB_2019 0x141748d10
namespace hkRootLevelContainer
{
    class NamedVariant
    {
    public:
        StringPtrStorage m_name;
        StringPtrStorage m_className;
        RefVariantStorage m_variant;

        NamedVariant(const char* name, const hkVariant& value);
    };
}

// src: PC_PDB_2019 0x141748d10
hkRootLevelContainer::NamedVariant::NamedVariant(const char* name, const hkVariant& value)
{
    m_name = name;
    m_variant = value;
    m_className = m_variant.getClass() ? hkClass_getName(m_variant.getClass()) : 0;
}
}   // namespace ns_hkRootLevelContainer_NamedVariant_ctor_char_hkVariant

// @f4 0x141748e80
namespace ns_hkRootLevelContainer_NamedVariant_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141748e80 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

namespace hkRootLevelContainer {
class NamedVariant
{
public:
    NamedVariant(hkFinishLoadedObjectFlag);

    hkStringPtr m_name;   // 00
    hkStringPtr m_className;   // 08
    uint8_t m_variant[0x8];   // 10 hkRefVariant
};
}


hkRootLevelContainer::NamedVariant::NamedVariant(hkFinishLoadedObjectFlag f)
    : m_name(f), m_className(f)
{
}
}   // namespace ns_hkRootLevelContainer_NamedVariant_ctor_hkFinishLoadedObjectFlag
