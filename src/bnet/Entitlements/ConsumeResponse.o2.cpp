// Functions of bnet/Entitlements/ConsumeResponse in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <new>
#include <string.h>

// @f4 0x1426729b0
namespace ns_bnet_Entitlements_ConsumeResponse_ctor {
// bnet::Entitlements::ConsumeResponse constructor (src: PDB 1.10.155).
// Growable string buffer: dynamic vector header followed by an inline
// character buffer.  Laid out to match the 0x48-byte stride used by the object.
struct GrowBuffer
{
    char* volatile begin;
    char* volatile end;
    char* capacityEnd;
    unsigned __int64 length;
    char inlineData[40];
};

struct ConsumeResponse
{
    unsigned char base[0x730];
    GrowBuffer date;
    GrowBuffer source;
};

extern "C" void bnet_EntitlementsType_BaseMapping_ctor_void(ConsumeResponse* self);

// bnet::Entitlements::ConsumeResponse::ConsumeResponse  // src: PDB 1.10.155
ConsumeResponse* bnet_Entitlements_ConsumeResponse_ctor(ConsumeResponse* self)
{
    bnet_EntitlementsType_BaseMapping_ctor_void(self);

    self->date.begin = nullptr;
    self->date.end = nullptr;
    self->date.capacityEnd = nullptr;
    self->date.length = 0;
    self->date.inlineData[0] = 0;
    self->date.end = self->date.begin;

    self->source.begin = nullptr;
    self->source.end = nullptr;
    self->source.capacityEnd = nullptr;
    self->source.length = 0;
    self->source.inlineData[0] = 0;
    self->source.end = self->source.begin;

    return self;
}
}   // namespace ns_bnet_Entitlements_ConsumeResponse_ctor
