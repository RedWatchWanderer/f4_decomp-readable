// Functions of Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8a60
namespace ns_hkbAiControlControlDataBlendable_staticClass {
extern unsigned char hkbAiControlControlDataBlendableClass[];

void* hkbAiControlControlDataBlendable_staticClass()
{
    return hkbAiControlControlDataBlendableClass;
}
}   // namespace ns_hkbAiControlControlDataBlendable_staticClass

// @f4 0x141de8a70
namespace ns_hkbAiControlControlDataNonBlendable_staticClass {
extern unsigned char hkbAiControlControlDataNonBlendableClass[];

void* hkbAiControlControlDataNonBlendable_staticClass()
{
    return hkbAiControlControlDataNonBlendableClass;
}
}   // namespace ns_hkbAiControlControlDataNonBlendable_staticClass

// @f4 0x141de8a80
namespace ns_hkbAiControlControlData_staticClass {
extern unsigned char hkbAiControlControlDataClass[];

void* hkbAiControlControlData_staticClass()
{
    return hkbAiControlControlDataClass;
}
}   // namespace ns_hkbAiControlControlData_staticClass

// @f4 0x141de8a90
namespace ns_finishLoadedObjecthkbAiControlControlData {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbAiControlControlData() {
}
}   // namespace ns_finishLoadedObjecthkbAiControlControlData

// @f4 0x141de8aa0
namespace ns_cleanupLoadedObjecthkbAiControlControlData {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbAiControlControlData() {
}
}   // namespace ns_cleanupLoadedObjecthkbAiControlControlData

// @f4 0x141de8ab0
namespace ns_finishLoadedObjecthkbAiControlControlDataBlendable {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbAiControlControlDataBlendable() {
}
}   // namespace ns_finishLoadedObjecthkbAiControlControlDataBlendable

// @f4 0x141de8ac0
namespace ns_cleanupLoadedObjecthkbAiControlControlDataBlendable {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbAiControlControlDataBlendable() {
}
}   // namespace ns_cleanupLoadedObjecthkbAiControlControlDataBlendable

// @f4 0x141de8ad0
namespace ns_finishLoadedObjecthkbAiControlControlDataNonBlendable {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbAiControlControlDataNonBlendable() {
}
}   // namespace ns_finishLoadedObjecthkbAiControlControlDataNonBlendable

// @f4 0x141de8ae0
namespace ns_cleanupLoadedObjecthkbAiControlControlDataNonBlendable {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbAiControlControlDataNonBlendable() {
}
}   // namespace ns_cleanupLoadedObjecthkbAiControlControlDataNonBlendable

// @f4 0x141de8af0
namespace ns_hkbAiControlControlData_ctor {
// src: PC_PDB_2019 0x141de8af0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbAiControlControlDataNonBlendable {
public:
    hkbAiControlControlDataNonBlendable(class hkFinishLoadedObjectFlag);
};

hkbAiControlControlDataNonBlendable::hkbAiControlControlDataNonBlendable(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkbAiControlControlData_ctor

// @f4 0x141de8b00
namespace ns_hkbAiControlControlDataBlendable_ctor {
// src: PC_PDB_2019 0x141de8b00
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbAiControlControlDataBlendable {
public:
    hkbAiControlControlDataBlendable(class hkFinishLoadedObjectFlag);
};

hkbAiControlControlDataBlendable::hkbAiControlControlDataBlendable(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkbAiControlControlDataBlendable_ctor

// @f4 0x141de8b10
namespace ns_hkbAiControlControlDataNonBlendable_ctor {
struct Obj
{
    void* hkbAiControlControlDataNonBlendable_ctor();
};

void* Obj::hkbAiControlControlDataNonBlendable_ctor()
{
    return this;
}
}   // namespace ns_hkbAiControlControlDataNonBlendable_ctor

// @f4 0x141de8b20
namespace ns_hkbAiControlControlData_operator_new {
class hkbAiControlControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbAiControlControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbAiControlControlData_operator_new

// @f4 0x141de8b30
namespace ns_hkbAiControlControlDataBlendable_operator_new {
// src: PC_PDB_2019 0x141de8b30
class hkbAiControlControlDataNonBlendable {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbAiControlControlDataNonBlendable::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbAiControlControlDataBlendable_operator_new

// @f4 0x141de8b40
namespace ns_hkbAiControlControlDataNonBlendable_operator_new {
void* hkbAiControlControlDataNonBlendable_operator_new(__int64, void* p)
{
    return p;
}
}   // namespace ns_hkbAiControlControlDataNonBlendable_operator_new

// @f4 0x142b00770
namespace ns_init_hkbAiControlControlDataBlendableClass {
extern unsigned char hkbAiControlControlDataBlendable_Default[];
extern unsigned char hkbAiControlControlDataBlendableClass_Members[];
extern unsigned char hkbAiControlControlDataBlendableClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbAiControlControlDataBlendableClass()
{
    hkClass_ctor(hkbAiControlControlDataBlendableClass, "hkbAiControlControlDataBlendable", 0, 8, 0, 0, 0, 0, hkbAiControlControlDataBlendableClass_Members, 2, hkbAiControlControlDataBlendable_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbAiControlControlDataBlendableClass

// @f4 0x142b007e0
namespace ns_init_hkbAiControlControlDataClass {
extern "C" char hkbAiControlControlDataClass_Members[];
extern "C" char hkbAiControlControlDataClass[];

extern "C" void* hkClass_ctor(void* dest, const char* name, void* ptr, int flags,
                               int64_t a5, int a6, int64_t a7, int a8, void* a9,
                               int a10, int64_t a11, int64_t a12, int a13, int a14);

// src: STRING "hkbAiControlControlData" -- registers the AI control behavior data type.
void registerHkbAiControlControlData() {
    hkClass_ctor(hkbAiControlControlDataClass, "hkbAiControlControlData", nullptr, 12,
                  0, 0, 0, 0, hkbAiControlControlDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbAiControlControlDataClass

// @f4 0x142b00840
namespace ns_init_hkbAiControlControlDataNonBlendableClass {
extern const char hkbAiControlControlDataNonBlendableClass_Members[];
extern unsigned char hkbAiControlControlDataNonBlendable_Default[];
extern unsigned char hkbAiControlControlDataNonBlendableClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, void*, int64_t, int, int);

void init_hkbAiControlControlDataNonBlendableClass()
{
    hkClass_ctor(hkbAiControlControlDataNonBlendableClass, "hkbAiControlControlDataNonBlendable", 0, 4, 0, 0, 0, 0, hkbAiControlControlDataNonBlendableClass_Members, 2, hkbAiControlControlDataNonBlendable_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbAiControlControlDataNonBlendableClass
