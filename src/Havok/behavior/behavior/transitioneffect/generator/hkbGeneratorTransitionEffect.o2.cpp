// Functions of Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418d41a0
namespace ns_hkbBehaviorGraph_getSyncInfoIsCloneIffIsTransitionEffect {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x43];
    unsigned char m43; // +0x43
    uint8_t pad44[0x34];
    void* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

Object2* hkbBehaviorGraph_getNodeClone(void*, Object*);

void* hkbBehaviorGraph_getSyncInfoIsCloneIffIsTransitionEffect(void* apArg1, Object* apArg2)
{
    if (((unsigned char)(apArg2->m43 - 0x30)) <= 0xf)
    {
        return apArg2->m78;
    }
    return (hkbBehaviorGraph_getNodeClone(apArg1, apArg2))->m78;
}
}   // namespace ns_hkbBehaviorGraph_getSyncInfoIsCloneIffIsTransitionEffect

// @f4 0x1418d41d0
namespace ns_hkbTransitionEffect_setParentStateMachine {
class hkbContext;
class hkbStateMachine;

// src: PC_PDB_2019 (hkbTransitionEffect), 168 bytes
class hkbTransitionEffect {
public:
    virtual void setParentStateMachine(const hkbContext& context, const hkbStateMachine& parentStateMachine);
};

// The base transition effect has no parent state machine to register with.
// src: PC_PDB_2019 0x1418d41d0
void hkbTransitionEffect::setParentStateMachine(const hkbContext& context, const hkbStateMachine& parentStateMachine)
{
}
}   // namespace ns_hkbTransitionEffect_setParentStateMachine
