// Functions of Havok/cloth/cloth/world/hclWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x141dced60
namespace ns_hclWorld_Options_ctor {
// A small object whose first byte is a flag.
struct FlagByte
{
    unsigned char flag;
};

// src: reasoned name (sets the flag and returns the object).
FlagByte* hclWorld_Options_ctor(FlagByte* self)
{
    self->flag = 1;
    return self;
}
}   // namespace ns_hclWorld_Options_ctor
