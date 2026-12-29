// Functions of Havok/common/serialize/version/hkVersionUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1417f9e30
namespace ns_hkVersionUtil_getCurrentVersion {
const char* hkVersionUtil_getCurrentVersion()
{
    return "hk_2014.1.0-r1";
}
}   // namespace ns_hkVersionUtil_getCurrentVersion

// @f4 0x1417f9e40
namespace ns_hkVersionUtil_renameMember {
struct Range {
    uint8_t data[0x10];
};

void hkClassMemberAccessor_ctor_hkVariant(Range* out, uint64_t first, uint64_t second);
uint8_t* hkClassMemberAccessor_isOk(Range* range, uint8_t* out);
void* hkClassMemberAccessor_getClassMember(Range* range);
int hkClassMember_getSizeInBytes(void* value);
void* hkClassMemberAccessor_asRaw(Range* range);
void hkString_memCpy(void* second, void* first, int mode);

void hkVersionUtil_renameMember(uint64_t oldObj, uint64_t oldName, uint64_t newObj, uint64_t newName)
{
    Range rangeA;
    Range rangeB;
    uint8_t flag;

    hkClassMemberAccessor_ctor_hkVariant(&rangeA, oldObj, oldName);
    hkClassMemberAccessor_ctor_hkVariant(&rangeB, newObj, newName);

    if (!*hkClassMemberAccessor_isOk(&rangeA, &flag))
        return;
    if (!*hkClassMemberAccessor_isOk(&rangeB, &flag))
        return;

    int mode = hkClassMember_getSizeInBytes(hkClassMemberAccessor_getClassMember(&rangeB));
    void* first = hkClassMemberAccessor_asRaw(&rangeA);
    void* second = hkClassMemberAccessor_asRaw(&rangeB);
    hkString_memCpy(second, first, mode);
}
}   // namespace ns_hkVersionUtil_renameMember

// @f4 0x1417fa070
namespace ns_hkPointerMap_hkClass_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkClass_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_hkClass_int_hkContainerHeapAllocator_dtor
