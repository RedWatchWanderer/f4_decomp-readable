// Functions of bsmenu/UI in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "Setting.h"

// @f4 0x142042430
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_UI_ProcessMessages {
#define BSTARRAY_SPECIAL_MEMBERS

// ---- strings, locks
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& aOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aOther);
    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }
    const char* pData;
};
namespace BSCRC32 { void GenerateCRC(unsigned& aiCRC, unsigned __int64 aiValue, unsigned aiSeed); }
namespace InterfaceStrings { const BSFixedString& QTopMenu(); }
class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
    unsigned uiWriterThread;
    unsigned uiLock;
};
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& aLock) : pLock(&aLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
private:
    BSReadWriteLock* pLock;
};
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& aLock) : pLock(&aLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }
private:
    BSReadWriteLock* pLock;
};
extern BSReadWriteLock MenuStackRWLock_2;     // the menu stack's lock
extern BSReadWriteLock MenuMapRWLock_2;     // the menu map's lock
extern BSSpinLock GFxStateChangeLock_2;          // held while a menu changes its movie
extern __declspec(thread) unsigned etMemContextS_2;

// Tags the allocations of one scope with a memory context.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
private:
    unsigned uiPrevious;
};

// ---- menus
namespace Scaleform
{
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    long iRefCount;
};
template <class T> class Ptr
{
public:
    Ptr() : pObject(nullptr) {}
    Ptr(const Ptr& aOther) : pObject(aOther.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& aOther)
    {
        if (aOther.pObject)
            aOther.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = aOther.pObject;
        return *this;
    }
    // Takes over an object that already counts this reference.
    void Take(T* apObject)
    {
        if (pObject)
            pObject->Release();
        pObject = apObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};
}
enum UI_MESSAGE_TYPE { UIM_UPDATE = 0, UIM_SHOW = 1, UIM_RESHOW = 2, UIM_HIDE = 3, UIM_FORCE_HIDE = 4, UIM_SCALEFORM_EVENT = 7, UIM_USER_EVENT = 11 };
enum UI_MESSAGE_RESULTS { UIR_PASS_ON = 2, UIR_HANDLED = 0, UIR_IGNORE = 1 };
enum UI_DEPTH_PRIORITY {};
namespace UserEvents { enum INPUT_CONTEXT_ID { CONTEXT_NONE = 0x22 }; }
class ControlMap
{
public:
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
};
class UIMessage
{
public:
    UIMessage(const BSFixedString& aMenu, UI_MESSAGE_TYPE aeType);
    virtual ~UIMessage();
    void SetMenuAndType(const BSFixedString& aMenu, UI_MESSAGE_TYPE aeType);
    const BSFixedString& QMenu() const { return Menu; }
    UI_MESSAGE_TYPE QType() const { return eType; }
    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};
struct MenuFlags
{
    bool IsSet(unsigned auiFlag) const { return (uiFlags & auiFlag) > 0; }
    unsigned uiFlags;
};
class IMenu : public Scaleform::RefCountVImpl
{
public:
    virtual ~IMenu();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void UnknownA();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    void SetCaptureThreadID();
    unsigned char unknown010[0x40];
    BSFixedString MenuName;
    MenuFlags Flags;
    unsigned unknown05C;
    unsigned unknown060;
    unsigned char cDepth;
    unsigned char unknown065[3];
    UserEvents::INPUT_CONTEXT_ID eInputContext;
};
struct UIMenuEntry
{
    UIMenuEntry() : pCreate(nullptr), pStaticUpdate(nullptr) {}
    Scaleform::Ptr<IMenu> spMenu;
    IMenu* (*pCreate)(const UIMessage& arMessage);
    void (*pStaticUpdate)();
};

