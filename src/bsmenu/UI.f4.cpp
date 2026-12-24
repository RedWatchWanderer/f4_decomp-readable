// Functions of bsmenu/UI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdarg.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <memory>
#include <new>
#include <stdlib.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x142042340
namespace ns_UI_GetTopMenu {
// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// Walks the elements from the last to the first.
template <class T>
class BSTArrayReverseIterator
{
public:
    explicit BSTArrayReverseIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayReverseIterator() {}
    bool operator!=(const BSTArrayReverseIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayReverseIterator& operator++()
    {
        --pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayReverseIterator<T> rbegin() { return BSTArrayReverseIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + (size - 1)); }
    BSTArrayReverseIterator<T> rend() { return BSTArrayReverseIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) - 1); }
};

namespace Scaleform
{
    // src: Scaleform (RefCountVImpl: the reference count of virtual Scaleform objects)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        int iRefCount;
    };

    // src: Scaleform (Ptr: a counted pointer)
    template <class T>
    class Ptr
    {
    public:
        Ptr& operator=(const Ptr& arOther)
        {
            if (arOther.pObject)
                arOther.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = arOther.pObject;
            return *this;
        }
        Ptr& operator=(T* apObject)
        {
            if (apObject)
                apObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = apObject;
            return *this;
        }
        T* operator->() const { return pObject; }
        T* GetPtr() const { return pObject; }

        T* pObject;
    };
}

enum UI_DEPTH_PRIORITY
{
};

// src: PC_PDB_2019 (IMenu: its depth priority at 0x64)
class IMenu : public Scaleform::RefCountVImpl
{
public:
    char cData10[0x54];
    unsigned char ucDepthPriority;   // 0x64
};

extern BSReadWriteLock MenuStackRWLock_2;   // UI::menuStackLock

// src: PC_PDB_2019 (UI: the open menus at 0x190)
class UI
{
public:
    void GetTopMenu(Scaleform::Ptr<IMenu>& aspMenu, UI_DEPTH_PRIORITY aeIgnorePriority);

    char cData[0x190];
    BSTArray<Scaleform::Ptr<IMenu> > menuStack;
};

// The topmost open menu whose depth priority is below the given one (none when there is no such menu).
// src: PC_PDB_2019 0x142042340
void UI::GetTopMenu(Scaleform::Ptr<IMenu>& aspMenu, UI_DEPTH_PRIORITY aeIgnorePriority)
{
    BSAutoReadLock kLock(&MenuStackRWLock_2);
    aspMenu = 0;
    for (BSTArrayReverseIterator<Scaleform::Ptr<IMenu> > it = menuStack.rbegin(); !aspMenu.GetPtr() && it != menuStack.rend(); ++it)
    {
        if ((*it)->ucDepthPriority < aeIgnorePriority)
            aspMenu = *it;
    }
}
}   // namespace ns_UI_GetTopMenu

// @f4 0x142043cf0
namespace ns_UI_RegisterMenu {
extern "C" __declspec(thread) uint32_t etMemContextS_2;

class MemoryContext {
public:
    explicit MemoryContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContext() { etMemContextS_2 = previous; }

private:
    uint32_t previous;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    unsigned int writerThread;
    unsigned int lockState;
};

extern BSReadWriteLock MenuMapRWLock_2;

class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    const void* GetEntry() const { return entry; }

private:
    const void* entry;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t data, unsigned int seed);
}

namespace Scaleform {
class RefCountVImpl {
public:
    void Release();
};

template <class T> class Ptr {
public:
    Ptr() : object(nullptr) {}
    ~Ptr()
    {
        if (object)
            object->Release();
    }

private:
    T* object;
};
}

class IMenu : public Scaleform::RefCountVImpl {};
class UIMessage;
typedef IMenu* (*CreateMenu)(const UIMessage&);
typedef void (*UpdateMenu)();

struct UIMenuEntry {
    Scaleform::Ptr<IMenu> menu;
    CreateMenu create;
    UpdateMenu update;
};

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.GetEntry()), 0);
        return crc;
    }
};

template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, protected Traits::HashPolicy {
protected:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor {};

public:
    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);

private:
    unsigned int size;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* terminator;
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicy HashPolicy;

public:
    void SetAt(const Key& key, const Value& value)
    {
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        const unsigned int hash = HashPolicy::Hash(key);
        while (!Kernel::SetAt(entries, hash, key, value, previousValue))
            Rehash();
    }

