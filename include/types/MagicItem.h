// MagicItem: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/TESBoundObject.h"

class Actor;
class ActorValueInfo;
class TESFile;

class MagicItem : public TESBoundObject
{
public:
    virtual ~MagicItem();
    virtual int GetSpellType() const;
    virtual void SetCastingType(int);
    virtual int GetCastingType() const;
    virtual void SetDelivery(int);
    virtual int GetDelivery() const;
    virtual bool IsValidDelivery(int);
    virtual float GetFixedCastDuration() const;
    virtual float GetRange() const;
    virtual bool IgnoreResistance() const;
    virtual bool IgnoreLOS() const;
    virtual bool IsFood() const;
    virtual bool GetNoAbsorb() const;
    virtual bool GetNoDualCastModifications() const;
    virtual bool GetSkillUsageData(void *) const;   // MagicItem::SkillUsageData &
    virtual bool IsPoison() const;
    virtual bool IsMedicine() const;
    virtual void AdjustCost(float &, Actor *) const;
    virtual float GetChargeTime() const;
    virtual unsigned int GetMaxEffectCount() const;
    virtual const ActorValueInfo *GetAssociatedSkill() const;
    virtual bool IsTwoHanded() const;
    virtual int GetChunkID();
    virtual void CopyMagicItemData(MagicItem *);
    virtual void LoadMagicItemChunk(TESFile *, int);
    virtual void LoadChunkDataPostProcess(TESFile *);
    virtual void *GetData();   // returns MagicItem::Data *
    virtual void *GetData() const;   // returns const MagicItem::Data *
    virtual unsigned __int64 GetDataSize() const;
    virtual void InitFromChunk(TESFile *);
};
