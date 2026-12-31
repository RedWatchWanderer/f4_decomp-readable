#include "f4_common.h"
#include "TESForm.h"
#include "types/FORM.h"
#include "types/TESTopic.h"


extern unsigned int formEnumString_2_iFormString;

bool TESForm_FormIDMatchesWithoutIndex(const TESForm* apForm, unsigned int auiFormID);


class TESTopicInfo : public TESForm {
public:
	TESTopic* pParentTopic;

	bool TESTopicInfo_BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
};

// src: PC_PDB_2019 0x140620c10
bool TESTopicInfo::TESTopicInfo_BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
	bool bBelongs = false;
	if (apGroupFORM && apGroupFORM->form == formEnumString_2_iFormString) {
		TESTopic* pparenttopic = pParentTopic;
		if (pparenttopic) {
			if (abAllowParentGroups)
				bBelongs = pparenttopic->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
			if (!bBelongs && apGroupFORM->iFormID == 7 && TESForm_FormIDMatchesWithoutIndex(pparenttopic, apGroupFORM->flags))
				bBelongs = true;
		}
	}
	return bBelongs;
}