private:
    void Rehash();

    uint64_t allocatorState;
    Entry* entries;
};

typedef BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage> MenuEntry;
typedef BSTScatterTableTraits<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<MenuEntry>, 8> MenuTableTraits;

class UI {
public:
    void RegisterMenu(const char* name, CreateMenu create, UpdateMenu update);

private:
    unsigned char uiState[0x1b0];
    BSTScatterTableBase<MenuTableTraits> menuTable;
};

// src: PC_PDB_2019 0x142043cf0
void UI::RegisterMenu(const char* name, CreateMenu create, UpdateMenu update)
{
    enum { kUIMemoryContext = 0x42 };
    MemoryContext context(kUIMemoryContext);
    UIMenuEntry entry = {Scaleform::Ptr<IMenu>(), create, update};
    MenuMapRWLock_2.LockForWrite();
    menuTable.SetAt(BSFixedString(name), entry);
    MenuMapRWLock_2.UnlockWrite();
}
}   // namespace ns_UI_RegisterMenu

// @f4 0x142044260
namespace ns_UI_DisplayLoadingText {
// src: PC_PDB_2019 0x142044260

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};

class DynamicMemoryManagementPol;

template <class T, int A, class P>
class BSStringT {
public:
    BSStringT() : pString(0), usLen(0), usMaxLen(0) {}
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    T* pString;                // 0x0
    unsigned short usLen;      // 0x8
    unsigned short usMaxLen;   // 0xa
};

class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, unsigned int auiData);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
int PrintFormattedV(void* apBuffer, char* apFormat, char* apArgs);

namespace InterfaceStrings {
    const BSFixedString& QLoadingMenu();
}

class UI {
public:
    static void DisplayLoadingText(const char* apFormat, ...);
};

void UI::DisplayLoadingText(const char* apFormat, ...)
{
    MemoryContextScope kContext(0x42);
    BSUIMessageData* pMessage = new BSUIMessageData;
    std::unique_ptr<BSUIMessageData> pdata(pMessage);
    pMessage->pString = new BSStringT<char, -1, DynamicMemoryManagementPol>;
    va_list kArgs;
    va_start(kArgs, apFormat);
    PrintFormattedV(pMessage->pString, const_cast<char*>(apFormat), kArgs);
    va_end(kArgs);
    UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_35;
    pQueue->AddMessage(InterfaceStrings::QLoadingMenu(), (UI_MESSAGE_TYPE)0, pdata);
}
}   // namespace ns_UI_DisplayLoadingText

// @f4 0x1420447e0
namespace ns_UI_OnMenuStackChanged {
// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// Walks the elements from the last to the first.
template <class T>
class BSTArrayReverseIterator
{
public:
    explicit BSTArrayReverseIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayReverseIterator() {}
    bool operator!=(const BSTArrayReverseIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayReverseIterator& operator++()
    {
        --pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayReverseIterator<T> rbegin() { return BSTArrayReverseIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + (size - 1)); }
    BSTArrayReverseIterator<T> rend() { return BSTArrayReverseIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) - 1); }

    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
};

namespace Scaleform
{
    // src: Scaleform (RefCountVImpl: the reference count of virtual Scaleform objects)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        int iRefCount;
    };

    // src: Scaleform (Ptr: a counted pointer)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& arOther)
        {
            if (arOther.pObject)
                arOther.pObject->AddRef();
            pObject = arOther.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        Ptr& operator=(const Ptr& arOther)
        {
            if (arOther.pObject)
                arOther.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = arOther.pObject;
            return *this;
        }
        Ptr& operator=(T* apObject)
        {
            if (apObject)
                apObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = apObject;
            return *this;
        }
        T* operator->() const { return pObject; }
        T* GetPtr() const { return pObject; }

        T* pObject;
    };
}

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    void* pData;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;   // the first-use flags of the empty string below
extern BSFixedString BSFixedString_QEmptyString_empty;  // "empty"; src: PC_PDB_2019 data names
extern const char string_2[];   // ""
void __cdecl atexit_BSFixedString_QEmptyString_empty();        // destroys it at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

