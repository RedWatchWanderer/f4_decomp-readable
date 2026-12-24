// Functions of bnet/ConversionUtil/ConvertBoolT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <ctype.h>
#include <windows.h>
#include <new>

// @f4 0x1426cafc0
namespace ns_bnet_ConversionUtil_ConvertBoolT_operator_call_char_bool_bnet_ConversionUtil_OptionalT {
struct Reference { void *value; };
void bnet_ConversionUtil_ConvertBoolT_operator_call_char_bool_bool(void *a, void *b, void *c, bool flag);

void bnet_ConversionUtil_ConvertBoolT_operator_call_char_bool_bnet_ConversionUtil_OptionalT(void *a, Reference unused, void *c)
{
    bnet_ConversionUtil_ConvertBoolT_operator_call_char_bool_bool(a, unused.value, c, true);
}
}   // namespace ns_bnet_ConversionUtil_ConvertBoolT_operator_call_char_bool_bnet_ConversionUtil_OptionalT
