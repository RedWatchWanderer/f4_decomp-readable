// Functions of bsanimation/BShkFloatController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x1416e6ee0
namespace ns_BShkFloatController_GetRawValue {
struct FloatValueTable {
    uint8_t pad00[0x62];
    int16_t count;
    int16_t valuesOffset;
};

struct FloatValueContext {
    const FloatValueTable* table;
};

struct FloatController {
    uint8_t pad00[0x8];
    uint32_t valueIndex;
};

float BShkFloatController_GetRawValue(const FloatController* controller, const FloatValueContext* context) {
    const FloatValueTable* table = context->table;
    if (controller->valueIndex < static_cast<uint32_t>(table->count)) {
        const float* values = reinterpret_cast<const float*>(
            reinterpret_cast<const char*>(table) + table->valuesOffset);
        return values[controller->valueIndex];
    }
    return 0.0f;
}
}   // namespace ns_BShkFloatController_GetRawValue

// @f4 0x1416e6f10
namespace ns_hkbGeneratorOutput_accessTrackHeader {
// src: reasoned; a 16-byte element
struct Element {
    void* unk[2];
};

struct Array {
    Element* elements;  // 00
};

// src: reasoned; address of element i + 1 (the first element is a header). Name unknown.
Element* hkbGeneratorOutput_accessTrackHeader(const Array* array, int i)
{
    return array->elements + i + 1;
}
}   // namespace ns_hkbGeneratorOutput_accessTrackHeader

// @f4 0x1416e6f20
namespace ns_hkbGeneratorOutput_getTrackDataReal {
// src: reasoned; a 16-byte directory entry whose +4 field is a byte offset from the block start
struct Entry {
    int unk00;       // 00
    short offset;    // 04
    short unk06;     // 06
    void* unk08;     // 08
};

// src: reasoned layout: a 16-byte header, then the entries
struct Block {
    void* unk00;                   // 00
    void* unk08;                   // 08
    Entry entries[1];    // 10
};

struct Handle {
    Block* block;  // 00
};

// src: reasoned; the address entry i points at inside the block. Name unknown.
char* hkbGeneratorOutput_getTrackDataReal(const Handle* handle, int i)
{
    Block* block = handle->block;
    return (char*)block + block->entries[i].offset;
}
}   // namespace ns_hkbGeneratorOutput_getTrackDataReal
