// Functions of bsgraphics/win32/BSD3DResourceCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7210
namespace ns_init_iMaxNumberOfCopiesPerFrame {
// src: placeholder name init_iMaxNumberOfCopiesPerFrame (dynamic initializer for 'iMaxNumberOfCopiesPerFrame', PC_PDB_2019 0x142af7210)

extern SettingT<INISettingCollection> iMaxNumberOfCopiesPerFrame_2;
extern void atexit_iMaxNumberOfCopiesPerFrame();

struct IniSettingAccess : SettingT<INISettingCollection> {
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

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iMaxNumberOfCopiesPerFrame_2);
    }
};

int init_iMaxNumberOfCopiesPerFrame()
{
    reinterpret_cast<SettingInit &>(iMaxNumberOfCopiesPerFrame_2).SettingInit::SettingInit();
    return atexit(atexit_iMaxNumberOfCopiesPerFrame);
}
}   // namespace ns_init_iMaxNumberOfCopiesPerFrame

// @f4 0x142af7280
namespace ns_init_pDeviceProxy {
void atexit_pDeviceProxy();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_pDeviceProxy()
{
    atexit_atonexit(atexit_pDeviceProxy);
}
}   // namespace ns_init_pDeviceProxy
