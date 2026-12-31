// DialogueMenuUtils::DialogueMessageData: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/IUIMessageData.h"

namespace DialogueMenuUtils {
class DialogueMessageData : public IUIMessageData
{
public:
    virtual ~DialogueMessageData();
};
}   // namespace DialogueMenuUtils
