#include "f4_common.h"
#include "Setting.h"

// src: RTTI (?ReadSetting@RegSettingCollection@@UEAA_NAEAVSetting@@@Z).
extern "C" __declspec(dllimport) long RegQueryValueExA(void* hKey, const char* name, uint32_t reserved,
                                                       uint32_t* type, uint8_t* data, uint32_t* size);
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);
void Setting_operator_assign_char(Setting* self, const char* value);

bool RegSettingCollection::ReadSetting(Setting& setting)
{
    bool bres = false;
    bool bopen = false;
    const char* key = setting.pKey;
    if (!key)
        goto done;

    bopen = (this->pHandle == 0);
    if (bopen)
    {
        void** vt = *(void***)this;
        reinterpret_cast<RegSettingCollection*>(this)->Open(0);
    }

    if (this->pHandle == 0)
        goto done;

    {
        uint32_t isize = setting.DataSize();
        int type = Setting::DataType(setting.pKey);
        uint32_t regType;
        switch (type) {
        case 0:  regType = 3; break;
        case 6:  regType = 1; break;
        default: regType = 4; break;
        }
        uint32_t itype = regType;

        char ptempKey[0x40];
        uint8_t pstring[0x104];
        const char* name;
        uint8_t* vpin;
        if (regType == 1)
        {
            strcpy_s(ptempKey, 0x40, key);
            ptempKey[0] = 's';
            name = ptempKey;
            pstring[0] = 0;
            isize = 0x104;
            vpin = pstring;
        }
        else
        {
            name = key;
            vpin = (uint8_t*)&setting.uValue;
        }

        long err = RegQueryValueExA(this->pHandle, name, 0, &itype, vpin, &isize);
        bres = (err == 0);
        if (bres && itype == 1)
            Setting_operator_assign_char(&setting, (const char*)pstring);
    }

done:
    if (bopen)
    {
        void** vt = *(void***)this;
        reinterpret_cast<RegSettingCollection*>(this)->Close();
    }
    return bres;
}
