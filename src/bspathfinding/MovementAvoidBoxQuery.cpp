// Functions of bspathfinding/MovementAvoidBoxQuery in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>

// @f4 0x14256bbc0  bspathfinding/MovementAvoidBoxQuery.cpp:25
void BSPathingLocation_Write(void* object, void* target);

struct BSPathingStreamWrite {
    virtual void Unused0();
    virtual void DoWrite(float value);
};

// Writes the object's common part (BSPathingLocation_Write), then its three floats at +0x30, +0x34 and +0x38 to the stream.
void MovementAvoidBoxQuery_Write(char* object, BSPathingStreamWrite& arStream)
{
    BSPathingLocation_Write(object, &arStream);
    arStream.DoWrite(*reinterpret_cast<float*>(object + 0x30));
    arStream.DoWrite(*reinterpret_cast<float*>(object + 0x34));
    arStream.DoWrite(*reinterpret_cast<float*>(object + 0x38));
}

// @f4 0x14256bc10  bspathfinding/MovementAvoidBoxQuery.cpp:36
void BSPathingLocation_Read(void* object, void* target);

struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void DoRead(void* value);
};

// Passes the object's common part (BSPathingLocation_Read), then its three 32-bit values at +0x30, +0x34 and +0x38, through
// the stream.
void MovementAvoidBoxQuery_Read(char* object, BSPathingStreamRead& arStream)
{
    BSPathingLocation_Read(object, &arStream);
    arStream.DoRead(object + 0x30);
    arStream.DoRead(object + 0x34);
    arStream.DoRead(object + 0x38);
}
