// Functions of bscore/BSCRC32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <cctype>
#include <ctype.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <string.h>

// @f4 0x141b10450  bscore/BSCRC32.cpp:19
namespace ns_BSCRC32_GetCRCTable {
extern void* uiCRCTable[];

void BSCRC32_GetCRCTable(void** apCRCTable)
{
	*apCRCTable = uiCRCTable;
}
}   // namespace ns_BSCRC32_GetCRCTable

// @f4 0x141b10470  bscore/BSCRC32.cpp:71
namespace ns_BSCRC32_GenerateCRC_char_ForceCaseMode {
extern "C" const unsigned int uiCRCTable[256];

// src: PC_PDB_2019 0x141b10470
namespace BSCRC32
{
enum ForceCaseMode
{
    FORCE_CASE_NONE = 0,
    FORCE_CASE_LOWER = 1,
    FORCE_CASE_UPPER = 2
};

unsigned int GenerateCRC(unsigned int& aiCRC, const char* __restrict apString, ForceCaseMode eForceCase, unsigned int aInitialValue)
{
    unsigned int uilen = 0;
    unsigned int uiCRC = aInitialValue;

    if (apString)
    {
        int c;
        switch (eForceCase)
        {
        case FORCE_CASE_LOWER:
            while ((c = *apString) != 0)
            {
                ++apString;
                int ch = tolower(c);
                ++uilen;
                uiCRC = uiCRCTable[(ch ^ uiCRC) & 0xff] ^ (uiCRC >> 8);
            }
            break;
        case FORCE_CASE_UPPER:
            while ((c = *apString) != 0)
            {
                ++apString;
                int ch = toupper(c);
                ++uilen;
                uiCRC = uiCRCTable[(ch ^ uiCRC) & 0xff] ^ (uiCRC >> 8);
            }
            break;
        default:
            while ((c = *apString) != 0)
            {
                ++apString;
                ++uilen;
                uiCRC = uiCRCTable[(c ^ uiCRC) & 0xff] ^ (uiCRC >> 8);
            }
            break;
        }
    }

    aiCRC = uiCRC;
    return uilen;
}
}
}   // namespace ns_BSCRC32_GenerateCRC_char_ForceCaseMode

// @f4 0x141b10580  bscore/BSCRC32.cpp:122
namespace ns_BSCRC32_GenerateCRC_char_uint64_ForceCaseMode {
extern "C" unsigned int uiCRCTable[256];   // uiCRCTable

namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0,
    kForceCaseLower = 1,
    kForceCaseUpper = 2
};

unsigned int GenerateCRC(unsigned int& aiCRC, const char* __restrict apString, unsigned __int64 auiNBytes,
                         ForceCaseMode eForceCase, unsigned int aInitialValue);

// src: PC_PDB_2019 0x141b10580
unsigned int GenerateCRC(unsigned int& aiCRC, const char* __restrict apString, unsigned __int64 auiNBytes,
                         ForceCaseMode eForceCase, unsigned int aInitialValue)
{
    unsigned int uiCRC = aInitialValue;
    unsigned int uiCount = 0;
    switch (eForceCase) {
    case kForceCaseLower:
        while (auiNBytes) {
            --auiNBytes;
            int c = *apString++;
            if (!c)
                break;
            c = tolower(c);
            ++uiCount;
            uiCRC = uiCRCTable[(c ^ uiCRC) & 0xFF] ^ (uiCRC >> 8);
        }
        break;
    case kForceCaseUpper:
        while (auiNBytes) {
            --auiNBytes;
            int c = *apString++;
            if (!c)
                break;
            c = toupper(c);
            ++uiCount;
            uiCRC = uiCRCTable[(c ^ uiCRC) & 0xFF] ^ (uiCRC >> 8);
        }
        break;
    default:
        while (auiNBytes) {
            --auiNBytes;
            int c = *apString++;
            if (!c)
                break;
            ++uiCount;
            uiCRC = uiCRCTable[(c ^ uiCRC) & 0xFF] ^ (uiCRC >> 8);
        }
        break;
    }
    aiCRC = uiCRC;
    return uiCount;
}
}  // namespace BSCRC32
}   // namespace ns_BSCRC32_GenerateCRC_char_uint64_ForceCaseMode

