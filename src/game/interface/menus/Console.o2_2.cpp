// Functions of game/interface/menus/Console in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142ac6f70
namespace ns_init_Console_ConsolePickRefs {
extern unsigned char Console_ConsolePickRefs[];
extern unsigned char Console_ConsolePickRefs_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Console_ConsolePickRefs();

void init_Console_ConsolePickRefs()
{
    BSTArrayHeapAllocator_ctor(Console_ConsolePickRefs);
    BSTArrayBase_ctor(Console_ConsolePickRefs_iSize);
    atexit_atonexit(atexit_Console_ConsolePickRefs);
}
}   // namespace ns_init_Console_ConsolePickRefs
