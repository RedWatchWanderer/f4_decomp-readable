// Functions of bnet/HttpConnection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <utility>
#include <windows.h>
#include <winhttp.h>
#include <memory>

// @f4 0x142620170
namespace ns_bnet_HttpConnection_IsSecure {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int bnet_HttpConnection_IsSecure(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_bnet_HttpConnection_IsSecure
