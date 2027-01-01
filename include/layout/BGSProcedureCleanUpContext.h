// BGSProcedureCleanUpContext: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class Actor;
class ActorPackage;

namespace layout {
struct BGSProcedureCleanUpContext
{
    ::Actor* rActor;   // 0x00
    ::ActorPackage* rActorPackage;   // 0x08
};   // 0x10
}
