// TelekinesisEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ActiveEffect.h"

class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;

class TelekinesisEffect : public ActiveEffect
{
public:
    virtual ~TelekinesisEffect();
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    virtual void Update(float);
    bool CreateSpring();
    void AdjustMoveVelocity(float);

    float fMoveVelocity;   // 0x98
    float fThrowVelocity;   // 0x9c
    __declspec(align(4)) uint8_t hTargetRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0xa0
    int eState;   // 0xa4
    bool bThrow;   // 0xa8
    bool bFirstUpdate;   // 0xa9
};   // 0xb0
