// Functions of bspathfinding/BSPathingStart in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "types/BSPathingStart.h"

// @f4 0x1425620a0  bspathfinding/BSPathingStart.cpp:24
void BSPathingLocation_Write(void* object, void* target);

struct BSPathingStreamWrite {
    virtual void Unused0();
    virtual bool DoWrite(float value);
};

// Runs BSPathingLocation_Write for the object and the target, then hands the object's float at +0x30 to the target's second
// virtual function.
void BSPathingStart_Write(BSPathingStart* object, BSPathingStreamWrite& arStream)
{
    BSPathingLocation_Write(object, &arStream);
    arStream.DoWrite(object->Tangent);
}

// @f4 0x1425620e0  bspathfinding/BSPathingStart.cpp:33
void BSPathingLocation_Read(void* object, void* target);

struct BSPathingStreamRead {
    virtual void Unused0();
    virtual bool DoRead(void* member);
};

// Runs BSPathingLocation_Read for the object and the target, then hands the object's member at +0x30 to the target's second
// virtual function.
void BSPathingStart_Read(char* object, BSPathingStreamRead& arStream)
{
    BSPathingLocation_Read(object, &arStream);
    arStream.DoRead(object + 0x30);
}