// src: PC_PDB_2019 (IMenu: its name at 0x50, its flags at 0x58, its depth priority at 0x64)
class IMenu : public Scaleform::RefCountVImpl
{
public:
    enum
    {
        kUsesCursor = 0x200,                // flag names assumed
        kTopmostRenderedMenu = 0x40000,
    };

    virtual void unresolved_vfunc_01();
    virtual void unresolved_vfunc_02();
    virtual void unresolved_vfunc_03();
    virtual void unresolved_vfunc_04();
    virtual void unresolved_vfunc_05();
    virtual void unresolved_vfunc_06();
    virtual void unresolved_vfunc_07();
    virtual void SetIsTopButtonBar(bool abIsTop);                                  // slot 8 (name assumed)
    virtual void OnMenuStackChanged(const BSFixedString& asTopMenuName, bool abPassesTopMenu);   // slot 9

    char cData10[0x40];
    BSFixedString sMenuName;          // 0x50
    unsigned int uiMenuFlags;         // 0x58
    char cData5c[0x8];
    unsigned char ucDepthPriority;    // 0x64
};

extern BSReadWriteLock MenuStackRWLock_2;   // UI::menuStackLock

// src: PC_PDB_2019 (UI: MenuStack at 0x190)
class UI
{
public:
    void OnMenuStackChanged();

    char cData[0x190];
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;
};

// Tells the open menus the stack changed: the topmost menu that uses the cursor, and which menus are at or above it.
// src: PC_PDB_2019 0x1420447e0
void UI::OnMenuStackChanged()
{
    Scaleform::Ptr<IMenu> spCursorMenu;
    {
        BSAutoReadLock kLock(&MenuStackRWLock_2);
        bool bTopFound = false;
        for (BSTArrayReverseIterator<Scaleform::Ptr<IMenu> > it = MenuStack.rbegin(); it != MenuStack.rend(); ++it)
        {
            IMenu* pMenu = (*it).GetPtr();
            if (!spCursorMenu.GetPtr() && (pMenu->uiMenuFlags & IMenu::kUsesCursor) > 0)
                spCursorMenu = *it;
            if ((pMenu->uiMenuFlags & IMenu::kTopmostRenderedMenu) > 0 && pMenu->ucDepthPriority < 16)
            {
                if (!bTopFound)
                {
                    bTopFound = true;
                    pMenu->SetIsTopButtonBar(bTopFound);
                }
                else
                    pMenu->SetIsTopButtonBar(false);
            }
        }
    }
    bool bPassed = !spCursorMenu.GetPtr();
    const BSFixedString& sTopMenuName = spCursorMenu.GetPtr() ? spCursorMenu->sMenuName : QEmptyString();
    {
        BSAutoReadLock kLock(&MenuStackRWLock_2);
        for (BSTArray<Scaleform::Ptr<IMenu> >::const_iterator it = MenuStack.begin(), itEnd = MenuStack.end(); it != itEnd; ++it)
        {
            Scaleform::Ptr<IMenu> spMenu = *it;
            if (spMenu->sMenuName == sTopMenuName)
                bPassed = true;
            spMenu->OnMenuStackChanged(sTopMenuName, bPassed);
        }
    }
}
}   // namespace ns_UI_OnMenuStackChanged

// @f4 0x1420449c0
namespace ns_UI_PerformInputProcessing {
class BSFixedString {
    const void* pData;
};

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
private:
    long RefCount;
};

template <class C>
class Ptr {
public:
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

class InputEvent {
public:
    enum HANDLED_RESULT { kHandledStop = 2 };   // enumerator name is a guess

    virtual ~InputEvent();
    int eDevice;                // INPUT_DEVICE
    int _DeviceID;
    int eEventType;             // INPUT_EVENT_TYPE
    InputEvent* pNext;
    unsigned int uiTimeCode;
    mutable HANDLED_RESULT eHandled;   // guess: mutable, since the queue is passed as const and this is written
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    void HandleInputEvent(const InputEvent* apEvent);
private:
    bool bUnknown08;    // meaning unknown
};

// Flag name is a guess: a menu with it set stops the event from reaching the menus below it.
enum {
    kBlocksFurtherInput = 0x10
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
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
    ~BSTArrayIterator() {}
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator--() { --pEntry; return *this; }
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator rbegin() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + (size - 1)); }
    iterator rend() { return iterator(size == 0 ? 0 : static_cast<T*>(data) - 1); }
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

