// Functions of Scaleform/render/Render_DrawableImage_Queue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <string.h>

// @f4 0x1423f49d0
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_DICommandQueue_dtor {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::DICommandQueue vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_DICommandQueue_vftable[];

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
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void Scaleform_RefCountImplCore_dtor(void* pthis);

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class Lock
    {
    public:
        ~Lock();
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock)
            {
                pLock = plock;
                pLock->DoLock();
            }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    class Mutex
    {
    public:
        virtual ~Mutex();

        void* unk08[4];
    };

    class WaitCondition
    {
    public:
        ~WaitCondition();

        void* pImpl;
    };

    template <class T>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = (T*)(UPInt)-1;
            pNext = (T*)(UPInt)-1;
        }

        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        T* GetFirst() const { return (T*)Root.pNext; }
        bool IsEmpty() const { return Root.pNext == (const T*)&Root; }

        ListNode<B> Root;
    };

    namespace Render
    {
        class DICommandSet;
        class ThreadCommandQueue;

        class DrawableImage
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void Release();
        };

        struct DIQueuePage : public ListNode<DIQueuePage>
        {
        };

        // stand-in for RefCountBase<DICommandQueue,2>: its core destructor is out of line and unnamed
        class SF_NOVTABLE DICommandQueueBase
        {
        public:
            virtual ~DICommandQueueBase() { Scaleform_RefCountImplCore_dtor(this); }

            int RefCount;
        };

        class SF_NOVTABLE DICommandQueue : public DICommandQueueBase, public ListNode<DICommandQueue>
        {
        public:
            enum
            {
                DICQueue_Free = 3,
                DICQueue_Count = 4
            };

            class ExecuteCommand : public RefCountVImpl
            {
            };

            virtual ~DICommandQueue();

            Mutex CommandSetMutex;
            WaitCondition CommandSetWC;
            DICommandSet* pRTCommands;
            Ptr<DrawableImage> pCPUModifiedImageList;
            Ptr<DrawableImage> pGPUModifiedImageList;
            ThreadCommandQueue* pRTCommandQueue;
            Lock QueueLock;
            Ptr<ExecuteCommand> ExecuteCmd;
            List<DIQueuePage> Queues[DICQueue_Count];
            unsigned CaptureFrameId;
            unsigned FreePageCount;
            unsigned AllocPageCount;
        };

        // src: PC_PDB_2019 0x1423f49d0
        DICommandQueue::~DICommandQueue()
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_Render_DICommandQueue_vftable;
            Lock::Locker lock(&QueueLock);
            while (!Queues[DICQueue_Free].IsEmpty())
            {
                DIQueuePage* page = Queues[DICQueue_Free].GetFirst();
                page->RemoveNode();
                Scaleform_Memory_pGlobalHeap->Free(page);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommandQueue_dtor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1423f4e40
namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_Execute {
namespace Scaleform
{

class Mutex
{
public:
    void DoLock();
    void Unlock();

    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex) { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };

private:
    char _pad[0x28];
};

class WaitCondition
{
public:
    void NotifyAll();

private:
    void* _pImpl;
};

class Event
{
public:
    void SetEvent();

private:
    char _pad[0x58];
};

struct ListNode
{
    ListNode* pPrev;
    ListNode* pNext;
};

class List
{
public:
    List() { Root.pNext = Root.pPrev = &Root; }

    bool IsEmpty() const { return Root.pNext == &Root; }

    ListNode* GetFirst() { return Root.pNext; }
    ListNode* GetLast() { return Root.pPrev; }

    void Clear() { Root.pNext = Root.pPrev = &Root; }

    void PushListToBack(List& src)
    {
        if (!src.IsEmpty())
        {
            ListNode* pfirst = src.GetFirst();
            ListNode* plast = src.GetLast();
            src.Clear();
            plast->pNext = &Root;
            pfirst->pPrev = Root.pPrev;
            Root.pPrev->pNext = pfirst;
            Root.pPrev = plast;
        }
    }

private:
    ListNode Root;
};

namespace Render
{

struct HAL { };
struct Renderer2D { };
struct TextureManager { };
typedef void* ThreadId;

struct Interfaces
{
    TextureManager* pTextureManager;
    HAL* pHAL;
    Renderer2D* pRenderer2D;
    ThreadId RenderThreadID;

    Interfaces() : pTextureManager(0), pHAL(0), pRenderer2D(0), RenderThreadID(0) { }
};

class ThreadCommand
{
public:
    virtual void Execute() = 0;

    int RefCount;
    char _pad00c[0x4];
};

class ThreadCommandQueue
{
public:
    virtual ~ThreadCommandQueue() { }
    virtual void PushThreadCommand(ThreadCommand* command) { }
    virtual void GetRenderInterfaces(Interfaces* p) { }
};

struct DICommandContext
{
    Renderer2D* pR2D;
    HAL* pHAL;

    DICommandContext(ThreadCommandQueue* rtQueue)
    {
        Interfaces i;
        if (!rtQueue)
            return;
        rtQueue->GetRenderInterfaces(&i);
        pR2D = i.pRenderer2D;
        pHAL = i.pHAL;
    }
};

enum DICommandSetType
{
    DICommand_All,
    DICommand_Displaying
};

class DICommandQueue;

class DICommandSet
{
    friend class DICommandQueue;

public:
    DICommandSet(DICommandQueue* queue) : pQueue(queue) { }

    void ExecuteCommandsRT(DICommandContext& context);

private:
    DICommandQueue* pQueue;
    List QueueList;
};

class DICommandQueue
{
public:
    enum DIQueueType
    {
        DIQueue_Active,
        DIQueue_Captured,
        DIQueue_Displaying,
        DIQueue_Free,
        DIQueue_Item_Count
    };

    class ExecuteCommand : public ThreadCommand
    {
    public:
        ExecuteCommand(DICommandQueue* queue) : pQueue(queue) { }

        virtual void Execute();

    private:
        DICommandQueue* pQueue;
        Event ExecuteDone;
    };

private:
    void popCommandSet(DICommandSet* cmdSet, DICommandSetType type)
    {
        Mutex::Locker mlock(&CommandSetMutex);
        cmdSet->QueueList.PushListToBack(Queues[DIQueue_Displaying]);
        if (type == DICommand_All)
        {
            cmdSet->QueueList.PushListToBack(Queues[DIQueue_Captured]);
            cmdSet->QueueList.PushListToBack(Queues[DIQueue_Active]);
        }
    }

    char _pad000[0x20];
    Mutex CommandSetMutex;
    WaitCondition CommandSetWC;
    DICommandSet* pRTCommands;
    char _pad058[0x10];
    ThreadCommandQueue* pRTCommandQueue;
    char _pad070[0x30];
    List Queues[DIQueue_Item_Count];
};

}

}

void Scaleform_RefCountImpl_Release(void* pRefCounted);  // Scaleform::RefCountVImpl::Release

// src: PC_PDB_2019 0x1423f4e40
void Scaleform::Render::DICommandQueue::ExecuteCommand::Execute()
{
    DICommandContext context(pQueue->pRTCommandQueue);
    DICommandSet cmdSet(pQueue);

    pQueue->popCommandSet(&cmdSet, DICommand_All);
    pQueue->pRTCommands = &cmdSet;
    cmdSet.ExecuteCommandsRT(context);

    {
        Mutex::Locker mlock(&pQueue->CommandSetMutex);
        pQueue->pRTCommands = 0;
        pQueue->CommandSetWC.NotifyAll();
    }

    Scaleform_RefCountImpl_Release(pQueue);
    ExecuteDone.SetEvent();
    Scaleform_RefCountImpl_Release(this);
}
}   // namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_Execute

