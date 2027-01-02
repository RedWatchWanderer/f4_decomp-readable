// Scaleform::FileConstants: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"



namespace Scaleform {
class FileConstants
{
public:
    enum Errors
    {
        Error_FileNotFound = 0x1001,
        Error_Access = 0x1002,
        Error_IOError = 0x1003,
        Error_DiskFull = 0x1004,
    };
    enum Modes
    {
        Mode_Read = 0x124,
        Mode_Write = 0x92,
        Mode_Execute = 0x49,
        Mode_ReadWrite = 0x1b6,
    };
    enum OpenFlags
    {
        Open_Read = 1,
        Open_Write = 2,
        Open_ReadWrite = 3,
        Open_Truncate = 4,
        Open_Create = 8,
        Open_CreateOnly = 0x18,
        Open_Buffered = 0x20,
    };
    enum SeekOps
    {
        Seek_Set = 0,
        Seek_Cur = 1,
        Seek_End = 2,
    };
};   // size 0x1
}

static_assert(sizeof(Scaleform::FileConstants) == 0x1, "sizeof(Scaleform::FileConstants)");
