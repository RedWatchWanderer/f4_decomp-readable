// Functions of bspathfinding/MovementAvoidancePriority in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14253a220
namespace ns_MovementAvoidancePriority_Write {
class Stream
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void WriteUInt32(uint32_t value);
};

struct Pair
{
    void MovementAvoidancePriority_Write(Stream* stream);

    uint32_t first;
    uint32_t second;
};

void Pair::MovementAvoidancePriority_Write(Stream* stream)
{
    stream->WriteUInt32(first);
    stream->WriteUInt32(second);
}
}   // namespace ns_MovementAvoidancePriority_Write

// @f4 0x14253a260
namespace ns_MovementAvoidancePriority_Read {
struct Stream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(void* value);
};

// Writes the object's first two 32-bit members to the stream, one after the other (its fifth virtual function).
void MovementAvoidancePriority_Read(uint32_t* object, Stream* stream)
{
    stream->Write(object);
    stream->Write(object + 1);
}
}   // namespace ns_MovementAvoidancePriority_Read

// @f4 0x142b3cae0
namespace ns_init_MovementAvoidancePriority_MaxPrioritySC {
void atexit_MovementAvoidancePriority_MaxPrioritySC();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MovementAvoidancePriority_MaxPrioritySC()
{
    atexit_atonexit(atexit_MovementAvoidancePriority_MaxPrioritySC);
}
}   // namespace ns_init_MovementAvoidancePriority_MaxPrioritySC

// @f4 0x142b3caf0
namespace ns_init_MovementAvoidancePriority_MinPrioritySC {
void atexit_MovementAvoidancePriority_MinPrioritySC();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MovementAvoidancePriority_MinPrioritySC()
{
    atexit_atonexit(atexit_MovementAvoidancePriority_MinPrioritySC);
}
}   // namespace ns_init_MovementAvoidancePriority_MinPrioritySC

// @f4 0x142b3cb00
namespace ns_init_MovementAvoidancePriority_StaticPrioritySC {
void atexit_MovementAvoidancePriority_StaticPrioritySC();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MovementAvoidancePriority_StaticPrioritySC()
{
    atexit_atonexit(atexit_MovementAvoidancePriority_StaticPrioritySC);
}
}   // namespace ns_init_MovementAvoidancePriority_StaticPrioritySC

// @f4 0x142c03290
namespace ns_atexit_MovementAvoidancePriority_MaxPrioritySC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_MovementAvoidancePriority_MaxPrioritySC()
{
}
}   // namespace ns_atexit_MovementAvoidancePriority_MaxPrioritySC

// @f4 0x142c032a0
namespace ns_atexit_MovementAvoidancePriority_MinPrioritySC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_MovementAvoidancePriority_MinPrioritySC()
{
}
}   // namespace ns_atexit_MovementAvoidancePriority_MinPrioritySC

// @f4 0x142c032b0
namespace ns_atexit_MovementAvoidancePriority_StaticPrioritySC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_MovementAvoidancePriority_StaticPrioritySC()
{
}
}   // namespace ns_atexit_MovementAvoidancePriority_StaticPrioritySC
