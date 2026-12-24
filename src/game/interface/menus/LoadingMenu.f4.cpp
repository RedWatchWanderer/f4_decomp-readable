// Functions of game/interface/menus/LoadingMenu in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <limits.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1412989e0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_LoadingMenu_PopulateLoadScreens {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


class TESLoadScreen;
class BGSLocation;
struct PlayerCharacter
{
    char playerState[0xcc8];
    BGSLocation* pCurrentLocation;
};
template <class T> struct SingletonStorage
{
    T* instance;
    T* Get() const { return instance; }
};
extern SingletonStorage<PlayerCharacter> pPlayer_2;

template <class T, class Allocator> struct ScreenArray : BSTArray<T, Allocator>
{
    using BSTArrayBase::size;
    struct Iterator
    {
        T* current;
        Iterator(T* p) : current(p) {}
        T& operator*() const { return *current; }
        bool operator!=(const Iterator& next) const { return current != next.current; }
        void operator++() { ++current; }
    };
    bool empty() const { return size == 0; }
    Iterator begin() const { return Iterator(empty() ? 0 : entries()); }
    Iterator end() const { return Iterator(empty() ? 0 : entries() + size); }
    T* entries() const { return static_cast<T*>(this->data); }
    void clear()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
    ~ScreenArray() { clear(); }
};
typedef ScreenArray<TESLoadScreen*, BSTArrayHeapAllocator> Screens;
typedef ScreenArray<TESLoadScreen*, BSScrapArrayAllocator> ScrapScreens;
struct TESDataHandler
{
    char formArraysBeforeScreens[0x848];
    ScreenArray<TESForm*, BSTArrayHeapAllocator> loadScreens;
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
class LoadingMenu
{
    char menuBase[0xe0];
    BGSLocation* pLoadLocation;
    TESLoadScreen* pArtScreen;
    char Upgrader[16];
    Screens ValidScreensA;
    void* hForegroundModel;
    class NiAVObject* pZoomTarget;
    char LUT[112];
    unsigned uiNumNonDefaultScreens;
    char modelState[212];
    bool bLoadingIntoInterior;
    char controls[7];
    bool bLoadScreenShown;

  protected:
    void PopulateLoadScreens();
};
struct CollectGoodLoadingScreensFunctor
{
    LoadingMenu* menu;
    unsigned* nonDefaultScreens;
    ScrapScreens* artScreens;
    Screens* validScreens;
    unsigned nonDefaultArtScreens;
};
class LoadScreenSortFunc
{
};
class Main
{
public:
    void* methods;
    char sortedVisibleHighActorsA[24];
    unsigned uiLocalMapRenderDelay;
    bool bQuitGame, bResetGame;
};
extern Main* appMain;

class TESLoadScreen : public TESForm
{
public:
    struct LoadNIFData { TESForm* pForm; };
    class TESConditionItem* Conditions;
    LoadNIFData* pLoadNIFData;

    bool CanDisplay() const;
    bool IsDefaultLoadScreen() const;
    bool HasArt() const { return pLoadNIFData && pLoadNIFData->pForm; }
    bool ShowOnReset() const { return ((iFormFlags >> 10) & 1) != 0; }
};

template<class Allocator>
static __forceinline void AppendScreen(ScreenArray<TESLoadScreen*, Allocator>& screens, TESLoadScreen* screen)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&screens);
    unsigned index = screens.AddUninitialized(allocator, screens.capacity, sizeof(screen));
    if (index != UINT_MAX)
    {
        TESLoadScreen** slot = screens.entries() + index;
        if (slot)
            *slot = screen;
    }
}

namespace BSContainer { enum ForEachResult : int { Stop, Continue }; }
// The loop passes the collector first and tests the full return code for zero.
// @f4-second-body 0x14129b7c0
BSContainer::ForEachResult CollectGoodLoadingScreensFunctor_operator_call(CollectGoodLoadingScreensFunctor* self, TESForm* apForm)
{
    TESLoadScreen* screen = static_cast<TESLoadScreen*>(apForm);
    if (appMain->bResetGame ? screen->ShowOnReset() : screen->CanDisplay())
    {
        if (!screen->IsDefaultLoadScreen())
        {
            ++*self->nonDefaultScreens;
            if (screen->HasArt())
            {
                AppendScreen(*self->artScreens, screen);
                ++self->nonDefaultArtScreens;
            }
        }
        else if (screen->HasArt())
        {
            AppendScreen(*self->artScreens, screen);
        }
        AppendScreen(*self->validScreens, screen);
    }
    return BSContainer::Continue;
}

extern unsigned ArrayPartitionRecursive_TESLoadScreen(BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>&, const LoadScreenSortFunc&, unsigned, unsigned);
extern void ArrayQuickSortRecursive_TESLoadScreen(BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>&, const LoadScreenSortFunc&, unsigned, unsigned);
extern unsigned ArrayPartitionRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(BSTArray<TESLoadScreen*, BSScrapArrayAllocator>&, const LoadScreenSortFunc&, unsigned, unsigned);
extern void ArrayQuickSortRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(BSTArray<TESLoadScreen*, BSScrapArrayAllocator>&, const LoadScreenSortFunc&, unsigned, unsigned);
namespace BSRandom
{
unsigned UnsignedInt(unsigned aMax);
}
extern bool RemoveFirstEqual_TESLoadScreen_BSTArrayHeapAllocator_TESLoadScreen(BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>&, TESLoadScreen* const&);

