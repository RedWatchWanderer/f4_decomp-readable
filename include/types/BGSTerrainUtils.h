// BGSTerrainUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BGSTerrainSettings;

class BGSTerrainUtils
{
public:
    static void BuildObjectSpecTextureAtlasFileName(char *, const unsigned int, const char *);
    static BGSTerrainSettings ReadSettingsFile(const char *);
};   // 0x1
