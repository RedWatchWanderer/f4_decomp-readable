// Functions of bsmain/XRegSetting in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"
#include "enums/Setting_SETTING_TYPE.h"

// @f4 0x141cf7710  bsmain/XRegSetting.cpp:72
namespace ns_RegSettingCollection_WriteSetting {
struct Setting
{
    uint64_t unk00;
    uint64_t uValue;
    const char* pKey;
};

struct RegSettingCollection
{
    virtual void LocalUnk00();
    virtual void LocalUnk08();
    virtual void LocalUnk10();
    virtual void LocalUnk18();
    virtual void LocalUnk20();
    virtual bool Open(bool open);
    virtual bool Close();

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
    HKEY pHandle;
};

uint32_t Setting_DataSize(Setting* value);
uint32_t Setting_DataType(const char* name);

bool RegSettingCollection_WriteSetting(RegSettingCollection* keyObj, Setting& arSetting)
{
    const char* pkey = arSetting.pKey;
    bool bres = false;

    if (pkey != 0)
    {
        bool bopen = (keyObj->pHandle == 0);
        if (bopen)
            keyObj->Open(true);

        if (keyObj->pHandle != 0)
        {
            uint32_t isize = Setting_DataSize(&arSetting);
            uint32_t dwtype = Setting_DataType(pkey);
            if (dwtype == 1)
            {
                char ptempKey[64];
                strcpy_s(ptempKey, sizeof(ptempKey), pkey);
                ptempKey[0] = 's';
                pkey = ptempKey;
            }
            bres = RegSetValueExA(keyObj->pHandle, pkey, 0, dwtype, (const BYTE*)&arSetting.uValue, isize) == ERROR_SUCCESS;
        }

        if (bopen)
            keyObj->Close();
    }

    return bres;
}
}   // namespace ns_RegSettingCollection_WriteSetting

// @f4 0x141cf7950  bsmain/XRegSetting.cpp:180
struct RegSettingCollection {
    void* vtable;
    char keyName[264];
    HKEY pHandle;
    bool Open(bool bWrite);
};
bool RegSettingCollection::Open(bool bWrite)
{
    DWORD dwthrowAway;
    bool bres = false;
    if (bWrite)
        bres = RegCreateKeyExA(HKEY_LOCAL_MACHINE, keyName, 0, 0, 0, KEY_ALL_ACCESS, 0, &pHandle, &dwthrowAway) == 0;
    else
        bres = RegOpenKeyExA(HKEY_LOCAL_MACHINE, keyName, 0, KEY_ALL_ACCESS, &pHandle) == 0;
    return bres;
}

// @f4 0x141cf79d0  bsmain/XRegSetting.cpp:206
namespace ns_RegSettingCollection_Close {
extern "C" __declspec(dllimport) long __stdcall RegCloseKey(void* hkey);

struct RegSettingCollection {
    uint8_t unk00[0x110];
    void* pHandle;
};

extern "C" bool RegSettingCollection_Close(RegSettingCollection* self) {
    void* key = self->pHandle;
    if (key != nullptr) {
        bool bres = (RegCloseKey(key) == 0);
        self->pHandle = nullptr;
        return bres;
    }

    return true;
}
}   // namespace ns_RegSettingCollection_Close

// @f4 0x141cf7a10  bsmain/XRegSetting.cpp:226
namespace ns_RegSettingCollection_GetType {
struct Request;

int Setting_DataType(Request* request);

struct Setting
{
    uint8_t unk00[0x10];
    Request* pKey;  // 0x10

    int RegSettingCollection_GetType();
};

// Maps the request's state: 3 when idle, 1 when finished (state 6), 4 otherwise.
int Setting::RegSettingCollection_GetType()
{
    int etype = Setting_DataType(pKey);
    if (etype)
        return etype != Setting_SETTING_TYPE::ST_STRING ? 4 : 1;
    return 3;
}
}   // namespace ns_RegSettingCollection_GetType
