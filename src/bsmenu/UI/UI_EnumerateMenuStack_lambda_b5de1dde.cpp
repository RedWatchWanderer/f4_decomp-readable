// src: PC_PDB_2019 0x142045f80
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTEventSource.h"

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    int RefCount;
};
template <class C> class Ptr {
public:
    Ptr(const Ptr<C>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    ~Ptr() { pObject->Release(); }
    C* operator->() const { return pObject; }
    C* pObject;
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual bool OnButtonEventRelease(unsigned int auiType, const void* apArg);
    bool IsMenuDisplayEnabled() const;
};

template <> class BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Scaleform::Ptr<IMenu> T;
    struct iterator {
        T* p;
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
    };
    T* Data() const { return (T*)data; }
    iterator begin() { iterator it; it.p = 0; if (size) it.p = Data(); return it; }
    T* end() { T* p = 0; if (size) p = Data() + size; return p; }
};

class BSInputEventReceiver {
public:
    virtual ~BSInputEventReceiver();
    unsigned int uiCurrInputTimeCount;
};

class UISingletonSDM {
public:
    bool bInitialized;
};

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct MenuModeCounterChangedEvent;
struct TutorialEvent;

extern BSReadWriteLock MenuStackRWLock_2;
void BSReadWriteLock_LockForRead(BSReadWriteLock*);
void BSReadWriteLock_UnlockRead(BSReadWriteLock*);

struct RenderLambda {
    bool* pbDone;
    const void* pArg;
    bool operator()(const Scaleform::Ptr<IMenu>& apMenu) const {
        if (apMenu->OnButtonEventRelease(4, pArg) && apMenu->IsMenuDisplayEnabled())
            *pbDone = true;
        return *pbDone;
    }
};

class UI : public BSInputEventReceiver, public UISingletonSDM,
           public BSTEventSource<MenuOpenCloseEvent>, public BSTEventSource<MenuModeChangeEvent>,
           public BSTEventSource<MenuModeCounterChangedEvent>, public BSTEventSource<TutorialEvent> {
public:
    BSTArray<BSFixedString, BSTArrayHeapAllocator> ReleasedMoviesA;
    BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> MenuStack;
    template <class F> void EnumerateMenuStack(const F& apfRenderFunc);
};

template <> void UI::EnumerateMenuStack<RenderLambda>(const RenderLambda& apfRenderFunc)
{
    BSReadWriteLock_LockForRead(&MenuStackRWLock_2);
    BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::iterator it = MenuStack.begin();
    Scaleform::Ptr<IMenu>* e = MenuStack.end();
    for (; it.p != e; ++it) {
        Scaleform::Ptr<IMenu> spMenu(*it);
        if (apfRenderFunc(spMenu))
            break;
    }
    BSReadWriteLock_UnlockRead(&MenuStackRWLock_2);
}
