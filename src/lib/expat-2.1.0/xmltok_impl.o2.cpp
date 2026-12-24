// Functions of lib/expat-2.1.0/xmltok_impl in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142444820
namespace ns_little2_scanCdataSection {
extern "C" int little2_scanCdataSection_2(const char* begin, const char* end, const char** out)
{
    if (end - begin < 0xC) {
        return -1;
    }

    const char* p = begin;
    const char* lit = "CDATA[";
    int i = 0;
    while (i < 6) {
        if (p[1] != 0) {
            *out = p;
            return 0;
        }
        if (p[0] != lit[i]) {
            *out = p;
            return 0;
        }
        ++i;
        p += 2;
    }

    *out = p;
    return 8;
}
}   // namespace ns_little2_scanCdataSection

// @f4 0x1424475c0
namespace ns_little2_predefinedEntityName {
// p points at one UTF-16LE code unit, read byte by byte.
static inline bool Is(const char* p, char value)
{
    return p[1] == 0 && p[0] == value;
}

struct EntityDecoder
{
    int little2_predefinedEntityName_2(const char* begin, const char* end);
};

// Named XML entity (between '&' and ';', UTF-16LE text) to its character.
int EntityDecoder::little2_predefinedEntityName_2(const char* begin, const char* end)
{
    switch ((end - begin) / 2)
    {
    case 2:
        if (Is(begin + 2, 't') && begin[1] == 0)
        {
            int c = begin[0];
            switch (c)
            {
            case 'l':
                return '<';
            case 'g':
                return '>';
            }
        }
        break;
    case 3:
        if (Is(begin, 'a') && Is(begin + 2, 'm') && Is(begin + 4, 'p'))
            return '&';
        break;
    case 4:
        if (begin[1] == 0)
        {
            int c = begin[0];
            switch (c)
            {
            case 'q':
                if (Is(begin + 2, 'u') && Is(begin + 4, 'o') && Is(begin + 6, 't'))
                    return '"';
                break;
            case 'a':
                if (Is(begin + 2, 'p') && Is(begin + 4, 'o') && Is(begin + 6, 's'))
                    return '\'';
                break;
            }
        }
        break;
    }
    return 0;
}
}   // namespace ns_little2_predefinedEntityName

// @f4 0x142447840
namespace ns_little2_nameMatchesAscii {
// Compares a narrow NUL-terminated string against a byte pair string.
int little2_nameMatchesAscii_2(void* context, const char* current, const char* end, const char* narrow)
{
    char ch = *narrow;
    while (ch != 0)
    {
        if (current == end || current[1] != 0 || *current != ch)
            return 0;
        ch = *++narrow;
        current += 2;
    }
    return current == end;
}
}   // namespace ns_little2_nameMatchesAscii

// @f4 0x1424480f0
namespace ns_big2_scanCdataSection {
enum
{
    XML_TOK_PARTIAL = -1,
    XML_TOK_INVALID = 0,
    XML_TOK_CDATA_SECT_OPEN = 8
};

// src: expat 2.1.0 xmltok_impl.c (scanCdataSection for big-endian UTF-16, two bytes per character)
extern "C" int big2_scanCdataSection(const char* ptr, const char* end, const char** nextTokPtr)
{
    static const char CDATA_LSQB[] = { 'C', 'D', 'A', 'T', 'A', '[' };
    int i;
    // CDATA[
    if (end - ptr < 6 * 2)
        return XML_TOK_PARTIAL;
    for (i = 0; i < 6; i++, ptr += 2) {
        if (!(ptr[0] == 0 && ptr[1] == CDATA_LSQB[i])) {
            *nextTokPtr = ptr;
            return XML_TOK_INVALID;
        }
    }
    *nextTokPtr = ptr;
    return XML_TOK_CDATA_SECT_OPEN;
}
}   // namespace ns_big2_scanCdataSection

// @f4 0x14244b0c0
namespace ns_big2_nameMatchesAscii {
int big2_nameMatchesAscii(void* unused, const uint8_t* cur, const uint8_t* end, const char* text)
{
    while (*text) {
        if (cur == end || cur[0] != 0 || cur[1] != (uint8_t)*text)
            return 0;
        ++text;
        cur += 2;
    }
    return cur == end;
}
}   // namespace ns_big2_nameMatchesAscii