// @f4 0x141b106b0  bscore/BSCRC32.cpp:170
namespace ns_BSCRC32_GenerateCRC_char_uint64 {
extern unsigned int uiCRCTable[];
namespace BSCRC32 {
    unsigned int GenerateCRC(unsigned int&,const char*,uint64_t,const char*,unsigned int);
}
// src: PC_PDB_2019 0x141b106b0
unsigned int BSCRC32::GenerateCRC(unsigned int& aiCRC,const char* apString,uint64_t auiNBytes,const char* apRemappingTable,unsigned int aInitialValue) {
    unsigned int uilen=0;
    unsigned int uiCRC=aInitialValue;
    if(auiNBytes) {
        do {
            unsigned int c=apRemappingTable[*apString];
            --auiNBytes;
            ++apString;
            if(c==0) break;
            unsigned int shifted=uiCRC>>8;
            size_t tableIndex=c;
            tableIndex^=uiCRC;
            ++uilen;
            uiCRC=uiCRCTable[tableIndex & 0xff]^shifted;
        } while(auiNBytes);
    }
    aiCRC=uiCRC;
    return uilen;
}
}   // namespace ns_BSCRC32_GenerateCRC_char_uint64

// @f4 0x141b10740  bscore/BSCRC32.cpp:192
namespace ns_BSCRC32_GenerateCRC {
extern const unsigned int uiCRCTable[256];   // uiCRCTable

// src: PC_PDB_2019
class BSCRC32 {
public:
    static void GenerateCRC(unsigned int& aiCRC, const void* apData, unsigned int aiByteCount, unsigned int aInitialValue);
};

// src: PC_PDB_2019 0x141b10740
void BSCRC32::GenerateCRC(unsigned int& aiCRC, const void* apData, unsigned int aiByteCount, unsigned int aInitialValue)
{
    const char* p = static_cast<const char*>(apData);
    unsigned int uiCRC = aInitialValue;
    while (aiByteCount--) {
        char c = *p++;
        uiCRC = uiCRCTable[(uiCRC ^ c) & 0xff] ^ (uiCRC >> 8);
    }
    aiCRC = uiCRC;
}
}   // namespace ns_BSCRC32_GenerateCRC

// @f4 0x141b107a0  bscore/BSCRC32.cpp:210
// src: PC_PDB_2019 0x141b107a0

extern "C" extern const uint32_t uiCRCTable[];

void BSCRC32_GenerateCRC_2(uint32_t& aiCRC, uint32_t auiData, uint32_t aInitialValue) {
    uint32_t uiCRC = aInitialValue;
    for (int i = 0; i < 4; ++i) {
        uiCRC = uiCRCTable[(uiCRC ^ auiData) & 0xff] ^ (uiCRC >> 8);
        auiData >>= 8;
    }
    aiCRC = uiCRC;
}

// @f4 0x141b10830  bscore/BSCRC32.cpp:229
namespace ns_BSCRC32_GenerateCRC_uint64 {
namespace BSCRC32 {
extern const uint32_t uiCRCTable[256];   // uiCRCTable
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PC_PDB_2019 0x141b10830
// CRC-32 of the eight bytes of a 64-bit value, continuing from aInitialValue.
void BSCRC32::GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue)
{
    uint64_t crc = aInitialValue;
    for (int i = 0; i < 7; ++i) {
        crc = uiCRCTable[(crc ^ auiData) & 0xff] ^ (crc >> 8);
        auiData >>= 8;
    }
    uint32_t index = static_cast<uint32_t>((crc ^ auiData) & 0xff);
    aiCRC = uiCRCTable[index] ^ static_cast<uint32_t>(crc >> 8);
}
}   // namespace ns_BSCRC32_GenerateCRC_uint64
