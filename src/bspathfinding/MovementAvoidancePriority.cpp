// Functions of bspathfinding/MovementAvoidancePriority in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14253a220  bspathfinding/MovementAvoidancePriority.cpp:26
class BSPathingStreamWrite
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool DoWrite(uint32_t value);
};

struct MovementAvoidancePriority
{
    void MovementAvoidancePriority_Write(BSPathingStreamWrite& stream);

    uint32_t iPriority;
    uint32_t iTieBreaker;
};

void MovementAvoidancePriority::MovementAvoidancePriority_Write(BSPathingStreamWrite& arStream)
{
    arStream.DoWrite(iPriority);
    arStream.DoWrite(iTieBreaker);
}

// @f4 0x14253a260  bspathfinding/MovementAvoidancePriority.cpp:34
struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual bool DoRead(void* value);
};

// Reads the object's first two 32-bit members from the stream, one after the other (its fifth virtual function).
void MovementAvoidancePriority_Read(uint32_t* object, BSPathingStreamRead& arStream)
{
    arStream.DoRead(object);
    arStream.DoRead(object + 1);
}

// @f4 0x142b3cae0  bspathfinding/MovementAvoidancePriority.cpp:20
void atexit_MovementAvoidancePriority_MaxPrioritySC();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MovementAvoidancePriority_MaxPrioritySC()
{
    atexit_atonexit(atexit_MovementAvoidancePriority_MaxPrioritySC);
}

// @f4 0x142b3caf0  bspathfinding/MovementAvoidancePriority.cpp:21
void atexit_MovementAvoidancePriority_MinPrioritySC();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MovementAvoidancePriority_MinPrioritySC()
{
    atexit_atonexit(atexit_MovementAvoidancePriority_MinPrioritySC);
}

// @f4 0x142b3cb00  bspathfinding/MovementAvoidancePriority.cpp:22
void atexit_MovementAvoidancePriority_StaticPrioritySC();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MovementAvoidancePriority_StaticPrioritySC()
{
    atexit_atonexit(atexit_MovementAvoidancePriority_StaticPrioritySC);
}

// @f4 0x142c03290
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'MovementAvoidancePriority::MaxPrioritySC'

void atexit_MovementAvoidancePriority_MaxPrioritySC()
{
}

// @f4 0x142c032a0
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'MovementAvoidancePriority::MinPrioritySC'

void atexit_MovementAvoidancePriority_MinPrioritySC()
{
}

// @f4 0x142c032b0
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'MovementAvoidancePriority::StaticPrioritySC'

void atexit_MovementAvoidancePriority_StaticPrioritySC()
{
}
