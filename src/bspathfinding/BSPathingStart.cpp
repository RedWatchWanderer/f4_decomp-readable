// Functions of bspathfinding/BSPathingStart in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1425620a0
namespace ns_BSPathingStart_Write {
void BSPathingLocation_Write(void* object, void* target);

struct BSPathingStreamWrite {
    virtual void Unused0();
    virtual void Apply(float value);
};

// Runs BSPathingLocation_Write for the object and the target, then hands the object's float at +0x30 to the target's second
// virtual function.
void BSPathingStart_Write(char* object, BSPathingStreamWrite& target)
{
    BSPathingLocation_Write(object, &target);
    target.Apply(*reinterpret_cast<float*>(object + 0x30));
}
}   // namespace ns_BSPathingStart_Write

// @f4 0x1425620e0
namespace ns_BSPathingStart_Read {
void BSPathingLocation_Read(void* object, void* target);

struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Apply(void* member);
};

// Runs BSPathingLocation_Read for the object and the target, then hands the object's member at +0x30 to the target's second
// virtual function.
void BSPathingStart_Read(char* object, BSPathingStreamRead& target)
{
    BSPathingLocation_Read(object, &target);
    target.Apply(object + 0x30);
}
}   // namespace ns_BSPathingStart_Read
