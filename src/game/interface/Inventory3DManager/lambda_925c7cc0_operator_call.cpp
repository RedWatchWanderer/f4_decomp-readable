#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <string>
#include "types/TESFullName.h"
#include "MemoryManager.h"
#include "GameOperatorNew.h"

// src: PC_PDB_2019 0x14128ef00
// Inventory3DManager lambda (Game/Interface/Inventory3DManager.cpp): folds the name of each attached mod into a
// running hash, using the standard library's string hash.




// src: modding community (BGSMod::Attachment::Mod: TESForm, then TESFullName at +0x20)
class BGSModAttachmentMod
{
public:
    char formData[0x20];         // 00 (TESForm)
    TESFullName fullName;        // 20
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// Reasoned: the lambda's captures (the running hash, by reference).
struct ModNameHashCaptures
{
    unsigned __int64& uiHash;
};

// src: PC_PDB_2019 0x14128ef00 (<lambda>::operator())
BSContainer::ForEachResult Inventory3DManager_lambda_925c7cc0_operator_call(const ModNameHashCaptures* apCaptures, const BGSModAttachmentMod* arMod)
{
    std::string name(arMod->fullName.GetFullName());
    apCaptures->uiHash += std::hash<std::string>()(name);
    return BSContainer::Continue;
}
