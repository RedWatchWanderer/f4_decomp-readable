// Functions of bsmain/XRegSetting in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"

// @f4 0x141cf7710
namespace ns_RegSettingCollection_WriteSetting {
struct RegistryValue
{
    uint64_t unk00;
    uint64_t data;
    const char* name;
};

struct RegistryKey
{
    virtual void unk00_141cf7710();
    virtual void unk08_141cf7710();
    virtual void unk10_141cf7710();
    virtual void unk18_141cf7710();
    virtual void unk20_141cf7710();
    virtual void open_141cf7710(bool open);
    virtual void close();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    HKEY key;
};

uint32_t Setting_DataSize(RegistryValue* value);
uint32_t Setting_DataType(const char* name);

bool RegSettingCollection_WriteSetting(RegistryKey* keyObj, RegistryValue* value)
{
    const char* name = value->name;
    bool succeeded = false;

    if (name != 0)
    {
        bool needsOpen = (keyObj->key == 0);
        if (needsOpen)
            keyObj->open_141cf7710(true);

        if (keyObj->key != 0)
        {
            uint32_t dataSize = Setting_DataSize(value);
            uint32_t type = Setting_DataType(name);
            if (type == 1)
            {
                char buffer[64];
                strcpy_s(buffer, sizeof(buffer), name);
                buffer[0] = 's';
                name = buffer;
            }
            succeeded = RegSetValueExA(keyObj->key, name, 0, type, (const BYTE*)&value->data, dataSize) == ERROR_SUCCESS;
        }

        if (needsOpen)
            keyObj->close();
    }

    return succeeded;
}
}   // namespace ns_RegSettingCollection_WriteSetting

// @f4 0x141cf7950
namespace ns_RegSettingCollection_Open {
struct RegSettingCollection {
    void* vtable;
    char keyName[264];
    HKEY handle;
    bool Open(bool create);
};
bool RegSettingCollection::Open(bool create)
{
    DWORD disposition;
    bool result = false;
    if (create)
        result = RegCreateKeyExA(HKEY_LOCAL_MACHINE, keyName, 0, 0, 0, KEY_ALL_ACCESS, 0, &handle, &disposition) == 0;
    else
        result = RegOpenKeyExA(HKEY_LOCAL_MACHINE, keyName, 0, KEY_ALL_ACCESS, &handle) == 0;
    return result;
}
}   // namespace ns_RegSettingCollection_Open

// @f4 0x141cf79d0
namespace ns_RegSettingCollection_Close {
extern "C" __declspec(dllimport) long __stdcall RegCloseKey(void* hkey);

struct Cls {
    uint8_t unk00[0x110];
    void* regKey;
};

extern "C" bool RegSettingCollection_Close(Cls* self) {
    void* key = self->regKey;
    if (key != nullptr) {
        bool success = (RegCloseKey(key) == 0);
        self->regKey = nullptr;
        return success;
    }

    return true;
}
}   // namespace ns_RegSettingCollection_Close

// @f4 0x141cf7a10
namespace ns_RegSettingCollection_GetType {
struct Request;

int Setting_DataType(Request* request);

struct RequestHandle
{
    uint8_t unk00[0x10];
    Request* request;  // 0x10

    int RegSettingCollection_GetType();
};

// Maps the request's state: 3 when idle, 1 when finished (state 6), 4 otherwise.
int RequestHandle::RegSettingCollection_GetType()
{
    int state = Setting_DataType(request);
    if (state)
        return state != 6 ? 4 : 1;
    return 3;
}
}   // namespace ns_RegSettingCollection_GetType
