// BSAttachTechniques.h: the ways in which one object can be attached to another, by name (bsmain/BSAttachTechniques.h).
// src: PDB 1.10.155. Every source file that includes the original header has its own copy of the map.
#pragma once
#include "BSFixedString.h"
#include "BSTHashMap.h"
#include "types/BSAttachTechniques_AttachTechniqueInput.h"

namespace BSAttachTechniques {
class BSAttachTechnique
{
public:
    virtual ~BSAttachTechnique();
    virtual bool Attach(const AttachTechniqueInput&) = 0;
    virtual bool Detach(const AttachTechniqueInput&);
    virtual void Init();
};

static BSTHashMap<BSFixedString, BSAttachTechnique*> AttachTechniqueM;
}
