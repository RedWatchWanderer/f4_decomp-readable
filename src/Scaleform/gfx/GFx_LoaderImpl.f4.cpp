// Functions of Scaleform/gfx/GFx_LoaderImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x14212a620
namespace ns_Scaleform_GFx_LoaderImpl_ctor_Scaleform_GFx_LoaderImpl {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x14212a620
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    Lock(unsigned spinCount = 0);
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall Alloc(UPInt size)                                       { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz) { void *p = Scaleform::Memory::Alloc((sz)); return p; }
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
class String
{
public:
    struct NoCaseHashFunctor
    {
    };
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    HashSetBase() : pTable(0)                       {   }
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
public:
    typedef AllocatorLH<U, SID>                               Allocator;
    typedef typename HashNode::NodeHashF                      HashNodeF;
    typedef HashSet<HashNode, HashNodeF,
                     typename HashNode::NodeAltHashF,
                     Allocator, Entry >                       Container;
    Container   mHash;
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class ResourceWeakLib : public ResourceLibBase
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
public:
    void                        SetLog(Log *plog);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
protected:
    Ptr<StateBagImpl> pDelegate;
    struct StatePtr
    {
    };
    struct StatePtrHashOp
    {
    };
    typedef HashSet<StatePtr, StatePtrHashOp> StateHash;
    StateHash       States;
    mutable Lock   StateLock;
public:
    StateBagImpl(StateBagImpl *pdelegate)
    {
        pDelegate = pdelegate;
    }
    void    CopyStatesFrom(StateBagImpl *pother);
};
struct LoadProcessNode : public ListNode<LoadProcessNode>, public NewOverrideBase<Stat_Default_Mem>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
private:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<ResourceWeakLib>    pWeakResourceLib;
    List<LoadProcessNode>   LoadProcesses;
    Lock                    LoadProcessesLock;
    bool                    DebugHeap;
    class HttpFileCache : public RefCountBase<HttpFileCache, Stat_Default_Mem>
    {
    };
    StringHashLH<Ptr<HttpFileCache> > HttpFilesOpened;
public:
    LoaderImpl(LoaderImpl* psource);
};
}}
namespace Scaleform { namespace GFx {
LoaderImpl::LoaderImpl(LoaderImpl* psource)
: pWeakResourceLib(psource->pWeakResourceLib), DebugHeap(psource->DebugHeap)
{
    if ((pStateBag = *new StateBagImpl(0)))
    {
        if (psource->pStateBag)
            pStateBag->CopyStatesFrom(psource->pStateBag);
        else
        {
            pStateBag->SetLog(Ptr<Log>(*new Log));
        }
    }
}
}}
}   // namespace ns_Scaleform_GFx_LoaderImpl_ctor_Scaleform_GFx_LoaderImpl

