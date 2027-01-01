// GameScript::DelayFunctor: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BSStorage;

namespace GameScript {
class DelayFunctor
{
public:
    // src: PC_PDB_2019
    enum FunctorType
    {
        FUNCTOR_MOVE_TO,
        FUNCTOR_MOVE_TO_OWN_EDITOR_LOC,
        FUNCTOR_DAMAGE_OBJECT,
        FUNCTOR_ENABLE,
        FUNCTOR_DISABLE,
        FUNCTOR_DELETE,
        FUNCTOR_SET_POSITION,
        FUNCTOR_SET_ANGLE,
        FUNCTOR_SET_MOTION_TYPE,
        FUNCTOR_NON_LATENT_DELETE,
        FUNCTOR_MOVE_TO_PACK_LOC,
        FUNCTOR_SET_SCALE,
        FUNCTOR_DROP_OBJECT,
        FUNCTOR_ATTACH_ASH_PILE,
        UNUSED_FUNCTOR_ADD_REMOVE_CONSTRAINT,
        FUNCTOR_ADD_REMOVE_RAGDOLL,
        FUNCTOR_APPLY_HAVOK_IMPULSE,
        FUNCTOR_RESET_REFR,
        FUNCTOR_SEND_PLAYER_TO_JAIL,
        FUNCTOR_ADD_ITEM,
        FUNCTOR_RESURRECT,
        FUNCTOR_CAST,
        FUNCTOR_SCROLL_CAST,
        FUNCTOR_REMOVE_ITEM,
        FUNCTOR_WAIT_FOR_3D,
        FUNCTOR_PLAY_BINK,
        FUNCTOR_MOVE_TO_NEAREST_NAVMESH,
        FUNCTOR_CLEAR_DESTRUCTION,
        FUNCTOR_WAIT_FOR_RESOURCE_RECALC,
        FUNCTOR_REMOVE_COMPONENT,
        FUNCTOR_DROP_REF,
        FUNCTOR_COUNT,
    };

    virtual ~DelayFunctor();
    virtual void *operator()(void *);   // returns BSScript::Variable
    virtual bool IsLatent() const;
    virtual bool WantsRequeue() const;
    virtual int GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
};
}   // namespace GameScript
