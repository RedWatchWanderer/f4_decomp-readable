// Functions of gamebryo/corelibs/nimain/NiFrustum in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141bae200
namespace ns_NiFrustum_ctor_bool {
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt18And0And8And10(uint8_t* fields, uint8_t value) {
    fields[24] = value;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    return fields;
}
}   // namespace ns_NiFrustum_ctor_bool

// @f4 0x141bae220
namespace ns_NiFrustum_ctor_float_float_float_float_float_float_bool {
struct Result
{
    float value000;
    float value004;
    float value008;
    float value00c;
    float value010;
    float value014;
    uint8_t value018;
};

Result* NiFrustum_ctor_float_float_float_float_float_float_bool(Result* object, float value000, float value004, float value008, float value00c, float value010, float value014, uint8_t value018)
{
    object->value000 = value000;
    object->value004 = value004;
    object->value008 = value008;
    object->value00c = value00c;
    object->value010 = value010;
    object->value014 = value014;
    object->value018 = value018;
    return object;
}
}   // namespace ns_NiFrustum_ctor_float_float_float_float_float_float_bool
