// Functions of bsgraphics/win32/BSGraphicsRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "shared/SettingLifetime.h"

// @f4 0x142af5c70
namespace ns_init_NVHBAO_bBackgroundAOEnable {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// Dynamic initializer of NVHBAO::bBackgroundAOEnable: files the allocation under context 99 and adds the
// setting to its INI preference collection.
// src: PDB 1.10.155 (0x142af5c70; object at 0x14384f850)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBackgroundAOEnable;   // NVHBAO::bBackgroundAOEnable

void atexit_NVHBAO_bBackgroundAOEnable();   // the setting's dynamic atexit destructor

// The constructor body the game wrote for every setting.
class SettingInitializer : public SettingT<INIPrefSettingCollection>
{
public:
    static void AddToCollection(SettingT<INIPrefSettingCollection>* setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

// The engine files a setting's allocation under memory context 99 for the duration of the call.
struct MemoryContextScope
{
    uint32_t previousContext;
    MemoryContextScope() : previousContext(etMemContextS) { etMemContextS = 99; }
    ~MemoryContextScope() { etMemContextS = previousContext; }
};

void init_NVHBAO_bBackgroundAOEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope;
            SettingInitializer::AddToCollection(&NVHBAO_bBackgroundAOEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bBackgroundAOEnable).SettingInit::SettingInit();
    atexit(atexit_NVHBAO_bBackgroundAOEnable);
}
}   // namespace ns_init_NVHBAO_bBackgroundAOEnable

// @f4 0x142af5ce0
namespace ns_init_NVHBAO_bBlurEnable {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_NVHBAO_bBlurEnable (dynamic initializer for 'bBlurEnable', PC_PDB_2019 0x142af5ce0)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBlurEnable;
extern void atexit_NVHBAO_bBlurEnable();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_NVHBAO_bBlurEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_bBlurEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bBlurEnable).SettingInit::SettingInit();
    return atexit(atexit_NVHBAO_bBlurEnable);
}
}   // namespace ns_init_NVHBAO_bBlurEnable

// @f4 0x142af5d50
namespace ns_init_NVHBAO_bBlurSharpnessProfileEnable {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_NVHBAO_bBlurSharpnessProfileEnable (dynamic initializer for 'bBlurSharpnessProfileEnable', PC_PDB_2019 0x142af5d50)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBlurSharpnessProfileEnable;
extern void atexit_NVHBAO_bBlurSharpnessProfileEnable();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_NVHBAO_bBlurSharpnessProfileEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_bBlurSharpnessProfileEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bBlurSharpnessProfileEnable).SettingInit::SettingInit();
    return atexit(atexit_NVHBAO_bBlurSharpnessProfileEnable);
}
}   // namespace ns_init_NVHBAO_bBlurSharpnessProfileEnable

// @f4 0x142af5dc0
namespace ns_init_NVHBAO_bDepthThresholdEnable {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_NVHBAO_bDepthThresholdEnable (dynamic initializer for 'bDepthThresholdEnable', PC_PDB_2019 0x142af5dc0)

extern SettingT<INIPrefSettingCollection> NVHBAO_bDepthThresholdEnable;
extern void atexit_NVHBAO_bDepthThresholdEnable();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_NVHBAO_bDepthThresholdEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_bDepthThresholdEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bDepthThresholdEnable).SettingInit::SettingInit();
    return atexit(atexit_NVHBAO_bDepthThresholdEnable);
}
}   // namespace ns_init_NVHBAO_bDepthThresholdEnable

// @f4 0x142af5e30
namespace ns_init_NVHBAO_bEnable {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_NVHBAO_bEnable (dynamic initializer for 'bEnable', PC_PDB_2019 0x142af5e30)

extern SettingT<INIPrefSettingCollection> NVHBAO_bEnable;
extern void atexit_NVHBAO_bEnable();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_NVHBAO_bEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_bEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bEnable).SettingInit::SettingInit();
    return atexit(atexit_NVHBAO_bEnable);
}
}   // namespace ns_init_NVHBAO_bEnable

// @f4 0x142af5ea0
namespace ns_init_BSGraphics_bShaderCache {
// src: placeholder name init_BSGraphics_bShaderCache (dynamic initializer for 'bShaderCache', PC_PDB_2019 0x142af5ea0)

extern SettingT<INISettingCollection> BSGraphics_bShaderCache;
extern void atexit_BSGraphics_bShaderCache();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&BSGraphics_bShaderCache);
    }
};