// @f4 0x1423f57c0
namespace ns_Scaleform_Render_DICommandQueue_ExecuteNextCapture {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_Queue.cpp, DICommandQueue::ExecuteNextCapture
// src: PC_PDB_2019 0x1423f57c0

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

class Mutex
{
public:
    char data[40];
    void DoLock();
    void Unlock();
    class Locker
    {
    public:
        Mutex *pMutex;
        Locker(Mutex *pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};

class WaitCondition
{
public:
    void NotifyAll();
    void* pImpl;
};

class Lock
{
public:
    char cs[40];
    inline void DoLock() { EnterCriticalSection(cs); }
    inline void Unlock() { LeaveCriticalSection(cs); }
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
            { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
            { pLock->Unlock(); }
    };
};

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

    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }

    const ValueType* GetFirst() const { return (const ValueType*)Root.pNext; }
    const ValueType* GetLast () const { return (const ValueType*)Root.pPrev; }
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
          ValueType* GetLast ()       { return (ValueType*)Root.pPrev; }

    bool IsEmpty()                   const { return Root.pVoidNext == (const T*)(const B*)&Root; }

    void PushListToBack(List<T>& src)
    {
        if (!src.IsEmpty())
        {
            ValueType* pfirst = src.GetFirst();
            ValueType* plast  = src.GetLast();
            src.Clear();
            plast->pNext   = (ValueType*)&Root;
            pfirst->pPrev  = Root.pPrev;
            Root.pPrev->pNext = pfirst;
            Root.pPrev        = plast;
        }
    }