extern BSReadWriteLock MenuStackRWLock_2;   // MenuStackRWLock
extern BSSpinLock GFxStateChangeLock_2;        // GFxStateChangeLock

// Its vtable has one slot, the pure PerformInputProcessing.  src: RTTI (vtable)
class BSInputEventReceiver {
protected:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead) = 0;
private:
    unsigned int uiUnknown08;       // meaning unknown
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    signed char cNotifying;
};

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct MenuModeCounterChangedEvent;
struct TutorialEvent;

class UI : public BSInputEventReceiver,
           public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>,
           public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>,
           public BSTEventSource<MenuModeCounterChangedEvent>,
           public BSTEventSource<TutorialEvent> {
public:
    void BeginMenuStateChange();
protected:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead);

    BSTArray<BSFixedString> ReleasedMoviesA;
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;
};

// src: PC_PDB_2019 0x1420449c0
void UI::PerformInputProcessing(const InputEvent* apQueueHead)
{
    BSTArray<Scaleform::Ptr<IMenu> >::iterator iter(0);
    MenuStackRWLock_2.LockForRead();
    for (; apQueueHead; apQueueHead = apQueueHead->pNext) {
        for (iter = MenuStack.rbegin(); apQueueHead->eHandled != InputEvent::kHandledStop && iter != MenuStack.rend(); --iter) {
            BeginMenuStateChange();
            (*iter)->HandleInputEvent(apQueueHead);
            GFxStateChangeLock_2.Unlock();
            if (((*iter)->uiMenuFlags & kBlocksFurtherInput) > 0)
                apQueueHead->eHandled = InputEvent::kHandledStop;
        }
    }
    MenuStackRWLock_2.UnlockRead();
}
}   // namespace ns_UI_PerformInputProcessing

// @f4 0x142044c80
namespace ns_UI_RemoveMoviesQueuedForRemoval {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char string_2[];
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();

// Q14: the function-local static "empty" of the engine's empty-string accessor written out by hand, because the
// shared symbol map has no name for its guard yet
inline const BSFixedString& EmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

extern BSReadWriteLock MenuMapRWLock_2;
extern BSSpinLock GFxStateChangeLock_2;

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();

    int RefCount;
};

template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    Ptr& operator=(T* pOther)
    {
        if (pOther)
            pOther->AddRef();
        if (pObject)
            pObject->Release();
        pObject = pOther;
        return *this;
    }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual bool PassesRenderConditionText(int aeContext, const BSFixedString& arCondition) const;

    void SetCaptureThreadID();
    void DisplayMenu(bool abDisplay);
    void ShutdownRendering();
    bool IsShutdownRenderingComplete();
};

// Q14: stand-in for the array iterator. Its user-written copy constructor matters: the engine passes this class to
// BSTArray::RemoveAt through memory, and with it the compiler keeps a by-value iterator parameter on the stack
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    bool QEmpty() const { return size == 0; }
    iterator begin() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data) + size); }
    __forceinline void Clear()
    {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            for (unsigned __int64 uiCount = size; uiCount; --uiCount, ++pItem)
                pItem->~T();
            size = 0;
        }
    }
    __forceinline void Remove(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        if (size == auiCount) {
            Clear();
        } else {
            T* pItem = static_cast<T*>(this->data) + auiIndex;
            for (unsigned __int64 uiCount = auiCount; uiCount; --uiCount, ++pItem)
                pItem->~T();
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    // Removes the item the iterator is at and returns an iterator at the item that follows it
    __forceinline iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pItem - static_cast<T*>(this->data));
        Remove(uiIndex);
        if (QEmpty())
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + uiIndex);
    }
};

class UIMenuEntry {
public:
    UIMenuEntry() : pCreate(0), pStaticUpdate(0) {}

    Scaleform::Ptr<IMenu> spMenu;
    void* pCreate;
    void* pStaticUpdate;
};

