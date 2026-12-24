// Functions of crt/misc/amd64/gshandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142937690
namespace ns_GSHandlerCheck {
struct Record {
    char pad00[0x38];
    void* extra;  // 38
};
void GSHandlerCheckCommon(void* b, Record* record, void* extra);

// Runs GSHandlerCheckCommon for the record and answers 1.
uint32_t GSHandlerCheck(void* a, void* b, void* c, Record* record)
{
    GSHandlerCheckCommon(b, record, record->extra);
    return 1;
}
}   // namespace ns_GSHandlerCheck
