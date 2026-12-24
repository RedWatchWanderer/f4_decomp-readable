// Functions of bsgraphics/win32/BSGraphicsRenderer_StateObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7290
namespace ns_init_BSGraphics_iMaxAnisotropy {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_iMaxAnisotropy (dynamic initializer for 'iMaxAnisotropy', PC_PDB_2019 0x142af7290)

extern SettingT<INIPrefSettingCollection> BSGraphics_iMaxAnisotropy;
extern void atexit_BSGraphics_iMaxAnisotropy();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

int init_BSGraphics_iMaxAnisotropy()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_iMaxAnisotropy);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_iMaxAnisotropy).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_iMaxAnisotropy);
}
}   // namespace ns_init_BSGraphics_iMaxAnisotropy