// Q14: stand-in for BSTHashMap<BSFixedString, UIMenuEntry>, with only the lookup this function has inline
class MenuHashMap {
public:
    struct Entry {
        BSFixedString kKey;
        UIMenuEntry kValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        Entry* pFound = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const BSFixedString& arKey, UIMenuEntry& arValue) const
    {
        Entry* pEntry = Find(arKey);
        if (pEntry) {
            arValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    void* unk20;
    Entry* pEntries;
};

struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

class UI {
public:
    void RemoveMoviesQueuedForRemoval();
    void BeginMenuStateChange();
    void EndMenuStateChange() { GFxStateChangeLock_2.Unlock(); }
    void RemoveMenuEntry(const BSFixedString& arName);
    // Q14: the loop of RemoveMoviesQueuedForRemoval. Its original name and exact form are not known; the code only
    // comes out the same when the loop's iterator is a by-value parameter of an inline function like this one
    __forceinline void RemoveQueuedMovies(BSTArrayIterator<BSFixedString> aIter)
    {
        while (aIter != ReleasedMoviesA.end()) {
            Scaleform::Ptr<IMenu> spMenu;
            UIMenuEntry menuEntry;
            {
                BSAutoReadLock lock(MenuMapRWLock_2);
                MenuMap.GetAt(*aIter, menuEntry);
            }
            if (menuEntry.spMenu) {
                BeginMenuStateChange();
                spMenu = menuEntry.spMenu;
                spMenu->ShutdownRendering();
                if (spMenu->PassesRenderConditionText(0, EmptyString()))
                    spMenu->DisplayMenu(false);
                if (spMenu->IsShutdownRenderingComplete()) {
                    spMenu->SetCaptureThreadID();
                    RemoveMenuEntry(*aIter);
                    spMenu = 0;
                    aIter = ReleasedMoviesA.RemoveAt(aIter);
                } else {
                    ++aIter;
                }
                EndMenuStateChange();
            } else {
                aIter = ReleasedMoviesA.RemoveAt(aIter);
            }
        }
    }

    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    BSTArray<BSFixedString> ReleasedMoviesA;
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;
    MenuHashMap MenuMap;
};

// src: PC_PDB_2019 0x142044c80
void UI::RemoveMoviesQueuedForRemoval()
{
    RemoveQueuedMovies(ReleasedMoviesA.begin());
}
}   // namespace ns_UI_RemoveMoviesQueuedForRemoval

// @f4 0x142045010
namespace ns_UI_GetMenuOpen_IMenu_BSTArrayIterator_Scaleform_Ptr_IMenu {
// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
    bool empty() const { return size == 0; }
};

class IMenu;

namespace Scaleform
{
    // src: Scaleform (Ptr: a counted pointer)
    template <class T>
    class Ptr
    {
    public:
        bool operator==(const T* apObject) const { return pObject == apObject; }

        T* pObject;
    };
}

extern BSReadWriteLock MenuStackRWLock_2;   // UI::menuStackLock

// src: PC_PDB_2019 (UI: the open menus at 0x190)
class UI
{
protected:
    bool GetMenuOpen(IMenu* apMenu, BSTArrayIterator<Scaleform::Ptr<IMenu> >& arIter);

public:
    char cData[0x190];
    BSTArray<Scaleform::Ptr<IMenu> > menuStack;
};

// Whether the menu is open; if it is, the iterator is set to it.
// src: PC_PDB_2019 0x142045010
bool UI::GetMenuOpen(IMenu* apMenu, BSTArrayIterator<Scaleform::Ptr<IMenu> >& arIter)
{
    BSAutoReadLock kLock(&MenuStackRWLock_2);
    bool bFound = false;
    for (BSTArrayIterator<Scaleform::Ptr<IMenu> > it = menuStack.begin(); !bFound && !menuStack.empty() && it != menuStack.end(); ++it)
    {
        if (*it == apMenu)
        {
            arIter = it;
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace ns_UI_GetMenuOpen_IMenu_BSTArrayIterator_Scaleform_Ptr_IMenu

// @f4 0x1420458d0
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_ctor {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class IMenu;

// Scaleform::RefCountVImpl::AddRef.  src: PC_PDB_2019 0x14210ebf0
void Scaleform_RefCountImpl_AddRef(IMenu* apMenu);

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

namespace Scaleform {
// A counted reference to a menu.  src: PC_PDB_2019 (Scaleform::Ptr)
template <class C>
class Ptr {
public:
    Ptr(const Ptr& aSrc)
    {
        if (aSrc.pObject) {
            Scaleform_RefCountImpl_AddRef(aSrc.pObject);
        }
        pObject = aSrc.pObject;
    }

    C* pObject;
};
}

typedef Scaleform::Ptr<IMenu> Unknown_MenuPtr;

// A position in a BSTArray of menus.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const Unknown_MenuPtr* item) : item(item) {}
    const Unknown_MenuPtr*& Get() { return item; }
    const Unknown_MenuPtr& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const Unknown_MenuPtr* item;
};

// A BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>.
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin() const
    {
        const Unknown_MenuPtr* first = nullptr;
        if (size) {
            first = static_cast<const Unknown_MenuPtr*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const Unknown_MenuPtr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_MenuPtr*>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>.  src: PC_PDB_2019 (layout)
class Unknown_ScrapArray : public BSScrapArrayAllocator {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(Unknown_MenuPtr));
    }

    void Add(const Unknown_MenuPtr& arItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown_MenuPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_MenuPtr*>(pBuffer) + index) Unknown_MenuPtr(arItem);
        }
    }

    // Builds the array as a copy of a heap array.  src: PC_PDB_2019 0x1420458d0 (converting constructor)
    Unknown_ScrapArray* BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_ctor(const Unknown_HeapArray& aCopy);

    BSTArrayBase base;
};

Unknown_ScrapArray* Unknown_ScrapArray::BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_ctor(const Unknown_HeapArray& aCopy)
{
    pScrapHeap = nullptr;
    pBuffer = nullptr;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_ctor

// @f4 0x142045a10
namespace ns_BSTArray_ConditionalRemove_lambda_9442a515_bool {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast);
};

namespace Scaleform
{
    // src: Scaleform (RefCountVImpl: the reference count of virtual Scaleform objects)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        int iRefCount;
    };

    // src: Scaleform (Ptr: a counted pointer)
    template <class T>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        T* operator->() const { return pObject; }

        T* pObject;
    };
}

