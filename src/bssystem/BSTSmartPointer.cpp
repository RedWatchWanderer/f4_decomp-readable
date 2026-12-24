// Functions of bssystem/BSTSmartPointer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x141b45660
namespace ns_BSTSmartPointerPrivate_IfHelperDummy {
extern "C" __declspec(dllimport) void __stdcall DebugBreak();
struct BSTSmartPointerPrivate_IfHelperDummy_Log;
extern BSTSmartPointerPrivate_IfHelperDummy_Log string_1913;
void BSprintf_char(BSTSmartPointerPrivate_IfHelperDummy_Log* log, const char* text);

// Reasoned: the BSTSmartPointer "if helper" dummy: should never be called.
void BSTSmartPointerPrivate_IfHelperDummy()
{
    BSprintf_char(&string_1913, "BSTSmartPointerPrivate::IfHelperDummy");
    DebugBreak();
}
}   // namespace ns_BSTSmartPointerPrivate_IfHelperDummy
