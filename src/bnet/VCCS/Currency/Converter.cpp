// Functions of bnet/VCCS/Currency/Converter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <algorithm>

// @f4 0x1426d83e0
namespace ns_bnet_VCCS_Currency_Converter_ConvertInfo {
struct Result
{
    uint64_t status;
};

struct ConvertInfo
{
    uint8_t name[0x30];
    uint8_t type[0x30];
    uint32_t currencyId;
    uint8_t pad64[4];
    uint8_t externalId[0x30];
};

struct JsonContext
{
    const char* objectName;
    void* json;
    Result* result;
    void* reporter;
};

struct JsonValue
{
    uint64_t data0;
    uint64_t data1;
    JsonContext context;
};

extern const char string_3140[1];
extern const char string_3141[1];
extern const char string_3142[1];
extern const char string_2960[1];
extern const char string_3143[1];
extern const char string_2961[1];
extern const char string_2967[1];

extern "C" void bnet_impl_detail_FixedString_format_8(void* reporter, const char* format, ...);
extern "C" int bnet_ElementNode_GetString(void* json, const char* key, JsonValue* value);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char(JsonValue* value, void* target);
extern "C" bool bnet_ConversionUtil_ConvertInteger64T_operator_call_char_int64_bool(JsonContext* context, const char* key, uint64_t* out, int defaultValue);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char(JsonValue* value, void* target);

void bnet_VCCS_Currency_Converter_ConvertInfo(void* json, ConvertInfo* info, Result* result, void* reporter)
{
    JsonValue value;
    value.context.objectName = string_3140;
    value.context.json = json;
    value.context.result = result;
    value.context.reporter = reporter;
    value.data0 = 0;
    value.data1 = 0;

    if (bnet_ElementNode_GetString(json, string_3141, &value) == 0)
    {
        bnet_JsonSubString_CopyTo_bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char(&value, info->name);

        value.data0 = 0;
        value.data1 = 0;
        if (bnet_ElementNode_GetString(json, string_3142, &value) == 0)
        {
            bnet_JsonSubString_CopyTo_bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char(&value, (uint8_t*)info + 0x30);

            uint64_t currencyId = 0;
            if (bnet_ConversionUtil_ConvertInteger64T_operator_call_char_int64_bool(&value.context, string_2960, &currencyId, 0))
            {
                if ((int64_t)currencyId < 0)
                {
                    result->status = 0x2000000000006ULL;
                    bnet_impl_detail_FixedString_format_8(reporter, string_3143, (int64_t)currencyId);
                }
                else
                {
                    info->currencyId = (uint32_t)currencyId;

                    value.data0 = 0;
                    value.data1 = 0;
                    if (bnet_ElementNode_GetString(json, string_2961, &value) == 0)
                    {
                        bnet_JsonSubString_CopyTo_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char(&value, (uint8_t*)info + 0x68);
                        result->status = 0;
                        return;
                    }
                    bnet_impl_detail_FixedString_format_8(reporter, string_2967, string_3140, string_2961);
                    result->status = 0x2000000000005ULL;
                    return;
                }
                return;
            }
            return;
        }
        bnet_impl_detail_FixedString_format_8(reporter, string_2967, string_3140, string_3142);
        result->status = 0x2000000000005ULL;
        return;
    }
    bnet_impl_detail_FixedString_format_8(reporter, string_2967, string_3140, string_3141);
    result->status = 0x2000000000005ULL;
}
}   // namespace ns_bnet_VCCS_Currency_Converter_ConvertInfo
