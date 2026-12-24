// Functions of Scaleform/render/Render_DrawableImage_Queue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1423f46c0
namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue {
struct Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue_Object {
    void* vtable;
};


extern "C" Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue_Object** Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue(Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue_Object** out, Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue_Object** src)
{
    Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue_Object* obj = *src;
    if (obj != nullptr) {
        typedef void (*ReleaseFn)(Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue_Object*);
        ReleaseFn fn = *reinterpret_cast<ReleaseFn*>(reinterpret_cast<uint8_t*>(obj->vtable) + 8);
        fn(obj);
    }
    *out = *src;
    return out;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue

// @f4 0x1423f4790
namespace ns_Scaleform_Render_DICommandContext_ctor {
struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" Cls* Scaleform_Render_DICommandContext_ctor(Cls* self, void* obj)
{
    uint64_t buf[4] = { 0, 0, 0, 0 };
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[2]);
        fn(obj, buf);
        self->unk00 = reinterpret_cast<void*>(buf[2]);
        self->unk08 = reinterpret_cast<void*>(buf[1]);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_DICommandContext_ctor

// @f4 0x1423f47f0
namespace ns_Scaleform_Render_DICommandQueue_ctor {
// src: reasoned, reference-counted object dispatch tables
struct VTable;
extern const VTable Scaleform_RefCountImplCore_vftable;
extern const VTable Scaleform_Render_DICommandQueue_vftable;
extern const VTable Scaleform_Render_DICommandQueue_ExecuteCommand_vftable;

namespace Scaleform
{
// src: RTTI
class RefCountImplCore
{
public:
    RefCountImplCore() throw() : pVTable(&Scaleform_RefCountImplCore_vftable), RefCount(1) {}
    ~RefCountImplCore() throw();

protected:
    const VTable* pVTable;

private:
    volatile int RefCount;
};

// src: PC_PDB_2019 0x1423f47f0
template <class T, int Stat>
class RefCountBase : public RefCountImplCore
{
protected:
    RefCountBase(const VTable& table) throw()
    {
        pVTable = &table;
    }
};

template <class T>
struct ListNode
{
    ListNode<T>* pPrev;
    ListNode<T>* pNext;
};

template <class T, class Node>
class List
{
public:
    List() throw()
    {
        Root.pPrev = &Root;
        Root.pNext = &Root;
    }

private:
    ListNode<Node> Root;
};

template <class T>
class Ptr
{
public:
    Ptr(T* ptr = 0) throw() : pObject(ptr) {}

private:
    T* pObject;
};

// src: PC_PDB_2019 0x14203b420
class Waitable : public RefCountImplCore
{
    class HandlerArray;
    HandlerArray* pHandlers;
};

// src: RTTI
class AcquireInterface
{
    const VTable* pAcquireVTable;
};

// src: PC_PDB_2019 0x14203e9b0
class Mutex : public Waitable, public AcquireInterface
{
public:
    Mutex(bool recursive, bool initiallyLocked) throw();
    ~Mutex() throw();

private:
    class MutexImpl;
    MutexImpl* pImpl;
};

// src: PC_PDB_2019 0x14203ed20
class WaitCondition
{
public:
    WaitCondition() throw();
    ~WaitCondition() throw();

private:
    class WaitConditionImpl;
    WaitConditionImpl* pImpl;
};

// src: PC_PDB_2019 0x14211e2e0
class Lock
{
public:
    Lock(unsigned int spinCount) throw();
    ~Lock() throw();

private:
    // src: reasoned, native critical section layout
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uintptr_t SpinCount;
};

// src: PC_PDB_2019 0x14203b1e0
class Event : public Waitable, public AcquireInterface
{
public:
    Event(bool state, bool manualReset) throw();

private:
    Mutex StateMutex;
    WaitCondition StateWaitCondition;
    bool State;
    bool Temporary;
};

// src: reasoned, allocation interface
struct AllocInfo;
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* AllocSysDirect(size_t size);
    virtual void FreeSysDirect(void* ptr, size_t size);
    virtual MemoryHeap* GetAllocHeap(const void* ptr);
    virtual void* Realloc(void* oldPtr, size_t size);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) throw();
    virtual void* Alloc(size_t size, const AllocInfo* info) throw();
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
namespace Render
{
class DICommandSet;
struct DIQueuePage;
class DrawableImage;
class ThreadCommandQueue;

namespace ContextImpl
{
class Context;

// src: PC_PDB_2019 0x1423f47f0
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    const VTable* pNotifyVTable;
    Context* pContext;
};
}

// src: PC_PDB_2019 0x1423f47f0
class DrawableImageContext : public RefCountBase<DrawableImageContext, 2>,
                             public ContextImpl::ContextCaptureNotify
{
    ContextImpl::Context* RContext;
    char RContextBacking[272];
    ContextImpl::Context* pControlContext;

public:
    ThreadCommandQueue* pRTCommandQueue;
};

// src: PC_PDB_2019 0x142138c40
class ThreadCommand : public RefCountBase<ThreadCommand, 2>
{
protected:
    ThreadCommand(const VTable& table) throw() : RefCountBase(table) {}
};

// src: PC_PDB_2019 0x1423f47f0
class DICommandQueue : public RefCountBase<DICommandQueue, 2>, public ListNode<DICommandQueue>
{
public:
    DICommandQueue(DrawableImageContext* dicontext) throw();

private:
    // src: PC_PDB_2019 0x1423f4950
    class ExecuteCommand : public ThreadCommand
    {
    public:
        ExecuteCommand(DICommandQueue* queue) throw()
            : ThreadCommand(Scaleform_Render_DICommandQueue_ExecuteCommand_vftable), pQueue(queue), CompletionEvent(false, false)
        {
        }

        static void* operator new(size_t size) throw()
        {
            return Scaleform_Memory_pGlobalHeap->Alloc(size, 0);
        }

    private:
        DICommandQueue* pQueue;
        Event CompletionEvent;
    };

    Mutex CommandSetMutex;
    WaitCondition CommandSetWC;
    DICommandSet* pRTCommands;
    Ptr<DrawableImage> pCPUModifiedImageList;
    Ptr<DrawableImage> pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock QueueLock;
    Ptr<ExecuteCommand> ExecuteCmd;
    List<DIQueuePage, DIQueuePage> Queues[4];
    unsigned int CaptureFrameId;
    unsigned int FreePageCount;
    unsigned int AllocPageCount;
};

// src: PC_PDB_2019 0x1423f47f0
DICommandQueue::DICommandQueue(DrawableImageContext* dicontext) throw()
    : RefCountBase(Scaleform_Render_DICommandQueue_vftable),
      CommandSetMutex(true, false),
      pRTCommands(0),
      pRTCommandQueue(dicontext->pRTCommandQueue),
      QueueLock(0),
      ExecuteCmd(new ExecuteCommand(this)),
      CaptureFrameId(0),
      FreePageCount(0),
      AllocPageCount(0)
{
}
}
}
}   // namespace ns_Scaleform_Render_DICommandQueue_ctor

// @f4 0x1423f4950
namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_ctor {
extern uint8_t Scaleform_RefCountImplCore_vftable;
extern uint8_t Scaleform_Render_DICommandQueue_ExecuteCommand_vftable;

void Scaleform_Event_ctor(void* sub, uint32_t first, uint32_t second);

struct SubObject {
    uint64_t unk00;
    uint64_t unk08;
};

struct NativeObject {
    void* vtable;
    volatile uint32_t refCount;
    uint32_t unk0c;
    void* arg;
    SubObject sub;
};

NativeObject* Scaleform_Render_DICommandQueue_ExecuteCommand_ctor(NativeObject* self, void* arg)
{
    self->arg = arg;
    self->vtable = &Scaleform_RefCountImplCore_vftable;
    self->refCount = 1;
    self->vtable = &Scaleform_Render_DICommandQueue_ExecuteCommand_vftable;
    Scaleform_Event_ctor(&self->sub, 0, 0);
    return self;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_ctor

// @f4 0x1423f4ad0
namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_dtor {
// Scaleform_Render_DICommandQueue_ExecuteCommand_dtor: runs Scaleform_Event_dtor on its part at +0x18, then Scaleform_RefCountImplCore_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void Scaleform_Event_dtor();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner part;  // 18

    void Scaleform_RefCountImplCore_dtor();
    void Scaleform_Render_DICommandQueue_ExecuteCommand_dtor();
};

void Object::Scaleform_Render_DICommandQueue_ExecuteCommand_dtor()
{
    part.Scaleform_Event_dtor();
    Scaleform_RefCountImplCore_dtor();
}
}   // namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_dtor

// @f4 0x1423f4b30
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_DrawableImage_Queue {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Render_DrawableImage_Queue(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_DrawableImage_Queue

// @f4 0x1423f4b70
namespace ns_Scaleform_Render_DICommandQueue_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_DICommandQueue_dtor(void* apThis);

void* Scaleform_Render_DICommandQueue_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_DICommandQueue_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_scalar_deleting_dtor

// @f4 0x1423f4bb0
namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_scalar_deleting_dtor {
// Saves and restores state around the target object's deferred operations.
// The two helpers are the game's own routines at their bound addresses.
extern "C" void Scaleform_Event_dtor(void* field, int flag);
extern "C" void Scaleform_RefCountImplCore_dtor(void* object);

// A listener with a notification virtual at vtable slot 12 (src: RTTI/vtable).
class GlobalListener {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Notify(void* object) = 0;
};

extern "C" GlobalListener* Scaleform_Memory_pGlobalHeap;

// The target object: a small state block whose flag word sits at offset 0x18.
struct Target {
    char unk00[0x18];  // 0x00
    int  flag;         // 0x18
};

Target* Scaleform_Render_DICommandQueue_ExecuteCommand_scalar_deleting_dtor(Target* object, int flag)
{
    Scaleform_Event_dtor(&object->flag, flag);
    Scaleform_RefCountImplCore_dtor(object);
    if (flag & 1) {
        Scaleform_Memory_pGlobalHeap->Notify(object);
    }
    return object;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_scalar_deleting_dtor

// @f4 0x1423f4c40
namespace ns_Scaleform_Render_ExecuteCommandsRTSceneManagement_CloseScene {
struct Scaleform_Render_ExecuteCommandsRTSceneManagement_CloseScene_Struct {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
};

extern "C" void Scaleform_Render_ExecuteCommandsRTSceneManagement_CloseScene(Scaleform_Render_ExecuteCommandsRTSceneManagement_CloseScene_Struct* self)
{
    if (self->unk08 != 0) {
        if (self->unk09 == 0) {
            void* obj = self->unk00;
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[6])(obj);
        }
        if (self->unk0a != 0) {
            void* obj = self->unk00;
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[9])(obj);
        }
    }
}
}   // namespace ns_Scaleform_Render_ExecuteCommandsRTSceneManagement_CloseScene

// @f4 0x1423f4c80
namespace ns_Scaleform_Render_DICommandQueue_DiscardCommands {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_Queue.cpp, DICommandQueue::DiscardCommands
// src: PC_PDB_2019 0x1423f4c80

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09(); virtual void* v0a(); virtual void* v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

class Mutex
{
public:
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

    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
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

class DrawableImage;

struct DICommand
{
    virtual ~DICommand() { }
    virtual int GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const = 0;
    virtual unsigned GetSourceImages(void*) const { return 0; }
    virtual void     ExecuteHW(void*) const { }
    virtual void     ExecuteSW(void*, void*, void** = 0) const { }
    virtual void     ExecuteDiscard() { }
    void* pImage;
};

template<class T>
inline void Destruct(T *pobj)
{
    pobj->~T();
}

struct DIQueuePage : public ListNode<DIQueuePage>
{
    enum { BufferSize = 512 - 16 };
    UByte        Buffer[BufferSize];
    unsigned     Offset;
    unsigned     CaptureFrameId;

    DICommand* getFirst()
    {
        return Offset ? ((DICommand*)Buffer) : 0;
    }
    DICommand* getNext(DICommand* prevCommand)
    {
        UPInt   commandSize = prevCommand->GetSize();
        UByte*  next = ((UByte*)prevCommand) + commandSize;
        if ((UByte*)next >= (Buffer + Offset))
            return 0;
        return (DICommand*)next;
    }

    DICommand* destroyAndGetNext(DICommand* prevCommand)
    {
        DICommand* next = getNext(prevCommand);
        Destruct(prevCommand);
        return next;
    }

    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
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

    DICommandQueue*     pQueue;
    List<DIQueuePage>   QueueList;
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

    void DiscardCommands();
    void popCommandSet(DICommandSet* cmdSet, DICommandSetType type);

    char                pad0[0x20];
    Mutex               CommandSetMutex;
    char                pad1[0xa0 - 0x21];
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

void DICommandQueue::DiscardCommands()
{
    DICommandSet cmdSet(this);

    popCommandSet(&cmdSet, DICommand_All);
    while(!cmdSet.QueueList.IsEmpty())
    {
        DIQueuePage* page = cmdSet.QueueList.GetFirst();
        page->RemoveNode();
        DICommand* cmd = page->getFirst();
        while (cmd)
        {
            cmd->ExecuteDiscard();
            cmd = page->destroyAndGetNext(cmd);
        }
        delete page;
    }
}

}}
}   // namespace ns_Scaleform_Render_DICommandQueue_DiscardCommands

// @f4 0x1423f4fe0
namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait {
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" void Scaleform_Event_Wait(void* self, int value);
extern "C" void Scaleform_Event_ResetEvent(void* self);

struct Cls {
    uint8_t unk00[0x68];
    void* ptr68;
    uint8_t unk70[0x28];
    void* ptr98;
};

extern "C" void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(Cls* self)
{
    Scaleform_RefCountImpl_AddRef(self);
    Scaleform_RefCountImpl_AddRef(self->ptr98);
    void* obj = self->ptr68;
    void* arg = self->ptr98;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[1])(obj, arg);
    void* p = self->ptr98;
    Scaleform_Event_Wait(reinterpret_cast<uint8_t*>(p) + 0x18, -1);
    Scaleform_Event_ResetEvent(reinterpret_cast<uint8_t*>(p) + 0x18);
}
}   // namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait

// @f4 0x142b36530
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_DrawableImage_Queue {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_DrawableImage_Queue
