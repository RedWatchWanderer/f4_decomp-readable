// BGSSaveLoadHeader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class BGSSaveLoadFile;
class BGSSaveLoadFileEntry;
class NiTexture;
struct _FILETIME;

class BGSSaveLoadHeader
{
public:
    static void SaveHeader(BGSSaveLoadFile *, NiPointer<NiTexture>);
    static void LoadHeaderData(BGSSaveLoadFile *, BGSSaveLoadFileEntry &);
    static void GetFileCreationDate(_FILETIME &);
};   // 0x1
