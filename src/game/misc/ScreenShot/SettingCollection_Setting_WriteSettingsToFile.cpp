#include "Setting.h"

// src: PC_PDB_2019 0x140d56b20
template <>
bool SettingCollection<Setting>::WriteSettingsToFile()
{
    bool bres = false;
    if (pSettingFile)
    {
        bres = Open(true);
    }
    if (bres)
    {
        bres = WriteSettings();
        Close();
    }
    return bres;
}
