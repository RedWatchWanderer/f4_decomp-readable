// Functions of shared/fileio/BGSPluginsFile_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x140046d60
namespace ns_PluginsFile_SupportsBackup {
// Always false (a trivial override).
bool PluginsFile_SupportsBackup()
{
    return false;
}
}   // namespace ns_PluginsFile_SupportsBackup

// @f4 0x140046d70
namespace ns_PluginsFile_BackupExists {
// Always false (a trivial override).
bool PluginsFile_BackupExists()
{
    return false;
}
}   // namespace ns_PluginsFile_BackupExists

// @f4 0x140046d80
namespace ns_PluginsFile_Backup {
// Always false (a trivial override).
bool PluginsFile_Backup()
{
    return false;
}
}   // namespace ns_PluginsFile_Backup

// @f4 0x140046d90
namespace ns_PluginsFile_Restore {
// Always false (a trivial override).
bool PluginsFile_Restore()
{
    return false;
}
}   // namespace ns_PluginsFile_Restore
