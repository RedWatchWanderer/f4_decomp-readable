// BSNullImplAudio: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSAudio.h"

class BSGameSound;

class BSNullImplAudio : public BSAudio
{
public:
    virtual ~BSNullImplAudio();
    virtual bool Init();
    virtual void Shutdown();
    virtual void ReleaseGameSound(BSGameSound *);
};   // 0x18
