// Functions of crt/src/pesect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142937ca0
namespace ns_FindPESection {
extern "C" void* FindPESection(void* self, uint64_t value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint8_t* header = base + *reinterpret_cast<int32_t*>(base + 0x3C);
    uint16_t count = *reinterpret_cast<uint16_t*>(header + 6);
    uint8_t* entry = header + 0x18 + *reinterpret_cast<uint16_t*>(header + 0x14);
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t start = *reinterpret_cast<uint32_t*>(entry + 0xC);
        if (value >= start) {
            uint32_t end = start + *reinterpret_cast<uint32_t*>(entry + 8);
            if (value < end) {
                return entry;
            }
        }
        entry += 0x28;
    }
    return nullptr;
}
}   // namespace ns_FindPESection

// @f4 0x142937cf0
namespace ns_IsNonwritableInCurrentImage {
extern "C" uint8_t lambda_1472f570_operator_call_helper[];
extern "C" int _ValidateImageBase(void *);
extern "C" uint64_t _FindPESection(void *, uint64_t);

uint32_t IsNonwritableInCurrentImage(uint8_t *argument1)
{
  int validateImageBase;
  uint64_t pESection;

  __try {
    validateImageBase = _ValidateImageBase((void *)(lambda_1472f570_operator_call_helper));
    if (validateImageBase == 0) {
      return 0;
    }
    pESection = _FindPESection((void *)(lambda_1472f570_operator_call_helper), (uint64_t)(argument1 - lambda_1472f570_operator_call_helper));
    if (pESection == 0) {
      return 0;
    }
    uint32_t flags = *(uint32_t *)(pESection + 0x24);
    return (flags & 0x80000000) == 0;
  } __except (GetExceptionCode() == STATUS_ACCESS_VIOLATION) {
    return 0;
  }
}
}   // namespace ns_IsNonwritableInCurrentImage

// @f4 0x142937d40
namespace ns_ValidateImageBase {
// True when the image at base is a valid PE32+ image (MZ, PE and optional-header magic 0x20b).
int ValidateImageBase(const char* base)
{
    if (*reinterpret_cast<const uint16_t*>(base) != 0x5A4D) {
        return 0;
    }
    const char* headers = base + *reinterpret_cast<const int32_t*>(base + 0x3c);
    if (*reinterpret_cast<const uint32_t*>(headers) != 0x4550) {
        return 0;
    }
    return *reinterpret_cast<const uint16_t*>(headers + 0x18) == 0x20B;
}
}   // namespace ns_ValidateImageBase