int init_BSGraphics_bShaderCache()
{
    reinterpret_cast<SettingInit &>(BSGraphics_bShaderCache).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bShaderCache);
}
}   // namespace ns_init_BSGraphics_bShaderCache

// @f4 0x142af5f10
namespace ns_init_NVHBAO_eBlurRadius {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_NVHBAO_eBlurRadius (dynamic initializer for 'eBlurRadius', PC_PDB_2019 0x142af5f10)

extern SettingT<INIPrefSettingCollection> NVHBAO_eBlurRadius;
extern void atexit_NVHBAO_eBlurRadius();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_NVHBAO_eBlurRadius()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_eBlurRadius);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_eBlurRadius).SettingInit::SettingInit();
    return atexit(atexit_NVHBAO_eBlurRadius);
}
}   // namespace ns_init_NVHBAO_eBlurRadius

// @f4 0x142af5f80
namespace ns_init_NVHBAO_eDepthClampMode {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_NVHBAO_eDepthClampMode (dynamic initializer for 'eDepthClampMode', PC_PDB_2019 0x142af5f80)

extern SettingT<INIPrefSettingCollection> NVHBAO_eDepthClampMode;
extern void atexit_NVHBAO_eDepthClampMode();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_NVHBAO_eDepthClampMode()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_eDepthClampMode);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_eDepthClampMode).SettingInit::SettingInit();
    return atexit(atexit_NVHBAO_eDepthClampMode);
}
}   // namespace ns_init_NVHBAO_eDepthClampMode

// @f4 0x142af65f0
namespace ns_init_BSGraphics_gRenderer {
extern uint64_t BSGraphics_pData;
extern volatile uint64_t BSGraphics_pDefaultContext;
extern uint64_t BSGraphics_gRenderer_Data_pShadowState;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pTexture;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_0;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_1;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_2;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_3;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_0;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_1;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_2;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_3;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_0;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_1;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_2;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_3;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_0;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_1;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_2;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_3;
extern __m128i BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth;

extern __declspec(thread) uint64_t BSGraphics_pCurContext;

extern "C" void BSGraphics_RendererData_ctor(uint64_t self);
extern "C" void atexit_atonexit(void* fn);
extern "C" void atexit_BSGraphics_gRenderer(void);

void init_BSGraphics_gRenderer(void)
{
    BSGraphics_RendererData_ctor((uint64_t)&BSGraphics_gRenderer_Data_pShadowState);
    BSGraphics_pData = (uint64_t)&BSGraphics_gRenderer_Data_pShadowState;
    uint64_t mem = BSGraphics_pCurContext;
    if (mem == 0)
        mem = BSGraphics_pDefaultContext;
    mem += 0x1b70;
    __m128i zero = _mm_setzero_si128();
    BSGraphics_gRenderer_Data_pShadowState = mem;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_0 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_0 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_0 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth = zero;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_0 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_1 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_1 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_1 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_1 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_2 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_2 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_2 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_2 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_3 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_3 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_3 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_3 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pTexture = 0;
    atexit_atonexit((void*)&atexit_BSGraphics_gRenderer);
}
}   // namespace ns_init_BSGraphics_gRenderer

// @f4 0x142af66e0
namespace ns_init_BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA {
extern unsigned char BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA_0_TexCoordTransform_b[];

void init_BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA()
{
    uint32_t loopValue1 = 0x3fff;
    uint64_t loopValue2 = reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA_0_TexCoordTransform_b);
    do {
        loopValue1 = (loopValue1 - 1);
        *reinterpret_cast<uint64_t*>(loopValue2 - 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue2) = static_cast<uint64_t>(0);
        loopValue2 = loopValue2 + 0x38;
    } while (static_cast<int32_t>(loopValue1) >= 0);
}
}   // namespace ns_init_BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA

// @f4 0x142af6710
namespace ns_init_BSGraphics_pAlphaTestZPrePassDrawDataA {
struct Slot48 { void* pad; void* a; void* b; char rest[0x30]; };
extern Slot48 BSGraphics_pAlphaTestZPrePassDrawDataA_0_pAlpha[];
void ClearSlotTable() { Slot48* p = BSGraphics_pAlphaTestZPrePassDrawDataA_0_pAlpha; for (int i = 0x3fff; i >= 0; --i, ++p) { p->a = 0; p->b = 0; } }
}   // namespace ns_init_BSGraphics_pAlphaTestZPrePassDrawDataA

