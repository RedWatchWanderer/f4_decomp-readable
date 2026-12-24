// Functions of Scaleform/gfx/GFx_LoadProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1422002b0
namespace ns_Scaleform_GFx_ImageResource_ctor_GFx_LoadProcess {
// Scaleform::GFx::Resource vftable
extern const void* const Scaleform_GFx_Resource_vftable[];
// Scaleform::GFx::ImageResource vftable
extern const void* const Scaleform_GFx_ImageResource_vftable[];
// Scaleform::GFx::ImageResource::ImageDelegate vftable
extern const void* const Scaleform_GFx_ImageResource_ImageDelegate_vftable[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
        AtomicInt& operator=(T v)
        {
            this->Value = v;
            return *this;
        }
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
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

    namespace Render
    {
        class Texture;
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Image : public ImageBase
        {
        public:
            Image() : pUpdateSync(0), pInverseMatrix(0) {}
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };
    }

    namespace GFx
    {
        class ResourceLib;

        class ResourceKey
        {
        public:
            ResourceKey();
            ResourceKey& operator=(const ResourceKey& src);

            void* pKeyInterface;
            void* hKeyData;
        };

        // Stand-in without virtuals: the game's Resource vftable (Scaleform_GFx_Resource_vftable) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            enum ResourceUse
            {
                Use_None = 0
            };

            Resource() : vfptr(Scaleform_GFx_Resource_vftable)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class ImageResource : public Resource
        {
        public:
            // The game's ImageDelegate vftable (Scaleform_GFx_ImageResource_ImageDelegate_vftable) has no symbol-map name,
            // so its ctor stores it by hand.
            class __declspec(novtable) ImageDelegate : public Render::Image
            {
            public:
                ImageDelegate() { *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_ImageResource_ImageDelegate_vftable; }

                Ptr<Render::Image> pImage;
            };

            ImageResource(Render::Image* pimage, const ResourceKey& key, ResourceUse use);

            Render::ImageBase* pImage;
            ImageDelegate Delegate;
            ResourceKey Key;
            ResourceUse UseType;
        };

        // src: PC_PDB_2019 0x1422002b0
        ImageResource::ImageResource(Render::Image* pimage, const ResourceKey& key, ResourceUse use) : pImage((vfptr = Scaleform_GFx_ImageResource_vftable, (Render::ImageBase*)0))
        {
            if (pImage && pImage != &Delegate)
                pImage->Release();
            Delegate.pImage = pimage;
            pImage = &Delegate;
            Key = key;
            UseType = use;
        }
    }
}
}   // namespace ns_Scaleform_GFx_ImageResource_ctor_GFx_LoadProcess