// src: PC_PDB_2019 (IMenu)
class IMenu : public Scaleform::RefCountVImpl
{
public:
    virtual void unresolved_vfunc_1();    // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();    // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();    // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();    // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();    // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();    // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();    // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();    // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();    // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
};

// The lambda that calls a virtual of every menu and removes it.
class lambda_9442a515b248f98a0933759081dda7a4
{
public:
    BSContainer::ForEachResult operator()(const Scaleform::Ptr<IMenu>& arspMenu, bool& rbRemove) const
    {
        arspMenu->unresolved_vfunc_12();
        rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x142045a10
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<Scaleform::Ptr<IMenu> >::ConditionalRemove<lambda_9442a515b248f98a0933759081dda7a4>(
    lambda_9442a515b248f98a0933759081dda7a4& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_9442a515_bool

// @f4 0x142045ba0
namespace ns_BSTArray_ConstructItems_UI_2 {
namespace Scaleform
{
	class RefCountVImpl
	{
	public:
		virtual ~RefCountVImpl();

		// RefCountVImpl::AddRef (src: PC_PDB_2019); not in the shared symbol map yet, so called by its address name.
		void Scaleform_RefCountImpl_AddRef();

		volatile int RefCount;
	};

	template <class C>
	class Ptr
	{
	public:
		Ptr(const Ptr& arSource)
		{
			if (arSource.pObject)
			{
				arSource.pObject->Scaleform_RefCountImpl_AddRef();
			}
			pObject = arSource.pObject;
		}

		C* pObject;
	};
}

class IMenu : public Scaleform::RefCountVImpl
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
	template <class A0>
	void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

// src: PC_PDB_2019 0x142045ba0
template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
	T* item = static_cast<T*>(this->data) + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i, ++item)
	{
		new (item) T(aP0);
	}
}

template void BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::ConstructItems<const Scaleform::Ptr<IMenu>&>(unsigned int aiStartIndex, unsigned int aiCount, const Scaleform::Ptr<IMenu>& aP0);
}   // namespace ns_BSTArray_ConstructItems_UI_2

// @f4 0x142045cc0
namespace ns_UI_EnumerateMenuStack_lambda_608bdc14 {
class BSReadWriteLock
{
public:
    void LockForRead();   // 0x141b10930
    void UnlockRead();    // 0x141b10bf0

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// Stand-ins for the unnamed BSFixedString::QEmptyString() static (0x1458d4170, guard 0x1458d4178, atexit stub 0x142b57d10).
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern const char string_2[];
void BSFixedString_ctor_char(BSFixedString* apString, const char* apText);   // BSFixedString::BSFixedString(const char*)

static inline const BSFixedString& QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        volatile int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(const Ptr& aSrc)
        {
            if (aSrc.pObject)
                aSrc.pObject->AddRef();
            pObject = aSrc.pObject;
        }
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }

