// Functions of gamebryo/corelibs/nianimation/NiQuatTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141c1c000
namespace ns_NiQuatTransform_LoadBinary {
uint64_t NiPoint3_LoadBinary();
uint64_t NiQuaternion_LoadBinary(uint64_t, uint64_t);
class DispatchInterface141c1c000_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiQuatTransform_LoadBinary(uint64_t self, uint64_t kStream)
{
    NiPoint3_LoadBinary();
    NiQuaternion_LoadBinary(self + 0xc, kStream);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(kStream + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c1c000_38*>(value3)->Invoke(self + 0x1c, 4);
    *reinterpret_cast<uint64_t*>(value3 + 0x8) = (*reinterpret_cast<const uint64_t*>(value3 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace ns_NiQuatTransform_LoadBinary

// @f4 0x141c1c050
namespace ns_NiQuatTransform_SaveBinary {
struct Stream
{
    virtual ~Stream();
    virtual void Close();
    virtual void Flush();
    virtual void Seek();
    virtual void Tell();
    virtual void Write();
    virtual size_t Read(void* destination, uint32_t size);
    uint64_t position;
};

struct LoadContext
{
    uint8_t contextState[0x3a0];
    Stream* stream;
};

struct Position
{
    float x, y, z;
};

struct Rotation
{
    float x, y, z, w;
};

struct Transform
{
    Position position;
    Rotation rotation;
    float scale;
};

void NiPoint3_SaveBinary(Position* position, LoadContext* context);
void NiQuaternion_SaveBinary(Rotation* rotation, LoadContext* context);

void NiQuatTransform_SaveBinary(Transform* transform, LoadContext* context)
{
    NiPoint3_SaveBinary(&transform->position, context);
    NiQuaternion_SaveBinary(&transform->rotation, context);
    Stream* stream = context->stream;
    stream->position += stream->Read(&transform->scale, sizeof(transform->scale));
}
}   // namespace ns_NiQuatTransform_SaveBinary

// @f4 0x142af0930
namespace ns_init_NiQuatTransform_INVALID_ROTATE {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern "C" float real_ff7fffff;
extern "C" unsigned char NiQuatTransform_INVALID_ROTATE[];

extern "C" void NiQuaternion_ctor(void* object, float first, float second, float third, float fourth);

void init_NiQuatTransform_INVALID_ROTATE()
{
    float value = real_ff7fffff;
    NiQuaternion_ctor(NiQuatTransform_INVALID_ROTATE, value, value, value, value);
}
}   // namespace ns_init_NiQuatTransform_INVALID_ROTATE
