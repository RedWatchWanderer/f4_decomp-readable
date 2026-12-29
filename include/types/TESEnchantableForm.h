// TESEnchantableForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class EnchantmentItem;
class ExtraDataList;
class TESForm;

class TESEnchantableForm : public BaseFormComponent
{
public:
    virtual ~TESEnchantableForm();
    virtual int GetCastingType() const;
    static EnchantmentItem *GetFormEnchanting(TESForm *, const ExtraDataList *);
    static unsigned short GetFormBaseCharge(TESForm *, const ExtraDataList *);

    EnchantmentItem *pFormEnchanting;   // 0x8
    unsigned short eCastingType;   // 0x10
    unsigned short iAmountofEnchantment;   // 0x12
};   // 0x18
