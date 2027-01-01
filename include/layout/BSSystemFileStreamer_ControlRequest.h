// BSSystemFileStreamer::ControlRequest: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ControlRequestTree_Node.h"

namespace layout {
struct BSSystemFileStreamer_ControlRequest
{
    ControlRequestTree_Node TRPrio;   // 0x00
    ControlRequestTree_Node TRFile;   // 0x20
    char pad40[0x58];
};   // 0x98
}
