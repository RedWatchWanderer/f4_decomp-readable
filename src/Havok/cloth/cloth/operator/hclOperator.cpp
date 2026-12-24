// Functions of Havok/cloth/cloth/operator/hclOperator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f7e8b0
namespace ns_hclOperator_spuSupported {
// A one-byte result returned through memory.
struct Result
{
    Result(uint8_t value) : value(value) {}

    uint8_t value;
};

struct Object
{
    Result hclOperator_spuSupported();
};

// Always returns 0.
Result Object::hclOperator_spuSupported()
{
    return Result(0);
}
}   // namespace ns_hclOperator_spuSupported

// @f4 0x141f7e8c0
namespace ns_hclOperator_spuElfsSupported {
class hclOperator;

int hclOperator_spuElfsSupported(const hclOperator*)
{
    return 0;
}
}   // namespace ns_hclOperator_spuElfsSupported

// @f4 0x141f7e8d0
namespace ns_hclOperator_notifyPreExecution {
class hclOperator;

// src: RTTI (slot 6 of hclOperator's vtable, shared with 33 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclOperator_notifyPreExecution(hclOperator* object)
{
}
}   // namespace ns_hclOperator_notifyPreExecution

// @f4 0x141f7e8e0
namespace ns_hclOperator_getStepTempMemorySize {
class hclOperator;

int hclOperator_getStepTempMemorySize(const hclOperator*)
{
    return 0;
}
}   // namespace ns_hclOperator_getStepTempMemorySize

// @f4 0x141f7e8f0
namespace ns_hclOperator_prepareStepTempMemory {
class hclOperator;

int hclOperator_prepareStepTempMemory(const hclOperator*)
{
    return 0;
}
}   // namespace ns_hclOperator_prepareStepTempMemory

// @f4 0x141f7e900
namespace ns_hclOperator_getOperatorTempMemorySize {
class hclOperator;

int hclOperator_getOperatorTempMemorySize(const hclOperator*)
{
    return 0;
}
}   // namespace ns_hclOperator_getOperatorTempMemorySize

// @f4 0x141f7e910
namespace ns_hclOperator_prepareOperatorTempMemory {
class hclOperator;

int hclOperator_prepareOperatorTempMemory(const hclOperator*)
{
    return 0;
}
}   // namespace ns_hclOperator_prepareOperatorTempMemory
