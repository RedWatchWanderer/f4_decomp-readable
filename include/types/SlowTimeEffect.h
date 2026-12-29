// SlowTimeEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTEventSink.h"
#include "shared/BSTAtomicValue.h"
#include "types/ScriptEffect.h"

class BGSSaveFormBuffer;
class MenuOpenCloseEvent;

class SlowTimeEffect : public ScriptEffect, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual ~SlowTimeEffect();
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void Finish();

    BSSoundHandle ActiveSound;   // 0xb0
    BSTAtomicValue<unsigned int> CurrUpdateStatus;   // 0xb8
    bool ShouldBlockEffect;   // 0xbc
};   // 0xc0
