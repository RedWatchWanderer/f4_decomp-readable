// GameScript::Internal::AnimationCallbacks: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

struct BSAnimationGraphEvent;

namespace GameScript { namespace Internal {
class AnimationCallbacks
{
public:
    virtual ~AnimationCallbacks();
    virtual int ProcessEvent(const BSAnimationGraphEvent &, void *);   // BSTEventSource<BSAnimationGraphEvent> *
};
}}   // namespace GameScript::Internal