// ---- arrays
class IteratorBase { public: ~IteratorBase() {} };
template <class T> class BSTArrayIterator : public IteratorBase
{
public:
    BSTArrayIterator() {}
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& aOther) : pItem(aOther.pItem) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *pItem; }
    T* operator->() const { return pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    BSTArrayIterator& operator--() { --pItem; return *this; }
    bool operator!=(const BSTArrayIterator& aOther) const { return pItem != aOther.pItem; }
    T* pItem;
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    T* QItems() { return static_cast<T*>(this->data); }
    const T* QItems() const { return static_cast<const T*>(this->data); }
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(size == 0 ? nullptr : QItems()); }
    iterator end() { return iterator(size == 0 ? nullptr : QItems() + size); }
    iterator rbegin() { return iterator(size == 0 ? nullptr : QItems() + (size - 1)); }
    iterator rend() { return iterator(size == 0 ? nullptr : QItems() - 1); }
    unsigned Add(const T& aItem);
    void Remove(unsigned auiIndex, unsigned auiCount);
    void RemoveFast(unsigned auiIndex, unsigned auiCount);
    int Find(const T& aItem) const
    {
        int iindex = -1;
        for (unsigned i = 0; i < size && iindex == -1; ++i)
            if (QItems()[i] == aItem)
                iindex = i;
        return iindex;
    }
};
namespace std
{
template <class T> struct default_delete { void operator()(T* ap) const { delete ap; } };
template <class T, class D = default_delete<T> > class unique_ptr
{
public:
    ~unique_ptr()
    {
        if (pObject)
            D()(pObject);
    }
    T& operator*() const { return *pObject; }
    T* get() const { return pObject; }
    T* pObject;
};
}
// The block of a small array: its first items are inside the array itself.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
};
template <int SIZE> class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    struct Header
    {
        Header() : uiCapacity(0) {}
        unsigned uiCapacity : 31;
        unsigned bLocal : 1;
    };
    BSTSmallArrayHeapAllocator() { Block.bLocal = 1; }
    void* QBuffer() { return Block.bLocal ? static_cast<void*>(cBuffer) : pHeap; }
    Header Block;
    union
    {
        void* pHeap;
        unsigned char cBuffer[SIZE];
    };
};
template <class T, int COUNT> class BSTSmallArray : public BSTSmallArrayHeapAllocator<COUNT * sizeof(T)>, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    ~BSTSmallArray()
    {
        if (this->Block.bLocal || this->pHeap) {
            DestroyItems();
            this->Deallocate();
            size = 0;
        }
    }
    T* QItems() { return static_cast<T*>(this->QBuffer()); }
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(size == 0 ? nullptr : QItems()); }
    iterator end() { return iterator(size == 0 ? nullptr : QItems() + size); }
    void DestroyItems()
    {
        T* const items = QItems();
        const unsigned uicount = size;
        for (unsigned i = 0; i < uicount; ++i)
            items[i].~T();
    }
    void Clear()
    {
        if (this->Block.bLocal || this->pHeap) {
            DestroyItems();
            size = 0;
        }
    }
};
typedef BSTSmallArray<std::unique_ptr<UIMessage>, 64> MessageArray;
class UIMessageQueue { public: void CopyOutCurrentMessages(MessageArray& arMessages); };

// ---- the menu map
struct NoOpPrevious {};
struct MenuTableEntry
{
    BSFixedString Key;
    UIMenuEntry Value;
    MenuTableEntry* pNext;
};
class MenuTable
{
public:
    class iterator
    {
    public:
        iterator() : pEntry(nullptr), pLast(nullptr) {}
        bool IsEmpty() const { return pEntry < pLast && !pEntry->pNext; }
        void Skip()
        {
            for (;;) {
                if (!IsEmpty())
                    return;
                ++pEntry;
            }
        }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pLast && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const iterator& aOther) const { return pEntry != aOther.pEntry; }
        MenuTableEntry* pEntry;
        MenuTableEntry* pLast;
    };
    iterator begin()
    {
        iterator result;
        if (pEntries) {
            result.pEntry = pEntries;
            result.pLast = pEntries + uiCapacity;
            result.Skip();
        }
        return result;
    }
    iterator end()
    {
        iterator result;
        if (pEntries)
            result.pEntry = result.pLast = pEntries + uiCapacity;
        return result;
    }
    static unsigned Hash(const BSFixedString& aKey)
    {
        unsigned ihash;
        BSCRC32::GenerateCRC(ihash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return ihash;
    }
    MenuTableEntry* Find(const BSFixedString& aKey)
    {
        const unsigned ihash = Hash(aKey);
        MenuTableEntry* presult = nullptr;
        if (pEntries) {
            MenuTableEntry* pentry = &pEntries[ihash & (uiCapacity - 1)];
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->Key == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pSentinel);
            }
        }
        return presult;
    }
    bool BSTScatterTableKernel_SetAt_UI(MenuTableEntry* apEntries, unsigned aiHash, const BSFixedString& aKey, const UIMenuEntry& aValue, NoOpPrevious& aPrevious);
    void BSTScatterTableBase_Rehash_UI();
    void SetAt(const BSFixedString& aKey, const UIMenuEntry& aValue)
    {
        NoOpPrevious previous;
        const unsigned ihash = Hash(aKey);
        for (;;) {
            MenuTableEntry* const pentries = pEntries;
            if (BSTScatterTableKernel_SetAt_UI(pentries, ihash, aKey, aValue, previous))
                break;
            BSTScatterTableBase_Rehash_UI();
        }
    }
    unsigned unknown000;
    unsigned uiCapacity;
    unsigned uiFree;
    unsigned uiLastFree;
    MenuTableEntry* pSentinel;
    void* unknown018;
    MenuTableEntry* pEntries;
};

