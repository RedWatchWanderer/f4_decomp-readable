// Functions of bnet/VCCS/Converter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <algorithm>

// @f4 0x1426d8290
namespace ns_bnet_VCCS_Converter_ConvertAssociatedMedia {
struct CallContext {
    const char* name;
    void* object;
    uint64_t* errorCode;
    void* errorContext;
};

struct JsonValue {
    uint64_t unk00;
    uint64_t unk08;
};

struct MediaResult {
    int32_t mediaId;
    uint8_t unk04[4];
    uint64_t unk08;
    uint8_t unk10[0xe0];
    uint64_t unkF0;
};

extern const char string_3130[];
extern const char string_2833[];
extern const char string_3131[];
extern const char string_3132[];
extern const char string_2967[];
extern const char string_2492[];

bool bnet_ConversionUtil_ConvertInteger64T_operator_call_char_int64_bool(CallContext* context, const char* key, int64_t* value, int flags);
void bnet_impl_detail_FixedString_format_8(void* errorContext, const char* format, ...);
int bnet_ElementNode_GetString(void* object, const char* key, JsonValue* value);
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_200_1_1_bnet_impl_StdAllocator_char(JsonValue* value, uint64_t* out);
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1000_1_0_bnet_impl_StdAllocator_char(JsonValue* value, uint64_t* out);

void bnet_VCCS_Converter_ConvertAssociatedMedia(void* object, MediaResult* result, uint64_t* errorCode, void* errorContext)
{
    CallContext context = { string_3130, object, errorCode, errorContext };
    *errorCode = 0;

    int64_t value = 0;
    if (!bnet_ConversionUtil_ConvertInteger64T_operator_call_char_int64_bool(&context, string_2833, &value, 0))
        return;

    if (value < 0) {
        *errorCode = 0x2000000000006ULL;
        bnet_impl_detail_FixedString_format_8(errorContext, string_3131, value);
        return;
    }

    result->mediaId = (int32_t)value;

    JsonValue parsed = { 0, 0 };
    if (bnet_ElementNode_GetString(object, string_3132, &parsed) == 0) {
        bnet_JsonSubString_CopyTo_bnet_impl_FixedString_200_1_1_bnet_impl_StdAllocator_char(&parsed, &result->unk08);
    } else {
        bnet_impl_detail_FixedString_format_8(errorContext, string_2967, string_3130, string_3132);
        *errorCode = 0x2000000000005ULL;
        return;
    }

    parsed.unk00 = 0;
    parsed.unk08 = 0;
    if (bnet_ElementNode_GetString(object, string_2492, &parsed) == 0) {
        bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1000_1_0_bnet_impl_StdAllocator_char(&parsed, &result->unkF0);
    } else {
        bnet_impl_detail_FixedString_format_8(errorContext, string_2967, string_3130, string_2492);
        *errorCode = 0x2000000000005ULL;
        return;
    }
}
}   // namespace ns_bnet_VCCS_Converter_ConvertAssociatedMedia
