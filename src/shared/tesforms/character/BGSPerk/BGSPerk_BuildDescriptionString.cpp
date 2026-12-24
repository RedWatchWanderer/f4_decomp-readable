#include "f4_common.h"
#include "MemoryManager.h"
struct FixedString {
  const char *entry;
  void BSFixedString_ctor_char(const char *) throw();
  void BSFixedString_dtor();
  const char *BSFixedString_QString() const;
  explicit FixedString(const char *text) { BSFixedString_ctor_char(text); }
  ~FixedString() { BSFixedString_dtor(); }
};
struct BSString {
  BSString() : text(0), length(0), capacity(0) {}
  char *text;
  unsigned short length, capacity;
  void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char *, unsigned);
  void BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(const char *);
};
extern void BSsprintf_char_u_int64_char(char *, unsigned, const char *, ...);
extern const char *sLevelAbbrev_uValue_str;
extern const char *sRequirementsText_uValue_str;
struct ActorValueInfo {
  const char *QAbbreviation() const;
};
struct ActorValueOwner {
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const;
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
};
struct Player {
  unsigned char reference[0x58];
  ActorValueOwner values;
  unsigned short Actor_GetLevel() const;
};
extern Player *pPlayer_2;
struct Condition {
  Condition *next;
  unsigned char comparisonAndRunOn[16];
  unsigned short function;
  ActorValueInfo *value;
  void *secondParameter;
  unsigned char flags;
  float TESConditionItem_GetComparisonValue() const;
};
struct Description {
  void TESDescription_GetDescription(BSString &, void *) const;
};
struct BGSPerk {
  unsigned char form[0x30];
  Description description;
  unsigned char perkData[0x28];
  signed char requiredLevel;
  Condition *conditions;
  void BuildDescriptionString(BSString &) const;
};
enum { GetBaseAV = 277, GetPermanentAV = 494 };

// src: PC_PDB_2019 0x140571290
void BGSPerk::BuildDescriptionString(BSString &out) const {
  static const FixedString gray("<font color='#888888'>");
  static const FixedString close("</font>");
  Condition *condition = conditions;
  char level[64] = "";
  char requirement[64] = "";
  out.BSStringT_char_1_DynamicMemoryManagementPol_Set("", 0);
  signed char needed = requiredLevel;
  if (needed > 0) {
    if (needed <= pPlayer_2->Actor_GetLevel())
      BSsprintf_char_u_int64_char(level, sizeof(level), "%s %d", sLevelAbbrev_uValue_str,
                    requiredLevel);
    else {
      const char *suffix = close.BSFixedString_QString();
      signed char displayLevel = requiredLevel;
      BSsprintf_char_u_int64_char(level, sizeof(level), "%s%s %d%s", gray.BSFixedString_QString(),
                    sLevelAbbrev_uValue_str, displayLevel, suffix);
    }
  }
  for (; condition; condition = condition->next) {
    if (condition->function != GetBaseAV &&
        condition->function != GetPermanentAV)
      continue;
    unsigned char op = condition->flags >> 5;
    if (static_cast<unsigned char>(op - 2) > 1)
      continue;
    ActorValueInfo *value = condition->value;
    if (!value)
      continue;
    const char *name = value->QAbbreviation();
    if (!name)
      continue;
    bool met = (condition->function == GetBaseAV &&
                pPlayer_2->values.GetBaseActorValue(*value) >=
                    condition->TESConditionItem_GetComparisonValue()) ||
               (condition->function == GetPermanentAV &&
                pPlayer_2->values.GetPermanentActorValue(*value) >=
                    condition->TESConditionItem_GetComparisonValue());
    int amount = static_cast<int>(condition->TESConditionItem_GetComparisonValue());
    if (met)
      BSsprintf_char_u_int64_char(requirement, sizeof(requirement), "%s %d", name, amount);
    else
      BSsprintf_char_u_int64_char(requirement, sizeof(requirement), "%s%s %d%s",
                    gray.BSFixedString_QString(), name, amount, close.BSFixedString_QString());
  }
  if (level[0] || requirement[0]) {
    out.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(sRequirementsText_uValue_str);
    if (level[0]) {
      out.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(level);
      if (requirement[0])
        out.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(", ");
    }
    if (requirement[0])
      out.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(requirement);
    out.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign("\n");
  }
  BSString body;
  description.TESDescription_GetDescription(body, 0);
  out.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(body.text ? body.text : "");
  char *allocation = body.text;
  if (allocation) {
    MemoryManager::Instance().Deallocate(allocation, false);
  }
}