    ListNode<B> Root;
};

namespace Render {

class HAL;
class Renderer2D;
class TextureManager;

struct Interfaces
{
    TextureManager* pTextureManager;
    HAL*            pHAL;
    Renderer2D*     pRenderer2D;
    UPInt           RenderThreadID;

    Interfaces(TextureManager* pmanager = 0, HAL* hal = 0, Renderer2D* r2d = 0, UPInt rtid = 0)
        : pTextureManager(pmanager), pHAL(hal), pRenderer2D(r2d), RenderThreadID(rtid)
    { }
    Interfaces(const Interfaces& other)
        : pTextureManager(other.pTextureManager), pHAL(other.pHAL),
          pRenderer2D(other.pRenderer2D), RenderThreadID(other.RenderThreadID)
    { }
};

class ThreadCommandQueue
{
public:
    virtual ~ThreadCommandQueue();
    virtual void Slot1();
    virtual void GetRenderInterfaces(Interfaces* p);
};

struct DICommandContext
{
    Renderer2D*     pR2D;
    HAL*            pHAL;

    DICommandContext(ThreadCommandQueue* rtQueue)
    {
        Interfaces i;
        if ( !rtQueue )
            return;
        rtQueue->GetRenderInterfaces(&i);
        pR2D = i.pRenderer2D;
        pHAL = i.pHAL;
    }
};

struct DIQueuePage : public ListNode<DIQueuePage>
{
    char Buffer[512 - 16];
    unsigned Offset;
    unsigned CaptureFrameId;
};

enum DICommandSetType
{
    DICommand_All,
    DICommand_Displaying
};

class DICommandQueue;

class DICommandSet
{
public:
    DICommandSet(DICommandQueue* queue)
        : pQueue(queue)
    { }

    void ExecuteCommandsRT(DICommandContext& context);

    DICommandQueue*     pQueue;
    List<DIQueuePage>   QueueList;
};

class ContextImpl
{
public:
    class RenderNotify
    {
    public:
        virtual ~RenderNotify();
        char pad[0x10];
        ThreadCommandQueue* pRTCommandQueue;
    };
};

class DICommandQueue
{
public:
    enum DIQueueType
    {
        DIQueue_Active,
        DIQueue_Captured,
        DIQueue_Displaying,
        DIQueue_Free,
        DIQueue_Item_Count
    };

    void ExecuteNextCapture(ContextImpl::RenderNotify* pnotify);
    void popCommandSet(DICommandSet* cmdSet, DICommandSetType type);

    char                pad0[0x20];
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    void*               pCPUModifiedImageList;
    void*               pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
    void*               ExecuteCmd;
    List<DIQueuePage>   Queues[DIQueue_Item_Count];
};

void DICommandQueue::popCommandSet(DICommandSet* cmdSet, DICommandSetType type)
{
    Mutex::Locker mlock(&CommandSetMutex);

    cmdSet->QueueList.PushListToBack(Queues[DIQueue_Displaying]);
    if (type == DICommand_All)
    {
        cmdSet->QueueList.PushListToBack(Queues[DIQueue_Captured]);
        cmdSet->QueueList.PushListToBack(Queues[DIQueue_Active]);
    }
}

void DICommandQueue::ExecuteNextCapture(ContextImpl::RenderNotify* pnotify)
{
    if (!pRTCommandQueue && pnotify)
        pRTCommandQueue = pnotify->pRTCommandQueue;

    DICommandContext context(pRTCommandQueue);
    DICommandSet     cmdSet(this);

    {
        Mutex::Locker mlock(&CommandSetMutex);

        Lock::Locker lock(&QueueLock);
        Queues[DIQueue_Displaying].PushListToBack(Queues[DIQueue_Captured]);
        popCommandSet(&cmdSet, DICommand_Displaying);
        pRTCommands = &cmdSet;
    }

    cmdSet.ExecuteCommandsRT(context);

    {
        Mutex::Locker mlock(&CommandSetMutex);
        pRTCommands = 0;
        CommandSetWC.NotifyAll();
    }
}

}}
}   // namespace ns_Scaleform_Render_DICommandQueue_ExecuteNextCapture

