#include "f4_common.h"
#include <string.h>

inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// src: PC_PDB_2019 0x140cf33f0

class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(const char* text);
    void* pData;
};

extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern "C" char string_2[];
extern "C" char string_778[];
extern "C" char string_27[];
extern "C" char string_779[];
extern "C" const char* sModdedString_uValue_str;
extern "C" const char* sSurvivalString_uValue_str;
extern "C" unsigned int ModdedSaveFlag_2;
extern "C" unsigned int SurvivalSaveFlag_2;

namespace {
void TranslatePlayerIDToPlayerNameSuffix(unsigned __int64 aPlayerID, BSFixedString& arNameSuffix)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    arNameSuffix = BSFixedString_QEmptyString_empty;

    uint64_t highFlags = aPlayerID >> 32;
    if (!highFlags)
        return;

    char buffer[0x104];
    memset(buffer, 0, 0x104);
    strcat_s(buffer, 0x104, string_778);

    bool hasFirst = false;
    if (highFlags & ModdedSaveFlag_2)
    {
        strcat_s(buffer, 0x104, sModdedString_uValue_str);
        hasFirst = true;
    }

    if (highFlags & SurvivalSaveFlag_2)
    {
        if (hasFirst)
            strcat_s(buffer, 0x104, string_27);
        strcat_s(buffer, 0x104, sSurvivalString_uValue_str);
    }

    strcat_s(buffer, 0x104, string_779);
    arNameSuffix = buffer;
}
} // namespace
