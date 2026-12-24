// Functions of Havok/animation/animation/classes/reflections/hkaSkeletonMapperDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419b3e90
namespace ns_cleanupLoadedObjecthkaSkeletonMapperDataSimpleMapping {
// src: PC_PDB_2019 0x1419b3e90
// Cleanup callback for a loaded hkaSkeletonMapperData partition mapping range.
// The loaded object owns nothing that needs releasing here, so the body is empty.
void cleanupLoadedObjecthkaSkeletonMapperDataPartitionMappingRange(void*) {}
}   // namespace ns_cleanupLoadedObjecthkaSkeletonMapperDataSimpleMapping

// @f4 0x1419b3ea0
namespace ns_cleanupLoadedObjecthkaSkeletonMapperDataChainMapping {
void cleanupLoadedObjecthkaSkeletonMapperDataChainMapping()
{
}
}   // namespace ns_cleanupLoadedObjecthkaSkeletonMapperDataChainMapping

// @f4 0x1419b3eb0
namespace ns_cleanupLoadedObjecthkaSkeletonMapperDataPartitionMappingRange {
// Nothing to unload for a skeleton mapper partition mapping range.
// src: PC_PDB_2019 0x1419b3eb0
void cleanupLoadedObjecthkaSkeletonMapperDataPartitionMappingRange()
{
}
}   // namespace ns_cleanupLoadedObjecthkaSkeletonMapperDataPartitionMappingRange

// @f4 0x1419b3ec0
namespace ns_finishLoadedObjecthkaSkeletonMapperData {
void hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkaSkeletonMapperData(void* object)
{
    if (object != 0)
        hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkaSkeletonMapperData

// @f4 0x1419b3ee0
namespace ns_cleanupLoadedObjecthkaSkeletonMapperData {
void hkaSkeletonMapperData_dtor();

void cleanupLoadedObjecthkaSkeletonMapperData(void)
{
    hkaSkeletonMapperData_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkaSkeletonMapperData

// @f4 0x1419b3ef0
namespace ns_hkaSkeletonMapperData_operator_new {
// src: PC_PDB_2019 0x1419b3ef0  static void* hkaSkeletonMapperData::operator new(unsigned __int64, void* p)
void* hkaSkeletonMapperData_operator_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkaSkeletonMapperData_operator_new

// @f4 0x1419b3f00
namespace ns_hkaSkeletonMapperData_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkaSkeletonMapperData_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xb0));
  }
  return;
}
}   // namespace ns_hkaSkeletonMapperData_operator_delete

// @f4 0x1419b3f40
namespace ns_hkaSkeletonMapperData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaSkeletonMapperData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkaSkeletonMapperData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0xb0);
    }
    return self;
}
}   // namespace ns_hkaSkeletonMapperData_scalar_deleting_dtor

// @f4 0x142ae4d80
namespace ns_init_hkaSkeletonMapperDataChainMappingClass {
extern unsigned char hkaSkeletonMapperData_ChainMappingClass_Members[];
extern unsigned char hkaSkeletonMapperDataChainMappingClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaSkeletonMapperDataChainMappingClass()
{
    hkClass_ctor(hkaSkeletonMapperDataChainMappingClass, "hkaSkeletonMapperDataChainMapping", 0, 112, 0, 0, 0, 0, hkaSkeletonMapperData_ChainMappingClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaSkeletonMapperDataChainMappingClass

// @f4 0x142ae4de0
namespace ns_init_hkaSkeletonMapperDataClass {
extern unsigned char hkaSkeletonMapperData_Default[];
extern unsigned char hkaSkeletonMapperDataEnums[];
extern unsigned char hkaSkeletonMapperDataClass_Members[];
extern unsigned char hkaSkeletonMapperDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkaSkeletonMapperDataClass()
{
    hkClass_ctor(hkaSkeletonMapperDataClass, "hkaSkeletonMapperData", 0, 176, 0, 0, hkaSkeletonMapperDataEnums, 1, hkaSkeletonMapperDataClass_Members, 11, hkaSkeletonMapperData_Default, 0, 0, 2);
}
}   // namespace ns_init_hkaSkeletonMapperDataClass

// @f4 0x142ae4e60
namespace ns_init_hkaSkeletonMapperDataClass_Members {
extern uint64_t hkaSkeletonMapperDataMappingTypeEnum;
extern uint64_t hkaSkeletonMapperDataClass_Members_10_m_enum;

void init_hkaSkeletonMapperDataClass_Members()
{
    hkaSkeletonMapperDataClass_Members_10_m_enum = hkaSkeletonMapperDataMappingTypeEnum;
}
}   // namespace ns_init_hkaSkeletonMapperDataClass_Members

// @f4 0x142ae4e70
namespace ns_init_hkaSkeletonMapperDataPartitionMappingRangeClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkaSkeletonMapperData_PartitionMappingRangeClass_Members[];
extern unsigned char hkaSkeletonMapperDataPartitionMappingRangeClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkaSkeletonMapperDataPartitionMappingRangeClass()
{
    hkClass_ctor(hkaSkeletonMapperDataPartitionMappingRangeClass, "hkaSkeletonMapperDataPartitionMappingRange", 0, 8,
                  0, 0, 0, 0, hkaSkeletonMapperData_PartitionMappingRangeClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaSkeletonMapperDataPartitionMappingRangeClass

// @f4 0x142ae4ed0
namespace ns_init_hkaSkeletonMapperDataSimpleMappingClass {
extern unsigned char hkaSkeletonMapperData_SimpleMappingClass_Members[];
extern unsigned char hkaSkeletonMapperDataSimpleMappingClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaSkeletonMapperDataSimpleMappingClass()
{
    hkClass_ctor(hkaSkeletonMapperDataSimpleMappingClass, "hkaSkeletonMapperDataSimpleMapping", 0, 64, 0, 0, 0, 0, hkaSkeletonMapperData_SimpleMappingClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaSkeletonMapperDataSimpleMappingClass
