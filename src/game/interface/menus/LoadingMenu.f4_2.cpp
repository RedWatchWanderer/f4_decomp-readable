// Functions of game/interface/menus/LoadingMenu in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <limits.h>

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
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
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
extern Main* appMain_2;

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
    if (appMain_2->bResetGame ? screen->ShowOnReset() : screen->CanDisplay())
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

extern unsigned ArrayPartitionRecursive_LoadingMenu_2(BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>&, const LoadScreenSortFunc&, unsigned, unsigned);
extern void ArrayQuickSortRecursive_LoadingMenu_2(BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>&, const LoadScreenSortFunc&, unsigned, unsigned);
extern unsigned ArrayPartitionRecursive_LoadingMenu(BSTArray<TESLoadScreen*, BSScrapArrayAllocator>&, const LoadScreenSortFunc&, unsigned, unsigned);
extern void ArrayQuickSortRecursive_LoadingMenu(BSTArray<TESLoadScreen*, BSScrapArrayAllocator>&, const LoadScreenSortFunc&, unsigned, unsigned);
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
            unsigned pivot = ArrayPartitionRecursive_LoadingMenu_2(screens, sortFunc, 0, high);
            if (pivot)
                ArrayQuickSortRecursive_LoadingMenu_2(screens, sortFunc, 0, pivot - 1);
            if (pivot < screens.size - 1)
                ArrayQuickSortRecursive_LoadingMenu_2(screens, sortFunc, pivot + 1, high);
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
            unsigned pivot = ArrayPartitionRecursive_LoadingMenu(screens, sortFunc, 0, high);
            if (pivot)
                ArrayQuickSortRecursive_LoadingMenu(screens, sortFunc, 0, pivot - 1);
            if (pivot < screens.size - 1)
                ArrayQuickSortRecursive_LoadingMenu(screens, sortFunc, pivot + 1, high);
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
    const ScreenArray<TESForm*, BSTArrayHeapAllocator>& forms = BSTSingletonSDMBase_pinstanceS_17->loadScreens;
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
