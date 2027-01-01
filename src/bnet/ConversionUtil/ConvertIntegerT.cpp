// Functions of bnet/ConversionUtil/ConvertIntegerT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <utility>

// @f4 0x1426de910
union Status {
    struct { uint32_t code; uint32_t sub; };
    uint64_t raw;
};

struct Json {
    const char* name;           // 0x00
    void* node;                 // 0x08
    Status* status;   // 0x10
    void* log;                  // 0x18
};

int bnet_ElementNode_GetInteger(void* node, const char* key, uint64_t extra);
void bnet_impl_detail_FixedString_format_512_0(void* log, const char* fmt, const char* a, const char* b);


bool bnet_ConversionUtil_ConvertIntegerT_operator_call(Json* self, const char* key, uint64_t extra, bool optional)
{
    if (bnet_ElementNode_GetInteger(self->node, key, extra) == 0)
        return true;
    if (!optional)
    {
        bnet_impl_detail_FixedString_format_512_0(self->log, "%s: \"%s\" not found in JSON", self->name, key);
        self->status->raw = 0x2000000000005ull;
    }
    return false;
}
