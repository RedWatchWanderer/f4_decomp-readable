// Functions of bssystem/win32/BSWin32FileUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b67c00
namespace ns_BSTranslateFileError {
uint32_t BSTranslateFileError_u_long(uint32_t value)
{
    switch (value)
    {
    case 0:
        return 0;
    case 2:
        return 2;
    case 3:
        return 4;
    case 0x13:
        return 5;
    case 0xb7:
        return 3;
    default:
        return 6;
    }
}
}   // namespace ns_BSTranslateFileError

// @f4 0x141b67c50
namespace ns_BSAddTrailingSlash {
void BSAddTrailingSlash(char* text)
{
    int current = *text;
    if (current != 0) {
        int last;
        do {
            ++text;
            last = current;
            current = *text;
        } while (current != 0);
        if (last == '\\')
            return;
    }
    text[0] = '\\';
    text[1] = 0;
}
}   // namespace ns_BSAddTrailingSlash
