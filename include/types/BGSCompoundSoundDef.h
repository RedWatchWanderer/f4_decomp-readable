// BGSCompoundSoundDef: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTSet.h"
#include "shared/BSISoundDescriptor.h"
#include "types/BGSSoundDescriptor.h"

class BGSSoundDescriptorForm;
class TESFile;
class TESForm;
template<class T0> class BSScrapArray;

class BGSCompoundSoundDef : public BGSSoundDescriptor
{
public:
    BGSCompoundSoundDef();
    virtual ~BGSCompoundSoundDef();
    virtual void InitItem(TESForm *);
    virtual void Load(TESFile *);
    static unsigned int GetTypeS();
    virtual float DoGetMaxAudibleDistance() const;
    virtual bool DoGetIsLoop() const;
    virtual unsigned int DoGetType() const;
    virtual bool DoAudibilityTest(float) const;
    virtual bool DoResolve(BSISoundDescriptor::Resolution &, float, BSISoundDescriptor::ExtraResolutionData *) const;
    virtual bool DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution> &, BSISoundDescriptor::ExtraResolutionData *) const;
    virtual bool DoGetMultiResolves() const;
    virtual bool DoHasChildForm(const TESForm *, unsigned int) const;

    BSTSet<BGSSoundDescriptorForm *> kChildDescriptors;   // 0x18
};   // 0x48