        C* pObject;
    };
}

class IMenu : public Scaleform::RefCountVImpl
{
public:
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void AdvanceMovie();                                                   // 28
    virtual void vf30();
    virtual bool CanProcess(int aeType, const BSFixedString& arName);              // 38
    bool IsMenuDisplayEnabled() const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator {
    public:
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
        bool operator==(const iterator& o) const { return p == o.p; }
        T* p;
    };
    uint32_t QSize() const { return size; }
    bool IsEmpty() const { return size == 0; }
    iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
    iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

class UI
{
public:
    void EnumerateMenuStack(const struct RenderFunc& apfRenderFunc);

    char                                   pad000[0x190];
    BSTArray<Scaleform::Ptr<IMenu> >       MenuStack;   // 190
};

extern BSReadWriteLock MenuStackRWLock_2;   // UI menu stack lock

struct RenderFunc
{
    void operator()(const Scaleform::Ptr<IMenu>& aspMenu) const
    {
        if (aspMenu->CanProcess(1, QEmptyString()) && aspMenu->IsMenuDisplayEnabled())
            aspMenu->AdvanceMovie();
    }
};

// src: PC_PDB_2019 0x142045cc0
// UI::EnumerateMenuStack<<lambda_608bdc143fd963e60def85fc296b0e34> >
void UI::EnumerateMenuStack(const RenderFunc& apfRenderFunc)
{
    BSAutoReadLock kLock(&MenuStackRWLock_2);
    for (Scaleform::Ptr<IMenu> spMenu : MenuStack)
        apfRenderFunc(spMenu);
}
}   // namespace ns_UI_EnumerateMenuStack_lambda_608bdc14

// @f4 0x142045db0
namespace ns_UI_EnumerateMenuStack_lambda_714bde53 {
namespace Scaleform
{
// src: PC_PDB_2019 (Scaleform::RefCountImplCore: vtable, then the count)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    int RefCount;   // 0x08
};

// src: PC_PDB_2019 (Scaleform::RefCountVImpl; AddRef 0x14210ebf0, Release 0x14210ec90)
class RefCountVImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: Scaleform SDK (Ptr<C>: AddRef before the pointer is taken over, Release when it goes)
template <class C>
class Ptr
{
public:
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* operator->() const { return pObject; }

    C* pObject;
};
}

// src: PC_PDB_2019 (IMenu; only the menu name and the stack-change notice are used here)
class IMenu : public Scaleform::RefCountVImpl
{
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    // src: reasoned name (slot 9; GameMenuBase::OnMenuStackChanged 0x14210f550 takes the same arguments)
    virtual void OnMenuStackChanged(const BSFixedString& arTopMenuName, bool abPassesTopMenuTest);

    void* unk10;                         // 0x10
    void* unk18;                         // 0x18
    void* unk20;                         // 0x20
    void* unk28;                         // 0x28
    void* unk30;                         // 0x30
    void* unk38;                         // 0x38
    void* unk40;                         // 0x40
    BSFixedString CustomRendererName;    // 0x48
    BSFixedString MenuName;              // 0x50
};

// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// BSReadWriteLock.h layout, plus its members LockForRead 0x141b10930 / UnlockRead 0x141b10bf0 (the shared header is flag-only and declares no members yet)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4 (volatile in the PDB; left out as in the shared header)
};

class BSAutoReadLock   // src: reasoned (scoped read lock: LockForRead in the constructor, null-tested UnlockRead at the end)
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;   // 0x0
};

// the menu stack's lock (a static of the UI, no name in the map)
extern BSReadWriteLock MenuStackRWLock_2;

// The UI's bases (PC_PDB_2019 offsets), not used here.
class BSInputEventReceiver
{
public:
    void* unk00;   // 0x00
    void* unk08;   // 0x08
};

// (8 bytes in the PDB's UI layout: the next base starts at 0x18)
template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned char unk00;   // not read here
};

struct BSTSingletonSDMOpStaticBuffer;

template <class T>
class BSTEventSink;

// src: PC_PDB_2019 (BSTEventSource<T>, 0x58)
template <class T>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                     // 0x00
    BSTArray<BSTEventSink<T>*> pSinksA;                   // 0x08
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;        // 0x20
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;      // 0x38
    unsigned char cNotifying;                             // 0x50
};

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct MenuModeCounterChangedEvent;
struct TutorialEvent;