// ---- events
class MenuOpenCloseEvent
{
public:
    MenuOpenCloseEvent(const BSFixedString& aMenu, bool abOpening) : Menu(aMenu), bOpening(abOpening) {}
    BSFixedString Menu;
    bool bOpening;
};
class MenuModeChangeEvent
{
public:
    MenuModeChangeEvent(const BSFixedString& aMenu, bool abEntering) : Menu(aMenu), bEntering(abEntering) {}
    BSFixedString Menu;
    bool bEntering;
};
class MenuModeCounterChangedEvent
{
public:
    MenuModeCounterChangedEvent(const BSFixedString& aMenu, bool abIncremented) : Menu(aMenu), bIncremented(abIncremented) {}
    BSFixedString Menu;
    bool bIncremented;
};
struct BlurEvent { unsigned uiState; };
template <class T> class BSTEventSource
{
public:
    void Notify(const T& aEvent);
    unsigned char unknown000[0x58];
};
class BSTGlobalEvent
{
public:
    template <class T> class EventSource
    {
    public:
        EventSource(void* apOwner);
        unsigned char unknown000[0x10];
        BSTEventSource<T> Source;
    };
    unsigned char unknown000[0x10];
    unsigned char Sources[1];
};
extern BSTGlobalEvent::EventSource<BlurEvent>* BSTSingletonSDMBase_pinstanceS_309;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_184[];
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_8;
class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    void RequireMinimumProcessorResources(bool abRequire);
};
class BSGFxEventBuffer { public: void ClearEventBuffers(); };
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_84;
extern BSGFxEventBuffer* BSTSingletonSDMBase_pinstanceS_284;
inline BSTGlobalEvent::EventSource<BlurEvent>* QBlurSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_309)
        BSTSingletonSDMBase_pinstanceS_309 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_184) BSTGlobalEvent::EventSource<BlurEvent>(BSTSingletonSDMBase_pinstanceS_8->Sources);
    return BSTSingletonSDMBase_pinstanceS_309;
}
inline void NotifyBlur(unsigned auiState)
{
    BlurEvent event = { auiState };
    QBlurSource()->Source.Notify(event);
}

// ---- the user interface
typedef BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> MenuArray;
typedef BSTArrayIterator<Scaleform::Ptr<IMenu> > MenuIterator;
void BubbleSortMenus_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator(MenuArray& arMenus);
struct AtomicCount
{
    void operator++() { _InterlockedIncrement(reinterpret_cast<long*>(&uiValue)); }
    void operator--() { _InterlockedDecrement(reinterpret_cast<long*>(&uiValue)); }
    unsigned uiValue;
};
class UI
{
public:
    void ProcessMessages();
    // The top menu below a depth.
    void GetTopMenu(Scaleform::Ptr<IMenu>& arMenu, UI_DEPTH_PRIORITY aeBelow)
    {
        BSAutoReadLock lock(MenuStackRWLock_2);
        arMenu.Take(nullptr);
        for (MenuIterator it = MenuStack.rbegin(); !arMenu && it != MenuStack.rend(); --it) {
            if ((*it)->cDepth < aeBelow)
                arMenu = *it;
        }
    }
    void BeginMenuStateChange();
    void EndMenuStateChange() { GFxStateChangeLock_2.Unlock(); }
    void RefreshCursor();
protected:
    void AddToMenuStack(UIMenuEntry& arEntry);
    void OnMenuStackChanged();
    void RemoveMenuEntry(const BSFixedString& aMenu);
    bool GetMenuOpen(IMenu* apMenu, MenuIterator& arWhere);
    __forceinline bool FindOpenMenu(IMenu* apMenu, MenuIterator& arWhere)
    {
        BSAutoReadLock lock(MenuStackRWLock_2);
        bool bfound = false;
        for (MenuIterator it = MenuStack.begin(); !bfound && !MenuStack.empty() && it != MenuStack.end(); ++it) {
            if (*it == apMenu) {
                arWhere = it;
                bfound = true;
            }
        }
        return bfound;
    }
    __forceinline bool IsMenuOpen(IMenu* apMenu)
    {
        BSAutoReadLock lock(MenuStackRWLock_2);
        bool bfound = false;
        for (MenuIterator it = MenuStack.begin(); !bfound && !MenuStack.empty() && it != MenuStack.end(); ++it) {
            if (*it == apMenu)
                bfound = true;
        }
        return bfound;
    }
    __forceinline void GetMenu(const BSFixedString& aMenu, Scaleform::Ptr<IMenu>& arMenu)
    {
        UIMenuEntry entry;
        BSAutoReadLock lock(MenuMapRWLock_2);
        if (MenuTableEntry* const pentry = MenuMap.Find(aMenu))
            entry = pentry->Value;
        arMenu = entry.spMenu;
    }
    __forceinline bool RemoveFromMenuStack(Scaleform::Ptr<IMenu> aspMenu)
    {
        MenuIterator where;
        const bool bopen = GetMenuOpen(aspMenu, where);
        if (bopen) {
            {
                BSAutoWriteLock lock(MenuStackRWLock_2);
                MenuStack.Remove(static_cast<unsigned>(where.pItem - MenuStack.QItems()), 1);
            }
            aspMenu->OnRemovedFromMenuStack();
            OnMenuStackChanged();
        }
        return bopen;
    }
    __forceinline void NotifyMenuMode(const BSFixedString& aMenu, unsigned auiOldMode)
    {
        bool bentering;
        if (auiOldMode == 0) {
            if (uiMenuMode == 0)
                return;
            bentering = true;
        } else {
            if (uiMenuMode != 0)
                return;
            bentering = false;
        }
        MenuModeChangeEvent newMenuModeEvent(aMenu, bentering);
        ModeChangeSource.Notify(newMenuModeEvent);
    }
    unsigned char unknown000[0x18];
    BSTEventSource<MenuOpenCloseEvent> OpenCloseSource;
    BSTEventSource<MenuModeChangeEvent> ModeChangeSource;
    BSTEventSource<MenuModeCounterChangedEvent> ModeCounterSource;
    unsigned char unknown120[0x58];
    BSTArray<BSFixedString, BSTArrayHeapAllocator> ReleasedMoviesA;
    MenuArray MenuStack;
    unsigned __int64 unknown1A8;
    MenuTable MenuMap;
    BSSpinLock ProcessMessagesLock;
    unsigned uiMenuMode;
    AtomicCount uiItemMenuMode;
    AtomicCount PauseMenuDisableCt;
    unsigned uiFreezeFrameMenuBG;
    unsigned uiFreezeFramePause;
    unsigned uiSavingDisabled;
    unsigned uiDisablesCompanion;
    unsigned uiLargeCacheRenderModeCount;
    unsigned MovementToDirectionalCount;
    unsigned char unknown204[0x44];
    bool bMenuSystemVisible;
    bool bClosingAllMenus;
};

