// Functions of bsmain/XINISetting in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include "NiExtraData.h"
#include "NiRefObject.h"

// @f4 0x141c937e0
namespace ns_INISettingCollection_Open {
struct SelfLinkedObject
{
    uint8_t objectState[0x110];
    SelfLinkedObject* activeLink;

    bool INISettingCollection_Open();
};

bool SelfLinkedObject::INISettingCollection_Open()
{
    activeLink = this;
    return true;
}
}   // namespace ns_INISettingCollection_Open

// @f4 0x141c937f0
namespace ns_INISettingCollection_Close {
// Stand-in for INISettingCollection.
struct SettingCollection {
    char pad000[0x110];
    void* handle;  // 110

    bool INISettingCollection_Close();
};

// src: RTTI - INISettingCollection, virtual function slot 6: close (forget the file handle); always succeeds.
bool SettingCollection::INISettingCollection_Close()
{
    handle = NULL;
    return true;
}
}   // namespace ns_INISettingCollection_Close

// @f4 0x141c93870
namespace ns_INISettingCollection_SubKey {
struct NamedEntry {
    void INISettingCollection_SubKey(char* prefix);

    uint8_t unk00[0x10];
    const char* name;
};

// Copies the part of the name before the first ':' (or all of it).
void NamedEntry::INISettingCollection_SubKey(char* prefix) {
    if (!prefix) {
        return;
    }
    *prefix = 0;
    const char* text = name;
    if (text) {
        const char* colon = strchr(text, ':');
        size_t span = colon ? static_cast<size_t>(colon - text) : strlen(text);
        uint32_t length = static_cast<uint32_t>(span);
        strncpy_s(prefix, length + static_cast<size_t>(1), text, length);
        prefix[length] = 0;
    }
}
}   // namespace ns_INISettingCollection_SubKey