static inline void sortScreens(Screens& screens, LoadScreenSortFunc& sortFunc)
{
    if (screens.size > 1)
    {
        unsigned high = screens.size - 1;
        if (high)
        {
            unsigned pivot = ArrayPartitionRecursive_TESLoadScreen(screens, sortFunc, 0, high);
            if (pivot)
                ArrayQuickSortRecursive_TESLoadScreen(screens, sortFunc, 0, pivot - 1);
            if (pivot < screens.size - 1)
                ArrayQuickSortRecursive_TESLoadScreen(screens, sortFunc, pivot + 1, high);
        }
    }
}
static inline void sortScreens(ScrapScreens& screens, LoadScreenSortFunc& sortFunc)
{
    if (screens.size > 1)
    {
        unsigned high = screens.size - 1;
        if (high)
        {
            unsigned pivot = ArrayPartitionRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(screens, sortFunc, 0, high);
            if (pivot)
                ArrayQuickSortRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(screens, sortFunc, 0, pivot - 1);
            if (pivot < screens.size - 1)
                ArrayQuickSortRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(screens, sortFunc, pivot + 1, high);
        }
    }
}

// src: PC_PDB_2019 0x1412989e0
void LoadingMenu::PopulateLoadScreens()
{
    if (bLoadingIntoInterior)
        return;
    BGSLocation* savedLocation = 0;
    if (pPlayer_2.Get())
    {
        savedLocation = pPlayer_2.Get()->pCurrentLocation;
        pPlayer_2.Get()->pCurrentLocation = pLoadLocation;
    }
    pArtScreen = 0;
    ValidScreensA.clear();
    ScrapScreens artscreensA;
    CollectGoodLoadingScreensFunctor func = {this, &uiNumNonDefaultScreens, &artscreensA, &ValidScreensA, 0};
    const ScreenArray<TESForm*, BSTArrayHeapAllocator>& forms = BSTSingletonSDMBase_pinstanceS_TESDataHandler->loadScreens;
    for (TESForm* form : forms)
    {
        if (form && !CollectGoodLoadingScreensFunctor_operator_call(&func, form))
            break;
    }
    unsigned nonDefaultArt = func.nonDefaultArtScreens;
    LoadScreenSortFunc sortFunc;
    sortScreens(ValidScreensA, sortFunc);
    sortScreens(artscreensA, sortFunc);
    if (artscreensA.size)
    {
        unsigned count = nonDefaultArt ? nonDefaultArt : artscreensA.size;
        TESLoadScreen* screen = static_cast<TESLoadScreen**>(artscreensA.data)[BSRandom::UnsignedInt(count)];
        if (screen && !bLoadScreenShown)
        {
            pArtScreen = screen;
            RemoveFirstEqual_TESLoadScreen_BSTArrayHeapAllocator_TESLoadScreen(ValidScreensA, pArtScreen);
        }
    }
    if (pPlayer_2.Get())
        pPlayer_2.Get()->pCurrentLocation = savedLocation;
}
}   // namespace ns_LoadingMenu_PopulateLoadScreens
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412999d0
namespace ns_LoadingMenu_ToggleHoloMode {
// src: PC_PDB_2019 0x1412999d0

class BGSLocation;
class TESLoadScreen;
class NiAVObject;
class BGSModelMaterialSwap;

extern "C" bool VatsEffectControl_bAlwaysRenderMask;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct BSIntrusiveRefCounted {
    void IncRefCount() {
        _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount));
    }
    uint32_t DecRefCount() {
        return static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)));
    }

    uint32_t uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObj) {
        apObj->IncRefCount();
    }
    template <class T>
    static void Release(T* apObj) {
        if (apObj->DecRefCount() == 0) {
            typedef T ElementType;
            apObj->~ElementType();
            MemoryManager::Instance().Deallocate(apObj, false);
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apObj) : pPtr(apObj) {
        if (pPtr) {
            RefManager::Acquire(pPtr);
        }
    }
    ~BSTSmartPointer() {
        if (pPtr) {
            RefManager::Release(pPtr);
        }
    }

    T* pPtr;
};

template <class T>
class NiPointer {
public:
    operator T*() const {
        return m_pObject;
    }

    T* m_pObject;
};

class NiAVObject {
public:
    uint64_t unk00[2];
};

class NiNode : public NiAVObject {
};

class VatsEffectTarget : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }
    static void operator delete(void* apPtr) {
        MemoryManager::Instance().Deallocate(apPtr, false);
    }

    VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    uint32_t unk04;
    uint64_t unk08[20];
};

class VatsEffectControl {
public:
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& aspTarget);
    static void Disable(bool abDisable);
};

namespace UIUtils {
void PlayMenuSound(const char* apSoundName);
}

namespace BSResource {
class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT>
struct Entry : public EntryBase {
    Entry* pNext;
    DataT Data;
};

template <class EntryT>
class RHandleType {
public:
    EntryT* operator->() const {
        return pEntry;
    }

    EntryT* pEntry;
};
}

class GameMenuBase {
public:
    uint64_t unk00[28];
};

struct ProcessObjectsCheck {
    uint64_t unk00[2];
};

struct ImageSpaceLUTData {
    uint64_t unk00[14];
};

struct NiMatrix3 {
    float m[3][4];
};

struct NiPoint2 {
    float x;
    float y;
};

struct BSSoundHandle {
    uint64_t handle;
};

