// Functions of bsgraphics/BSGraphicsState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x142af6830
namespace ns_init_BSGraphics_bAsyncResourceCopies {
// src: placeholder name init_BSGraphics_bAsyncResourceCopies (dynamic initializer for 'bAsyncResourceCopies', PC_PDB_2019 0x142af6830)

extern SettingT<INISettingCollection> BSGraphics_bAsyncResourceCopies;
extern void atexit_BSGraphics_bAsyncResourceCopies();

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
        IniSettingAccess::AddToCollection(&BSGraphics_bAsyncResourceCopies);
    }
};

int init_BSGraphics_bAsyncResourceCopies()
{
    reinterpret_cast<SettingInit &>(BSGraphics_bAsyncResourceCopies).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bAsyncResourceCopies);
}
}   // namespace ns_init_BSGraphics_bAsyncResourceCopies

// @f4 0x142af68a0
namespace ns_init_BSGraphics_bBorderless {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_bBorderless (dynamic initializer for 'bBorderless', PC_PDB_2019 0x142af68a0)

extern SettingT<INIPrefSettingCollection> BSGraphics_bBorderless;
extern void atexit_BSGraphics_bBorderless();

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

int init_BSGraphics_bBorderless()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_bBorderless);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_bBorderless).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bBorderless);
}
}   // namespace ns_init_BSGraphics_bBorderless

// @f4 0x142af6910
namespace ns_init_BSGraphics_bEnableCameraCache {
// src: placeholder name init_BSGraphics_bEnableCameraCache (dynamic initializer for 'bEnableCameraCache', PC_PDB_2019 0x142af6910)

extern SettingT<INISettingCollection> BSGraphics_bEnableCameraCache;
extern void atexit_BSGraphics_bEnableCameraCache();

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
        IniSettingAccess::AddToCollection(&BSGraphics_bEnableCameraCache);
    }
};

int init_BSGraphics_bEnableCameraCache()
{
    reinterpret_cast<SettingInit &>(BSGraphics_bEnableCameraCache).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bEnableCameraCache);
}
}   // namespace ns_init_BSGraphics_bEnableCameraCache

// @f4 0x142af6980
namespace ns_init_BSGraphics_bFullScreen {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_bFullScreen (dynamic initializer for 'bFullScreen', PC_PDB_2019 0x142af6980)

extern SettingT<INIPrefSettingCollection> BSGraphics_bFullScreen;
extern void atexit_BSGraphics_bFullScreen();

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

int init_BSGraphics_bFullScreen()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_bFullScreen);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_bFullScreen).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bFullScreen);
}
}   // namespace ns_init_BSGraphics_bFullScreen

// @f4 0x142af69f0
namespace ns_init_BSGraphics_bMaximizeWindow {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_bMaximizeWindow (dynamic initializer for 'bMaximizeWindow', PC_PDB_2019 0x142af69f0)

extern SettingT<INIPrefSettingCollection> BSGraphics_bMaximizeWindow;
extern void atexit_BSGraphics_bMaximizeWindow();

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

int init_BSGraphics_bMaximizeWindow()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_bMaximizeWindow);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_bMaximizeWindow).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bMaximizeWindow);
}
}   // namespace ns_init_BSGraphics_bMaximizeWindow

// @f4 0x142af6a60
namespace ns_init_BSGraphics_bTopMostWindow {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_bTopMostWindow (dynamic initializer for 'bTopMostWindow', PC_PDB_2019 0x142af6a60)

extern SettingT<INIPrefSettingCollection> BSGraphics_bTopMostWindow;
extern void atexit_BSGraphics_bTopMostWindow();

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

int init_BSGraphics_bTopMostWindow()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_bTopMostWindow);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_bTopMostWindow).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bTopMostWindow);
}
}   // namespace ns_init_BSGraphics_bTopMostWindow

// @f4 0x142af6ad0
namespace ns_init_BSGraphics_gState {
struct GlobalObject;
extern GlobalObject BSGraphics_gState;
void BSGraphics_State_ctor(GlobalObject* object);
void atexit_BSGraphics_gState();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSGraphics_gState()
{
    BSGraphics_State_ctor(&BSGraphics_gState);
    return atexit_atonexit(atexit_BSGraphics_gState);
}
}   // namespace ns_init_BSGraphics_gState

// @f4 0x142af6af0
namespace ns_init_BSGraphics_iINIScreenHeight {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_iINIScreenHeight (dynamic initializer for 'iINIScreenHeight', PC_PDB_2019 0x142af6af0)

extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenHeight;
extern void atexit_BSGraphics_iINIScreenHeight();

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

int init_BSGraphics_iINIScreenHeight()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_iINIScreenHeight);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_iINIScreenHeight).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_iINIScreenHeight);
}
}   // namespace ns_init_BSGraphics_iINIScreenHeight

// @f4 0x142af6b60
namespace ns_init_BSGraphics_iINIScreenPosX {
// src: placeholder name init_BSGraphics_iINIScreenPosX (dynamic initializer for 'iINIScreenPosX', PC_PDB_2019 0x142af6b60)

extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosX;
extern void atexit_BSGraphics_iINIScreenPosX();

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
        IniSettingAccess::AddToCollection(&BSGraphics_iINIScreenPosX);
    }
};

int init_BSGraphics_iINIScreenPosX()
{
    reinterpret_cast<SettingInit &>(BSGraphics_iINIScreenPosX).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_iINIScreenPosX);
}
}   // namespace ns_init_BSGraphics_iINIScreenPosX

