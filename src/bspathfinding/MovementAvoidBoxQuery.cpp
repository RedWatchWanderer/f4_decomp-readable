// Functions of bspathfinding/MovementAvoidBoxQuery in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>

// @f4 0x14256bbc0
namespace ns_MovementAvoidBoxQuery_Write {
void BSPathingLocation_Write(void* object, void* target);

struct BSPathingStreamWrite {
    virtual void Unused0();
    virtual void WriteFloat(float value);
};

// Writes the object's common part (BSPathingLocation_Write), then its three floats at +0x30, +0x34 and +0x38 to the stream.
void MovementAvoidBoxQuery_Write(char* object, BSPathingStreamWrite* stream)
{
    BSPathingLocation_Write(object, stream);
    stream->WriteFloat(*reinterpret_cast<float*>(object + 0x30));
    stream->WriteFloat(*reinterpret_cast<float*>(object + 0x34));
    stream->WriteFloat(*reinterpret_cast<float*>(object + 0x38));
}
}   // namespace ns_MovementAvoidBoxQuery_Write

// @f4 0x14256bc10
namespace ns_MovementAvoidBoxQuery_Read {
void BSPathingLocation_Read(void* object, void* target);

struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Passes the object's common part (BSPathingLocation_Read), then its three 32-bit values at +0x30, +0x34 and +0x38, through
// the stream.
void MovementAvoidBoxQuery_Read(char* object, BSPathingStreamRead* stream)
{
    BSPathingLocation_Read(object, stream);
    stream->Transfer(object + 0x30);
    stream->Transfer(object + 0x34);
    stream->Transfer(object + 0x38);
}
}   // namespace ns_MovementAvoidBoxQuery_Read