// Works through the queued messages (at most 16 rounds, because menus queue new ones): shows and hides menus and hands
// the other messages down the menu stack; then updates the menus on top.
void UI::ProcessMessages() // src: PC_PDB_2019 0x142042430
{
    MemoryContextScope context(0x42);
    {
        BSAutoWriteLock lock(MenuStackRWLock_2);
        BubbleSortMenus_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator(MenuStack);
    }
    BSAutoLock<BSSpinLock> processLock(ProcessMessagesLock);
    {
        BSAutoReadLock lock(MenuMapRWLock_2);
        for (MenuTable::iterator it = MenuMap.begin(), last = MenuMap.end(); it != last; ++it) {
            if (it.pEntry->Value.pStaticUpdate)
                it.pEntry->Value.pStaticUpdate();
        }
    }
    MessageArray messagesA;
    BSTSingletonSDMBase_pinstanceS_35->CopyOutCurrentMessages(messagesA);
    for (unsigned uiround = 0; !messagesA.empty() && uiround < 16; ++uiround) {
        for (MessageArray::iterator iter = messagesA.begin(), last = messagesA.end(); iter != last; ++iter) {
            UIMessage& message = **iter;
            const unsigned uioldMenuMode = uiMenuMode;
            Scaleform::Ptr<IMenu> spcurrMenu;
            if (message.QMenu() == InterfaceStrings::QTopMenu())
                GetTopMenu(spcurrMenu, static_cast<UI_DEPTH_PRIORITY>(0x15));
            else
                GetMenu(message.QMenu(), spcurrMenu);
            if (!spcurrMenu && message.QType() != UIM_SHOW)
                continue;
            switch (message.QType()) {
            case UIM_SHOW: {
                UIMenuEntry menuEntry;
                {
                    BSAutoReadLock lock(MenuMapRWLock_2);
                    if (MenuTableEntry* const pentry = MenuMap.Find(message.QMenu()))
                        menuEntry = pentry->Value;
                }
                if (!menuEntry.spMenu) {
                    if (menuEntry.pCreate) {
                        BeginMenuStateChange();
                        menuEntry.spMenu.Take(menuEntry.pCreate(message));
                        menuEntry.spMenu->MenuName = message.QMenu();
                        EndMenuStateChange();
                        BSAutoWriteLock lock(MenuMapRWLock_2);
                        MenuMap.SetAt(message.QMenu(), menuEntry);
                    }
                } else {
                    menuEntry.spMenu->SetCaptureThreadID();
                }
                const bool bopen = IsMenuOpen(menuEntry.spMenu);
                if (menuEntry.spMenu) {
                    if (!bopen) {
                        BeginMenuStateChange();
                        const UI_MESSAGE_RESULTS eresult = menuEntry.spMenu->ProcessMessage(message);
                        EndMenuStateChange();
                        if (eresult != UIR_IGNORE) {
                            AddToMenuStack(menuEntry);
                            if (menuEntry.spMenu->Flags.IsSet(1)) {
                                ++uiMenuMode;
                                MenuModeCounterChangedEvent event(message.QMenu(), true);
                                ModeCounterSource.Notify(event);
                            }
                            if (menuEntry.spMenu->Flags.IsSet(0x20000))
                                BSSystemUtility::QInstance().RequireMinimumProcessorResources(true);
                            if (menuEntry.spMenu->Flags.IsSet(0x4000000))
                                ++uiLargeCacheRenderModeCount;
                            if (menuEntry.spMenu->Flags.IsSet(0x2000))
                                ++uiItemMenuMode;
                            if (menuEntry.spMenu->Flags.IsSet(0x80))
                                ++PauseMenuDisableCt;
                            if (menuEntry.spMenu->Flags.IsSet(0x20))
                                ++uiFreezeFrameMenuBG;
                            if (menuEntry.spMenu->Flags.IsSet(0x400000))
                                NotifyBlur(0);
                            if (!menuEntry.spMenu->Flags.IsSet(0x800))
                                ++uiSavingDisabled;
                            if (menuEntry.spMenu->Flags.IsSet(0x1000000))
                                ++uiFreezeFramePause;
                            if (!menuEntry.spMenu->Flags.IsSet(0x800000))
                                ++uiDisablesCompanion;
                            if (menuEntry.spMenu->Flags.IsSet(0x8000000))
                                ++MovementToDirectionalCount;
                            if (menuEntry.spMenu->Flags.IsSet(8)) {
                                BSTSingletonSDMBase_pinstanceS_84->PushInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(1));
                                BSTSingletonSDMBase_pinstanceS_84->PushInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(2));
                            }
                            if (menuEntry.spMenu->eInputContext != UserEvents::CONTEXT_NONE)
                                BSTSingletonSDMBase_pinstanceS_84->PushInputContext(menuEntry.spMenu->eInputContext);
                            RefreshCursor();
                            MenuOpenCloseEvent newOpenCloseEvent(message.QMenu(), true);
                            OpenCloseSource.Notify(newOpenCloseEvent);
                            NotifyMenuMode(message.QMenu(), uioldMenuMode);
                            const int iindex = ReleasedMoviesA.Find(message.QMenu());
                            if (iindex != -1)
                                ReleasedMoviesA.RemoveFast(iindex, 1);
                        } else if (!menuEntry.spMenu->Flags.IsSet(2)) {
                            RemoveMenuEntry(message.QMenu());
                            menuEntry.spMenu.Take(nullptr);
                            spcurrMenu.Take(nullptr);
                        }
                    } else {
                        message.SetMenuAndType(message.QMenu(), UIM_RESHOW);
                        BeginMenuStateChange();
                        menuEntry.spMenu->ProcessMessage(message);
                        EndMenuStateChange();
                    }
                }
                break;
            }
            case UIM_HIDE:
            case UIM_FORCE_HIDE: {
                BeginMenuStateChange();
                const UI_MESSAGE_RESULTS eresult = spcurrMenu->ProcessMessage(message);
                EndMenuStateChange();
                if (eresult != UIR_IGNORE) {
                    const bool bremoved = RemoveFromMenuStack(spcurrMenu);
                    if (bremoved) {
                        const MenuFlags& flags = spcurrMenu->Flags;
                        if (flags.IsSet(1)) {
                            --uiMenuMode;
                            MenuModeCounterChangedEvent event(message.QMenu(), false);
                            ModeCounterSource.Notify(event);
                        }
                        if (flags.IsSet(0x20000))
                            BSSystemUtility::QInstance().RequireMinimumProcessorResources(false);
                        if (flags.IsSet(0x2000))
                            --uiItemMenuMode;
                        if (flags.IsSet(0x80) && PauseMenuDisableCt.uiValue > 0)
                            --PauseMenuDisableCt;
                        if (flags.IsSet(0x20))
                            --uiFreezeFrameMenuBG;
                        if (flags.IsSet(0x400000))
                            NotifyBlur(1);
                        if (flags.IsSet(0x4000000) && uiLargeCacheRenderModeCount)
                            --uiLargeCacheRenderModeCount;
                        if (!flags.IsSet(0x800))
                            --uiSavingDisabled;
                        if (flags.IsSet(0x1000000))
                            --uiFreezeFramePause;
                        if (!flags.IsSet(0x800000))
                            --uiDisablesCompanion;
                        if (flags.IsSet(0x8000000) && MovementToDirectionalCount)
                            --MovementToDirectionalCount;
                        if (spcurrMenu->eInputContext != UserEvents::CONTEXT_NONE)
                            BSTSingletonSDMBase_pinstanceS_84->PopInputContext(spcurrMenu->eInputContext);
                        if (flags.IsSet(8)) {
                            BSTSingletonSDMBase_pinstanceS_84->PopInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(1));
                            BSTSingletonSDMBase_pinstanceS_84->PopInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(2));
                        }
                    }
                    if (!spcurrMenu->Flags.IsSet(2) || message.QType() == UIM_FORCE_HIDE) {
                        if (ReleasedMoviesA.Find(message.QMenu()) == -1)
                            ReleasedMoviesA.Add(message.QMenu());
                    }
                    RefreshCursor();
                    if (bremoved) {
                        MenuOpenCloseEvent newOpenCloseEvent(message.QMenu(), false);
                        OpenCloseSource.Notify(newOpenCloseEvent);
                        NotifyMenuMode(message.QMenu(), uioldMenuMode);
                    }
                }
                break;
            }
            default: {
                UI_MESSAGE_RESULTS eresult = UIR_PASS_ON;
                const bool bevent = message.QType() == UIM_SCALEFORM_EVENT || message.QType() == UIM_USER_EVENT;
                MenuIterator where;
                if (FindOpenMenu(spcurrMenu, where)) {
                    BSAutoReadLock lock(MenuStackRWLock_2);
                    for (; where != MenuStack.rend() && (eresult == UIR_PASS_ON || bevent); --where) {
                        BeginMenuStateChange();
                        eresult = (*where)->ProcessMessage(message);
                        EndMenuStateChange();
                        if ((*where)->Flags.IsSet(0x10) && !bevent)
                            eresult = UIR_IGNORE;
                    }
                } else {
                    BeginMenuStateChange();
                    spcurrMenu->ProcessMessage(message);
                    EndMenuStateChange();
                }
                break;
            }
            }
        }
        messagesA.Clear();
        BSTSingletonSDMBase_pinstanceS_35->CopyOutCurrentMessages(messagesA);
    }
    BSTSingletonSDMBase_pinstanceS_284->ClearEventBuffers();
    bClosingAllMenus = false;
    Scaleform::Ptr<IMenu> sptopMenu;
    UIMessage topMenuUpdateMessage(InterfaceStrings::QTopMenu(), UIM_UPDATE);
    GetTopMenu(sptopMenu, static_cast<UI_DEPTH_PRIORITY>(15));
    if (sptopMenu) {
        MenuIterator where;
        if (FindOpenMenu(sptopMenu, where)) {
            UI_MESSAGE_RESULTS eresult = UIR_PASS_ON;
            for (; where != MenuStack.rend() && eresult == UIR_PASS_ON; --where) {
                if ((*where)->Flags.IsSet(0x100)) {
                    BeginMenuStateChange();
                    eresult = (*where)->ProcessMessage(topMenuUpdateMessage);
                    EndMenuStateChange();
                }
                if ((*where)->Flags.IsSet(0x10))
                    eresult = UIR_IGNORE;
            }
        }
    }
}
}   // namespace ns_UI_ProcessMessages
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142043530
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_UI_AdvanceMenus {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
    const void* pData;
};

