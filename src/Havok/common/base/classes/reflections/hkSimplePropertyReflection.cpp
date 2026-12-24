// Functions of Havok/common/base/classes/reflections/hkSimplePropertyReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8ca0
namespace ns_hkSimplePropertyValue_staticClass {
extern unsigned char hkSimplePropertyValueClass[];

void* hkSimplePropertyValue_staticClass()
{
    return hkSimplePropertyValueClass;
}
}   // namespace ns_hkSimplePropertyValue_staticClass

// @f4 0x141de8cb0
namespace ns_hkSimpleProperty_staticClass {
extern unsigned char hkSimplePropertyClass[];

void* hkSimpleProperty_staticClass()
{
    return hkSimplePropertyClass;
}
}   // namespace ns_hkSimpleProperty_staticClass

// @f4 0x141de8cc0
namespace ns_finishLoadedObjecthkSimpleProperty {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSimpleProperty() {
}
}   // namespace ns_finishLoadedObjecthkSimpleProperty

// @f4 0x141de8cd0
namespace ns_cleanupLoadedObjecthkSimpleProperty {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSimpleProperty() {
}
}   // namespace ns_cleanupLoadedObjecthkSimpleProperty

// @f4 0x141de8ce0
namespace ns_cleanupLoadedObjecthkSimplePropertyValue {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSimplePropertyValue() {
}
}   // namespace ns_cleanupLoadedObjecthkSimplePropertyValue

// @f4 0x141de8cf0
namespace ns_hkSimpleProperty_ctor {
struct Obj
{
    void* hkSimpleProperty_ctor();
};

void* Obj::hkSimpleProperty_ctor()
{
    return this;
}
}   // namespace ns_hkSimpleProperty_ctor

// @f4 0x141de8d00
namespace ns_hkSimplePropertyValue_ctor {
class hkSimplePropertyValue {
public:
    hkSimplePropertyValue();
};

hkSimplePropertyValue::hkSimplePropertyValue()
{
}
}   // namespace ns_hkSimplePropertyValue_ctor

// @f4 0x141de8d10
namespace ns_hkSimpleProperty_operator_new {
// src: PC_PDB_2019 0x141de8d10
class hkSimpleProperty {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkSimpleProperty::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkSimpleProperty_operator_new

// @f4 0x142b00b00
namespace ns_init_hkSimplePropertyClass {
extern unsigned char hkSimplePropertyClass_Members[];
extern unsigned char hkSimplePropertyClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkSimplePropertyClass()
{
    hkClass_ctor(hkSimplePropertyClass, "hkSimpleProperty", 0, 16, 0, 0, 0, 0, hkSimplePropertyClass_Members, 3, 0, 0, 0, 2);
}
}   // namespace ns_init_hkSimplePropertyClass

// @f4 0x142b00b70
namespace ns_init_hkSimplePropertyValueClass {
extern unsigned char hkSimplePropertyValueClass_Members[];
extern unsigned char hkSimplePropertyValueClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkSimplePropertyValueClass()
{
    hkClass_ctor(hkSimplePropertyValueClass, "hkSimplePropertyValue", 0, 8, 0, 0, 0, 0, hkSimplePropertyValueClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace ns_init_hkSimplePropertyValueClass