class LoadingMenu : public GameMenuBase {
protected:
    void ToggleHoloMode();

public:
    BGSLocation* pLoadLocation;
    TESLoadScreen* pArtScreen;
    ProcessObjectsCheck Upgrader;
    BSTArray<TESLoadScreen*> ValidScreensA;
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode> > > hForegroundModel;
    NiAVObject* pZoomTarget;
    ImageSpaceLUTData LUT;
    uint32_t uiNumNonDefaultScreens;
    float fModelAggregateRotation;
    float fModelMinAggregateRotation;
    float fModelMaxAggregateRotation;
    float fFrameTimeDelta;
    float CurrentZoom;
    float MinZoom;
    float MaxZoom;
    float HorizontalBound;
    float VerticalBound;
    float VerticalBoundOffset;
    float unk452;
    float unk456;
    float unk460;
    NiMatrix3 InitialRotation;
    NiPoint2 CalcedPanMaxima;
    NiPoint2 CalcedPanMinima;
    uint64_t LastAdvanceMovieTime;
    uint64_t LastUserInteractTime;
    uint64_t LastPanTime;
    uint64_t LastRotationTime;
    uint64_t LastZoomTime;
    BSSoundHandle hRotationSoundLoop;
    BSSoundHandle hZoomSoundLoop;
    const BGSModelMaterialSwap* pModelMaterialSwap;
    NiPoint3 ModelInitialRotation;
    NiPoint3 ModelTranslationOffset;
    float ModelScale;
    uint32_t NumFrames;
    bool bLoadingIntoInterior;
    bool bMenuAdded;
    bool LeftButtonDown;
    bool RightButtonDown;
    bool AllowRotation;
    bool AutoRotate;
    bool AutoRotateInvert;
    bool HoloMode;
    bool bLoadScreenShown;
    bool LeftStickReady;
    bool RightStickReady;
    bool LeftStickWasPreviouslyActive;
    bool RightStickWasPreviouslyActive;
    bool ModelRequested;
    bool PCKeysDebounced;
};

void LoadingMenu::ToggleHoloMode() {
    if (hForegroundModel.pEntry) {
        uint32_t uiState = hForegroundModel->Ctrl & 0x70000000U;
        if (uiState == 0x30000000U || uiState == 0x40000000U) {
            HoloMode = !HoloMode;
            if (HoloMode) {
                BSTSmartPointer<VatsEffectTarget> spvatsTarget(new VatsEffectTarget(hForegroundModel->Data));
                VatsEffectControl::AddTarget(spvatsTarget);
                VatsEffectControl_bAlwaysRenderMask = true;
                UIUtils::PlayMenuSound("UILoadScreenShaderEnter");
            } else {
                VatsEffectControl::Disable(true);
                VatsEffectControl_bAlwaysRenderMask = false;
                UIUtils::PlayMenuSound("UILoadScreenShaderExit");
            }
        }
    }
}
}   // namespace ns_LoadingMenu_ToggleHoloMode

