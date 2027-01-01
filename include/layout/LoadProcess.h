// Scaleform::GFx::LoadProcess: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Ptr_LoadTaskData.h"
#include "layout/Ptr_MovieBindProcess.h"

namespace layout {
struct FontDataUseNode;
struct ImportData;
struct ResourceDataNode;

struct LoadProcess
{
    char pad00[0x30];
    Ptr_MovieBindProcess pBindProcess;   // 0x30
    Ptr_LoadTaskData pLoadData;   // 0x38
    char pad40[0x338];
    unsigned int ImportDataCount;   // 0x378
    unsigned int ResourceDataCount;   // 0x37c
    unsigned int FontDataCount;   // 0x380
    char pad384[0xc];
    ImportData* pImportData;   // 0x390
    ResourceDataNode* pResourceData;   // 0x398
    char pad3a0[0x8];
    FontDataUseNode* pFontData;   // 0x3a8
    char pad3b0[0x70];
};   // 0x420
}