namespace InterfaceStrings { const BSFixedString& QPauseMenu(); }

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Release();
private:
    long RefCount;
};

template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* operator->() const { return pObject; }
private:
    C* pObject;
};

namespace GFx {
class Value {
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    enum ValueType : int;
    ValueType Type;
    union ValueUnion { void* pData; } mValue;
    uint64_t DataAux;
};
class Movie;
}
}

class SWFToCodeFunctionHandler : public Scaleform::RefCountVImpl {
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
private:
    bool bUnknown08;    // meaning unknown
};

// Flag name is a guess: menus with it set are advanced each frame.
enum {
    kAdvancesMovie = 0x40
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    // Slots 0x08 to 0x18 are placeholders; this function does not call them.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void AdvanceMovie(float afInterval, unsigned __int64 auiCurrentTime);
    // Slots 0x28 to 0x60 are placeholders; this function does not call them.
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual bool CanAdvanceMovie(bool abPauseMenuShowing);

    void CacheShaderFXQuadsForRenderer();

    Scaleform::GFx::Value MenuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    unsigned int uiMenuFlags;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pScrapHeap;   // guessed name
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    template <class U, class OtherAllocator>
    BSTArray(const BSTArray<U, OtherAllocator>& arOther);
    ~BSTArray()
    {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItem[i].~T();
            this->Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

class BSInputEventReceiver {
protected:
    virtual void PerformInputProcessing(const void* apQueueHead) = 0;
private:
    unsigned int uiUnknown08;       // meaning unknown
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
private:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    signed char cNotifying;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct MenuModeCounterChangedEvent;
struct TutorialEvent;
struct UIAdvanceMenusFunctionCompleteEvent {
};

class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent> {
public:
    virtual ~BSTGlobalEvent();
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};
    KillSDMEventSource killSDMEventSource;

    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent>, public BSTSingletonSDM<EventSource<T> > {
    public:
        explicit EventSource(void* apKillSDMEventSource);
        static EventSource* QInstance();   // guess: the BS singleton accessor name
        BSTEventSource<T> source;
    };
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_8;   // BSTSingletonSDM<BSTGlobalEvent>::pinstanceS
// BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent> >::pinstanceS and its cBuffer
extern BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>* BSTSingletonSDMBase_pinstanceS_125;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_28[];
template <>
inline BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>* BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::QInstance()
{
    if (!BSTSingletonSDMBase_pinstanceS_125)
        BSTSingletonSDMBase_pinstanceS_125 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_28) BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>(&BSTSingletonSDMBase_pinstanceS_8->killSDMEventSource);
    return BSTSingletonSDMBase_pinstanceS_125;
}
extern BSSpinLock GFxStateChangeLock_2;        // GFxStateChangeLock
extern unsigned __int64 BSTimer_uiFrequency;  // the performance counter frequency

// Field names are guesses from BSTimer::Init and BSTimer::Update; the offsets are the real ones.
// UI reads the protected clock directly.
class BSTimer {
public:
    void Update(unsigned int auiTime);
    friend class UI;

    __int64 iStartTime;             // performance counter at BSTimer::Init
    float fUnknown08;               // meaning unknown
    float fUnknown0C;               // meaning unknown
    float fUnknown10;               // meaning unknown
    float fUnscaledDelta;           // frame delta before the time multiplier
    unsigned __int64 uiCurrentTime; // milliseconds, advanced by BSTimer::Update
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    unsigned int uiUnknown38;   // meaning unknown
    bool bUnknown3C;        // meaning unknown

protected:
    __int64 GetHighPrecisionTime() const;
};

// Unused here; the six words keep the later fields at their real offsets.
struct BSTDefaultScatterTable;
struct UIMenuEntry;
template <class Key, class Value, class Table>
class BSTHashMap {
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

template <class T>
struct BSTAtomicValue {
    T value;
};

enum MEM_CONTEXT {
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class UI : public BSInputEventReceiver,
           public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>,
           public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>,
           public BSTEventSource<MenuModeCounterChangedEvent>,
           public BSTEventSource<TutorialEvent> {
public:
    void AdvanceMenus();
    bool GetMenuOpen(const BSFixedString& arMenuName);
    void BeginMenuStateChange();
protected:
    virtual void PerformInputProcessing(const void* apQueueHead);

    BSTArray<BSFixedString> ReleasedMoviesA;
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;
    BSTHashMap<BSFixedString, UIMenuEntry, BSTDefaultScatterTable> MenuMap;
    BSSpinLock ProcessMessagesLock;
    unsigned int uiMenuMode;
    BSTAtomicValue<unsigned int> uiItemMenuMode;
    BSTAtomicValue<unsigned int> _PauseMenuDisableCt;
    unsigned int uiFreezeFrameMenuBG;
    unsigned int uiFreezeFramePause;
    unsigned int uiSavingDisabled;
    unsigned int uiDisablesCompanion;
    unsigned int uiLargeCacheRenderModeCount;
    unsigned int MovementToDirectionalCount;
    BSTimer UITimer;
    bool bMenuSystemVisible;
    bool bClosingAllMenus;
    bool bFreezeFrameScreenshotReady;
};

// src: PC_PDB_2019 0x142043530
void UI::AdvanceMenus()
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x42), false, 0, 0);
    UITimer.Update((unsigned int)((UITimer.GetHighPrecisionTime() - UITimer.iStartTime) * 1000 / BSTimer_uiFrequency));
    bool bPauseMenuShowing = GetMenuOpen(InterfaceStrings::QPauseMenu());

    BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator> menuStack(MenuStack);
    BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::iterator iter(0), iterEnd(0);
    for (iter = menuStack.begin(), iterEnd = menuStack.end(); iter != iterEnd; ++iter) {
        if (((*iter)->uiMenuFlags & kAdvancesMovie) > 0 && (*iter)->CanAdvanceMovie(bPauseMenuShowing)) {
            BeginMenuStateChange();
            (*iter)->AdvanceMovie(UITimer.fUnscaledDelta, UITimer.uiCurrentTime);
            GFxStateChangeLock_2.Unlock();
        }
    }
    BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::iterator iter2(0), iterEnd2(0);
    for (iter2 = menuStack.begin(), iterEnd2 = menuStack.end(); iter2 != iterEnd2; ++iter2) {
        if (((*iter2)->uiMenuFlags & kAdvancesMovie) > 0) {
            BeginMenuStateChange();
            (*iter2)->CacheShaderFXQuadsForRenderer();
            GFxStateChangeLock_2.Unlock();
        }
    }

    BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::QInstance()->source.Notify(UIAdvanceMenusFunctionCompleteEvent());
}
}   // namespace ns_UI_AdvanceMenus
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