// @f4 0x142af6bd0
namespace ns_init_BSGraphics_iINIScreenPosY {
// src: placeholder name init_BSGraphics_iINIScreenPosY (dynamic initializer for 'iINIScreenPosY', PC_PDB_2019 0x142af6bd0)

extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosY;
extern void atexit_BSGraphics_iINIScreenPosY();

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
        IniSettingAccess::AddToCollection(&BSGraphics_iINIScreenPosY);
    }
};

int init_BSGraphics_iINIScreenPosY()
{
    reinterpret_cast<SettingInit &>(BSGraphics_iINIScreenPosY).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_iINIScreenPosY);
}
}   // namespace ns_init_BSGraphics_iINIScreenPosY

// @f4 0x142af6c40
namespace ns_init_BSGraphics_iINIScreenWidth {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_iINIScreenWidth (dynamic initializer for 'iINIScreenWidth', PC_PDB_2019 0x142af6c40)

extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenWidth;
extern void atexit_BSGraphics_iINIScreenWidth();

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

int init_BSGraphics_iINIScreenWidth()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_iINIScreenWidth);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_iINIScreenWidth).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_iINIScreenWidth);
}
}   // namespace ns_init_BSGraphics_iINIScreenWidth

// @f4 0x142af6cb0
namespace ns_init_BSGraphics_iPresentInterval {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_iPresentInterval (dynamic initializer for 'iPresentInterval', PC_PDB_2019 0x142af6cb0)

extern SettingT<INIPrefSettingCollection> BSGraphics_iPresentInterval;
extern void atexit_BSGraphics_iPresentInterval();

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

int init_BSGraphics_iPresentInterval()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_iPresentInterval);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_iPresentInterval).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_iPresentInterval);
}
}   // namespace ns_init_BSGraphics_iPresentInterval

// @f4 0x142bff330
namespace ns_atexit_BSGraphics_bAsyncResourceCopies {
// src: PC_PDB_2019 0x142bff330
// BSGraphics::`dynamic atexit destructor for 'bAsyncResourceCopies''
// Exit-time destructor of the async resource copy setting: re-points the object at its own vtable and removes it
// from the INI setting collection before the base Setting is destroyed.

extern SettingT<INISettingCollection> BSGraphics_bAsyncResourceCopies;

void atexit_BSGraphics_bAsyncResourceCopies()
{
    BSGraphics_bAsyncResourceCopies.~SettingT();
}
}   // namespace ns_atexit_BSGraphics_bAsyncResourceCopies

// @f4 0x142bff380
namespace ns_atexit_BSGraphics_bBorderless {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_bBorderless;

void atexit_BSGraphics_bBorderless()
{
    BSGraphics_bBorderless.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_bBorderless

// @f4 0x142bff3d0
namespace ns_atexit_BSGraphics_bEnableCameraCache {
extern SettingT<INISettingCollection> BSGraphics_bEnableCameraCache;

// src: PC_PDB_2019 0x142bff3d0
void atexit_BSGraphics_bEnableCameraCache()
{
    BSGraphics_bEnableCameraCache.~SettingT();
}
}   // namespace ns_atexit_BSGraphics_bEnableCameraCache

// @f4 0x142bff420
namespace ns_atexit_BSGraphics_bFullScreen {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_bFullScreen;

void atexit_BSGraphics_bFullScreen()
{
    BSGraphics_bFullScreen.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_bFullScreen

// @f4 0x142bff470
namespace ns_atexit_BSGraphics_bMaximizeWindow {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_bMaximizeWindow;

void atexit_BSGraphics_bMaximizeWindow()
{
    BSGraphics_bMaximizeWindow.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_bMaximizeWindow

// @f4 0x142bff4c0
namespace ns_atexit_BSGraphics_bTopMostWindow {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_bTopMostWindow;

void atexit_BSGraphics_bTopMostWindow()
{
    BSGraphics_bTopMostWindow.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_bTopMostWindow

// @f4 0x142bff510
namespace ns_atexit_BSGraphics_gState {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSGraphics_gState;
void BSGraphics_State_dtor(void *object);

void atexit_BSGraphics_gState() { BSGraphics_State_dtor(&BSGraphics_gState); }
}   // namespace ns_atexit_BSGraphics_gState

// @f4 0x142bff520
namespace ns_atexit_BSGraphics_iINIScreenHeight {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenHeight;

void atexit_BSGraphics_iINIScreenHeight()
{
    BSGraphics_iINIScreenHeight.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_iINIScreenHeight

// @f4 0x142bff570
namespace ns_atexit_BSGraphics_iINIScreenPosX {
// src: placeholder name atexit_BSGraphics_iINIScreenPosX (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff570)

extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosX;

void atexit_BSGraphics_iINIScreenPosX()
{
    BSGraphics_iINIScreenPosX.~SettingT();
}
}   // namespace ns_atexit_BSGraphics_iINIScreenPosX

// @f4 0x142bff5c0
namespace ns_atexit_BSGraphics_iINIScreenPosY {
// src: placeholder name atexit_BSGraphics_iINIScreenPosY (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff5c0)

extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosY;

void atexit_BSGraphics_iINIScreenPosY()
{
    BSGraphics_iINIScreenPosY.~SettingT();
}
}   // namespace ns_atexit_BSGraphics_iINIScreenPosY

// @f4 0x142bff610
namespace ns_atexit_BSGraphics_iINIScreenWidth {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenWidth;

void atexit_BSGraphics_iINIScreenWidth()
{
    BSGraphics_iINIScreenWidth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_iINIScreenWidth

// @f4 0x142bff660
namespace ns_atexit_BSGraphics_iPresentInterval {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_iPresentInterval;

void atexit_BSGraphics_iPresentInterval()
{
    BSGraphics_iPresentInterval.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_iPresentInterval
