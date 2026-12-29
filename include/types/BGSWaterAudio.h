// BGSWaterAudio: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"

class BGSSoundDescriptorForm;
class NiNode;

class BGSWaterAudio : public BSTSingletonSDM<BGSWaterAudio,BSTSingletonSDMOpStaticBuffer>
{
public:
    void UpdateExteriorAutoWaterAudio();
    void RegisterWaterAudioEmitter(NiNode *, const BGSSoundDescriptorForm *);
    void UnRegisterWaterAudioEmitter(NiNode *);
    void SetUnderWater(bool);
};   // 0x1
