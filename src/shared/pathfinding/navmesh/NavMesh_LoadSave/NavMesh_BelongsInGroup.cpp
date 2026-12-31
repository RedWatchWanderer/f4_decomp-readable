#include "f4_common.h"
#include "TESForm.h"
#include "types/FORM.h"


extern unsigned int formEnumString_2_iFormString;

bool TESForm_FormIDMatchesWithoutIndex(const TESForm* form, unsigned int aiFormID);

class TESObjectCELL : public TESForm {
public:
    bool TESForm_FormIDMatchesWithoutIndex(unsigned int aiFormID) const;  // src: PC_PDB_2019 name TESForm::FormIDMatchesWithoutIndex
};

class NavMesh : public TESForm {
public:
    TESObjectCELL* GetParentCell();  // src: PC_PDB_2019 name NavMesh::GetSaveParentCell
    virtual bool BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
};

// src: PC_PDB_2019 0x140749df0
bool NavMesh::BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString_2_iFormString) {
        TESObjectCELL* pparentcell = GetParentCell();
        unsigned int groupType = apGroupFORM->iFormID;
        if (groupType == 6 || groupType - 8 <= 1) {
            if (groupType != 6 || abAllowParentGroups) {
                if (pparentcell->TESForm_FormIDMatchesWithoutIndex(apGroupFORM->flags))
                    bretval = apGroupFORM->iFormID != 8;
            }
        } else if (abAllowParentGroups) {
            bretval = pparentcell->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
        }
    }
    return bretval;
}
