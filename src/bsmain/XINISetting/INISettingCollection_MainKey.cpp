#include "f4_common.h"
#include "Setting.h"
#include <string.h>

// src: PC_PDB_2019 0x141c93810
void INISettingCollection::MainKey(Setting& arSetting, char* apMainKey)
{
    const char* cpm = "MAIN";
    if (apMainKey)
    {
        if (arSetting.pKey)
        {
            const char* pcolon = strchr(arSetting.pKey, ':');
            if (pcolon)
                cpm = pcolon + 1;
        }
        strcpy_s(apMainKey, 64, cpm);
    }
}