// @f4 0x142af6740
namespace ns_init_BSGraphics_pFPAlphaTestZPrePassDrawDataA {
extern unsigned char BSGraphics_pFPAlphaTestZPrePassDrawDataA_0_TexCoordTransform_b[];

void init_BSGraphics_pFPAlphaTestZPrePassDrawDataA()
{
    uint32_t loopValue1 = 0x3fff;
    uint64_t loopValue2 = reinterpret_cast<uintptr_t>(BSGraphics_pFPAlphaTestZPrePassDrawDataA_0_TexCoordTransform_b);
    do {
        loopValue1 = (loopValue1 - 1);
        *reinterpret_cast<uint64_t*>(loopValue2 - 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue2) = static_cast<uint64_t>(0);
        loopValue2 = loopValue2 + 0x48;
    } while (static_cast<int32_t>(loopValue1) >= 0);
}
}   // namespace ns_init_BSGraphics_pFPAlphaTestZPrePassDrawDataA

// @f4 0x142af6770
namespace ns_init_BSGraphics_strShaderIDPath {
// src: placeholder name init_BSGraphics_strShaderIDPath (dynamic initializer for 'strShaderIDPath', PC_PDB_2019 0x142af6770)

extern SettingT<INISettingCollection> BSGraphics_strShaderIDPath;
extern void atexit_BSGraphics_strShaderIDPath();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&BSGraphics_strShaderIDPath);
    }
};

int init_BSGraphics_strShaderIDPath()
{
    reinterpret_cast<SettingInit &>(BSGraphics_strShaderIDPath).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_strShaderIDPath);
}
}   // namespace ns_init_BSGraphics_strShaderIDPath

// @f4 0x142bfec70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer

// @f4 0x142bfec80
namespace ns_atexit_BSGraphics_InputLayoutLock {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION BSGraphics_InputLayoutLock;

void atexit_BSGraphics_InputLayoutLock()
{
    DeleteCriticalSection(&BSGraphics_InputLayoutLock);
}
}   // namespace ns_atexit_BSGraphics_InputLayoutLock

