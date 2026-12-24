// Functions of Havok/common/base/classes/reflections/hkRefCountedPropertiesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417b9d90
namespace ns_hkRefCountedProperties_staticClass {
extern unsigned char hkRefCountedPropertiesClass[];

void* hkRefCountedProperties_staticClass()
{
    return hkRefCountedPropertiesClass;
}
}   // namespace ns_hkRefCountedProperties_staticClass

// @f4 0x1417b9da0
namespace ns_hkRefCountedProperties_Entry_staticClass {
extern unsigned char hkRefCountedPropertiesEntryClass[];

void* hkRefCountedProperties_Entry_staticClass()
{
    return hkRefCountedPropertiesEntryClass;
}
}   // namespace ns_hkRefCountedProperties_Entry_staticClass

// @f4 0x1417b9db0
namespace ns_finishLoadedObjecthkRefCountedPropertiesEntry {
// src: PC_PDB_2019 0x1417b9db0
extern "C" void finishLoadedObjecthkRefCountedPropertiesEntry(void* p, bool finishing)
{
}
}   // namespace ns_finishLoadedObjecthkRefCountedPropertiesEntry

// @f4 0x1417b9dc0
namespace ns_cleanupLoadedObjecthkRefCountedPropertiesEntry {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_cleanupLoadedObjecthkRefCountedPropertiesEntry

// @f4 0x1417b9e30
namespace ns_finishLoadedObjecthkRefCountedProperties {
void hkRefCountedProperties_ctor_hkFinishLoadedObjectFlag(void* param);

void finishLoadedObjecthkRefCountedProperties(void* param)
{
    if (param != nullptr)
    {
        hkRefCountedProperties_ctor_hkFinishLoadedObjectFlag(param);
    }
}
}   // namespace ns_finishLoadedObjecthkRefCountedProperties

// @f4 0x1417b9e50
namespace ns_cleanupLoadedObjecthkRefCountedProperties {
void hkRefCountedProperties_dtor();

void cleanupLoadedObjecthkRefCountedProperties(void)
{
    hkRefCountedProperties_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkRefCountedProperties

// @f4 0x1417b9e60
namespace ns_hkRefCountedProperties_Entry_ctor {
// src: PC_PDB_2019 0x1417b9e60
struct hkRefCountedProperties_Entry_ctor
{
    hkRefCountedProperties_Entry_ctor();
};

hkRefCountedProperties_Entry_ctor::hkRefCountedProperties_Entry_ctor()
{
}
}   // namespace ns_hkRefCountedProperties_Entry_ctor

// @f4 0x1417b9e70
namespace ns_hkRefCountedProperties_Entry_operator_new {
// src: PC_PDB_2019 0x1417b9e70  static void* hkRefCountedProperties::Entry::operator new(unsigned __int64, void* p)
void* hkRefCountedProperties_Entry_operator_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkRefCountedProperties_Entry_operator_new

// @f4 0x1417b9e80
namespace ns_hkRefCountedProperties_operator_new_u_int64_void {
// src: PC_PDB_2019 0x1417b9e80  static void* hkRefCountedProperties::operator new(unsigned __int64, void* p)
void* hkRefCountedProperties_operator_new_u_int64_void(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkRefCountedProperties_operator_new_u_int64_void