// src: PC_PDB_2019 (UI; only the menu stack is used here)
class UI : public BSInputEventReceiver, public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>, public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>, public BSTEventSource<MenuModeCounterChangedEvent>, public BSTEventSource<TutorialEvent>
{
public:
    template <class F>
    void EnumerateMenuStack(const F& apfRenderFunc)
    {
        BSAutoReadLock kLock(&MenuStackRWLock_2);
        for (BSTArray<Scaleform::Ptr<IMenu> >::iterator it = MenuStack.begin(), itEnd = MenuStack.end(); it != itEnd; ++it)
        {
            Scaleform::Ptr<IMenu> spMenu(*it);
            apfRenderFunc(spMenu);
        }
    }

    BSTArray<BSFixedString> ReleasedMoviesA;      // 0x178
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;   // 0x190
};

static_assert(offsetof(UI, MenuStack) == 0x190, "MenuStack");

// src: PC_PDB_2019 (<lambda_714bde5306120dbcdb8cf2ecc49cc075>, UI.cpp: tells each menu the stack changed)
struct lambda_714bde5306120dbcdb8cf2ecc49cc075
{
    const BSFixedString& TopMenuName;   // 0x00
    bool& bPassesTopMenuTest;           // 0x08

    void operator()(const Scaleform::Ptr<IMenu>& aspMenu) const
    {
        if (aspMenu->MenuName.pData == TopMenuName.pData)
            bPassesTopMenuTest = true;
        aspMenu->OnMenuStackChanged(TopMenuName, bPassesTopMenuTest);
    }
};

// src: PC_PDB_2019 0x142045db0
template void UI::EnumerateMenuStack<lambda_714bde5306120dbcdb8cf2ecc49cc075>(const lambda_714bde5306120dbcdb8cf2ecc49cc075& apfRenderFunc);
}   // namespace ns_UI_EnumerateMenuStack_lambda_714bde53

// @f4 0x142046a80
namespace ns_BSTScatterTableKernel_SetAt_UI {
struct FixedStr { const void* pData; };
extern "C" {
void Scaleform_RefCountImpl_AddRef(void* obj);
void Scaleform_RefCountImpl_Release(void* obj);
}
struct MenuEntry {
    void* obj;
    uint64_t b;
    uint64_t c;
    __forceinline void Assign(const MenuEntry& o) {
        if (o.obj) { Scaleform_RefCountImpl_AddRef(o.obj); }
        if (obj) { Scaleform_RefCountImpl_Release(obj); }
        obj = o.obj;
        b = o.b;
        c = o.c;
    }
};
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_UI(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const MenuEntry* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_UI(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    MenuEntry value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const MenuEntry& newValue) {
        BSTScatterTableKernel_ConstructEntry_UI(this, nextEntry, &newKey, &newValue);
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const MenuEntry* value);
};

// src: PC_PDB_2019 0x142046a80
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const MenuEntry* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_UI(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_UI(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_UI(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_UI

// @f4 0x1420486b0
namespace ns_BSTScatterTableKernel_ConstructEntry_UI {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct RefCountedObject
{
    void* vtable;
    int32_t refCount;

    void Scaleform_RefCountImpl_AddRef();
};

struct ObjectPointer
{
    RefCountedObject* object;

    ObjectPointer(const ObjectPointer& other)
    {
        if (other.object)
            other.object->Scaleform_RefCountImpl_AddRef();
        object = other.object;
    }
};

struct ValueEntry
{
    ObjectPointer object;
    uint64_t unk08;
    uint64_t unk10;
};

struct NamedValueEntry
{
    BSFixedString key;
    ValueEntry value;
    NamedValueEntry* next;

    NamedValueEntry(NamedValueEntry* nextEntry, const BSFixedString& name, const ValueEntry& entry)
        : key(name), value(entry), next(nextEntry)
    {
    }
};

// Constructs a scatter-table entry in place from its key, value and chain link.
void BSTScatterTableKernel_ConstructEntry_UI(NamedValueEntry* entry, NamedValueEntry* next, const BSFixedString& key, const ValueEntry& value)
{
    new (entry) NamedValueEntry(next, key, value);
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_UI
