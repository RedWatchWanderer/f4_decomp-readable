#include "f4_common.h"
#include "ActorValueOwner.h"
#include "MemoryManager.h"
struct FixedString {
  const char *pData;
  void BSFixedString_ctor_char(const char *) throw();
  void BSFixedString_dtor();
  const char *BSFixedString_QString() const;
  explicit FixedString(const char *text) { BSFixedString_ctor_char(text); }
  ~FixedString() { BSFixedString_dtor(); }
};
struct BSString {
  BSString() : pString(0), sLen(0), sMaxLen(0) {}
  char *pString;
  unsigned short sLen, sMaxLen;
  void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char *, unsigned);
  void BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(const char *);
};
extern void BSsprintf_char_uint64(char *, unsigned, const char *, ...);
extern const char *sLevelAbbrev_uValue_str;
extern const char *sRequirementsText_uValue_str;
struct ActorValueInfo {
  const char *QAbbreviation() const;
};
struct Player {
  unsigned char reference[0x58];
  ActorValueOwner values;
  unsigned short Actor_GetLevel() const;
};
extern Player *pPlayer_2;
struct TESConditionItem {
  TESConditionItem *pNext;
  unsigned char comparisonAndRunOn[16];
  unsigned short Data_FunctionData_iFunction;
  ActorValueInfo *value;
  void *secondParameter;
  unsigned char Data_iFlags;
  float TESConditionItem_GetComparisonValue() const;
};
struct Description {
  void TESDescription_GetDescription(BSString &, void *) const;
};
struct BGSPerk {
  unsigned char form[0x30];
  Description description;
  unsigned char perkData[0x28];
  signed char Data_cLevel;
  TESConditionItem *PerkConditions;
  void BuildDescriptionString(BSString &) const;
};
enum { GetBaseAV = 277, GetPermanentAV = 494 };

// src: PC_PDB_2019 0x140571290
void BGSPerk::BuildDescriptionString(BSString &arOutText) const {
  static const FixedString gray("<font color='#888888'>");
  static const FixedString close("</font>");
  TESConditionItem *pcurrCondition = PerkConditions;
  char strLevelTemp[64] = "";
  char strReqsTemp[64] = "";
  arOutText.BSStringT_char_1_DynamicMemoryManagementPol_Set("", 0);
  signed char needed = Data_cLevel;
  if (needed > 0) {
    if (needed <= pPlayer_2->Actor_GetLevel())
      BSsprintf_char_uint64(strLevelTemp, sizeof(strLevelTemp), "%s %d", sLevelAbbrev_uValue_str,
                    Data_cLevel);
    else {
      const char *suffix = close.BSFixedString_QString();
      signed char displayLevel = Data_cLevel;
      BSsprintf_char_uint64(strLevelTemp, sizeof(strLevelTemp), "%s%s %d%s", gray.BSFixedString_QString(),
                    sLevelAbbrev_uValue_str, displayLevel, suffix);
    }
  }
  for (; pcurrCondition; pcurrCondition = pcurrCondition->pNext) {
    if (pcurrCondition->Data_FunctionData_iFunction != GetBaseAV &&
        pcurrCondition->Data_FunctionData_iFunction != GetPermanentAV)
      continue;
    unsigned char op = pcurrCondition->Data_iFlags >> 5;
    if (static_cast<unsigned char>(op - 2) > 1)
      continue;
    ActorValueInfo *pinfo = pcurrCondition->value;
    if (!pinfo)
      continue;
    const char *name = pinfo->QAbbreviation();
    if (!name)
      continue;
    bool met = (pcurrCondition->Data_FunctionData_iFunction == GetBaseAV &&
                pPlayer_2->values.GetBaseActorValue(*pinfo) >=
                    pcurrCondition->TESConditionItem_GetComparisonValue()) ||
               (pcurrCondition->Data_FunctionData_iFunction == GetPermanentAV &&
                pPlayer_2->values.GetPermanentActorValue(*pinfo) >=
                    pcurrCondition->TESConditionItem_GetComparisonValue());
    int amount = static_cast<int>(pcurrCondition->TESConditionItem_GetComparisonValue());
    if (met)
      BSsprintf_char_uint64(strReqsTemp, sizeof(strReqsTemp), "%s %d", name, amount);
    else
      BSsprintf_char_uint64(strReqsTemp, sizeof(strReqsTemp), "%s%s %d%s",
                    gray.BSFixedString_QString(), name, amount, close.BSFixedString_QString());
  }
  if (strLevelTemp[0] || strReqsTemp[0]) {
    arOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(sRequirementsText_uValue_str);
    if (strLevelTemp[0]) {
      arOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(strLevelTemp);
      if (strReqsTemp[0])
        arOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(", ");
    }
    if (strReqsTemp[0])
      arOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(strReqsTemp);
    arOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign("\n");
  }
  BSString tempDesc;
  description.TESDescription_GetDescription(tempDesc, 0);
  arOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(tempDesc.pString ? tempDesc.pString : "");
  char *allocation = tempDesc.pString;
  if (allocation) {
    MemoryManager::Instance().Deallocate(allocation, false);
  }
}