// @f4 0x142bfec90
namespace ns_atexit_NVHBAO_bBackgroundAOEnable {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBackgroundAOEnable;

void atexit_NVHBAO_bBackgroundAOEnable()
{
    NVHBAO_bBackgroundAOEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_bBackgroundAOEnable

// @f4 0x142bfece0
namespace ns_atexit_NVHBAO_bBlurEnable {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBlurEnable;

void atexit_NVHBAO_bBlurEnable()
{
    NVHBAO_bBlurEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_bBlurEnable

// @f4 0x142bfed30
namespace ns_atexit_NVHBAO_bBlurSharpnessProfileEnable {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBlurSharpnessProfileEnable;

void atexit_NVHBAO_bBlurSharpnessProfileEnable()
{
    NVHBAO_bBlurSharpnessProfileEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_bBlurSharpnessProfileEnable

// @f4 0x142bfed80
namespace ns_atexit_NVHBAO_bDepthThresholdEnable {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bDepthThresholdEnable;

void atexit_NVHBAO_bDepthThresholdEnable()
{
    NVHBAO_bDepthThresholdEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_bDepthThresholdEnable

// @f4 0x142bfedd0
namespace ns_atexit_NVHBAO_bEnable {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bEnable;

void atexit_NVHBAO_bEnable()
{
    NVHBAO_bEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_bEnable

// @f4 0x142bfee20
namespace ns_atexit_BSGraphics_bShaderCache {
// src: placeholder name atexit_BSGraphics_bShaderCache (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bfee20)

extern SettingT<INISettingCollection> BSGraphics_bShaderCache;

void atexit_BSGraphics_bShaderCache()
{
    BSGraphics_bShaderCache.~SettingT();
}
}   // namespace ns_atexit_BSGraphics_bShaderCache

// @f4 0x142bfee70
namespace ns_atexit_NVHBAO_eBlurRadius {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_eBlurRadius;

void atexit_NVHBAO_eBlurRadius()
{
    NVHBAO_eBlurRadius.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_eBlurRadius

// @f4 0x142bfeec0
namespace ns_atexit_NVHBAO_eDepthClampMode {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_eDepthClampMode;

void atexit_NVHBAO_eDepthClampMode()
{
    NVHBAO_eDepthClampMode.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_eDepthClampMode

// @f4 0x142bfef10
namespace ns_atexit_NVHBAO_fBackgroundAOViewDepth {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBackgroundAOViewDepth;

void atexit_NVHBAO_fBackgroundAOViewDepth()
{
    NVHBAO_fBackgroundAOViewDepth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fBackgroundAOViewDepth

// @f4 0x142bfef60
namespace ns_atexit_NVHBAO_fBias {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBias;

void atexit_NVHBAO_fBias()
{
    NVHBAO_fBias.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fBias

// @f4 0x142bfefb0
namespace ns_atexit_NVHBAO_fBlurSharpness {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBlurSharpness;

void atexit_NVHBAO_fBlurSharpness()
{
    NVHBAO_fBlurSharpness.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fBlurSharpness

// @f4 0x142bff000
namespace ns_atexit_NVHBAO_fBlurSharpnessProfileBackgroundViewDepth {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBlurSharpnessProfileBackgroundViewDepth;

void atexit_NVHBAO_fBlurSharpnessProfileBackgroundViewDepth()
{
    NVHBAO_fBlurSharpnessProfileBackgroundViewDepth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fBlurSharpnessProfileBackgroundViewDepth

// @f4 0x142bff050
namespace ns_atexit_NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale;

void atexit_NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale()
{
    NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale

// @f4 0x142bff0a0
namespace ns_atexit_NVHBAO_fBlurSharpnessProfileForegroundViewDepth {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBlurSharpnessProfileForegroundViewDepth;

void atexit_NVHBAO_fBlurSharpnessProfileForegroundViewDepth()
{
    NVHBAO_fBlurSharpnessProfileForegroundViewDepth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fBlurSharpnessProfileForegroundViewDepth

// @f4 0x142bff0f0
namespace ns_atexit_NVHBAO_fCoarseAO {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fCoarseAO;

void atexit_NVHBAO_fCoarseAO()
{
    NVHBAO_fCoarseAO.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fCoarseAO

// @f4 0x142bff140
namespace ns_atexit_NVHBAO_fDepthThresholdMaxViewDepth {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fDepthThresholdMaxViewDepth;

void atexit_NVHBAO_fDepthThresholdMaxViewDepth()
{
    NVHBAO_fDepthThresholdMaxViewDepth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fDepthThresholdMaxViewDepth

// @f4 0x142bff190
namespace ns_atexit_NVHBAO_fDepthThresholdSharpness {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fDepthThresholdSharpness;

void atexit_NVHBAO_fDepthThresholdSharpness()
{
    NVHBAO_fDepthThresholdSharpness.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fDepthThresholdSharpness

// @f4 0x142bff1e0
namespace ns_atexit_NVHBAO_fDetailAO {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fDetailAO;

void atexit_NVHBAO_fDetailAO()
{
    NVHBAO_fDetailAO.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fDetailAO

// @f4 0x142bff230
namespace ns_atexit_NVHBAO_fPowerExponent {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fPowerExponent;

void atexit_NVHBAO_fPowerExponent()
{
    NVHBAO_fPowerExponent.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fPowerExponent

// @f4 0x142bff280
namespace ns_atexit_NVHBAO_fRadius {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fRadius;

void atexit_NVHBAO_fRadius()
{
    NVHBAO_fRadius.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fRadius

// @f4 0x142bff2d0
namespace ns_atexit_BSGraphics_gRenderer {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION BSGraphics_gRenderer_Data_RendererLock_CriticalSection_DebugInfo;

void atexit_BSGraphics_gRenderer()
{
    DeleteCriticalSection(&BSGraphics_gRenderer_Data_RendererLock_CriticalSection_DebugInfo);
}
}   // namespace ns_atexit_BSGraphics_gRenderer

// @f4 0x142bff2e0
namespace ns_atexit_BSGraphics_strShaderIDPath {
// src: placeholder name atexit_BSGraphics_strShaderIDPath (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff2e0)

extern SettingT<INISettingCollection> BSGraphics_strShaderIDPath;

void atexit_BSGraphics_strShaderIDPath()
{
    BSGraphics_strShaderIDPath.~SettingT();
}
}   // namespace ns_atexit_BSGraphics_strShaderIDPath