// @f4 0x1423f5a40
namespace ns_Scaleform_Render_DICommand_ExecuteSWOnAddCommand {
// src: PC_PDB_2019 0x1423f5a40 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, arrow access)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (member, DoLock, Unlock, Locker)
    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    namespace Render
    {
        class TextureManager;
        class HAL;
        class Renderer2D;

        // src: PDB 1.10.155 (members, constructor)
        struct Interfaces
        {
            Interfaces() : pTextureManager(0), pHAL(0), pRenderer2D(0), RenderThreadID(0) {}

            TextureManager* pTextureManager;
            HAL* pHAL;
            Renderer2D* pRenderer2D;
            void* RenderThreadID;
        };

        // src: PDB 1.10.155 (virtual slots)
        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(void* command) = 0;
            virtual void GetRenderInterfaces(Interfaces* result);
        };

        // src: PDB 1.10.155 (members, constructor from a render-thread queue)
        struct DICommandContext
        {
            DICommandContext(ThreadCommandQueue* queue)
            {
                Interfaces found;
                if (!queue)
                    return;
                queue->GetRenderInterfaces(&found);
                pR2D = found.pRenderer2D;
                pHAL = found.pHAL;
            }

            Renderer2D* pR2D;
            HAL* pHAL;
        };

        // src: PDB 1.10.155 (enum values)
        class ImageBase
        {
        public:
            enum ImageType
            {
                Type_DrawableImage = 6
            };
        };

        // src: PDB 1.10.155 (virtual slots, size)
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
            virtual ImageBase::ImageType GetImageType() const;

            uint8_t unknown008[0x20];
        };

        // src: PDB 1.10.155 (member, constructor, operator[])
        struct DISourceImages
        {
            DISourceImages() { memset(pImages, 0, sizeof(pImages)); }

            Image* operator[](unsigned index) const { return pImages[index]; }

            Image* pImages[2];
        };

        // src: PDB 1.10.155 (member)
        class DICommandQueue
        {
        public:
            uint8_t unknown000[0x70];
            Lock QueueLock;
        };

        // src: PDB 1.10.155 (member, GetQueue)
        class DrawableImageContext
        {
        public:
            ThreadCommandQueue* GetQueue() const { return pRTCommandQueue; }

            uint8_t unknown000[0x150];
            ThreadCommandQueue* pRTCommandQueue;
        };

        // src: PDB 1.10.155 (members, base class, GetContext, isMappedWithEmptyQueue, addToCPUModifiedList)
        class DrawableImage : public Image
        {
        public:
            DrawableImageContext* GetContext() const { return pContext.pObject; }

        protected:
            friend class DICommand;
            bool isMappedWithEmptyQueue() const;
            void addToCPUModifiedList();

        public:

            uint8_t unknown028[0x28];
            Ptr<DICommandQueue> pQueue;
            uint8_t unknown058[0x58];
            Ptr<DrawableImageContext> pContext;
        };

        // src: PDB 1.10.155 (virtual slots, member, enum values, executeSWHelper)
        class DICommand
        {
        public:
            enum RenderCaps
            {
                RC_CPU_Return = 0x10,
                RC_CPU_NoModify = 0x20
            };

            virtual ~DICommand();
            virtual int GetType() const = 0;
            virtual unsigned GetCPUCaps() const = 0;
            virtual unsigned GetRenderCaps() const;
            virtual unsigned GetSize() const = 0;
            virtual unsigned GetSourceImages(DISourceImages* result) const;

            bool ExecuteSWOnAddCommand(DrawableImage* i) const;

        protected:
            bool executeSWHelper(DICommandContext& context, DrawableImage* i, DISourceImages& sources,
                                 unsigned count) const;

        public:
            Ptr<DrawableImage> pImage;
        };

        bool DICommand::ExecuteSWOnAddCommand(DrawableImage* i) const
        {
            unsigned renderFlags = GetRenderCaps();
            // Only a command that must hand back a value runs at once on this thread.
            if ((renderFlags & RC_CPU_Return) == 0)
                return false;

            DISourceImages sources;
            unsigned count = GetSourceImages(&sources);

            Lock::Locker guard(&i->pQueue->QueueLock);

            if (!i->isMappedWithEmptyQueue())
                return false;

            for (unsigned n = 0; n < 2; ++n)
            {
                if (sources[n] && sources[n]->GetImageType() == ImageBase::Type_DrawableImage)
                {
                    if (!static_cast<DrawableImage*>(sources[n])->isMappedWithEmptyQueue())
                        return false;
                }
            }

            DICommandContext context(i->GetContext()->GetQueue());
            executeSWHelper(context, i, sources, count);

            if ((renderFlags & RC_CPU_NoModify) == 0)
                i->addToCPUModifiedList();
            return true;
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_ExecuteSWOnAddCommand
