#include "f4_common.h"
#include "Actor.h"
#include "types/ExtraDataList.h"

namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "AllowPCDialogue" (native function of the script class Actor)
void AllowPCDialogue(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abAllow)
{
    apActor->spExtraList.pPtr->SetTalkToPlayer(abAllow);
}

}
