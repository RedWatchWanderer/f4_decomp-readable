// Functions of bspathfinding/MovementAvoidancePriority in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14253a220
namespace ns_MovementAvoidancePriority_Write {
class BSPathingStreamWrite
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void WriteUInt32(uint32_t value);
};

struct MovementAvoidancePriority
{
    void MovementAvoidancePriority_Write(BSPathingStreamWrite* stream);

    uint32_t iPriority;
    uint32_t iTieBreaker;
};

void MovementAvoidancePriority::MovementAvoidancePriority_Write(BSPathingStreamWrite* stream)
{
    stream->WriteUInt32(iPriority);
    stream->WriteUInt32(iTieBreaker);
}
}   // namespace ns_MovementAvoidancePriority_Write

// @f4 0x14253a260
namespace ns_MovementAvoidancePriority_Read {
struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(void* value);
};

// Writes the object's first two 32-bit members to the stream, one after the other (its fifth virtual function).
void MovementAvoidancePriority_Read(uint32_t* object, BSPathingStreamRead* stream)
{
    stream->Write(object);
    stream->Write(object + 1);
}
}   // namespace ns_MovementAvoidancePriority_Read

// @f4 0x142b3cae0
void atexit_MovementAvoidancePriority_MaxPrioritySC();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MovementAvoidancePriority_MaxPrioritySC()
{
    atexit_atonexit(atexit_MovementAvoidancePriority_MaxPrioritySC);
}

// @f4 0x142b3caf0
void atexit_MovementAvoidancePriority_MinPrioritySC();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MovementAvoidancePriority_MinPrioritySC()
{
    atexit_atonexit(atexit_MovementAvoidancePriority_MinPrioritySC);
}

// @f4 0x142b3cb00
void atexit_MovementAvoidancePriority_StaticPrioritySC();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MovementAvoidancePriority_StaticPrioritySC()
{
    atexit_atonexit(atexit_MovementAvoidancePriority_StaticPrioritySC);
}

// @f4 0x142c03290
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_MovementAvoidancePriority_MaxPrioritySC()
{
}

// @f4 0x142c032a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_MovementAvoidancePriority_MinPrioritySC()
{
}

// @f4 0x142c032b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_MovementAvoidancePriority_StaticPrioritySC()
{
}