// @f4 0x14212a7c0
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_GFx_LoaderImpl_ctor_Scaleform_GFx_ResourceLib_bool {
#define SF_NOVTABLE __declspec(novtable)

// GFx::StateBag vftable
extern const void* const Scaleform_GFx_StateBag_vftable[];
// GFx::StateBagImpl vftables (RefCountBase part, StateBag part, LogBase part)
extern const void* const Scaleform_GFx_StateBagImpl_vftable[];
extern const void* const Scaleform_GFx_StateBagImpl_vftable_2[];
extern const void* const Scaleform_GFx_StateBagImpl_vftable_3[];
// GFx::LoaderImpl vftables (RefCountBase part, StateBag part, LogBase part)
extern const void* const Scaleform_GFx_LoaderImpl_vftable[];
extern const void* const Scaleform_GFx_LoaderImpl_vftable_2[];
extern const void* const Scaleform_GFx_LoaderImpl_vftable_3[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace Render
    {
        class TextureManager;
    }

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    // (RefCountImpl::AddRef/Release are folded into RefCountVImpl's in the game's symbol map)
    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr(const Ptr& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        char cs[40];
    };

    class Log : public RefCountBaseStatImpl<RefCountVImpl, 2>
    {
    public:
        virtual ~Log();
    };

    template <class C>
    class StringHashLH
    {
    public:
        StringHashLH() : pTable(0) {}

        void* pTable;
    };

    namespace GFx
    {
        class LoadProcessNode;

        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_ImageCreator = 14,
                State_Clipboard = 25,
                State_TextKeyMap = 26
            };
        };

        class SF_NOVTABLE StateBag
        {
        public:
            StateBag() { *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_StateBag_vftable; }
            virtual ~StateBag();
            virtual void vf08();
            virtual void SetState(int stateType, State* pstate);
            void SetLog(Log* plog);
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        class SF_NOVTABLE StateBagImpl : public RefCountBase<StateBagImpl, 2>, public StateBag, public LogBase<StateBagImpl>
        {
        public:
            StateBagImpl(StateBagImpl* pdelegate)
                : pDelegate((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_StateBagImpl_vftable, *reinterpret_cast<const void* const**>(static_cast<StateBag*>(this)) = Scaleform_GFx_StateBagImpl_vftable_2, *reinterpret_cast<const void* const**>(static_cast<LogBase<StateBagImpl>*>(this)) = Scaleform_GFx_StateBagImpl_vftable_3, Ptr<StateBagImpl>())), States(0)
            {
                pDelegate = pdelegate;
            }

            void CopyStatesFrom(StateBagImpl* pother);

            Ptr<StateBagImpl> pDelegate;
            void* States;
            Lock StateLock;
        };

        class ResourceWeakLib : public RefCountVImpl
        {
        };

        class ResourceLib : public RefCountBase<ResourceLib, 2>
        {
        public:
            ResourceWeakLib* GetWeakLib() const { return pWeakLib; }

            ResourceWeakLib* pWeakLib;
        };

        class ImageCreator : public State
        {
        public:
            ImageCreator(Render::TextureManager* textureManager = 0);

            void* pTextureManager;
            bool IsKeepingImageData;
        };

        class Clipboard : public State
        {
        public:
            Clipboard();

            char Data[48];
        };

        class TextKeyMap : public State
        {
        public:
            TextKeyMap();
            TextKeyMap* InitWindowsKeyMap();

            char Data[32];
        };

        class SF_NOVTABLE LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
        {
        public:
            class HttpFileCache;

            LoaderImpl(ResourceLib* plib, bool debugHeap);

            Ptr<StateBagImpl> pStateBag;
            Ptr<ResourceWeakLib> pWeakResourceLib;
            List<LoadProcessNode, LoadProcessNode> LoadProcesses;
            Lock LoadProcessesLock;
            bool DebugHeap;
            StringHashLH<Ptr<HttpFileCache> > HttpFilesOpened;
        };

        // src: PC_PDB_2019 0x14212a7c0
        LoaderImpl::LoaderImpl(ResourceLib* plib, bool debugHeap)
            : pStateBag((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_LoaderImpl_vftable, *reinterpret_cast<const void* const**>(static_cast<StateBag*>(this)) = Scaleform_GFx_LoaderImpl_vftable_2, *reinterpret_cast<const void* const**>(static_cast<LogBase<LoaderImpl>*>(this)) = Scaleform_GFx_LoaderImpl_vftable_3, Ptr<StateBagImpl>())), DebugHeap(debugHeap)
        {
            if (plib)
                pWeakResourceLib = plib->GetWeakLib();
            pStateBag = *new StateBagImpl(0);
            if (pStateBag)
            {
                pStateBag->SetLog(Ptr<Log>(*new Log));
                pStateBag->SetState(State::State_ImageCreator, Ptr<ImageCreator>(*new ImageCreator()));
                pStateBag->SetState(State::State_Clipboard, Ptr<Clipboard>(*new Clipboard()));
                Ptr<TextKeyMap> keyMap = *(new TextKeyMap())->InitWindowsKeyMap();
                pStateBag->SetState(State::State_TextKeyMap, keyMap);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_ctor_Scaleform_GFx_ResourceLib_bool
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14212aa60
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_GFx_LoaderImpl_ctor_Scaleform_GFx_StateBag_Scaleform_GFx_ResourceLib_bool {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// GFx::LoaderImpl vftables (RefCountBase part, StateBag part, LogBase part)
extern const void* const Scaleform_GFx_LoaderImpl_vftable[];
extern const void* const Scaleform_GFx_LoaderImpl_vftable_2[];
extern const void* const Scaleform_GFx_LoaderImpl_vftable_3[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        char cs[40];
    };

    template <class C>
    class StringHashLH
    {
    public:
        StringHashLH() : pTable(0) {}

        void* pTable;
    };

    namespace GFx
    {
        class LoadProcessNode;

        class SF_NOVTABLE StateBag
        {
        public:
            virtual ~StateBag();
        };

        class StateBagImpl : public RefCountVImpl, public StateBag
        {
        };

        class ResourceWeakLib : public RefCountVImpl
        {
        };

        class ResourceLib : public RefCountBase<ResourceLib, 2>
        {
        public:
            ResourceWeakLib* pWeakLib;
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        // The game's LoaderImpl vftables (Scaleform_GFx_LoaderImpl_vftable / f50 / f78) have no symbol-map names,
        // so the ctor stores them by hand.
        class SF_NOVTABLE LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
        {
        public:
            class HttpFileCache;

            LoaderImpl(StateBag* pstates, ResourceLib* plib, bool debugHeap);

            Ptr<StateBagImpl> pStateBag;
            Ptr<ResourceWeakLib> pWeakResourceLib;
            List<LoadProcessNode, LoadProcessNode> LoadProcesses;
            Lock LoadProcessesLock;
            bool DebugHeap;
            StringHashLH<Ptr<HttpFileCache> > HttpFilesOpened;
        };

        // src: PC_PDB_2019 0x14212aa60
        LoaderImpl::LoaderImpl(StateBag* pstates, ResourceLib* plib, bool debugHeap)
            : pStateBag((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<LoaderImpl, 2>*>(this)) = Scaleform_GFx_LoaderImpl_vftable,
                         *reinterpret_cast<const void* const**>(static_cast<StateBag*>(this)) = Scaleform_GFx_LoaderImpl_vftable_2,
                         *reinterpret_cast<const void* const**>(static_cast<LogBase<LoaderImpl>*>(this)) = Scaleform_GFx_LoaderImpl_vftable_3, (StateBagImpl*)0)),
              DebugHeap(debugHeap)
        {
            if (plib)
                pWeakResourceLib = plib->pWeakLib;
            pStateBag = static_cast<StateBagImpl*>(pstates);
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_ctor_Scaleform_GFx_StateBag_Scaleform_GFx_ResourceLib_bool
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14212e1a0
namespace ns_Scaleform_GFx_LoaderImpl_IsMovieLoaded {
namespace Scaleform
{
    typedef uint64_t UPInt;
    typedef int64_t SInt64;

    class MemoryHeap
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const void* pinfo);
        virtual void VirtualSlot11();
        virtual void Free(void* pmemory);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        String();
        String(const char* pdata);
        String(const String& src);

        ~String()
        {
            GetData()->Release();
        }

        DataDesc* GetData() const
        {
            return reinterpret_cast<DataDesc*>(HeapTypeData & ~static_cast<UPInt>(3));
        }

        const char* ToCStr() const
        {
            return GetData()->Data;
        }

        UPInt HeapTypeData;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        volatile int RefCount;
    };

    namespace GFx
    {
        class LoaderImpl;
        class StateBag;
        class MovieDefBindStates;
        class ImageCreator;

        class FileOpener
        {
        public:
            virtual ~FileOpener();
            virtual void OpenFile();
            virtual SInt64 GetFileModifyTime(const char* purl);
        };

        class MovieDefBindStates
        {
        public:
            void* pVtable;
            volatile int RefCount;
            FileOpener* pFileOpener;
        };

        class ResourceKey
        {
        public:
            class KeyInterface
            {
            public:
                virtual void AddRef(const void* hdata);
                virtual void Unused08();
                virtual void Release(const void* hdata);
            };

            ~ResourceKey()
            {
                if (pKeyInterface)
                    pKeyInterface->Release(hKey);
            }

            KeyInterface* pKeyInterface;
            const void* hKey;
        };

        class Resource
        {
        public:
            void Release();
        };

        class ResourceWeakLib
        {
        public:
            Resource* GetResource(const ResourceKey& key);
        };

        class MovieDataDef
        {
        public:
            static ResourceKey CreateMovieFileKey(const char* pfilename, SInt64 modifyTime,
                                                  FileOpener* pfileOpener, ImageCreator* pimageCreator);
        };

        struct URLBuilder
        {
            enum LocationUse
            {
                File_Regular = 0
            };

            struct LocationInfo
            {
                LocationUse Use;
                String FileName;
                String ParentPath;

                LocationInfo(LocationUse use, const String& filename, const String& path)
                    : Use(use), FileName(filename), ParentPath(path)
                {
                }
            };
        };

        class LoadStates : public RefCountVImpl
        {
        public:
            static void* operator new(UPInt size)
            {
                return Scaleform_Memory_pGlobalHeap->Alloc(size, 0);
            }
            static void operator delete(void* pmemory)
            {
                Scaleform_Memory_pGlobalHeap->Free(pmemory);
            }

            LoadStates(LoaderImpl* ploader, StateBag* pstates = 0, MovieDefBindStates* pbindStates = 0);

            void BuildURL(String* pdest, const URLBuilder::LocationInfo& loc) const;
            ImageCreator* GetLoadTimeImageCreator(unsigned int loadConstants) const;

            FileOpener* GetFileOpener() const { return pBindStates->pFileOpener; }
            ResourceWeakLib* GetLib() const { return pWeakResourceLib; }

            MovieDefBindStates* pBindStates;
            void* pLoaderImpl;
            void* pLog;
            void* pParseControl;
            void* pProgressHandler;
            void* pTaskManager;
            void* pJpegSupport;
            void* pZlibSupport;
            void* pLzmaSupport;
            ResourceWeakLib* pWeakResourceLib;
            void* pPNGSupport;
            void* pAS2Support;
            void* pAS3Support;
            void* pImageFileHandlerRegistry;
            void* pRelativePath;
            bool ThreadedLoading;
        };

        template <class C>
        class Ptr
        {
        public:
            Ptr(C& robj) : pObject(&robj) {}
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }
            C* operator->() const { return pObject; }

            C* pObject;
        };

        class LoaderImpl
        {
        public:
            bool IsMovieLoaded(const char* pfilename, unsigned int loadConstants);
        };

        // src: PC_PDB_2019 0x14212e1a0
        bool LoaderImpl::IsMovieLoaded(const char* pfilename, unsigned int loadConstants)
        {
            Ptr<LoadStates> pls = *new LoadStates(this);
            SInt64 modifyTime = 0;
            if (!pls->GetLib())
                return false;
            {
                URLBuilder::LocationInfo loc(URLBuilder::File_Regular, pfilename, "");
                String fileName;
                pls->BuildURL(&fileName, loc);

                ImageCreator* pimageCreator = pls->GetLoadTimeImageCreator(loadConstants);
                FileOpener* pfileOpener = pls->GetFileOpener();
                if (pfileOpener)
                    modifyTime = pfileOpener->GetFileModifyTime(fileName.ToCStr());

                Resource* pres;
                {
                    ResourceKey fileDataKey = MovieDataDef::CreateMovieFileKey(fileName.ToCStr(), modifyTime,
                                                                               pfileOpener, pimageCreator);
                    pres = pls->GetLib()->GetResource(fileDataKey);
                }
                bool loaded = pres != 0;
                if (pres)
                    pres->Release();
                return loaded;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_IsMovieLoaded

// @f4 0x14212e3c0
namespace ns_Scaleform_GFx_LoaderImpl_IsProtocolImage {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14212e3c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}
inline int __cdecl SFtolower(int c)
{
    return (c >= 'A' && c <= 'Z') ? c - 'A' + 'a' : c;
}
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    ~String()
    {
        GetData()->Release();
    }
    operator const char*() const        { return GetData()->Data; }
    UPInt       GetLength() const;
    String   Substring(UPInt start, UPInt end) const;
    String   ToLower() const;
    bool        operator == (const char* str) const
    {
        return SFstrcmp(GetData()->Data, str) == 0;
    }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
public:
    static bool IsProtocolImage(const String& url, bool *bilinear = 0, bool* sync = 0);
};
}}
namespace Scaleform { namespace GFx {
bool LoaderImpl::IsProtocolImage(const String& url, bool *bilinear, bool* sync)
{
    if (url.GetLength() > 6)
    {
        int firstChar = SFtolower(url[0]);
        if (firstChar == 'i' || firstChar == 's')
        {
            int idx = 0;
            if (firstChar == 's')
                idx = 1;
            String urlLowerCase = url.ToLower();
            if (urlLowerCase.Substring(0+idx, 6+idx) == "img://")
            {
                if (bilinear)
                    *bilinear = true;
                if (sync)
                    *sync = (idx != 0);
                return true;
            }
            if (urlLowerCase.Substring(0+idx, 8+idx) == "imgps://")
            {
                if (bilinear)
                    *bilinear = false;
                if (sync)
                    *sync = (idx != 0);
                return true;
            }
        }
    }
    return false;
}
}}
}   // namespace ns_Scaleform_GFx_LoaderImpl_IsProtocolImage

// @f4 0x14212e5d0
namespace ns_Scaleform_GFx_LoaderImpl_LoadBuiltinImage {
namespace Scaleform {

class MemoryHeap;

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();

    volatile int RefCount;
};

// A reference-holding pointer.
template <class C>
class Ptr {
public:
    Ptr(const Ptr& src) : pObject(src.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }

    C* pObject;
};

class File {
public:
    virtual ~File();
    virtual const char* GetFilePath();
};

class Log {
public:
    void LogMessage(const char* pfmt, ...);
    void LogError(const char* pfmt, ...);
};

namespace Render {

class ImageSource;
class TextureManager;
class ImageUpdateSync;

enum ImageFileFormat { ImageFile_Unopened, ImageFile_Unknown };

// The arguments of image creation.
struct ImageCreateArgs {
    ImageCreateArgs() : Format(0), pHeap(0), pManager(0), pUpdateSync(0), Use(0) {}

    int Format;
    MemoryHeap* pHeap;
    TextureManager* pManager;
    ImageUpdateSync* pUpdateSync;
    unsigned Use;
};

class ImageFileReader {
public:
    virtual ~ImageFileReader();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual ImageSource* ReadImageSource(File* file, const ImageCreateArgs& args);
};

class ImageFileHandlerRegistry {
public:
    ImageFileReader* GetReader(ImageFileFormat format);

    void* readers[4];
};

} // namespace Render

namespace GFx {

class State : public RefCountVImpl {
public:
    int SType;
};

class ImageFileHandlerRegistry : public State, public Render::ImageFileHandlerRegistry {};

namespace FileTypeConstants {
enum FileFormatType { File_Unopened, File_Unknown };
}

class Resource {
public:
    enum ResourceUse { Use_None };
};

class LoadStates {
public:
    void* vtable;
    int RefCount;
    void* pBindStates;
    void* pLog;
    void* pParseControl;
    void* pProgressHandler;
    void* pTaskManager;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
};

class LoaderImpl {
public:
    static Render::ImageFileFormat FileFormat2RenderImageFile(FileTypeConstants::FileFormatType format);
    static Render::ImageSource* LoadBuiltinImage(File* pfile, FileTypeConstants::FileFormatType format, Resource::ResourceUse use,
                                                 LoadStates* pls, Log* plog, MemoryHeap* pimageHeap);
};

} // namespace GFx
} // namespace Scaleform

// Error messages: no reader for the file's format, and no image file handler registry installed.
extern const char string_2452[];
extern const char string_2451[];

namespace Scaleform {
namespace GFx {

// Loads an image file of a built-in format through the installed image file readers.  src: PC_PDB_2019 0x14212e5d0
Render::ImageSource* LoaderImpl::LoadBuiltinImage(File* pfile, FileTypeConstants::FileFormatType format, Resource::ResourceUse use,
                                                  LoadStates* pls, Log* plog, MemoryHeap* pimageHeap)
{
    Render::ImageSource* pimageSource = 0;
    const char* pfilePath = pfile->GetFilePath();
    Render::ImageFileFormat ff = FileFormat2RenderImageFile(format);
    if (ff == Render::ImageFile_Unknown) {
        if (plog)
            plog->LogMessage("Default image loader failed to load '%s'", pfilePath);
        return 0;
    }
    Ptr<ImageFileHandlerRegistry> pregistry = pls->pImageFileHandlerRegistry;
    if (pregistry) {
        Render::ImageFileReader* preader = pregistry->GetReader(ff);
        if (!preader) {
            if (plog)
                plog->LogError(string_2452, pfilePath);
        } else {
            Render::ImageCreateArgs args;
            args.pHeap = pimageHeap;
            pimageSource = preader->ReadImageSource(pfile, args);
        }
    } else if (plog) {
        plog->LogError(string_2451);
    }
    return pimageSource;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_LoaderImpl_LoadBuiltinImage

// @f4 0x14212f2c0
namespace ns_Scaleform_GFx_LoaderImpl_RegisterLoadProcess {
// src: PC_PDB_2019 0x14212f2c0
// Scaleform::GFx::LoaderImpl::RegisterLoadProcess
// ?RegisterLoadProcess@LoaderImpl@GFx@Scaleform@@QEAAXPEAVLoaderTask@23@@Z

struct LoadProcessNode
{
    LoadProcessNode* next;   // +0
    LoadProcessNode* prev;   // +8
};  // size 0x10 (list sentinel); allocated nodes are 0x18 with ptask at +0x10

struct LoadProcessNodeFull
{
    LoadProcessNode links;   // +0
    void* ptask;             // +0x10
};  // size 0x18

struct CritGuard {
    CRITICAL_SECTION* p;
    CritGuard(CRITICAL_SECTION* p): p(p) { EnterCriticalSection(p); }
    ~CritGuard() { LeaveCriticalSection(p); }
};
struct AllocVTable
{
    void* pad[10];
    void* (*allocate)(void* alloc, size_t size, unsigned int flags);
};
struct Allocator
{
    AllocVTable* vtbl;
};
extern "C" { extern Allocator* Scaleform_Memory_pGlobalHeap; }

namespace Scaleform { namespace GFx {

class LoaderTask;

class LoaderImpl
{
public:
    void RegisterLoadProcess(LoaderTask* ptask);

private:
    char pad0[0x30];
    LoadProcessNode LoadProcesses;      // +0x30
    CRITICAL_SECTION LoadProcessesLock; // +0x40
};

void LoaderImpl::RegisterLoadProcess(LoaderTask* ptask)
{
    CritGuard guard(&LoadProcessesLock);

    Allocator* alloc = Scaleform_Memory_pGlobalHeap;
    LoadProcessNodeFull* raw = (LoadProcessNodeFull*)alloc->vtbl->allocate(alloc, 0x18, 0);
    LoadProcessNodeFull* node = raw;
    if (raw)
        raw->ptask = ptask;
    else
        node = 0;

    LoadProcessNode* head = &LoadProcesses;
    node->links.next = head->next;
    node->links.prev = head;
    head->next->prev = &node->links;
    head->next = &node->links;

}

} } // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_LoaderImpl_RegisterLoadProcess

// @f4 0x14212f8e0
namespace ns_Scaleform_GFx_LoaderImpl_UnRegisterLoadProcess {
typedef struct _CRITICAL_SECTION_X { void* opaque[5]; } CRITICAL_SECTION_X;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_X*);

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

class Lock
{
public:
    class Locker
    {
    public:
        Locker(Lock* l) : pLock(l) { EnterCriticalSection(&l->cs); }
        ~Locker() { LeaveCriticalSection(&pLock->cs); }
        Lock* pLock;
    };
    CRITICAL_SECTION_X cs;
};

namespace GFx {

class LoaderTask;

struct LoadProcessList
{
    struct LoadProcessNode* pPrev;
    struct LoadProcessNode* pNext;
};

struct LoadProcessNode : LoadProcessList
{
    LoaderTask* pTask;
};

class LoaderImpl
{
public:
    void UnRegisterLoadProcess(LoaderTask* ptask);

    char pad[0x30];
    LoadProcessList LoadProcesses;      // 0x30 (root)
    Lock LoadProcessesLock;             // 0x40
};

// src: PC_PDB_2019 0x14212f8e0
void LoaderImpl::UnRegisterLoadProcess(LoaderTask* ptask)
{
    Lock::Locker locker(&LoadProcessesLock);
    for (LoadProcessNode* n = LoadProcesses.pNext; n != (LoadProcessNode*)&LoadProcesses; n = n->pNext)
    {
        if (n->pTask == ptask)
        {
            n->pPrev->pNext = n->pNext;
            n->pNext->pPrev = n->pPrev;
            GlobalHeap::get().Free(n);
            break;
        }
    }
}

} }
}   // namespace ns_Scaleform_GFx_LoaderImpl_UnRegisterLoadProcess