// @f4 0x14129bb90
namespace ns_TMenuFactory_LoadingMenu_g_pLoadingMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class LoadingMenu : public IMenu {
public:
    // LoadingMenu::LoadingMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    LoadingMenu* LoadingMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pLoadingMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a LoadingMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<LoadingMenu, &g_pLoadingMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x280);  // sizeof(LoadingMenu)
    if (memory) {
        return static_cast<LoadingMenu*>(memory)->LoadingMenu_ctor(message);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_LoadingMenu_g_pLoadingMenuNameA_CreateMenu

// @f4 0x142acb7d0
namespace ns_init_bDefRenderLoadingMenu {
// src: PC_PDB_2019 0x142acb7d0: bDefRenderLoadingMenu. One definition, two functions: its dynamic initializer 0x142acb7d0 and its atexit
// destructor 0x142bf3400.
SettingT<INISettingCollection> bDefRenderLoadingMenu("bDefRenderLoadingMenu:Interface", true);
}   // namespace ns_init_bDefRenderLoadingMenu

// @f4 0x142acb830
namespace ns_init_bLoadingModel_PlaySoundLoopDuringAutoSpin {
// src: PC_PDB_2019 0x142acb830: bLoadingModel_PlaySoundLoopDuringAutoSpin. One definition, two functions: its dynamic initializer 0x142acb830 and its atexit
// destructor 0x142bf3440.
SettingT<INISettingCollection> bLoadingModel_PlaySoundLoopDuringAutoSpin("bLoadingModel_PlaySoundLoopDuringAutoSpin:Interface", false);
}   // namespace ns_init_bLoadingModel_PlaySoundLoopDuringAutoSpin

// @f4 0x142acb890
namespace ns_init_bUseAllNonDefaultLoadScreensFirst {
// src: PC_PDB_2019 0x142acb890: bUseAllNonDefaultLoadScreensFirst. One definition, two functions: its dynamic initializer 0x142acb890 and its atexit
// destructor 0x142bf3480.
SettingT<INISettingCollection> bUseAllNonDefaultLoadScreensFirst("bUseAllNonDefaultLoadScreensFirst:Interface", false);
}   // namespace ns_init_bUseAllNonDefaultLoadScreensFirst

// @f4 0x142acc320
namespace ns_init_fLoadingMenuSceneLightSpotFOV {
// src: PC_PDB_2019 0x142acc320: fLoadingMenuSceneLightSpotFOV. One definition, two functions: its dynamic initializer 0x142acc320 and its atexit
// destructor 0x142bf3a80.
SettingT<INISettingCollection> fLoadingMenuSceneLightSpotFOV("fLoadingMenuSceneLightSpotFOV:Interface", 10.0f);
}   // namespace ns_init_fLoadingMenuSceneLightSpotFOV

// @f4 0x142acc940
namespace ns_init_fLoadingModel_ThumbstickAxisMin {
// src: PC_PDB_2019 0x142acc940: fLoadingModel_ThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142acc940 and its atexit
// destructor 0x142bf3e00.
SettingT<INISettingCollection> fLoadingModel_ThumbstickAxisMin("fLoadingModel_ThumbstickAxisMin:Interface", 0.35f);
}   // namespace ns_init_fLoadingModel_ThumbstickAxisMin

// @f4 0x142acc9b0
namespace ns_init_fLoadingModel_ThumbstickToPanSpeed {
// src: PC_PDB_2019 0x142acc9b0: fLoadingModel_ThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142acc9b0 and its atexit
// destructor 0x142bf3e40.
SettingT<INISettingCollection> fLoadingModel_ThumbstickToPanSpeed("fLoadingModel_ThumbstickToPanSpeed:Interface", 0.2f);
}   // namespace ns_init_fLoadingModel_ThumbstickToPanSpeed

// @f4 0x142acca90
namespace ns_init_fLoadingModel_TriggerRepeatRate {
// src: PC_PDB_2019 0x142acca90: fLoadingModel_TriggerRepeatRate. One definition, two functions: its dynamic initializer 0x142acca90 and its atexit
// destructor 0x142bf3ec0.
SettingT<INISettingCollection> fLoadingModel_TriggerRepeatRate("fLoadingModel_TriggerRepeatRate:Interface", 0.016666f);
}   // namespace ns_init_fLoadingModel_TriggerRepeatRate

// @f4 0x142accb00
namespace ns_init_fLoadingModel_TriggerZoomSpeed {
// src: PC_PDB_2019 0x142accb00: fLoadingModel_TriggerZoomSpeed. One definition, two functions: its dynamic initializer 0x142accb00 and its atexit
// destructor 0x142bf3f00.
SettingT<INISettingCollection> fLoadingModel_TriggerZoomSpeed("fLoadingModel_TriggerZoomSpeed:Interface", 0.02f);
}   // namespace ns_init_fLoadingModel_TriggerZoomSpeed

// @f4 0x142accc10
namespace ns_init_sForcedLoadScreenEditorID {
// src: PC_PDB_2019 0x142accc10: sForcedLoadScreenEditorID. One definition, two functions: its dynamic initializer 0x142accc10 and its atexit
// destructor 0x142bf3f40.
SettingT<INISettingCollection> sForcedLoadScreenEditorID("sForcedLoadScreenEditorID:Interface", "");
}   // namespace ns_init_sForcedLoadScreenEditorID

// @f4 0x142accc70
namespace ns_init_sLoadScreenLUT {
// src: PC_PDB_2019 0x142accc70: sLoadScreenLUT. One definition, two functions: its dynamic initializer 0x142accc70 and its atexit
// destructor 0x142bf3f80.
SettingT<INISettingCollection> sLoadScreenLUT("sLoadScreenLUT:Display", "Textures\\Effects\\LUTs\\LoadingMenuColorLUT.dds");
}   // namespace ns_init_sLoadScreenLUT

// @f4 0x142accd70
namespace ns_init_uLoadingModel_DelayBeforeAutoSpin {
// src: PC_PDB_2019 0x142accd70: uLoadingModel_DelayBeforeAutoSpin. One definition, two functions: its dynamic initializer 0x142accd70 and its atexit
// destructor 0x142bf4010.
SettingT<INISettingCollection> uLoadingModel_DelayBeforeAutoSpin("uLoadingModel_DelayBeforeAutoSpin:Interface", 1000u);
}   // namespace ns_init_uLoadingModel_DelayBeforeAutoSpin

// @f4 0x142accdd0
namespace ns_init_uLoadingModel_DelayBeforeSoundLoopEnds {
// src: PC_PDB_2019 0x142accdd0: uLoadingModel_DelayBeforeSoundLoopEnds. One definition, two functions: its dynamic initializer 0x142accdd0 and its atexit
// destructor 0x142bf4050.
SettingT<INISettingCollection> uLoadingModel_DelayBeforeSoundLoopEnds("uLoadingModel_DelayBeforeSoundLoopEnds:Interface", 100u);
}   // namespace ns_init_uLoadingModel_DelayBeforeSoundLoopEnds

// @f4 0x142bf3400
namespace ns_atexit_bDefRenderLoadingMenu {
// src: PC_PDB_2019 0x142acb7d0: bDefRenderLoadingMenu. One definition, two functions: its dynamic initializer 0x142acb7d0 and its atexit
// destructor 0x142bf3400.
SettingT<INISettingCollection> bDefRenderLoadingMenu("bDefRenderLoadingMenu:Interface", true);
}   // namespace ns_atexit_bDefRenderLoadingMenu

// @f4 0x142bf3440
namespace ns_atexit_bLoadingModel_PlaySoundLoopDuringAutoSpin {
// src: PC_PDB_2019 0x142acb830: bLoadingModel_PlaySoundLoopDuringAutoSpin. One definition, two functions: its dynamic initializer 0x142acb830 and its atexit
// destructor 0x142bf3440.
SettingT<INISettingCollection> bLoadingModel_PlaySoundLoopDuringAutoSpin("bLoadingModel_PlaySoundLoopDuringAutoSpin:Interface", false);
}   // namespace ns_atexit_bLoadingModel_PlaySoundLoopDuringAutoSpin

// @f4 0x142bf3480
namespace ns_atexit_bUseAllNonDefaultLoadScreensFirst {
// src: PC_PDB_2019 0x142acb890: bUseAllNonDefaultLoadScreensFirst. One definition, two functions: its dynamic initializer 0x142acb890 and its atexit
// destructor 0x142bf3480.
SettingT<INISettingCollection> bUseAllNonDefaultLoadScreensFirst("bUseAllNonDefaultLoadScreensFirst:Interface", false);
}   // namespace ns_atexit_bUseAllNonDefaultLoadScreensFirst

// @f4 0x142bf34c0
namespace ns_atexit_fLoadingMenuSceneLight2DiffuseColorB {
// src: PC_PDB_2019 0x142acb910: fLoadingMenuSceneLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acb910 and its atexit
// destructor 0x142bf34c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorB("fLoadingMenuSceneLight2DiffuseColorB:Interface", 0.74f);
}   // namespace ns_atexit_fLoadingMenuSceneLight2DiffuseColorB

// @f4 0x142bf3500
namespace ns_atexit_fLoadingMenuSceneLight2DiffuseColorG {
// src: PC_PDB_2019 0x142acb980: fLoadingMenuSceneLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acb980 and its atexit
// destructor 0x142bf3500.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorG("fLoadingMenuSceneLight2DiffuseColorG:Interface", 0.78f);
}   // namespace ns_atexit_fLoadingMenuSceneLight2DiffuseColorG

// @f4 0x142bf3540
namespace ns_atexit_fLoadingMenuSceneLight2DiffuseColorR {
// src: PC_PDB_2019 0x142acb9f0: fLoadingMenuSceneLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acb9f0 and its atexit
// destructor 0x142bf3540.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorR("fLoadingMenuSceneLight2DiffuseColorR:Interface", 0.64f);
}   // namespace ns_atexit_fLoadingMenuSceneLight2DiffuseColorR

// @f4 0x142bf3580
namespace ns_atexit_fLoadingMenuSceneLight2DimmerValue {
// src: PC_PDB_2019 0x142acba60: fLoadingMenuSceneLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acba60 and its atexit
// destructor 0x142bf3580.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DimmerValue("fLoadingMenuSceneLight2DimmerValue:Interface", 12.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLight2DimmerValue

// @f4 0x142bf35c0
namespace ns_atexit_fLoadingMenuSceneLight2Radius {
// src: PC_PDB_2019 0x142acbad0: fLoadingMenuSceneLight2Radius. One definition, two functions: its dynamic initializer 0x142acbad0 and its atexit
// destructor 0x142bf35c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Radius("fLoadingMenuSceneLight2Radius:Interface", 4000.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLight2Radius

// @f4 0x142bf3600
namespace ns_atexit_fLoadingMenuSceneLight2SpotFOV {
// src: PC_PDB_2019 0x142acbb40: fLoadingMenuSceneLight2SpotFOV. One definition, two functions: its dynamic initializer 0x142acbb40 and its atexit
// destructor 0x142bf3600.
SettingT<INISettingCollection> fLoadingMenuSceneLight2SpotFOV("fLoadingMenuSceneLight2SpotFOV:Interface", 10.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLight2SpotFOV

// @f4 0x142bf3640
namespace ns_atexit_fLoadingMenuSceneLight2X {
// src: PC_PDB_2019 0x142acbbb0: fLoadingMenuSceneLight2X. One definition, two functions: its dynamic initializer 0x142acbbb0 and its atexit
// destructor 0x142bf3640.
SettingT<INISettingCollection> fLoadingMenuSceneLight2X("fLoadingMenuSceneLight2X:Interface", 1450.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLight2X

// @f4 0x142bf3680
namespace ns_atexit_fLoadingMenuSceneLight2Y {
// src: PC_PDB_2019 0x142acbc20: fLoadingMenuSceneLight2Y. One definition, two functions: its dynamic initializer 0x142acbc20 and its atexit
// destructor 0x142bf3680.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Y("fLoadingMenuSceneLight2Y:Interface", 2400.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLight2Y

// @f4 0x142bf36c0
namespace ns_atexit_fLoadingMenuSceneLight2Z {
// src: PC_PDB_2019 0x142acbc90: fLoadingMenuSceneLight2Z. One definition, two functions: its dynamic initializer 0x142acbc90 and its atexit
// destructor 0x142bf36c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Z("fLoadingMenuSceneLight2Z:Interface", 1700.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLight2Z

// @f4 0x142bf3700
namespace ns_atexit_fLoadingMenuSceneLight3DiffuseColorB {
// src: PC_PDB_2019 0x142acbd00: fLoadingMenuSceneLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acbd00 and its atexit
// destructor 0x142bf3700.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorB("fLoadingMenuSceneLight3DiffuseColorB:Interface", 0.74f);
}   // namespace ns_atexit_fLoadingMenuSceneLight3DiffuseColorB

// @f4 0x142bf3740
namespace ns_atexit_fLoadingMenuSceneLight3DiffuseColorG {
// src: PC_PDB_2019 0x142acbd70: fLoadingMenuSceneLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acbd70 and its atexit
// destructor 0x142bf3740.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorG("fLoadingMenuSceneLight3DiffuseColorG:Interface", 0.82f);
}   // namespace ns_atexit_fLoadingMenuSceneLight3DiffuseColorG

// @f4 0x142bf3780
namespace ns_atexit_fLoadingMenuSceneLight3DiffuseColorR {
// src: PC_PDB_2019 0x142acbde0: fLoadingMenuSceneLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acbde0 and its atexit
// destructor 0x142bf3780.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorR("fLoadingMenuSceneLight3DiffuseColorR:Interface", 0.8f);
}   // namespace ns_atexit_fLoadingMenuSceneLight3DiffuseColorR

// @f4 0x142bf37c0
namespace ns_atexit_fLoadingMenuSceneLight3DimmerValue {
// src: PC_PDB_2019 0x142acbe50: fLoadingMenuSceneLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142acbe50 and its atexit
// destructor 0x142bf37c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DimmerValue("fLoadingMenuSceneLight3DimmerValue:Interface", 1.2f);
}   // namespace ns_atexit_fLoadingMenuSceneLight3DimmerValue

// @f4 0x142bf3800
namespace ns_atexit_fLoadingMenuSceneLight3Radius {
// src: PC_PDB_2019 0x142acbec0: fLoadingMenuSceneLight3Radius. One definition, two functions: its dynamic initializer 0x142acbec0 and its atexit
// destructor 0x142bf3800.
SettingT<INISettingCollection> fLoadingMenuSceneLight3Radius("fLoadingMenuSceneLight3Radius:Interface", 5000.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLight3Radius

// @f4 0x142bf3840
namespace ns_atexit_fLoadingMenuSceneLight3SpotFOV {
// src: PC_PDB_2019 0x142acbf30: fLoadingMenuSceneLight3SpotFOV. One definition, two functions: its dynamic initializer 0x142acbf30 and its atexit
// destructor 0x142bf3840.
SettingT<INISettingCollection> fLoadingMenuSceneLight3SpotFOV("fLoadingMenuSceneLight3SpotFOV:Interface", 10.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLight3SpotFOV

// @f4 0x142bf3880
namespace ns_atexit_fLoadingMenuSceneLight3X {
// src: PC_PDB_2019 0x142acbfa0: fLoadingMenuSceneLight3X. One definition, two functions: its dynamic initializer 0x142acbfa0 and its atexit
// destructor 0x142bf3880.
SettingT<INISettingCollection> fLoadingMenuSceneLight3X("fLoadingMenuSceneLight3X:Interface", 400.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLight3X

// @f4 0x142bf38c0
namespace ns_atexit_fLoadingMenuSceneLight3Y {
// src: PC_PDB_2019 0x142acc010: fLoadingMenuSceneLight3Y. One definition, two functions: its dynamic initializer 0x142acc010 and its atexit
// destructor 0x142bf38c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight3Y("fLoadingMenuSceneLight3Y:Interface", -800.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLight3Y

// @f4 0x142bf3900
namespace ns_atexit_fLoadingMenuSceneLight3Z {
// src: PC_PDB_2019 0x142acc080: fLoadingMenuSceneLight3Z. One definition, two functions: its dynamic initializer 0x142acc080 and its atexit
// destructor 0x142bf3900.
SettingT<INISettingCollection> fLoadingMenuSceneLight3Z("fLoadingMenuSceneLight3Z:Interface", 220.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLight3Z

// @f4 0x142bf3940
namespace ns_atexit_fLoadingMenuSceneLightDiffuseColorB {
// src: PC_PDB_2019 0x142acc0f0: fLoadingMenuSceneLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142acc0f0 and its atexit
// destructor 0x142bf3940.
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorB("fLoadingMenuSceneLightDiffuseColorB:Interface", 0.9f);
}   // namespace ns_atexit_fLoadingMenuSceneLightDiffuseColorB

// @f4 0x142bf3980
namespace ns_atexit_fLoadingMenuSceneLightDiffuseColorG {
// src: PC_PDB_2019 0x142acc160: fLoadingMenuSceneLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142acc160 and its atexit
// destructor 0x142bf3980.
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorG("fLoadingMenuSceneLightDiffuseColorG:Interface", 1.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLightDiffuseColorG

// @f4 0x142bf39c0
namespace ns_atexit_fLoadingMenuSceneLightDiffuseColorR {
// src: PC_PDB_2019 0x142acc1d0: fLoadingMenuSceneLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142acc1d0 and its atexit
// destructor 0x142bf39c0.
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorR("fLoadingMenuSceneLightDiffuseColorR:Interface", 1.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLightDiffuseColorR

// @f4 0x142bf3a00
namespace ns_atexit_fLoadingMenuSceneLightDimmerValue {
// src: PC_PDB_2019 0x142acc240: fLoadingMenuSceneLightDimmerValue. One definition, two functions: its dynamic initializer 0x142acc240 and its atexit
// destructor 0x142bf3a00.
SettingT<INISettingCollection> fLoadingMenuSceneLightDimmerValue("fLoadingMenuSceneLightDimmerValue:Interface", 8.5f);
}   // namespace ns_atexit_fLoadingMenuSceneLightDimmerValue

// @f4 0x142bf3a40
namespace ns_atexit_fLoadingMenuSceneLightRadius {
// src: PC_PDB_2019 0x142acc2b0: fLoadingMenuSceneLightRadius. One definition, two functions: its dynamic initializer 0x142acc2b0 and its atexit
// destructor 0x142bf3a40.
SettingT<INISettingCollection> fLoadingMenuSceneLightRadius("fLoadingMenuSceneLightRadius:Interface", 5000.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLightRadius

// @f4 0x142bf3a80
namespace ns_atexit_fLoadingMenuSceneLightSpotFOV {
// src: PC_PDB_2019 0x142acc320: fLoadingMenuSceneLightSpotFOV. One definition, two functions: its dynamic initializer 0x142acc320 and its atexit
// destructor 0x142bf3a80.
SettingT<INISettingCollection> fLoadingMenuSceneLightSpotFOV("fLoadingMenuSceneLightSpotFOV:Interface", 10.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLightSpotFOV

// @f4 0x142bf3ac0
namespace ns_atexit_fLoadingMenuSceneLightX {
// src: PC_PDB_2019 0x142acc390: fLoadingMenuSceneLightX. One definition, two functions: its dynamic initializer 0x142acc390 and its atexit
// destructor 0x142bf3ac0.
SettingT<INISettingCollection> fLoadingMenuSceneLightX("fLoadingMenuSceneLightX:Interface", -1800.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLightX

// @f4 0x142bf3b00
namespace ns_atexit_fLoadingMenuSceneLightY {
// src: PC_PDB_2019 0x142acc400: fLoadingMenuSceneLightY. One definition, two functions: its dynamic initializer 0x142acc400 and its atexit
// destructor 0x142bf3b00.
SettingT<INISettingCollection> fLoadingMenuSceneLightY("fLoadingMenuSceneLightY:Interface", 1000.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLightY

// @f4 0x142bf3b40
namespace ns_atexit_fLoadingMenuSceneLightZ {
// src: PC_PDB_2019 0x142acc470: fLoadingMenuSceneLightZ. One definition, two functions: its dynamic initializer 0x142acc470 and its atexit
// destructor 0x142bf3b40.
SettingT<INISettingCollection> fLoadingMenuSceneLightZ("fLoadingMenuSceneLightZ:Interface", 1500.0f);
}   // namespace ns_atexit_fLoadingMenuSceneLightZ

// @f4 0x142bf3b80
namespace ns_atexit_fLoadingModel_DefaultSpinRate {
// src: PC_PDB_2019 0x142acc4e0: fLoadingModel_DefaultSpinRate. One definition, two functions: its dynamic initializer 0x142acc4e0 and its atexit
// destructor 0x142bf3b80.
SettingT<INISettingCollection> fLoadingModel_DefaultSpinRate("fLoadingModel_DefaultSpinRate:Interface", 0.08f);
}   // namespace ns_atexit_fLoadingModel_DefaultSpinRate

// @f4 0x142bf3bc0
namespace ns_atexit_fLoadingModel_KeyToPanSpeed {
// src: PC_PDB_2019 0x142acc550: fLoadingModel_KeyToPanSpeed. One definition, two functions: its dynamic initializer 0x142acc550 and its atexit
// destructor 0x142bf3bc0.
SettingT<INISettingCollection> fLoadingModel_KeyToPanSpeed("fLoadingModel_MouseToRotateSpeed:Interface", 0.005f);
}   // namespace ns_atexit_fLoadingModel_KeyToPanSpeed

// @f4 0x142bf3c00
namespace ns_atexit_fLoadingModel_MaxScreenThresholdX {
// src: PC_PDB_2019 0x142acc5c0: fLoadingModel_MaxScreenThresholdX. One definition, two functions: its dynamic initializer 0x142acc5c0 and its atexit
// destructor 0x142bf3c00.
SettingT<INISettingCollection> fLoadingModel_MaxScreenThresholdX("fLoadingModel_MaxScreenThresholdX:Interface", 0.85f);
}   // namespace ns_atexit_fLoadingModel_MaxScreenThresholdX

// @f4 0x142bf3c40
namespace ns_atexit_fLoadingModel_MaxScreenThresholdY {
// src: PC_PDB_2019 0x142acc630: fLoadingModel_MaxScreenThresholdY. One definition, two functions: its dynamic initializer 0x142acc630 and its atexit
// destructor 0x142bf3c40.
SettingT<INISettingCollection> fLoadingModel_MaxScreenThresholdY("fLoadingModel_MaxScreenThresholdX:Interface", 0.65f);
}   // namespace ns_atexit_fLoadingModel_MaxScreenThresholdY

// @f4 0x142bf3c80
namespace ns_atexit_fLoadingModel_MaxZoomDistance {
// src: PC_PDB_2019 0x142acc6a0: fLoadingModel_MaxZoomDistance. One definition, two functions: its dynamic initializer 0x142acc6a0 and its atexit
// destructor 0x142bf3c80.
SettingT<INISettingCollection> fLoadingModel_MaxZoomDistance("fLoadingModel_MaxZoomDistance:Interface", 1.0f);
}   // namespace ns_atexit_fLoadingModel_MaxZoomDistance

// @f4 0x142bf3cc0
namespace ns_atexit_fLoadingModel_MinScreenThresholdX {
// src: PC_PDB_2019 0x142acc710: fLoadingModel_MinScreenThresholdX. One definition, two functions: its dynamic initializer 0x142acc710 and its atexit
// destructor 0x142bf3cc0.
SettingT<INISettingCollection> fLoadingModel_MinScreenThresholdX("fLoadingModel_MinScreenThresholdX:Interface", 0.15f);
}   // namespace ns_atexit_fLoadingModel_MinScreenThresholdX

// @f4 0x142bf3d00
namespace ns_atexit_fLoadingModel_MinScreenThresholdY {
// src: PC_PDB_2019 0x142acc780: fLoadingModel_MinScreenThresholdY. One definition, two functions: its dynamic initializer 0x142acc780 and its atexit
// destructor 0x142bf3d00.
SettingT<INISettingCollection> fLoadingModel_MinScreenThresholdY("fLoadingModel_MinScreenThresholdX:Interface", 0.35f);
}   // namespace ns_atexit_fLoadingModel_MinScreenThresholdY

// @f4 0x142bf3d40
namespace ns_atexit_fLoadingModel_MinZoomDistance {
// src: PC_PDB_2019 0x142acc7f0: fLoadingModel_MinZoomDistance. One definition, two functions: its dynamic initializer 0x142acc7f0 and its atexit
// destructor 0x142bf3d40.
SettingT<INISettingCollection> fLoadingModel_MinZoomDistance("fLoadingModel_MinZoomDistance:Interface", -1.0f);
}   // namespace ns_atexit_fLoadingModel_MinZoomDistance

// @f4 0x142bf3d80
namespace ns_atexit_fLoadingModel_MouseToRotateSpeed {
// src: PC_PDB_2019 0x142acc860: fLoadingModel_MouseToRotateSpeed. One definition, two functions: its dynamic initializer 0x142acc860 and its atexit
// destructor 0x142bf3d80.
SettingT<INISettingCollection> fLoadingModel_MouseToRotateSpeed("fLoadingModel_MouseToRotateSpeed:Interface", 0.1f);
}   // namespace ns_atexit_fLoadingModel_MouseToRotateSpeed

// @f4 0x142bf3dc0
namespace ns_atexit_fLoadingModel_MouseToZoomSpeed {
// src: PC_PDB_2019 0x142acc8d0: fLoadingModel_MouseToZoomSpeed. One definition, two functions: its dynamic initializer 0x142acc8d0 and its atexit
// destructor 0x142bf3dc0.
SettingT<INISettingCollection> fLoadingModel_MouseToZoomSpeed("fLoadingModel_MouseToZoomSpeed:Interface", 0.025f);
}   // namespace ns_atexit_fLoadingModel_MouseToZoomSpeed

// @f4 0x142bf3e00
namespace ns_atexit_fLoadingModel_ThumbstickAxisMin {
// src: PC_PDB_2019 0x142acc940: fLoadingModel_ThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142acc940 and its atexit
// destructor 0x142bf3e00.
SettingT<INISettingCollection> fLoadingModel_ThumbstickAxisMin("fLoadingModel_ThumbstickAxisMin:Interface", 0.35f);
}   // namespace ns_atexit_fLoadingModel_ThumbstickAxisMin

// @f4 0x142bf3e40
namespace ns_atexit_fLoadingModel_ThumbstickToPanSpeed {
// src: PC_PDB_2019 0x142acc9b0: fLoadingModel_ThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142acc9b0 and its atexit
// destructor 0x142bf3e40.
SettingT<INISettingCollection> fLoadingModel_ThumbstickToPanSpeed("fLoadingModel_ThumbstickToPanSpeed:Interface", 0.2f);
}   // namespace ns_atexit_fLoadingModel_ThumbstickToPanSpeed

// @f4 0x142bf3e80
namespace ns_atexit_fLoadingModel_ThumbstickToRotateSpeed {
// src: PC_PDB_2019 0x142acca20: fLoadingModel_ThumbstickToRotateSpeed. One definition, two functions: its dynamic initializer 0x142acca20 and its atexit
// destructor 0x142bf3e80.
SettingT<INISettingCollection> fLoadingModel_ThumbstickToRotateSpeed("fLoadingModel_ThumbstickToRotateSpeed:Interface", 0.6f);
}   // namespace ns_atexit_fLoadingModel_ThumbstickToRotateSpeed

// @f4 0x142bf3ec0
namespace ns_atexit_fLoadingModel_TriggerRepeatRate {
// src: PC_PDB_2019 0x142acca90: fLoadingModel_TriggerRepeatRate. One definition, two functions: its dynamic initializer 0x142acca90 and its atexit
// destructor 0x142bf3ec0.
SettingT<INISettingCollection> fLoadingModel_TriggerRepeatRate("fLoadingModel_TriggerRepeatRate:Interface", 0.016666f);
}   // namespace ns_atexit_fLoadingModel_TriggerRepeatRate

// @f4 0x142bf3f00
namespace ns_atexit_fLoadingModel_TriggerZoomSpeed {
// src: PC_PDB_2019 0x142accb00: fLoadingModel_TriggerZoomSpeed. One definition, two functions: its dynamic initializer 0x142accb00 and its atexit
// destructor 0x142bf3f00.
SettingT<INISettingCollection> fLoadingModel_TriggerZoomSpeed("fLoadingModel_TriggerZoomSpeed:Interface", 0.02f);
}   // namespace ns_atexit_fLoadingModel_TriggerZoomSpeed

// @f4 0x142bf3f40
namespace ns_atexit_sForcedLoadScreenEditorID {
// src: PC_PDB_2019 0x142accc10: sForcedLoadScreenEditorID. One definition, two functions: its dynamic initializer 0x142accc10 and its atexit
// destructor 0x142bf3f40.
SettingT<INISettingCollection> sForcedLoadScreenEditorID("sForcedLoadScreenEditorID:Interface", "");
}   // namespace ns_atexit_sForcedLoadScreenEditorID

// @f4 0x142bf3f80
namespace ns_atexit_sLoadScreenLUT {
// src: PC_PDB_2019 0x142accc70: sLoadScreenLUT. One definition, two functions: its dynamic initializer 0x142accc70 and its atexit
// destructor 0x142bf3f80.
SettingT<INISettingCollection> sLoadScreenLUT("sLoadScreenLUT:Display", "Textures\\Effects\\LUTs\\LoadingMenuColorLUT.dds");
}   // namespace ns_atexit_sLoadScreenLUT

// @f4 0x142bf4010
namespace ns_atexit_uLoadingModel_DelayBeforeAutoSpin {
// src: PC_PDB_2019 0x142accd70: uLoadingModel_DelayBeforeAutoSpin. One definition, two functions: its dynamic initializer 0x142accd70 and its atexit
// destructor 0x142bf4010.
SettingT<INISettingCollection> uLoadingModel_DelayBeforeAutoSpin("uLoadingModel_DelayBeforeAutoSpin:Interface", 1000u);
}   // namespace ns_atexit_uLoadingModel_DelayBeforeAutoSpin

// @f4 0x142bf4050
namespace ns_atexit_uLoadingModel_DelayBeforeSoundLoopEnds {
// src: PC_PDB_2019 0x142accdd0: uLoadingModel_DelayBeforeSoundLoopEnds. One definition, two functions: its dynamic initializer 0x142accdd0 and its atexit
// destructor 0x142bf4050.
SettingT<INISettingCollection> uLoadingModel_DelayBeforeSoundLoopEnds("uLoadingModel_DelayBeforeSoundLoopEnds:Interface", 100u);
}   // namespace ns_atexit_uLoadingModel_DelayBeforeSoundLoopEnds