// @f4 0x1422003e0
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_GFx_LoadProcess_ctor {
#define SF_NOVTABLE __declspec(novtable)

// GFx::LoadProcess vftables (LoaderTask part, LogBase part; no symbol-map names)
extern const void* const Scaleform_GFx_LoadProcess_vftable[];
extern const void* const Scaleform_GFx_LoadProcess_vftable_2[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned short UInt16;

    class MemoryHeap;
    class File;
    class Log;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountVImpl
    {
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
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
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T, int SID, class P>
    class Array
    {
    public:
        Array() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <int A, int B, int C>
    struct ArrayConstPolicy
    {
    };

    namespace Render
    {
        namespace JPEG
        {
            class TablesHeader : public RefCountBase<TablesHeader, 2>
            {
            };
        }
    }

    namespace GFx
    {
        class State : public RefCountBase<State, 2>
        {
        public:
            unsigned SType;
        };

        class ParseControl : public State
        {
        public:
            unsigned GetParseFlags() const { return ParseFlags; }

            unsigned ParseFlags;
        };

        class LoadStates : public RefCountBase<LoadStates, 2>
        {
        public:
            void* pBindStates;
            void* pLog;
            Ptr<ParseControl> pParseControl;
        };

        class Task : public RefCountBase<Task, 2>
        {
        public:
            enum TaskId
            {
                Id_MovieDataLoad = 0x20001
            };

            TaskId ThreadingType;
        };

        class SF_NOVTABLE LoaderTask : public Task
        {
        public:
            LoaderTask(LoadStates* pls, TaskId id);

            Ptr<LoadStates> pLoadStates;
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        class ParseControl;

        class Stream
        {
        public:
            Stream(File* pinput, MemoryHeap* pheap, Log* plog, ParseControl* pparseControl);

            char Data[0x280];
        };

        class MovieHeaderData
        {
        public:
            MovieHeaderData();

            char Data[128];
        };

        struct __declspec(align(16)) SWFProcessInfo
        {
            SWFProcessInfo(MemoryHeap* pheap) : Stream(0, pheap, 0, 0), FileAttributes(0) {}

            GFx::Stream Stream;
            MovieHeaderData Header;
            UInt16 FileAttributes;
            char Pad[14];
        };

        class MovieBindProcess : public RefCountBase<MovieBindProcess, 2>
        {
        };
        class TempBindData;
        class ImportData;
        class ResourceDataNode;
        class FontDataUseNode;
        class TimelineIODef;
        class ExecuteTag;

        class MovieDataDef
        {
        public:
            class LoadTaskData : public RefCountBase<LoadTaskData, 2>
            {
            public:
                char Pad[0x28];
                MemoryHeap* pHeap;
            };

            char Pad[0x40];
            Ptr<LoadTaskData> pData;
        };

        class SF_NOVTABLE LoadProcess : public LoaderTask, public LogBase<LoadProcess>
        {
        public:
            enum LoadStateType
            {
                LS_LoadingRoot,
                LS_LoadingSprite,
                LS_LoadFinished,
                LS_LoadCanceled,
                LS_LoadError
            };

            LoadProcess(MovieDataDef* pdataDef, LoadStates* pstates, unsigned loadFlags);

            unsigned ParseFlags;
            Ptr<MovieBindProcess> pBindProcess;
            Ptr<MovieDataDef::LoadTaskData> pLoadData;
            MovieDataDef* pDataDef_Unsafe;
            SWFProcessInfo ProcessInfo;
            Ptr<Render::JPEG::TablesHeader> pJpegTables;
            unsigned LoadFlags;
            unsigned ImportIndex;
            TempBindData* pTempBindData;
            unsigned ImportDataCount;
            unsigned ResourceDataCount;
            unsigned FontDataCount;
            ImportData* pImportDataLast;
            ImportData* pImportData;
            ResourceDataNode* pResourceData;
            ResourceDataNode* pResourceDataLast;
            FontDataUseNode* pFontData;
            FontDataUseNode* pFontDataLast;
            LoadStateType LoadState;
            TimelineIODef* pTimelineDef;
            Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, 0> > FrameTags[2];
            Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, 0> > InitActionTags;
            unsigned ASInitActionTagsNum;
            Stream* pAltStream;
        };

        // src: PC_PDB_2019 0x1422003e0
        LoadProcess::LoadProcess(MovieDataDef* pdataDef, LoadStates* pstates, unsigned loadFlags)
            : LoaderTask(pstates, Id_MovieDataLoad),
              pBindProcess((*reinterpret_cast<const void* const**>(static_cast<LoaderTask*>(this)) = Scaleform_GFx_LoadProcess_vftable, *reinterpret_cast<const void* const**>(static_cast<LogBase<LoadProcess>*>(this)) = Scaleform_GFx_LoadProcess_vftable_2, Ptr<MovieBindProcess>())),
              ProcessInfo(pdataDef->pData->pHeap)
        {
            ParseFlags = pstates->pParseControl ? pstates->pParseControl->GetParseFlags() : 0;
            pLoadData = pdataDef->pData;
            pDataDef_Unsafe = pdataDef;
            pTimelineDef = 0;
            LoadFlags = loadFlags;
            LoadState = LS_LoadingRoot;
            ImportIndex = 0;
            ImportDataCount = 0;
            ResourceDataCount = 0;
            FontDataCount = 0;
            pImportData = pImportDataLast = 0;
            pResourceData = pResourceDataLast = 0;
            pFontData = pFontDataLast = 0;
            pAltStream = 0;
            pTempBindData = 0;
            ASInitActionTagsNum = 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoadProcess_ctor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142200570
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_GFx_LoadStates_ctor_GFx_LoadProcess {
#define SF_NOVTABLE __declspec(novtable)

// GFx::LoadStates vftable (no symbol-map name)
extern const void* const Scaleform_GFx_LoadStates_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }
        Ptr& operator=(C* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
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

        C* pObject;
    };

    class String
    {
    public:
        String();
        ~String();

        void* pData;
    };

    template <class T, int SID = 2>
    class Array
    {
    public:
        Array() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    namespace GFx
    {
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_ImageFileHandlerRegistry = 15,
                State_ParseControl = 16,
                State_ProgressHandler = 17,
                State_TaskManager = 24,
                State_ZlibSupport = 29,
                State_AS3Support = 39
            };
        };

        class LogState : public State {};
        class ParseControl : public State {};
        class ProgressHandler : public State {};
        class TaskManager : public State {};
        class ImageFileHandlerRegistry : public State {};
        class ZlibSupportBase : public State {};
        class ASSupport : public State {};
        class ResourceWeakLib : public RefCountBase<ResourceWeakLib, 2> {};
        class MovieDefImpl;

        class SF_NOVTABLE StateBag
        {
        public:
            virtual ~StateBag();
            virtual void vf08();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            Ptr<LogState> GetLogState() const;
            Ptr<ParseControl> GetParseControl() const { return *(ParseControl*)GetStateAddRef(State::State_ParseControl); }
            Ptr<ProgressHandler> GetProgressHandler() const { return *(ProgressHandler*)GetStateAddRef(State::State_ProgressHandler); }
            Ptr<TaskManager> GetTaskManager() const { return *(TaskManager*)GetStateAddRef(State::State_TaskManager); }
            Ptr<ImageFileHandlerRegistry> GetImageFileHandlerRegistry() const { return *(ImageFileHandlerRegistry*)GetStateAddRef(State::State_ImageFileHandlerRegistry); }
            Ptr<ZlibSupportBase> GetZlibSupport() const { return *(ZlibSupportBase*)GetStateAddRef(State::State_ZlibSupport); }
            Ptr<ASSupport> GetAS3Support() const { return *(ASSupport*)GetStateAddRef(State::State_AS3Support); }
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        class SF_NOVTABLE LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
        {
        public:
            ResourceWeakLib* GetWeakResourceLib() const { return pWeakResourceLib.pObject; }

            void* pStateBag;
            Ptr<ResourceWeakLib> pWeakResourceLib;
        };

        class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
        {
        public:
            MovieDefBindStates(MovieDefBindStates* pother);
            MovieDefBindStates(StateBag* pstates);

            char Data[64];
        };

        class SF_NOVTABLE LoadStates : public RefCountBase<LoadStates, 2>
        {
        public:
            LoadStates(LoaderImpl* pimpl, StateBag* pstates, MovieDefBindStates* pbindStates);

            Ptr<MovieDefBindStates> pBindStates;
            Ptr<LogState> pLog;
            Ptr<ParseControl> pParseControl;
            Ptr<ProgressHandler> pProgressHandler;
            Ptr<TaskManager> pTaskManager;
            Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
            Ptr<ZlibSupportBase> pZlibSupport;
            Ptr<ASSupport> pAS2Support;
            Ptr<ASSupport> pAS3Support;
            Ptr<ResourceWeakLib> pWeakResourceLib;
            Ptr<LoaderImpl> pLoaderImpl;
            String RelativePath;
            bool ThreadedLoading;
            Array<Ptr<MovieDefImpl> > SubstituteFontMovieDefs;
        };

        // src: PC_PDB_2019 0x142200570
        LoadStates::LoadStates(LoaderImpl* pimpl, StateBag* pstates, MovieDefBindStates* pbindStates)
            : RefCountBase<LoadStates, 2>(Scaleform_GFx_LoadStates_vftable), ThreadedLoading(false)
        {
            pLoaderImpl = pimpl;
            pWeakResourceLib = pimpl->GetWeakResourceLib();
            if (!pstates)
                pstates = pimpl;
            pBindStates = *(pbindStates ? new MovieDefBindStates(pbindStates) : new MovieDefBindStates(pstates));
            pLog = pstates->GetLogState();
            pParseControl = pstates->GetParseControl();
            pProgressHandler = pstates->GetProgressHandler();
            pTaskManager = pstates->GetTaskManager();
            pImageFileHandlerRegistry = pstates->GetImageFileHandlerRegistry();
            pZlibSupport = pstates->GetZlibSupport();
            pAS3Support = pstates->GetAS3Support();
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoadStates_ctor_GFx_LoadProcess
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142200870
namespace ns_Scaleform_GFx_LoadStates_ctor_void {
// src: PC_PDB_2019 0x142200870 (declaration types; members are read and written at byte offsets)
// Scaleform::GFx::LoadStates::LoadStates(void) (symbols file)

extern uint8_t Scaleform_RefCountImplCore_vftable[];     // Scaleform::RefCountImplCore::`vftable'
extern uint8_t Scaleform_GFx_LoadStates_vftable[];     // Scaleform::GFx::LoadStates::`vftable'

namespace Scaleform {

class String
{
public:
    String();
    ~String();

    uint64_t HeapTypeBits;
};

namespace GFx {

// RefCountImplCore: the reference count starts at 1.
struct RefCountImplCore142200870
{
    const void* vt;
    volatile int RefCount;

    RefCountImplCore142200870() : vt(Scaleform_RefCountImplCore_vftable), RefCount(1) {}
    ~RefCountImplCore142200870();
};

// RefCountBase<LoadStates, StatMD_Other_Mem>
struct RefCountBase142200870 : RefCountImplCore142200870
{
    RefCountBase142200870() { vt = Scaleform_GFx_LoadStates_vftable; }
};

template<class T>
struct Ptr
{
    T* pObject;
    Ptr() : pObject(0) {}
};

// ArrayDefaultPolicy
struct ArrayPolicy
{
    uint64_t Capacity;
    ArrayPolicy() : Capacity(0) {}
};

// ArrayLH<T>: ArrayData<T, AllocatorLH<T>, ArrayDefaultPolicy>
template<class T>
struct ArrayLH142200870
{
    T* Data;
    uint64_t Size;
    ArrayPolicy Policy;
    ArrayLH142200870() : Data(0), Size(0) {}
};

class LoadStates : public RefCountBase142200870
{
public:
    LoadStates();

    Ptr<void> pLoaderImpl;             // 0x10
    Ptr<void> pBindStates;             // 0x18
    Ptr<void> pWeakResourceLib;        // 0x20
    Ptr<void> pLog;                    // 0x28
    Ptr<void> pParseControl;           // 0x30
    Ptr<void> pProgressHandler;        // 0x38
    Ptr<void> pTaskManager;            // 0x40
    Ptr<void> pFileOpener;             // 0x48
    Ptr<void> pImageCreator;           // 0x50
    Ptr<void> pFontCompactorParams;    // 0x58
    Ptr<void> pFontPackParams;         // 0x60
    String RelativePath;                        // 0x68
    bool ThreadedLoading;                       // 0x70
    ArrayLH142200870<void*> SubstituteFontMovieDefs;    // 0x78
};

LoadStates::LoadStates() : ThreadedLoading(false)
{
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_LoadStates_ctor_void

// @f4 0x142200a60
namespace ns_Scaleform_GFx_MovieDefBindStates_ctor_Scaleform_GFx_StateBag {
// GFx::MovieDefBindStates vftable
extern const void* const Scaleform_GFx_MovieDefBindStates_vftable[];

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
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        C* pObject;
    };

    namespace GFx
    {
        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_None
            };
        };

        class FileOpener : public State {};
        class URLBuilder : public State {};
        class ImageCreator : public State {};
        class ImageFileHandlerRegistry : public State {};
        class ImportVisitor : public State {};
        class FontPackParams : public State {};
        class FontCompactorParams : public State {};
        class ImagePackParamsBase : public State {};

        class StateBag
        {
        public:
            virtual ~StateBag();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void GetStatesAddRef(State** pstates, const State::StateType* pstateTypes, unsigned count) const;
        };
    }
}

// the static list of the seven state types MovieDefBindStates pulls from the shared bag
extern const Scaleform::GFx::State::StateType Scaleform_GFx_MovieDefBindStates_MovieDefBindStates_stateQuery[];

namespace Scaleform
{
    namespace GFx
    {
        // The game's MovieDefBindStates vftable (Scaleform_GFx_MovieDefBindStates_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
        {
        public:
            MovieDefBindStates(StateBag* psharedState);

            Ptr<FileOpener> pFileOpener;
            Ptr<URLBuilder> pURLBulider;
            Ptr<ImageCreator> pImageCreator;
            Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
            Ptr<ImportVisitor> pImportVisitor;
            Ptr<FontPackParams> pFontPackParams;
            Ptr<FontCompactorParams> pFontCompactorParams;
            Ptr<ImagePackParamsBase> pImagePackParams;
        };

        // src: PC_PDB_2019 0x142200a60
        MovieDefBindStates::MovieDefBindStates(StateBag* psharedState)
            : pFileOpener((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_MovieDefBindStates_vftable, (FileOpener*)0))
        {
            State* pstates[7] = { 0, 0, 0, 0, 0, 0, 0 };
            psharedState->GetStatesAddRef(pstates, Scaleform_GFx_MovieDefBindStates_MovieDefBindStates_stateQuery, 7);
            pFileOpener = *(FileOpener*)pstates[0];
            pURLBulider = *(URLBuilder*)pstates[1];
            pImageCreator = *(ImageCreator*)pstates[2];
            pImportVisitor = *(ImportVisitor*)pstates[3];
            pFontPackParams = *(FontPackParams*)pstates[4];
            pFontCompactorParams = *(FontCompactorParams*)pstates[5];
            pImagePackParams = *(ImagePackParamsBase*)pstates[6];
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieDefBindStates_ctor_Scaleform_GFx_StateBag

// @f4 0x142200d00
namespace ns_Scaleform_Render_WrapperImageSource_ctor {
// src: PC_PDB_2019 0x142200d00 (Scaleform::Render::WrapperImageSource::WrapperImageSource, Scaleform/GFx/GFx_LoadProcess.cpp)
// An image source that just hands out an existing image: keeps a counted reference to the delegate.

extern const void* const Scaleform_Render_WrapperImageSource_vftable[];   // Scaleform::Render::WrapperImageSource vtable

namespace Scaleform
{
    // src: Scaleform (RefCountImplCore: vtable + reference count starting at 1)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;          // 08
    };

namespace Render
{
    // src: PC_PDB_2019 (Scaleform::Render::Image, reduced; RefCountVImpl puts AddRef in slot 1)
    class Image
    {
    public:
        virtual ~Image();
        virtual void AddRef();
        virtual void Release();
    };

    // src: PC_PDB_2019 (Scaleform::Render::ImageSource, reduced)
    class __declspec(novtable) ImageSource : public RefCountImplCore
    {
    };

    // src: PC_PDB_2019 (Scaleform::Render::WrapperImageSource)
    class __declspec(novtable) WrapperImageSource : public ImageSource
    {
    public:
        WrapperImageSource(Image* pdelegate);

        Image* pDelegate;               // 10 Ptr<Image>
    };

    WrapperImageSource::WrapperImageSource(Image* pdelegate)
    {
        *reinterpret_cast<const void* const**>(this) = Scaleform_Render_WrapperImageSource_vftable;
        if (pdelegate)
            pdelegate->AddRef();
        pDelegate = pdelegate;
    }
}
}
}   // namespace ns_Scaleform_Render_WrapperImageSource_ctor

// @f4 0x142201f60
namespace ns_Scaleform_GFx_LoadProcess_AddDataResource {
// src: PC_PDB_2019 0x142201f60 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, virtual slots, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member and Store_Release; volatile as the PDB declares it)
    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        // a volatile store is a release store under MSVC
        void Store_Release(T newValue) { Value = newValue; }

        volatile T Value;
    };

    // src: PDB 1.10.155 (base, constructor, conversion)
    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    public:
        AtomicPtr() : AtomicValueBase<T*>() { this->Value = 0; }

        operator T*() const { return this->Value; }
    };

    // the library declares this helper forced-inline
    template <class T>
    __forceinline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (member, constructors)
        class ResourceId
        {
        public:
            ResourceId(const ResourceId& other) : Id(other.Id) {}

            unsigned long Id;
        };

        // src: PDB 1.10.155 (members, HandleType, GetBindIndex)
        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer = 0,
                RH_Index = 1
            };

            ~ResourceHandle();

            unsigned int GetBindIndex() const { return BindIndex; }

            HandleType HType;
            uint8_t unknown004[0x4];
            union
            {
                unsigned int BindIndex;
                uint64_t unknown008[0x1];
            };
        };

        // src: PDB 1.10.155 (members, constructors, assignment, interface slots)
        class ResourceData
        {
        public:
            class DataInterface
            {
            public:
                virtual ~DataInterface();
                virtual void AddRef(void* handle);
                virtual void Release(void* handle);
            };

            ResourceData()
            {
                pInterface = 0;
                hData = 0;
            }

            ResourceData& operator=(const ResourceData& other)
            {
                if (other.pInterface)
                {
                    other.pInterface->AddRef(other.hData);
                }
                if (pInterface)
                {
                    pInterface->Release(hData);
                }
                pInterface = other.pInterface;
                hData = other.hData;
                return *this;
            }

            DataInterface* pInterface;
            void* hData;
        };

        // src: PDB 1.10.155 (members)
        struct ResourceDataNode
        {
            ResourceData Data;
            unsigned int BindIndex;
            AtomicPtr<ResourceDataNode> pNext;
        };

        // src: PDB 1.10.155 (members, OverflowAlloc)
        class DataAllocator
        {
        public:
            // rounds the request up to pointer size and takes it from the current block when it fits
            void* Alloc(size_t size)
            {
                size = (size + (sizeof(void*) - 1)) & ~(sizeof(void*) - 1);
                if (size <= BytesLeft)
                {
                    void* block = pCurrent;
                    pCurrent += size;
                    BytesLeft -= size;
                    return block;
                }
                return OverflowAlloc(size);
            }

            uint8_t* pCurrent;
            size_t BytesLeft;
            uint8_t unknown010[0x10];

        private:
            void* OverflowAlloc(size_t size);
        };

        class MovieDataDef
        {
        public:
            // src: PDB 1.10.155 (members)
            struct DefBindingData
            {
                uint8_t unknown000[0x30];
                AtomicPtr<ResourceDataNode> pResourceNodes;
                ResourceDataNode* pResourceNodesLast;
            };

            // src: PDB 1.10.155 (members, AddNewResourceHandle, AllocMovieDefClass)
            class LoadTaskData
            {
            public:
                ResourceHandle AddNewResourceHandle(ResourceId rid);

                template <class T>
                T* AllocMovieDefClass()
                {
                    return Construct<T>(TagMemAllocator.Alloc(sizeof(T)));
                }

                uint8_t unknown000[0x10];
                DataAllocator TagMemAllocator;
                uint8_t unknown030[0xd0];
                DefBindingData BindData;
            };
        };

        // src: PDB 1.10.155 (members, AddDataResource)
        class LoadProcess
        {
        public:
            ResourceHandle AddDataResource(ResourceId rid, const ResourceData& resData);

            uint8_t unknown000[0x38];
            MovieDataDef::LoadTaskData* pLoadData;
            uint8_t unknown040[0x33c];
            unsigned int ResourceDataCount;
            uint8_t unknown380[0x18];
            ResourceDataNode* pResourceData;
        };

        // src: PC_PDB_2019 0x142201f60
        ResourceHandle LoadProcess::AddDataResource(ResourceId rid, const ResourceData& resData)
        {
            ResourceHandle handle = pLoadData->AddNewResourceHandle(rid);
            MovieDataDef::DefBindingData& binding = pLoadData->BindData;

            ResourceDataNode* node = pLoadData->AllocMovieDefClass<ResourceDataNode>();
            if (node)
            {
                node->Data = resData;
                node->BindIndex = handle.GetBindIndex();

                // the first node of this load starts the local list
                if (!pResourceData)
                {
                    pResourceData = node;
                }

                // append to the end of the shared list
                if (!binding.pResourceNodes)
                {
                    binding.pResourceNodes.Store_Release(node);
                }
                else
                {
                    binding.pResourceNodesLast->pNext.Store_Release(node);
                }
                binding.pResourceNodesLast = node;

                ResourceDataCount++;
            }
            return handle;
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoadProcess_AddDataResource

// @f4 0x1422035d0
namespace ns_Scaleform_GFx_ImageResourceCreator_CreateResource {
// src: PC_PDB_2019 0x1422035d0 (function name, class names)
// src: PDB 1.10.155 (parameter and local names, members, layouts, slots, helper names)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (operator new and delete in a heap)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(unsigned __int64 size, MemoryHeap* heap) { return heap->Alloc(size); }
        static void operator delete(void* memory, MemoryHeap* heap) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (member, GetPtr); a holder that owns one reference
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        explicit Ptr(T* owned) : pObject(owned) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        // takes over the reference the caller holds
        Ptr& operator=(T* owned)
        {
            if (pObject)
                pObject->Release();
            pObject = owned;
            return *this;
        }

        template <class U>
        Ptr& operator=(const Ptr<U>& other)
        {
            if (other.GetPtr())
                other.GetPtr()->AddRef();
            if (pObject)
                pObject->Release();
            pObject = other.GetPtr();
            return *this;
        }

        T* GetPtr() const { return pObject; }

    private:
        T* pObject;
    };

    // src: PDB 1.10.155 (GetGlobalLog)
    class Log
    {
    public:
        static Log* GetGlobalLog();   // Log::GetGlobalLog (src: PDB 1.10.155)
    };

    namespace Render
    {
        class ImageSource;

        // src: PDB 1.10.155 (first slots)
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
        };
    }

    namespace GFx
    {
        class FileOpener;
        class ImageFileHandlerRegistry;
        class Movie;
        class ResourceLibBase;
        class ResourceBinding;

        // src: PDB 1.10.155 (base, members, AddRef, Release)
        class Resource : public NewOverrideBase<2>
        {
        public:
            enum ResourceUse
            {
                Use_None = 0,
                Use_Bitmap = 1
            };

            virtual ~Resource();

            void AddRef();
            void Release();

            long RefCount;
            ResourceLibBase* pLib;
        };

        // src: PDB 1.10.155 (base, constructor)
        class ImageResource : public Resource
        {
        public:
            ImageResource(Render::Image* image, ResourceUse use = Use_Bitmap);

            uint8_t unknown018[0x50];
        };

        // src: PDB 1.10.155 (members, constructor, SetStates)
        class ImageCreateInfo
        {
        public:
            enum CreateType
            {
                Create_Protocol = 0,
                Create_FileImage = 1
            };

            ImageCreateInfo(CreateType type, MemoryHeap* heap, unsigned int use, Resource::ResourceUse resourceUse)
                : Type(type), pHeap(heap), Use(use), RUse(resourceUse), pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
            {
            }

            void SetStates(Log* log, FileOpener* opener, ImageFileHandlerRegistry* registry)
            {
                pFileOpener = opener;
                pLog = log;
                pIFHRegistry = registry;
            }

            CreateType Type;
            MemoryHeap* pHeap;
            unsigned int Use;
            Resource::ResourceUse RUse;
            Log* pLog;
            FileOpener* pFileOpener;
            ImageFileHandlerRegistry* pIFHRegistry;
            Movie* pMovie;
        };

        // src: PDB 1.10.155 (slots up to CreateImage)
        class ImageCreator
        {
        public:
            virtual ~ImageCreator();
            virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const void* url);
            virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const void* url);
            virtual Render::Image* LoadExportedImage(const ImageCreateInfo& info, const void* url);
            virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
        };

        // src: PDB 1.10.155 (members, GetLog)
        class LogState
        {
        public:
            Log* GetLog() const { return pLog ? pLog : Log::GetGlobalLog(); }

            uint8_t unknown000[0x20];
            Log* pLog;
        };

        // src: PDB 1.10.155 (members)
        class MovieDefBindStates
        {
        public:
            uint8_t unknown000[0x10];
            FileOpener* pFileOpener;
            void* pURLBulider;
            ImageCreator* pImageCreator;
        };

        // src: PDB 1.10.155 (members, GetLog, GetFileOpener, GetImageFileHandlerRegistry, GetBindStates)
        class LoadStates
        {
        public:
            Log* GetLog() const { return pLog ? pLog->GetLog() : 0; }
            FileOpener* GetFileOpener() const { return pBindStates->pFileOpener; }
            ImageFileHandlerRegistry* GetImageFileHandlerRegistry() const { return pImageFileHandlerRegistry; }
            MovieDefBindStates* GetBindStates() const { return pBindStates; }

            uint8_t unknown000[0x10];
            MovieDefBindStates* pBindStates;
            LogState* pLog;
            uint8_t unknown020[0x18];
            ImageFileHandlerRegistry* pImageFileHandlerRegistry;
        };

        // src: PDB 1.10.155 (members)
        struct ResourceBindData
        {
            Ptr<Resource> pResource;
            ResourceBinding* pBinding;
        };

        // src: PDB 1.10.155 (base slot 0, CreateResource)
        class ImageResourceCreator
        {
        public:
            virtual ~ImageResourceCreator();

        private:
            virtual bool CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* pls, MemoryHeap* pbindHeap) const;
        };

        bool ImageResourceCreator::CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* pls, MemoryHeap* pbindHeap) const
        {
            Render::ImageSource* source = static_cast<Render::ImageSource*>(hdata);

            // describe a file image made in the bind heap
            ImageCreateInfo icreateInfo(ImageCreateInfo::Create_FileImage, pbindHeap, 0, Resource::Use_None);
            icreateInfo.SetStates(pls->GetLog(), pls->GetFileOpener(), pls->GetImageFileHandlerRegistry());
            icreateInfo.pHeap = pbindHeap;

            ImageCreator* creator = pls->GetBindStates()->pImageCreator;
            if (!creator)
                return false;

            Ptr<Render::Image> image;
            if (creator)
                image = creator->CreateImage(icreateInfo, source);
            if (!image.GetPtr())
                return false;

            Ptr<ImageResource> res(new (pbindHeap) ImageResource(image.GetPtr()));
            if (!res.GetPtr())
                return false;

            // the bind data takes its own reference to the new resource
            pbindData->pResource = res;
            return true;
        }
    }
}
}   // namespace ns_Scaleform_GFx_ImageResourceCreator_CreateResource
