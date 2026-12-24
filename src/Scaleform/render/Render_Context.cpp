// Functions of Scaleform/render/Render_Context in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <new>

// @f4 0x14213e020
namespace ns_Scaleform_Render_ContextImpl_Context_ctor {
extern "C" char Scaleform_Render_ContextImpl_ContextLock_vftable[];
extern "C" char Scaleform_RefCountImplCore_vftable[];   // ??_7RefCountImplCore@Scaleform@@6B@

void Scaleform_Lock_ctor(void* lock, uint32_t mode);
void Scaleform_RefCountImpl_Release(void* object);
void* Scaleform_GetCurrentThreadId();
void* Scaleform_Render_ContextImpl_Snapshot_ctor(void* snapshot, void* context, void* heap);

struct Allocator
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void* unk50(uint32_t size, uint32_t flags) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Context
{
    void* pHeap;
    void* CreateThreadId;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint8_t unk40[0x28];
    void* unk68;
    void* pCaptureLock;
    void* captureFirst;
    void* captureLast;
    void* pRenderer;
    bool multiThreaded;
    bool nextCaptureCalledInFrame;
    volatile bool captureCalled;
    volatile bool diChangesRequired;
    volatile bool shutdownRequested;
    uint8_t unk95[3];
    void* pShutdownEvent;
    uint8_t renderNode[8];
    void* renderNodeSentinel;
    void* renderNodeOwner;
    void* rtFirst;
    void* rtLast;
    void* pSnapshots[4];
    uint64_t snapshotFrameIds[4];
    uint64_t finalizedFrameId;
};

struct ContextLock
{
    void* vtable;
    volatile uint32_t refCount;
    uint8_t unk0c[4];
    uint8_t lockStorage[0x28];
    Context* owner;
};

static inline void InitSelfList(void** field)
{
    field[0] = field;
    field[1] = field;
}

static inline void InitList(void** field, size_t offset)
{
    void* node = field ? (void*)((char*)field - offset) : 0;
    field[0] = node;
    field[1] = node;
}

// src: PC_PDB_2019 0x14213e020
Context* Scaleform_Render_ContextImpl_Context_ctor(Context* context, Allocator* heap)
{
    context->pHeap = heap;
    context->unk10 = context;
    context->unk18 = heap;
    InitSelfList(&context->unk20);
    InitSelfList(&context->unk30);
    context->unk68 = 0;
    context->pCaptureLock = 0;
    InitList(&context->captureFirst, 8);
    context->pRenderer = 0;
    (&context->nextCaptureCalledInFrame)[0] = false;
    (&context->diChangesRequired)[0] = false;
    void** rtField = &context->rtFirst;
    (&context->shutdownRequested)[0] = false;
    context->pShutdownEvent = 0;
    context->renderNodeOwner = context;
    InitList(rtField, 0x10);

    void* mem = Scaleform_Memory_pGlobalHeap->unk50(0x40, 0);
    ContextLock* lock;
    if (mem)
    {
        lock = (ContextLock*)mem;
        (&lock->vtable)[0] = Scaleform_RefCountImplCore_vftable;
        lock->refCount = 1;
        lock->vtable = Scaleform_Render_ContextImpl_ContextLock_vftable;
        Scaleform_Lock_ctor(lock->lockStorage, 0);
        lock->owner = context;
    }
    else
        lock = 0;

    if (context->pCaptureLock)
        Scaleform_RefCountImpl_Release(context->pCaptureLock);
    context->pCaptureLock = lock;
    context->CreateThreadId = Scaleform_GetCurrentThreadId();
    context->multiThreaded = false;

    void* snapshot = ((Allocator*)context->pHeap)->unk50(0xa0, 0);
    context->pSnapshots[0] = snapshot ? Scaleform_Render_ContextImpl_Snapshot_ctor(snapshot, context, context->pHeap) : 0;
    context->pSnapshots[3] = 0;
    context->pSnapshots[2] = 0;
    context->pSnapshots[1] = 0;
    context->finalizedFrameId = 0;
    void* firstSnapshot = context->pSnapshots[0];
    context->snapshotFrameIds[1] = 0;
    context->snapshotFrameIds[2] = 0;
    context->snapshotFrameIds[3] = 0;
    context->snapshotFrameIds[0] = 1;
    context->unk68 = firstSnapshot;
    context->captureCalled = false;
    return context;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_ctor

// @f4 0x14213e1c0
namespace ns_Scaleform_Render_ContextImpl_ContextLock_ctor {
struct Object;
struct Base;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0x27];
    void* m38;
};

struct Base
{
    void* volatile m0;
    int m8;
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Render_ContextImpl_ContextLock_vftable[];
void Scaleform_Lock_ctor(void*, int);

void* Scaleform_Render_ContextImpl_ContextLock_ctor(Object* apArg1, void* apArg2)
{
    ((Base*)apArg1)->m0 = Scaleform_RefCountImplCore_vftable;
    apArg1->m8 = 1;
    apArg1->m0 = Scaleform_Render_ContextImpl_ContextLock_vftable;
    Scaleform_Lock_ctor(&apArg1->m10, 0);
    apArg1->m38 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextLock_ctor

// @f4 0x14213e250
namespace ns_Scaleform_Render_ContextImpl_RTHandle_HandleData_ctor {
// src: PC_PDB_2019 0x14213e250

extern "C" char Scaleform_RefCountImplCore_vftable[]; // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" char Scaleform_Render_ContextImpl_RTHandle_HandleData_vftable[]; // ??_7HandleData... vftable
extern "C" void Scaleform_RefCountImpl_AddRef(void*);

namespace Scaleform {
namespace Render {
namespace ContextImpl {

class ContextLock;
class Entry;

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() {}
    inline Ptr& operator=(const Ptr<T>& src) throw() {
        if (src.pObject)
            Scaleform_RefCountImpl_AddRef(src.pObject);
        pObject = src.pObject;
        return *this;
    }
};

class Context {
public:
    char pad[112];
    Ptr<ContextLock> pCaptureLock; // offset 112 = 0x70
};

struct RTHandle {
    enum HandleState {
        Handle_None = 0
    };

    struct HandleData {
        void* vptr;
        volatile int RefCount;
        int padC;
        void* pPrev;
        void* pNext;
        Ptr<ContextLock> pContextLock; // offset 32 = 0x20
        HandleState State;             // offset 40 = 0x28
        int pad2C;
        Entry* pEntry;                 // offset 48 = 0x30

        HandleData(Entry* entry, Context* context) throw();
    };
};

RTHandle::HandleData::HandleData(Entry* entry, Context* context) throw()
{
    this->vptr = Scaleform_RefCountImplCore_vftable;
    this->RefCount = 1;
    this->vptr = Scaleform_Render_ContextImpl_RTHandle_HandleData_vftable;

    this->pContextLock = context->pCaptureLock;
    this->pEntry = entry;
    this->State = Handle_None;
}

} // namespace ContextImpl
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_HandleData_ctor

// @f4 0x14213e3e0
namespace ns_Scaleform_Render_ContextImpl_Snapshot_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    unsigned char m50; // +0x50
    uint8_t pad51[0x37];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    unsigned char m90; // +0x90
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object5
{
    Object8* m0; // +0x0
    void* m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object7* vf10(int, int);
};

struct Object7
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    __int64 m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};

struct Object8
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


Object* Scaleform_Render_ContextImpl_Snapshot_ctor(Object* apArg1, void* apArg2, Object6* apArg3)
{
    apArg1->m10 = apArg2;
    Object2* sub = (Object2*)&apArg1->m18;
    sub->m0 = &apArg1->m18;
    sub->m8 = sub;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    Object3* sub2 = (Object3*)&apArg1->m40;
    sub2->m0 = &apArg1->m40;
    sub2->m8 = sub2;
    Object4* sub3 = (Object4*)&apArg1->m50;
    sub3->m0 = &apArg1->m50;
    sub3->m8 = sub3;
    apArg1->m88 = 0;
    Object5* sub4 = (Object5*)&apArg1->m90;
    sub4->m0 = (Object8*)&apArg1->m90;
    sub4->m8 = sub4;
    Object7* result = (Object7*)(apArg3->vf10(0 + 0x38, 0));
    Object7* value6;
    if (result != 0)
    {
        result->m10 = apArg3;
        result->m18 = 0x2000;
        result->m20 = 0;
        result->m28 = 0;
        result->m30 = 0;
        value6 = result;
    }
    else
    {
        value6 = 0;
    }
    value6->m0 = sub4->m0;
    value6->m8 = sub4;
    sub4->m0->m8 = value6;
    sub4->m0 = (Object8*)value6;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_ctor

// @f4 0x14213e4d0
namespace ns_Scaleform_Render_PagedItemBuffer_dtor {
// src: PC_PDB_2019 0x14213e4d0 (function name)
// src: PDB 1.10.155 (class, struct, member, method and template names, layouts of the stand-in types below)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class, nested Entry and EntryChange with its pNode member and layout)
        class ContextImpl
        {
        public:
            class Entry;

            class EntryChange
            {
            public:
                Entry* pNode;
                unsigned char unknown008[8];   // a union of the change bits and the next free node, not read here
            };
        };

        // src: PDB 1.10.155 (class template, struct Page with its members, pPages, pLast, freePages, the destructor):
        // items are allocated page by page and every page is freed when the buffer goes
        template <class T, int PerPage>
        class PagedItemBuffer
        {
        public:
            struct Page
            {
                Page* pNext;
                unsigned int Count;
                T Items[PerPage];
            };

            ~PagedItemBuffer();

        private:
            void freePages(bool keepLast)
            {
                Page* page = pPages;
                Page* previous = 0;

                while (page)
                {
                    for (unsigned int i = 0; i < page->Count; i++)
                        page->Items[i].~T();
                    if (previous)
                        Memory::Free(previous);
                    previous = page;
                    page = page->pNext;
                }

                if (previous)
                {
                    if (keepLast)
                    {
                        previous->Count = 0;
                    }
                    else
                    {
                        Memory::Free(previous);
                        previous = 0;
                    }
                }

                pLast = pPages = previous;
            }

            Page* pPages;
            Page* pLast;
        };

        template <>
        PagedItemBuffer<ContextImpl::EntryChange, 63>::~PagedItemBuffer()
        {
            freePages(false);
        }
    }
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_dtor

// @f4 0x14213e6f0
namespace ns_Scaleform_Render_ContextImpl_ContextCaptureNotify_dtor {
extern uint8_t Scaleform_Render_ContextImpl_ContextCaptureNotify_vftable[];
extern void Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify(uint64_t, uint64_t);

void Scaleform_Render_ContextImpl_ContextCaptureNotify_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_ContextImpl_ContextCaptureNotify_vftable);
  if (argument1[3] == 0) {
    return;
  }
  Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify((uint64_t)(argument1[3]), (uint64_t)(argument1));
  return;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextCaptureNotify_dtor

// @f4 0x14213e710
namespace ns_Scaleform_Render_ContextImpl_ContextLock_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_Lock_dtor(void*);

void Scaleform_Render_ContextImpl_ContextLock_dtor(Object* apArg1)
{
    Scaleform_Lock_dtor(&apArg1->m10);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextLock_dtor

// @f4 0x14213e730
namespace ns_Scaleform_Render_ContextImpl_EntryData_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_ContextImpl_EntryData_vftable[];

void* Scaleform_Render_ContextImpl_EntryData_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_Render_ContextImpl_EntryData_vftable;
    return Scaleform_Render_ContextImpl_EntryData_vftable;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryData_dtor

// @f4 0x14213e740
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_ContextImpl_RTHandle_HandleData_dtor {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::ContextImpl::RTHandle::HandleData vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_ContextImpl_RTHandle_HandleData_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    class Lock
    {
    public:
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

    namespace Render
    {
        namespace ContextImpl
        {
            class Context;

            class ContextLock : public RefCountVImpl
            {
            public:
                Lock LockObject;
                Context* pContext;
            };

            // stand-in: only the flags word is reached here
            class Entry
            {
            public:
                void ClearHasRTHandle() { Flags &= ~(UPInt)1; }

                void* unk00[2];
                UPInt Flags;
            };

            class RTHandle
            {
            public:
                enum HandleState
                {
                    State_Valid
                };

                // stand-in for RefCountBase<HandleData,69>: its destructor is out of line and unnamed
                class SF_NOVTABLE HandleDataBase
                {
                public:
                    virtual ~HandleDataBase() {}

                    int RefCount;
                };

                class SF_NOVTABLE HandleData : public HandleDataBase, public ListNode<HandleData>
                {
                public:
                    virtual ~HandleData();

                    ContextLock* pContextLock;
                    HandleState State;
                    Entry* pEntry;
                };
            };
        }
    }
}

// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void Scaleform_RefCountImplCore_dtor(void* pthis);

namespace Scaleform
{
    namespace Render
    {
        namespace ContextImpl
        {
            // src: PC_PDB_2019 0x14213e740
            RTHandle::HandleData::~HandleData()
            {
                *reinterpret_cast<const void* const**>(this) = Scaleform_Render_ContextImpl_RTHandle_HandleData_vftable;
                {
                    Lock::Locker lock(&pContextLock->LockObject);
                    if (pContextLock->pContext && pEntry)
                    {
                        pEntry->ClearHasRTHandle();
                        RemoveNode();
                    }
                }
                if (pContextLock)
                    pContextLock->Release();
                Scaleform_RefCountImplCore_dtor(this);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_HandleData_dtor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14213e7f0
namespace ns_Scaleform_Render_ContextImpl_RTHandle_dtor {
struct Holder {
    void* ptr;
};

void Scaleform_RefCountImpl_Release(void* ptr);

void Scaleform_Render_ContextImpl_RTHandle_dtor(Holder* holder)
{
    void* ptr = holder->ptr;
    if (ptr != 0)
        Scaleform_RefCountImpl_Release(ptr);
}
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_dtor

// @f4 0x14213e800
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern unsigned char Scaleform_Render_ContextImpl_RenderNotify_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData(Object*);

void Scaleform_Render_ContextImpl_RenderNotify_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_Render_ContextImpl_RenderNotify_vftable;
    Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData(apArg1);
    Scaleform_RefCountImplCore_dtor(&apArg1->m20);
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_dtor

// @f4 0x14213e840
namespace ns_Scaleform_Render_ContextImpl_Snapshot_dtor {
struct Object;

struct ListNodeBase
{
    ListNodeBase* unk00;
    ListNodeBase* unk08;
};

struct Disposer
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(void* value) = 0;
};

extern Object* Scaleform_Memory_pGlobalHeap;

struct Element
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct FirstNode
{
    FirstNode* unk00;
    FirstNode* unk08;
    Disposer* unk10;
    uint64_t unk18;
    Element* unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct SecondNode
{
    SecondNode* unk00;
    SecondNode* unk08;
    uint64_t unk10;
    SecondNode* unk18;
    SecondNode* unk20;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    void* unk98;
};

template <class Node>
static inline void Unlink(Node* node)
{
    Node* previous = node->unk00;
    Node* following = node->unk08;
    previous->unk08 = following;
    node->unk08->unk00 = node->unk00;
}

void Scaleform_Render_PagedItemBuffer_dtor(uint64_t* state);

void Scaleform_Render_ContextImpl_Snapshot_dtor(Owner* object)
{
    {
        ListNodeBase* head = reinterpret_cast<ListNodeBase*>(&object->unk90);
        if (head->unk08 != head)
        {
            uint64_t zero = 0;
            do
            {
                FirstNode* node = reinterpret_cast<FirstNode*>(object->unk98);
                Unlink(node);
                node->unk00 = reinterpret_cast<FirstNode*>(static_cast<uintptr_t>(-1));
                node->unk08 = reinterpret_cast<FirstNode*>(static_cast<uintptr_t>(-1));

                uint64_t count = (&node->unk30)[0];
                if (count != zero)
                {
                    void** slots = reinterpret_cast<void**>(node->unk20);
                    Element* element = reinterpret_cast<Element*>(slots + (count * 3 - 3));
                    do
                    {
                        --node->unk30;
                        void* value = element->unk00;
                        if (value)
                            static_cast<Disposer*>(node->unk10)->unk60(value);
                        --element;
                    } while (node->unk30 != zero);

                    Disposer* disposer = static_cast<Disposer*>(node->unk10);
                    --node->unk30;
                    disposer->unk60(node->unk20);
                }

                node->unk28 = zero;
                node->unk20 = reinterpret_cast<Element*>(static_cast<uintptr_t>(zero));
                node->unk30 = zero;
                (*reinterpret_cast<Disposer**>(&Scaleform_Memory_pGlobalHeap))->unk60(node);
            } while (head->unk08 != head);
        }
    }

    {
        ListNodeBase* head = reinterpret_cast<ListNodeBase*>(&object->unk18);
        if (head->unk08 != head)
        {
            do
            {
                SecondNode* node = reinterpret_cast<SecondNode*>(object->unk20);
                Unlink(node);
                SecondNode* nextLink = node->unk20;
                node->unk00 = reinterpret_cast<SecondNode*>(static_cast<uintptr_t>(-1));
                node->unk08 = reinterpret_cast<SecondNode*>(static_cast<uintptr_t>(-1));
                if (nextLink)
                    nextLink->unk18 = node->unk18;
                if (node->unk18)
                    node->unk18->unk20 = node->unk20;
                (*reinterpret_cast<Disposer**>(&Scaleform_Memory_pGlobalHeap))->unk60(node);
            } while (head->unk08 != head);
        }
    }

    return Scaleform_Render_PagedItemBuffer_dtor(&object->unk28);
}
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_dtor

// @f4 0x14213ea20
namespace ns_Scaleform_Ptr_operator_assign_Scaleform_Render_ContextImpl_RTHandle_HandleData {
// src: PC_PDB_2019 0x14213ea20
namespace Scaleform
{
	class Unnamed;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_operator_assign_Scaleform_Render_ContextImpl_RTHandle_HandleData

// @f4 0x14213ea60
namespace ns_Scaleform_Ptr_Scaleform_Render_ContextImpl_ContextLock_operator_assign {
// src: PC_PDB_2019 0x14213ea60
namespace Scaleform
{
	class Unnamed;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ContextImpl_ContextLock_operator_assign

// @f4 0x14213eac0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_Context {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Render_Context(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_Context

// @f4 0x14213eb00
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_Context_2 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Render_Context_2(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Render_Context_2

// @f4 0x14213eb40
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_Render_Context {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_Render_Context(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_Render_Context

// @f4 0x14213eb80
namespace ns_Scaleform_Render_ContextImpl_ContextCaptureNotify_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern unsigned char Scaleform_Render_ContextImpl_ContextCaptureNotify_vftable[];
void operator_delete_void(void*);
void Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify(void*, void*);

void* Scaleform_Render_ContextImpl_ContextCaptureNotify_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_ContextImpl_ContextCaptureNotify_vftable;
    if (apArg1->m18 != 0)
    {
        Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify(apArg1->m18, apArg1);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextCaptureNotify_scalar_deleting_dtor

// @f4 0x14213ebd0
namespace ns_Scaleform_Render_ContextImpl_ContextLock_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_Lock_dtor(void*, int);

void* Scaleform_Render_ContextImpl_ContextLock_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    Scaleform_Lock_dtor(&apArg1->m10, apArg2);
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextLock_scalar_deleting_dtor

// @f4 0x14213ec20
namespace ns_Scaleform_Render_ContextImpl_RTHandle_HandleData_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_ContextImpl_RTHandle_HandleData_dtor(void*, int);

void* Scaleform_Render_ContextImpl_RTHandle_HandleData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_ContextImpl_RTHandle_HandleData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_HandleData_scalar_deleting_dtor

// @f4 0x14213ec60
namespace ns_Scaleform_Render_ContextImpl_Snapshot_HeapNode_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_LinearHeap_ClearAndRelease(void*, int);

void* Scaleform_Render_ContextImpl_Snapshot_HeapNode_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    Scaleform_Render_LinearHeap_ClearAndRelease(&apArg1->m10, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_HeapNode_scalar_deleting_dtor

// @f4 0x14213eca0
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern unsigned char Scaleform_Render_ContextImpl_RenderNotify_vftable[];
void operator_delete_void(void*);
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData(Object*, int);

void* Scaleform_Render_ContextImpl_RenderNotify_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_ContextImpl_RenderNotify_vftable;
    Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData(apArg1, apArg2);
    Scaleform_RefCountImplCore_dtor(&apArg1->m20);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_scalar_deleting_dtor

// @f4 0x14213ecf0
namespace ns_Scaleform_Render_ContextImpl_Snapshot_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_ContextImpl_Snapshot_dtor(void*, int);

void* Scaleform_Render_ContextImpl_Snapshot_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_ContextImpl_Snapshot_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_scalar_deleting_dtor

// @f4 0x14213ed30
namespace ns_Scaleform_Render_ContextImpl_Context_AddCaptureNotify {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp, Context::AddCaptureNotify
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.h, Context / ContextCaptureNotify / getLock
// src: PC_PDB_2019 0x14213ed30

namespace Scaleform {

extern void (*imp_EnterCriticalSection)(void*);
extern void (*imp_LeaveCriticalSection)(void*);

class Lock
{
public:
    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* p) : pLock(p) { imp_EnterCriticalSection(p); }
        ~Locker() { imp_LeaveCriticalSection(pLock); }
    };
};


template<class T>
class ListNode
{
public:
    T* pPrev;
    T* pNext;
};

template<class T>
class List
{
public:
    ListNode<T> Root;
    void PushBack(T* p)
    {
        p->pPrev          = Root.pPrev;
        p->pNext          = (T*)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev        = p;
    }
};

namespace Render { namespace ContextImpl {

class ContextCaptureNotify;
class Context;

template<class T>
class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator -> () const { return pObject; }
};

class ContextLock
{
public:
    int RefCount;
    void* pad;
    Lock LockObject;
    Context* pContext;
    void Release();
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
public:
    virtual ~ContextCaptureNotify() {}
    Context* pOwnedContext;
};

class Context
{
public:
    void* pHeap;
    void* CreateThreadId;
    char Table[96];
    Ptr<ContextLock> pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;

    Lock* getLock() const { return &pCaptureLock->LockObject; }
    void AddCaptureNotify(ContextCaptureNotify* notify);
};

void Context::AddCaptureNotify(ContextCaptureNotify* notify)
{
    Lock::Locker scopeLock(getLock());
    notify->pOwnedContext = this;
    CaptureNotifyList.PushBack(notify);
}

} } // Render::ContextImpl

} // Scaleform
}   // namespace ns_Scaleform_Render_ContextImpl_Context_AddCaptureNotify

// @f4 0x14213ed90
namespace ns_Scaleform_Render_ContextImpl_Snapshot_AddChangeItem {
// src: PC_PDB_2019 0x14213ed90
namespace Scaleform { namespace Render {

template <class T, int PageSize> class PagedItemBuffer
{
public:
    struct Page
    {
        Page* pNext;
        unsigned int Count;
        T Items[PageSize];
    };
    T* AddItem()
    {
        ensureCountAvailable(1);
        Page* page = pLast;
        return &page->Items[page->Count++];
    }
private:
    void ensureCountAvailable(unsigned int count);
public:
    Page* pPages;
    Page* pLast;
};

namespace ContextImpl {
class Entry;

class EntryChange
{
public:
    Entry* pNode;
    union
    {
        unsigned int ChangeBits;
        EntryChange* pNextFreeNode;
    };
};

class Snapshot
{
public:
    EntryChange* AddChangeItem(Entry* pentry, unsigned int changeBits);
    char pad[0x28];
    PagedItemBuffer<EntryChange, 63> Changes; // 0x28
    EntryChange* pFreeChangeNodes;            // 0x38
};

EntryChange* Snapshot::AddChangeItem(Entry* pentry, unsigned int changeBits)
{
    EntryChange* e;
    if (pFreeChangeNodes)
    {
        e = pFreeChangeNodes;
        pFreeChangeNodes = e->pNextFreeNode;
    }
    else
    {
        e = Changes.AddItem();
    }
    e->pNode = pentry;
    e->ChangeBits = changeBits;
    return e;
}
}

} }
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_AddChangeItem

// @f4 0x14213ee00
namespace ns_Scaleform_Render_ContextImpl_EntryPage_AddEntriesToList {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
    uint8_t unk10[0x28];
};

struct Object
{
    ListNode nodes[73];
};

void Scaleform_Render_ContextImpl_EntryPage_AddEntriesToList(Object* object, ListNode* head)
{
    for (uint32_t group = 0; group < 12; ++group)
    {
        for (uint32_t index = 0; index < 6; ++index)
        {
            ListNode* node = &object->nodes[group * 6 + index + 1];
            node->next = head->next;
            node->prev = head;
            head->next->prev = node;
            head->next = node;
        }
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryPage_AddEntriesToList

// @f4 0x14213eeb0
namespace ns_Scaleform_Render_PagedItemBuffer_AddItem_Render_Context {
namespace Scaleform { namespace Render
{
    namespace ContextImpl
    {
        class Entry;

        class EntryChange
        {
        public:
            Entry* pNode;
            union
            {
                unsigned     ChangeBits;
                EntryChange* pNextFreeNode;
            };
        };
    }

    template<class T, int PageSize>
    class PagedItemBuffer
    {
    public:
        struct Page
        {
            Page*    pNext;
            unsigned Count;
            T        Items[PageSize];
        };

        // src: PC_PDB_2019 0x14213eeb0
        T* AddItem()
        {
            ensureCountAvailable(1);
            return &pLast->Items[pLast->Count++];
        }

    private:
        void ensureCountAvailable(unsigned count);

        Page* pPages;
        Page* pLast;
    };

    template ContextImpl::EntryChange* PagedItemBuffer<ContextImpl::EntryChange, 63>::AddItem();
} }
}   // namespace ns_Scaleform_Render_PagedItemBuffer_AddItem_Render_Context

// @f4 0x14213ef00
namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_Alloc {
struct Object {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void* unk48(uint32_t size, uint32_t align, uint32_t flags);
};

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    void* owner;
    uint64_t unk18;
    uint64_t unk20;
};

Node* Scaleform_Render_ContextImpl_SnapshotPage_Alloc(Object* allocator, void* owner)
{
    Node* node = (Node*)allocator->unk48(0x268, 0x10, 0);
    if (node == 0)
        return 0;

    node->owner = owner;
    node->unk00 = 0;
    node->unk08 = 0;
    node->unk18 = 0;
    node->unk20 = 0;
    return node;
}
}   // namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_Alloc

// @f4 0x14213ef50
namespace ns_Scaleform_Render_ContextImpl_EntryTable_AllocEntry {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14213ef50
namespace Scaleform {
typedef size_t              UPInt;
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
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
    inline static void SetPrev(ValueType* self, ValueType* what)  { Accessor::SetPrev(self, what);  }
    inline static void SetNext(ValueType* self, ValueType* what)  { Accessor::SetNext(self, what);  }
    inline static const ValueType* GetNext(const ValueType* self) { return Accessor::GetNext(self); }
    inline static       ValueType* GetPrev(ValueType* self)       { return Accessor::GetPrev(self); }
    inline static       ValueType* GetNext(ValueType* self)       { return Accessor::GetNext(self); }
          ValueType* GetFirst()       { return GetNext(&Root); }
    bool IsEmpty()                   const { return GetNext(&Root) == &Root; }
    static void Remove(ValueType* p)
    {
        SetNext(GetPrev(p), GetNext(p));
        SetPrev(GetNext(p), GetPrev(p));
    }
private:
    ValueType Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
class RefCountImplCore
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
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
};
struct EntryListAccessor
{
    static void SetPrev(Entry* self, Entry* what)  { self->pPrev = what; }
    static void SetNext(Entry* self, Entry* what)  { self->pNext = what; }
    static const Entry* GetNext(const Entry* self) { return self->pNext; }
    static       Entry* GetPrev(Entry* self)       { return self->pPrev; }
    static       Entry* GetNext(Entry* self)       { return self->pNext; }
};
typedef List2<Entry, EntryListAccessor> EntryList;
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryPage*       GetEntryPage() const       { return pPage; }
    inline EntryData*&      GetDataRef() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    bool            AllocEntryPage();
public:
    Entry*  AllocEntry(EntryData* pdata);
};
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
}}}
namespace Scaleform { namespace Render { namespace ContextImpl {
EntryData*& EntryRef::GetDataRef() const
{
    return pPage->pSnapshotPage->pData[Index];
}
Entry* EntryTable::AllocEntry(EntryData* pdata)
{
    if (FreeNodes.IsEmpty() && !AllocEntryPage())
        return 0;
    Entry* p = FreeNodes.GetFirst();
    FreeNodes.Remove(p);
    EntryRef eref(p);
    eref.GetEntryPage()->UseCount++;
    eref.GetDataRef() = pdata;
    return p;
}
}}}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryTable_AllocEntry

// @f4 0x14213eff0
namespace ns_Scaleform_Render_ContextImpl_EntryTable_AllocEntryPage {
namespace Scaleform
{
    typedef size_t UPInt;
    struct AllocInfo;

    // src: Scaleform SDK (Kernel/SF_MemoryHeap.h); overloads sit reversed in the vtable
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(UPInt arena, void* sysAlloc);
        virtual void DestroyArena(UPInt arena);
        virtual bool ArenaIsEmpty(UPInt arena);
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
        virtual void SetLimitHandler(void* handler);
        virtual void SetLimit(UPInt newLimit);
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

            // src: Scaleform SDK (Kernel/SF_List.h)
            template <class T, class B = T>
            struct ListNode
            {
                ListNode() : pPrev(0), pNext(0) {}
                T* pPrev;
                T* pNext;
            };

            template <class T, class B = T>
            class List
            {
            public:
                void PushBack(T* p)
                {
                    p->pPrev = Root.pPrev;
                    p->pNext = (T*)&Root;
                    Root.pPrev->pNext = p;
                    Root.pPrev = p;
                }
                ListNode<B> Root;
            };

            template <class T, class Accessor>
            class List2
            {
            public:
                T* pFirst;
            };

    namespace Render
    {
        namespace ContextImpl
        {
            class Context;
            class Snapshot;
            class Entry;
            class EntryPage;
            struct EntryListAccessor;

            // src: Scaleform SDK (Render/Render_Context.h)
            class SnapshotPage : public ListNode<SnapshotPage>
            {
            public:
                SnapshotPage(EntryPage* entryPage)
                    : pEntryPage(entryPage), pSnapshot(0), pPrevSnapshotPage(0)
                {
                }


                EntryPage* pEntryPage;           // 10
                Snapshot* pSnapshot;             // 18
                SnapshotPage* pPrevSnapshotPage; // 20
                char Data[0x268 - 0x28];         // 28 entry snapshot data
            };

            class EntryPageBase : public ListNode<EntryPageBase>
            {
            };

            class EntryPage : public EntryPageBase
            {
            public:
                enum { PageSize = 0x1000 - 8 };

                void AddEntriesToList(List2<Entry, EntryListAccessor>* list);

                unsigned UseCount;           // 10
                Snapshot* pSnapshot;         // 18
                SnapshotPage* pSnapshotPage; // 20
                Entry* pFreeEntries;         // 28
            };

            // src: PC_PDB_2019 (Scaleform::Render::ContextImpl::EntryTable)
            class EntryTable
            {
            public:
                bool AllocEntryPage();

                Context* pContext;                                  // 00
                MemoryHeap* pHeap;                                  // 08
                List<EntryPage, EntryPageBase> EntryPages;          // 10
                List2<Entry, EntryListAccessor> FreeNodes;          // 20
                char FreeNodesData[0x58 - 0x28];
                Snapshot* pActiveSnapshot;                          // 58
            };
        }
    }
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace Render { namespace ContextImpl {

// src: PC_PDB_2019 0x14213eff0
bool EntryTable::AllocEntryPage()
{
    EntryPage* page = (EntryPage*)pHeap->Alloc(EntryPage::PageSize, 0x1000);
    if (!page)
        return false;
    memset(page, 0, EntryPage::PageSize);

    void* mem = pHeap->Alloc(sizeof(SnapshotPage), 16);
    page->pSnapshotPage = !mem ? 0 : new(mem) SnapshotPage(page);
    if (!page->pSnapshotPage)
    {
        Scaleform_Memory_pGlobalHeap->Free(page);
        return false;
    }
    page->pFreeEntries = 0;
    page->pSnapshot = pActiveSnapshot;
    page->UseCount = 0;
    page->AddEntriesToList(&FreeNodes);
    EntryPages.PushBack(page);
    return true;
}

}}}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryTable_AllocEntryPage

// @f4 0x14213f3f0
namespace ns_Scaleform_Render_LinearHeap_ClearAndRelease {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef size_t UPInt;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace Render
    {
        class LinearHeap
        {
        public:
            struct PageType
            {
                UByte* pStart;
                UByte* pEnd;
                UByte* pFree;
            };

            void ClearAndRelease();

            MemoryHeap* pHeap;
            UPInt Granularity;
            PageType* pPagePool;
            PageType* pLastPage;
            UPInt MaxPages;
        };
    }
}

// Frees every page (last first) and the page pool itself.
// src: PC_PDB_2019 0x14213f3f0
void Scaleform::Render::LinearHeap::ClearAndRelease()
{
    if (MaxPages)
    {
        PageType* page = pPagePool + MaxPages - 1;
        while (MaxPages--)
        {
            if (page->pStart)
                pHeap->Free(page->pStart);
            --page;
        }
        pHeap->Free(pPagePool);
    }
    pPagePool = pLastPage = 0;
    MaxPages = 0;
}
}   // namespace ns_Scaleform_Render_LinearHeap_ClearAndRelease

// @f4 0x14213f4b0
namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_Clone {
// src: PC_PDB_2019 0x14213f4b0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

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
    };

    // src: PDB 1.10.155 (AllocInHeap)
    class Memory
    {
    public:
        static void* AllocInHeap(MemoryHeap* heap, size_t size, size_t align) { return heap->Alloc(size, align); }
    };

    // src: PDB 1.10.155 (members)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            class EntryPage;
            class EntryData;

            // src: PDB 1.10.155 (base, members, Clone)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                static SnapshotPage* Clone(MemoryHeap* pheap, SnapshotPage* psource);

                EntryPage* pEntryPage;
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];
            };

            SnapshotPage* SnapshotPage::Clone(MemoryHeap* pheap, SnapshotPage* psource)
            {
                SnapshotPage* page = static_cast<SnapshotPage*>(Memory::AllocInHeap(pheap, sizeof(SnapshotPage), 16));
                if (!page)
                {
                    return 0;
                }

                // a copy of the source's entries, linked to it as its newer page
                page->pNext = page->pPrev = 0;
                page->pEntryPage = psource->pEntryPage;
                page->pOlderSnapshotPage = psource;
                page->pNewerSnapshotPage = 0;
                memcpy(page->pData, psource->pData, sizeof(page->pData));

                psource->pNewerSnapshotPage = page;
                return page;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_Clone

// @f4 0x14213f5c0
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_ContextReleased {
void Scaleform_Render_ContextImpl_RenderNotify_ContextReleased(uint64_t argument1,int64_t argument2)
{
  *(uint64_t *)(*(int64_t *)(argument2 + 0xa0) + 8) = *(uint64_t *)(argument2 + 0xa8);
  **(uint64_t **)(argument2 + 0xa8) = *(uint64_t *)(argument2 + 0xa0);
  *(uint64_t *)(argument2 + 0xa0) = 0xffffffffffffffff;
  *(uint64_t *)(argument2 + 0xa8) = 0xffffffffffffffff;
  *(uint64_t *)(argument2 + 0x88) = 0;
  *(uint8_t *)(argument2 + 0x91) = 0;
  return;
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_ContextReleased

// @f4 0x14213f610
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_EndFrameContextNotify {
void Scaleform_Render_ContextImpl_RenderNotify_EndFrameContextNotify(int64_t argument1)
{
  int64_t value1;

  for (value1 = *(int64_t *)(argument1 + 0x10); value1 != argument1 + 8; value1 = *(int64_t *)(value1 + 8)
      ) {
    *(uint8_t *)(*(int64_t *)(value1 + 0x10) + 0x91) = 0;
  }
  return;
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_EndFrameContextNotify

// @f4 0x14213f640
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_EntryChanges {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ContextImpl_RenderNotify_EntryChanges() {
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_EntryChanges

// @f4 0x14213f650
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_EntryDestroy {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ContextImpl_RenderNotify_EntryDestroy() {
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_EntryDestroy

// @f4 0x14213f660
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_EntryFlush {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ContextImpl_RenderNotify_EntryFlush() {
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_EntryFlush

// @f4 0x14213f670
namespace ns_Scaleform_Render_ContextImpl_Context_ForceUpdateImages {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Snapshot
{
    uint8_t unknown000[0x88];
    uint8_t unknown088;
};

struct Context
{
    uint8_t unknown000[0xc8];
    Snapshot* pSnapshots[4];
};

void Scaleform_Render_ContextImpl_Context_ForceUpdateImages(Context* context)
{
    Snapshot* snapshot = context->pSnapshots[0];
    if (snapshot != nullptr)
    {
        snapshot->unknown088 = 1;
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_ForceUpdateImages

// @f4 0x14213f690
namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_Free {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object4* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_ContextImpl_SnapshotPage_Free(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        apArg1->m20->m18 = apArg1->m18;
    }
    if (apArg1->m18 != 0)
    {
        apArg1->m18->m20 = apArg1->m20;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1);
}
}   // namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_Free

// @f4 0x14213f6d0
namespace ns_Scaleform_Render_ContextImpl_Snapshot_FreeChangeItem {
namespace Scaleform { namespace Render {
class ContextImpl {
public:
    struct EntryChange { void* pNode; EntryChange* pNext; };
    class Snapshot {
    public:
        void FreeChangeItem(EntryChange* pnode);
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        EntryChange* pFreeChangeItems;   // 38
    };
};
}}

// src: PC_PDB_2019 0x14213f6d0
void Scaleform::Render::ContextImpl::Snapshot::FreeChangeItem(EntryChange* pnode) {
    pnode->pNode = 0;
    pnode->pNext = pFreeChangeItems;
    pFreeChangeItems = pnode;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_FreeChangeItem

// @f4 0x14213f6f0
namespace ns_Scaleform_Render_ContextImpl_EntryTable_FreeEntry {
struct HeapRegion;

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct HeapRegion {
    uint8_t unk00[0x10];
    uint32_t count;
    uint8_t unk14[0xc];
    HeapPageLookup* lookup;
};

struct ListNode {
    ListNode* next;
    ListNode* prev;
};

struct ListOwner {
    uint8_t unk00[0x20];
    ListNode head;
};

void Scaleform_Render_ContextImpl_EntryTable_FreeEntryPage(ListOwner* owner, HeapRegion* region);

void Scaleform_Render_ContextImpl_EntryTable_FreeEntry(ListOwner* owner, ListNode* node)
{
    ListNode* previous = owner->head.prev;
    ListNode* head = &owner->head;
    node->next = head;
    node->prev = previous;
    head->prev->next = node;
    head->prev = node;

    uintptr_t address = (uintptr_t)node;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    region->lookup->slots[(uint32_t)index] = 0;

    if (--region->count == 0)
        Scaleform_Render_ContextImpl_EntryTable_FreeEntryPage(owner, region);
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryTable_FreeEntry

// @f4 0x14213f900
namespace ns_Scaleform_Render_ContextImpl_Entry_GetContext {
struct Header
{
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Block
{
    uint8_t unknown000[0x10];
    void* unknown010;
};

void* Scaleform_Render_ContextImpl_Entry_GetContext(void* address)
{
    Header* header = (Header*)((uintptr_t)address & 0xfffffffffffff000);
    return ((Block*)header->unknown018)->unknown010;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_GetContext

// @f4 0x14213f910
namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetDataRef {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace ContextImpl {

class EntryData;

class EntryPage
{
    uint8_t unknown000[0x20];
public:
    EntryData** unknown020;
};

class EntryRef
{
public:
    EntryPage* pPage;
    unsigned int Index;

    EntryData*& GetDataRef() const;
};

}
}
}

Scaleform::Render::ContextImpl::EntryData*& Scaleform::Render::ContextImpl::EntryRef::GetDataRef() const
{
    EntryPage* page = pPage;
    uint64_t index = static_cast<uint64_t>(Index);
    return page->unknown020[index + 5];
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetDataRef

// @f4 0x14213f930
namespace ns_Scaleform_Render_DepthUpdateArrayPOD_GetDepthUsed {
struct Obj
{
    char pad[8];
    int f;
};

int Scaleform_Render_DepthUpdateArrayPOD_GetDepthUsed(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_Render_DepthUpdateArrayPOD_GetDepthUsed

// @f4 0x14213f940
namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetDisplaySnapshotPage {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};


void* Scaleform_Render_ContextImpl_EntryRef_GetDisplaySnapshotPage(Object* apArg1)
{
    return apArg1->m0->m28;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetDisplaySnapshotPage

// @f4 0x14213f950
namespace ns_Scaleform_Render_ContextImpl_Entry_PropagateNode_GetEntry {
struct A_14213f950 { char pad[40]; int f; };
A_14213f950* Scaleform_Render_ContextImpl_Entry_PropagateNode_GetEntry(int* p) { return (A_14213f950*)((char*)p - 40); }
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_PropagateNode_GetEntry

// @f4 0x14213f960
namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetEntryPage {
struct Obj
{
    void* f;
    void* Scaleform_Render_ContextImpl_EntryRef_GetEntryPage();
};

void* Obj::Scaleform_Render_ContextImpl_EntryRef_GetEntryPage()
{
    return f;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetEntryPage

// @f4 0x14213f970
namespace ns_Scaleform_List2_GetFirst {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List2_GetFirst();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List2_GetFirst()
{
    return form;
}
}   // namespace ns_Scaleform_List2_GetFirst

// @f4 0x14213f980
namespace ns_Scaleform_List_GetFirst_Render_Context {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_Render_Context();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_Render_Context()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_Render_Context

// @f4 0x14213f990
namespace ns_Scaleform_List_GetFirst_Render_Context_2 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_Render_Context_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_Render_Context_2()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_Render_Context_2

// @f4 0x14213f9a0
namespace ns_Scaleform_List_GetFirst_Render_Context_3 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_Render_Context_3();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_Render_Context_3()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_Render_Context_3

// @f4 0x14213f9b0
namespace ns_Scaleform_List_GetFirst_Render_Context_4 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_Render_Context_4();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_Render_Context_4()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_Render_Context_4

// @f4 0x14213f9c0
namespace ns_Scaleform_List_GetFirst_Render_Context_5 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_Render_Context_5();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_Render_Context_5()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_Render_Context_5

// @f4 0x14213f9d0
namespace ns_Scaleform_List_GetFirst_Render_Context_6 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_Render_Context_6();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_Render_Context_6()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_Render_Context_6

// @f4 0x14213f9e0
namespace ns_Scaleform_List_GetFirst_Render_Context_7 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_Render_Context_7();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_Render_Context_7()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_Render_Context_7

// @f4 0x14213f9f0
namespace ns_Scaleform_Render_PagedItemBuffer_GetFirstPage {
// src: PC_PDB_2019 0x14213f9f0

namespace Scaleform {
namespace Render {
namespace ContextImpl {

struct Entry {
    Entry* pPrev;        // +0x00 (union with pChange)
    Entry* pNext;        // +0x08 (union with RefCount)
    void* pNative;       // +0x10
    void* pRenderer;     // +0x18
    Entry* pParent;      // +0x20
    struct PropagateNode {
        void* unk00;
        void* unk08;
    } PNode;             // +0x28
};

struct EntryListAccessor {
};

} // namespace ContextImpl

class List2 {
public:
    ContextImpl::Entry Root;   // +0x00

    ContextImpl::Entry* GetLast();
};

ContextImpl::Entry* List2::GetLast()
{
    return Root.pPrev;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_PagedItemBuffer_GetFirstPage

// @f4 0x14213fa00
namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetIndex {
struct Obj
{
    char pad[8];
    int f;
};

int Scaleform_Render_ContextImpl_EntryRef_GetIndex(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetIndex

// @f4 0x14213fa10
namespace ns_Scaleform_Render_PagedItemBuffer_Page_GetItem {
// src: PC_PDB_2019 0x14213fa10

namespace Scaleform
{
namespace Render
{
namespace ContextImpl
{
class EntryChange
{
public:
    void* pNode;
    unsigned int ChangeBits;
    unsigned int m_padding;
};

class Entry;
}

template <typename T, int PageSize>
class PagedItemBuffer
{
public:
    struct Page
    {
        Page* pNext;
        unsigned int Count;
        T Items[PageSize];

        T& GetItem(unsigned int index) { return Items[index]; }
    };
};
}
}

template class Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63>;
}   // namespace ns_Scaleform_Render_PagedItemBuffer_Page_GetItem

// @f4 0x14213fa20
namespace ns_Scaleform_List2_GetLast {
struct Obj
{
    void* f;
    void* Scaleform_List2_GetLast();
};

void* Obj::Scaleform_List2_GetLast()
{
    return f;
}
}   // namespace ns_Scaleform_List2_GetLast

// @f4 0x14213fa30
namespace ns_Scaleform_List_GetLast_Render_Context {
struct Obj
{
    void* f;
    void* Scaleform_List_GetLast_Render_Context();
};

void* Obj::Scaleform_List_GetLast_Render_Context()
{
    return f;
}
}   // namespace ns_Scaleform_List_GetLast_Render_Context

// @f4 0x14213fa40
namespace ns_Scaleform_Render_ContextImpl_Entry_GetNative {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t Scaleform_Render_ContextImpl_Entry_GetNative(UnkObject* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_GetNative

// @f4 0x14213fa50
namespace ns_Scaleform_List2_GetNext_Render_Context {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List2_GetNext_Render_Context();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List2_GetNext_Render_Context()
{
    return form;
}
}   // namespace ns_Scaleform_List2_GetNext_Render_Context

// @f4 0x14213fa60
namespace ns_Scaleform_List2_GetNext_Render_Context_2 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List2_GetNext_Render_Context_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List2_GetNext_Render_Context_2()
{
    return form;
}
}   // namespace ns_Scaleform_List2_GetNext_Render_Context_2

// @f4 0x14213fa70
namespace ns_Scaleform_List_GetNext_Scaleform_Render_ContextImpl_SnapshotPage {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetNext_Scaleform_Render_ContextImpl_SnapshotPage();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetNext_Scaleform_Render_ContextImpl_SnapshotPage()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetNext_Scaleform_Render_ContextImpl_SnapshotPage

// @f4 0x14213fa80
namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_GetNext_Render_Context {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_ContextImpl_EntryListAccessor_GetNext_Render_Context();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_ContextImpl_EntryListAccessor_GetNext_Render_Context()
{
    return form;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_GetNext_Render_Context

// @f4 0x14213fa90
namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_GetNext_Render_Context_2 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_ContextImpl_EntryListAccessor_GetNext_Render_Context_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_ContextImpl_EntryListAccessor_GetNext_Render_Context_2()
{
    return form;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_GetNext_Render_Context_2

// @f4 0x14213faa0
namespace ns_Scaleform_List2_GetPrev {
struct Obj
{
    void* f;
};

void* Scaleform_List2_GetPrev(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_List2_GetPrev

// @f4 0x14213fab0
namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_GetPrev {
struct Obj
{
    void* f;
};

void* Scaleform_Render_ContextImpl_EntryListAccessor_GetPrev(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_GetPrev

// @f4 0x14213fac0
namespace ns_Scaleform_Render_ContextImpl_Entry_GetRenderDataClean {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

class TreeCacheNode;

class ContextImpl
{
public:
    class Entry
    {
    public:
        TreeCacheNode* GetRenderDataClean(void) const;
    };
};

}

}

Scaleform::Render::TreeCacheNode* Scaleform_Render_ContextImpl_Entry_GetRenderDataClean(const Scaleform::Render::ContextImpl::Entry* object)
{
    struct EntryData
    {
        uint8_t unknown000[0x18];
        Scaleform::Render::TreeCacheNode* renderDataClean;
    };
    const EntryData* data = (const EntryData*)object;
    return data->renderDataClean != (Scaleform::Render::TreeCacheNode*)0xbad ? data->renderDataClean : nullptr;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_GetRenderDataClean

// @f4 0x14213fad0
namespace ns_Scaleform_Render_ContextImpl_RTHandle_GetRenderEntry {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
};


void* Scaleform_Render_ContextImpl_RTHandle_GetRenderEntry(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        if (apArg1->m0->m28 == 1)
        {
            return apArg1->m0->m30;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_GetRenderEntry

// @f4 0x14213faf0
namespace ns_Scaleform_Render_PagedItemBuffer_Page_GetSize_Render_Context {
struct Obj
{
    char pad[8];
    int f;
    int Scaleform_Render_PagedItemBuffer_Page_GetSize_Render_Context();
};

int Obj::Scaleform_Render_PagedItemBuffer_Page_GetSize_Render_Context()
{
    return f;
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_Page_GetSize_Render_Context

// @f4 0x14213fb00
namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetSnapshot {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


void* Scaleform_Render_ContextImpl_EntryRef_GetSnapshot(Object* apArg1)
{
    return apArg1->m0->m18;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetSnapshot

// @f4 0x14213fb10
namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetSnapshotPage {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* Scaleform_Render_ContextImpl_EntryRef_GetSnapshotPage(Object* apArg1)
{
    return apArg1->m0->m20;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetSnapshotPage

// @f4 0x14213fb20
namespace ns_Scaleform_Render_ContextImpl_Context_HasChanges {
struct Item
{
    uint64_t unk00;
    uint32_t value;
};

struct ListNode
{
    void* unk00;
    ListNode* next;
};

struct SubObject
{
    uint8_t unk00[0x28];
    Item* item;
    uint8_t unk30[0x20];
    ListNode list;
};

struct Owner
{
    uint8_t unk00[0x93];
    volatile uint8_t flag;
    uint8_t unk94[0x34];
    SubObject* sub;
};

__forceinline bool Cond_1(Item*& item)
{
    return item != 0 && item->value != 0;
}

bool Scaleform_Render_ContextImpl_Context_HasChanges(Owner* owner)
{
    SubObject* sub = owner->sub;

    Item* item = sub->item;
    if (Cond_1(item))
        goto isTrue;

    ListNode* node = &sub->list;
    if (node->next != node)
        goto isTrue;

    if (owner->flag == 0)
        return false;

isTrue:
    return true;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_HasChanges

// @f4 0x14213fb50
namespace ns_Scaleform_Render_ContextImpl_Entry_Init {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
};

void Scaleform_Render_ContextImpl_Entry_Init(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m8 = (void*)1;
    apArg1->m10 = apArg2;
    (&apArg1->m18)[0] = 0;
    apArg1->m20 = 0;
    apArg1->m0 = apArg3;
    apArg1->m30 = 0;
    apArg1->m28 = 0;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_Init

// @f4 0x14213fb80
namespace ns_Scaleform_Render_ContextImpl_EntryRef_IsDestroyed {
// src: PC_PDB_2019 0x14213fb80
// Scaleform::Render::ContextImpl::EntryRef::IsDestroyed

namespace Scaleform { namespace Render {

class EntryPage;

class ContextImpl
{
public:
    class EntryRef
    {
    public:
        bool IsDestroyed() const;

    private:
        EntryPage* pPage;       // 0x00
        unsigned int Index;     // 0x08
    };
};

// One eight-byte entry of a page's table; the destroyed bit is the low bit.
struct EntryInfo
{
    unsigned char m_isDestroyed : 1;
    unsigned char m_reserved : 7;
    unsigned char m_payload[7];
};

// The table itself starts with a 0x28-byte header, then the entries.
struct EntryTable
{
    unsigned char m_header[0x28];
    EntryInfo m_entries[1];
};

class EntryPage
{
public:
    unsigned char m_state[0x20];        // 0x00
    EntryTable* m_table;                // 0x20
};

} } // namespace Scaleform::Render

bool Scaleform::Render::ContextImpl::EntryRef::IsDestroyed() const
{
    return pPage->m_table->m_entries[Index].m_isDestroyed;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_IsDestroyed

// @f4 0x14213fba0
namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_IsDestroyed {
namespace Scaleform
{
namespace Render
{
namespace ContextImpl
{

class EntryData;
struct EntryPage;

template <class T>
class ListNode
{
public:
    T* pPrev;
    T* pNext;
};

enum
{
    PageEntryCount = 72
};

// SnapshotPage holds a table of EntryData pointers for its associated
// EntryPage; the low bit of a slot marks the entry as destroyed.
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage* pEntryPage;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    EntryData* pData[PageEntryCount];

    bool IsDestroyed(unsigned index) const;
};

// src: PC_PDB_2019 0x14213fba0
bool SnapshotPage::IsDestroyed(unsigned index) const
{
    return *((uintptr_t*)(void*)&pData[index]) & 1;
}

}
}
}
}   // namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_IsDestroyed

// @f4 0x14213fbb0
namespace ns_Scaleform_List2_IsEmpty {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_List2_IsEmpty(Object* apArg1)
{
    return ((void*)apArg1->m8 == (void*)apArg1);
}
}   // namespace ns_Scaleform_List2_IsEmpty

// @f4 0x14213fbc0
namespace ns_Scaleform_List_IsEmpty_Render_Context {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_List_IsEmpty_Render_Context(Object* apArg1)
{
    return ((void*)apArg1->m8 == (void*)apArg1);
}
}   // namespace ns_Scaleform_List_IsEmpty_Render_Context

// @f4 0x14213fbd0
namespace ns_Scaleform_List_IsEmpty_Render_Context_2 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct NodeOwner;

struct HandleData
{
    uint8_t unknown000[0x10];
};

struct ListNodeHandleData
{
    ListNodeHandleData* next;
    NodeOwner* prev;
    HandleData value;
};

struct List
{
    ListNodeHandleData root;
};

struct ListPrefix
{
    uint8_t unknown000[0x10];
};

struct NodeOwner : ListPrefix, List
{
};

bool Scaleform_List_IsEmpty_Render_Context_2(const List* list)
{
    const NodeOwner* owner = static_cast<const NodeOwner*>(list);
    return list->root.prev == owner;
}
}   // namespace ns_Scaleform_List_IsEmpty_Render_Context_2

// @f4 0x14213fbf0
namespace ns_Scaleform_List_IsEmpty_Render_Context_3 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_List_IsEmpty_Render_Context_3(Object* apArg1)
{
    return ((void*)apArg1->m8 == (void*)apArg1);
}
}   // namespace ns_Scaleform_List_IsEmpty_Render_Context_3

// @f4 0x14213fc00
namespace ns_Scaleform_List_IsEmpty_Render_Context_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_List_IsEmpty_Render_Context_4(Object* apArg1)
{
    return ((void*)apArg1->m8 == (void*)apArg1);
}
}   // namespace ns_Scaleform_List_IsEmpty_Render_Context_4

// @f4 0x14213fc10
namespace ns_Scaleform_List_IsEmpty_Render_Context_5 {
// Scaleform_List_IsEmpty_Render_Context_5: 21 bytes.
// A node of an intrusive list keeps a back pointer to the owner record that sits immediately before it in
// memory; the check answers whether that back pointer is the owner, which is null for the list head. The
// comparison itself is unconditional, as the original is.

// The owner record an intrusive node hangs off.
struct Owner
{
    char m_kFields[0x08];
};

struct Node
{
    char m_kHead[0x08];  // +0x00
    void* m_pBack;       // +0x08
};

bool Scaleform_List_IsEmpty_Render_Context_5(Node* apNode)
{
    void* const pOwner = (apNode != 0) ? (void*)((Owner*)apNode - 1) : 0;

    return apNode->m_pBack == pOwner;
}
}   // namespace ns_Scaleform_List_IsEmpty_Render_Context_5

// @f4 0x14213fc30
namespace ns_Scaleform_Render_PagedItemBuffer_IsEmpty {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Page
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

struct PagedItemBuffer
{
    Page* pPages;
    Page* pLast;
};

bool Scaleform_Render_PagedItemBuffer_IsEmpty(const PagedItemBuffer* object)
{
    Page* pPages = object->pPages;
    if (pPages == nullptr || pPages->unknown008 == 0)
        return true;
    return false;
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_IsEmpty

// @f4 0x14213fc50
namespace ns_Scaleform_Render_ContextImpl_EntryChange_IsNewNode {
// One flag of the object state word at 0x08: this accessor reads only the
// highest bit of the word.
class FlaggedObject
{
public:
    void* pUnknown;               // 0x00
    unsigned int Settings : 31;   // 0x08
    unsigned int HighBit : 1;     // bit 31 of the word at 0x08
};

// src: unknown (this address has no name in the shared symbol map)
bool Scaleform_Render_ContextImpl_EntryChange_IsNewNode(FlaggedObject* pObject)
{
    return pObject->HighBit;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryChange_IsNewNode

// @f4 0x14213fc60
namespace ns_Scaleform_List2_IsNull {
// src: PC_PDB_2019 0x14213fc60
// Scaleform::List2<Scaleform::Render::ContextImpl::Entry,
//                  Scaleform::Render::ContextImpl::EntryListAccessor>::IsNull
// The list object is its own sentinel node, so "null" means "the list itself".

namespace Scaleform
{
namespace Render
{

class ContextImpl
{
public:
	// One node of an entry list.
	class Entry
	{
	public:
		char m_links[56];
	};

	// Intrusive list accessors for the entry links.
	struct EntryListAccessor
	{
	};
};

}   // namespace Render
}   // namespace Scaleform

namespace Scaleform
{

template <class T, class Accessor>
class List2 : public T
{
public:
	bool IsNull(const T* p) const;
};

template <class T, class Accessor>
bool List2<T, Accessor>::IsNull(const T* p) const
{
	return p == this;
}

}   // namespace Scaleform

template class Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>;
}   // namespace ns_Scaleform_List2_IsNull

// @f4 0x14213fc70
namespace ns_Scaleform_List_IsNull_Scaleform_Render_ContextImpl_RenderNotify_ContextNode {
// src: PC_PDB_2019 0x14213fc70
//
// Scaleform::List::IsNull: a node pointer names the list's root when it points
// at the list header itself, which is where the root node sits.

namespace Scaleform
{
// One link of a list: the node before it and the node after it.
template <class T>
class ListNode
{
public:
	ListNode<T>* pNext;   // +0
	ListNode<T>* pPrev;   // +8
};

namespace Render
{
namespace ContextImpl
{
struct EntryPageBase
{
};

struct EntryPage : EntryPageBase
{
};
}
}

// The intrusive list: the root node comes first.
template <class T, class U>
class List
{
public:
	bool IsNull(const T* p) const
	{
		return p == (const T*)&Root;
	}

	ListNode<U> Root;   // +0
};

// The unit instantiates the list for the render context's pages.
template class List<Render::ContextImpl::EntryPage, Render::ContextImpl::EntryPageBase>;
}
}   // namespace ns_Scaleform_List_IsNull_Scaleform_Render_ContextImpl_RenderNotify_ContextNode

// @f4 0x14213fc80
namespace ns_Scaleform_List_IsNull_Scaleform_Render_ContextImpl_EntryPage {
// src: PC_PDB_2019 0x14213fc80

namespace Scaleform
{
    template <class T>
    class ListNode
    {
    public:
        ListNode* pNext;
        ListNode* pPrev;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            struct EntryPageBase;
            struct EntryPage;
        }
    }

    template <class C, class B>
    class List
    {
    public:
        ListNode<B> Root;

        bool IsNull(const C* p) const;
    };

    template <class C, class B>
    bool List<C, B>::IsNull(const C* p) const
    {
        return p == (const C*)&Root;
    }
}

namespace Scaleform
{
    namespace Render
    {
        namespace ContextImpl
        {
            struct EntryPageBase : public Scaleform::ListNode<EntryPageBase>
            {
            };

            struct EntryPage : public EntryPageBase
            {
            };
        }
    }
}

template bool Scaleform::List<Scaleform::Render::ContextImpl::EntryPage,
                              Scaleform::Render::ContextImpl::EntryPageBase>::IsNull(
    const Scaleform::Render::ContextImpl::EntryPage* p) const;
}   // namespace ns_Scaleform_List_IsNull_Scaleform_Render_ContextImpl_EntryPage

// @f4 0x14213fc90
namespace ns_Scaleform_List_IsNull_Scaleform_Render_ContextImpl_RTHandle_HandleData {
struct ContextCaptureNotify;

bool Scaleform_List_IsNull_Scaleform_Render_ContextImpl_RTHandle_HandleData(void* pThis, const ContextCaptureNotify* p)
{
    return p == (pThis ? (const ContextCaptureNotify*)((const char*)pThis - 0x10) : 0);
}
}   // namespace ns_Scaleform_List_IsNull_Scaleform_Render_ContextImpl_RTHandle_HandleData

// @f4 0x14213fcb0
namespace ns_Scaleform_List_IsNull_Scaleform_Render_ContextImpl_Entry_PropagateNode {
// src: PC_PDB_2019 0x14213fcb0

namespace Scaleform {

template <class T>
class ListNode
{
public:
    ListNode* pPrev;
    ListNode* pNext;
    T*        pValue;
};

template <class T, class B>
class List
{
public:
    ListNode<B> Root;

    bool IsNull(const T* p) const;
};

namespace Render {
namespace ContextImpl {

struct EntryPageBase
{
    char BaseData[56];
};

struct EntryPage : EntryPageBase
{
    char Entries[4032];
};

} // namespace ContextImpl
} // namespace Render

template <class T, class B>
bool List<T, B>::IsNull(const T* p) const
{
    return p == reinterpret_cast<const T*>(&Root);
}

template bool List<Render::ContextImpl::EntryPage, Render::ContextImpl::EntryPageBase>::IsNull(
    const Render::ContextImpl::EntryPage* p) const;

} // namespace Scaleform
}   // namespace ns_Scaleform_List_IsNull_Scaleform_Render_ContextImpl_Entry_PropagateNode

// @f4 0x14213fcc0
namespace ns_Scaleform_List_IsNull_Scaleform_Render_ContextImpl_SnapshotPage {
// src: PC_PDB_2019 0x14213fcc0

namespace Scaleform
{
    template <class T>
    class ListNode
    {
    public:
        ListNode* pNext;
        ListNode* pPrev;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            struct SnapshotPage;
        }
    }

    template <class C, class B>
    class List
    {
    public:
        ListNode<B> Root;

        bool IsNull(const C* p) const;
    };

    template <class C, class B>
    bool List<C, B>::IsNull(const C* p) const
    {
        return p == (const C*)&Root;
    }
}

namespace Scaleform
{
    namespace Render
    {
        namespace ContextImpl
        {
            struct SnapshotPage : public Scaleform::ListNode<SnapshotPage>
            {
            };
        }
    }
}

template bool Scaleform::List<Scaleform::Render::ContextImpl::SnapshotPage,
                              Scaleform::Render::ContextImpl::SnapshotPage>::IsNull(
    const Scaleform::Render::ContextImpl::SnapshotPage* p) const;
}   // namespace ns_Scaleform_List_IsNull_Scaleform_Render_ContextImpl_SnapshotPage

// @f4 0x14213fcd0
namespace ns_Scaleform_List_IsNull_Scaleform_Render_ContextImpl_ContextCaptureNotify {
// src: PC_PDB_2019 0x14213fcd0

struct MovieDefRootNode
{
    void* m_pValue; // 0x00
};

// A list node wrapper: the node it wraps sits just before the list object.
class List
{
public:
    bool IsNull(MovieDefRootNode const* pNode) const;
};

// Whether the given node is the one this list object carries.
bool List::IsNull(MovieDefRootNode const* pNode) const
{
    return pNode == (this ? reinterpret_cast<MovieDefRootNode const*>(this) - 1 : 0);
}
}   // namespace ns_Scaleform_List_IsNull_Scaleform_Render_ContextImpl_ContextCaptureNotify

// @f4 0x14213fcf0
namespace ns_Scaleform_Render_ContextImpl_Context_IsShutdownComplete {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ShutdownRequested (Render/Render_Context.h:841).
// src: PC_PDB_2019 0x14213fcf0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
class MemoryHeap;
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
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
typedef void* ThreadId;
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class TreeCacheNode;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class EntryChange;
class Context;
class RenderNotify;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
public:
    Lock     LockObject;
};
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
};
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
struct EntryPage : public EntryPageBase
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
class Context
{
public:
    bool    IsShutdownComplete() const;
private:
    Lock*    getLock() const { return &pCaptureLock->LockObject; }
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    bool            NextCaptureCalledInFrame;
    bool   CaptureCalled;
    bool   DIChangesRequired;
    volatile bool   ShutdownRequested;
};
}}}
namespace Scaleform { namespace Render { namespace ContextImpl {
bool Context::IsShutdownComplete() const
{
    Lock::Locker scopeLock(getLock());
    return ShutdownRequested && (pRenderer == 0);
}
}}}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_IsShutdownComplete

// @f4 0x14213fd50
namespace ns_Scaleform_Render_DepthUpdateArrayPOD_Link {
// src: PC_PDB_2019 0x14213fd50
namespace Scaleform { namespace Render {

namespace ContextImpl { class Entry { public: struct PropagateNode { void* pPrev; void* pNext; }; }; }

template <class T> class DepthUpdateArrayPOD
{
public:
    void Link(unsigned int index, T* pnext, T val);
private:
    bool grow(unsigned int size);
public:
    T* pData;
    unsigned int Size;
    unsigned int Reserved;
};

template <class T>
void DepthUpdateArrayPOD<T>::Link(unsigned int index, T* pnext, T val)
{
    if (index >= Reserved && !grow(index + 1))
        return;
    *pnext = pData[index];
    pData[index] = val;
    if (Size < index + 1)
        Size = index + 1;
}

template void DepthUpdateArrayPOD<ContextImpl::Entry::PropagateNode*>::Link(unsigned int, ContextImpl::Entry::PropagateNode**, ContextImpl::Entry::PropagateNode*);

} }
}   // namespace ns_Scaleform_Render_DepthUpdateArrayPOD_Link

// @f4 0x14213fdd0
namespace ns_Scaleform_Render_ContextImpl_Snapshot_Merge {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp, Snapshot::Merge
// src: PC_PDB_2019 0x14213fdd0

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

namespace Scaleform {

typedef unsigned __int64 UPInt;

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker {
    public:
        Lock* pLock;
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

template<class T> struct ListNode {
    T* pPrev;
    T* pNext;
};

template<class T, class B = T> class List {
public:
    ListNode<B> Root;
    T* GetFirst() const { return (T*)Root.pNext; }
    T* GetNext(const T* p) const { return (T*)p->pNext; }
    bool IsNull(const T* p) const { return (p == (const T*)&Root); }
    bool IsEmpty() const { return Root.pNext == (const T*)&Root; }
    T* GetLast() const { return (T*)Root.pPrev; }
    void Clear() { Root.pNext = Root.pPrev = (T*)&Root; }
    void PushListToFront(List<T, B>& src)
    {
        if (!src.IsEmpty())
        {
            T* pfirst = src.GetFirst();
            T* plast = src.GetLast();
            src.Clear();
            plast->pNext = Root.pNext;
            pfirst->pPrev = (T*)&Root;
            Root.pNext->pPrev = plast;
            Root.pNext = pfirst;
        }
    }
    void PushBack(T* p)
    {
        p->pPrev = Root.pPrev;
        p->pNext = (T*)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev = p;
    }
};

class MemoryHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(unsigned __int64 size, void* info);
};

class GlobalHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* v0a();
    virtual void* v0b();
    virtual void* v0c();
    virtual void* v0d();
    virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, void* info);
};

namespace Render {
namespace ContextImpl {

class Context;
class Entry;
class EntryData;
struct SnapshotPage;
struct EntryPage;
class Snapshot;
class RenderNotify;

}}}

extern Scaleform::GlobalHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render { namespace ContextImpl {

class EntryData {
public:
    virtual ~EntryData();
    virtual void ConstructCopy();
    virtual void CopyTo(void* pdest) const;
    virtual void ReleaseNodes() const;
    virtual void Destroy();
};

class EntryChange;

class Entry {
public:
    union { Entry* pPrev; EntryChange* pChange; };
    union { Entry* pNext; UPInt RefCount; };
    EntryData* pNative;
    void* pRenderer;
    Entry* pParent;
    void* PNode[2];

    EntryChange* GetChange() const { return pChange; }
    void SetChange(EntryChange* p) { pChange = p; }
    EntryData* GetNative() const { return (EntryData*)(((UPInt)pNative) & ~UPInt(1)); }
};

struct List2 {
    Entry Root;
    bool IsEmpty() const { return Root.pNext == &Root; }
    Entry* GetFirst() const { return Root.pNext; }
    Entry* GetLast() const { return Root.pPrev; }
    void Clear() { Root.pNext = Root.pPrev = &Root; }
    void PushListToFront(List2& src)
    {
        if (!src.IsEmpty())
        {
            Entry* pfirst = src.GetFirst();
            Entry* plast = src.GetLast();
            src.Clear();
            plast->pNext = Root.pNext;
            pfirst->pPrev = &Root;
            Root.pNext->pPrev = plast;
            Root.pNext = pfirst;
        }
    }
};

enum { Change_Context_NewNode = 0x80000000 };

class EntryChange {
public:
    Entry* pNode;
    union {
        unsigned ChangeBits;
        EntryChange* pNextFreeNode;
    };
    bool IsNewNode() const { return (ChangeBits & Change_Context_NewNode) != 0; }
};

enum { PageEntryCount = 72 };

struct SnapshotPage : public ListNode<SnapshotPage> {
    EntryPage* pEntryPage;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    EntryData* pData[PageEntryCount];

    bool IsDestroyed(unsigned index) const { return *((UPInt*)(void*)&pData[index]) & 1; }
    void SetData_KeepDestroyedBit(unsigned index, EntryData* arg)
    { pData[index] = (EntryData*)(((UPInt)arg & ~(UPInt)1) | (((UPInt)pData[index]) & 1)); }
    EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

struct EntryPage : public ListNode<EntryPage> {
    unsigned UseCount;
    Snapshot* pSnapshot;
    SnapshotPage* pSnapshotPage;
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[PageEntryCount];
};

class EntryRef {
    EntryPage* pPage;
    unsigned Index;
public:
    EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryPage* GetEntryPage() const { return pPage; }
    unsigned GetIndex() const { return Index; }
    SnapshotPage* GetSnapshotPage() const { return pPage->pSnapshotPage; }
    EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }
    EntryData* GetCleanData() const { return pPage->pSnapshotPage->GetCleanData(Index); }
    void SetData_KeepDestroyedBit(EntryData* arg) { pPage->pSnapshotPage->SetData_KeepDestroyedBit(Index, arg); }
    bool IsDestroyed() const { return pPage->pSnapshotPage->IsDestroyed(Index); }
};

template<class C, int ItemsPerPage> class PagedItemBuffer {
public:
    struct Page {
        Page* pNext;
        unsigned Count;
        C Items[ItemsPerPage];
        Page* GetNextPage() const { return pNext; }
        unsigned GetSize() const { return Count; }
        C& GetItem(unsigned index) { return Items[index]; }
    };
private:
    Page* pPages;
    Page* pLast;

    void ensureCountAvailable(unsigned count)
    {
        if (!pLast)
        {
            pLast = pPages = (Page*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(Page), 0);
            pLast->pNext = 0;
            pLast->Count = 0;
        }
        else if ((pLast->Count + count) > ItemsPerPage)
        {
            Page* plast = pLast;
            pLast = (Page*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(Page), 0);
            plast->pNext = pLast;
            pLast->pNext = 0;
            pLast->Count = 0;
        }
    }
public:
    Page* GetFirstPage() const { return pPages; }
    C* AddItem()
    {
        ensureCountAvailable(1);
        C* pitem = &pLast->Items[pLast->Count];
        pLast->Count++;
        return pitem;
    }
};

typedef PagedItemBuffer<EntryChange, (0x400 - 16) / sizeof(EntryChange)> ChangeBuffer;

class HeapNode : public ListNode<HeapNode> {};

class Snapshot : public ListNode<Snapshot> {
public:
    Context* pContext;
    List<SnapshotPage> SnapshotPages;
    ChangeBuffer Changes;
    EntryChange* pFreeChangeNodes;
    List<Entry> PropagateEntrys;
    List2 DestroyedNodes;
    bool ForceUpdateImagesFlag;
    List<HeapNode> Heaps;

    EntryChange* AddChangeItem(Entry* pentry, unsigned changeBits);
    void Merge(Snapshot* pold);
};

EntryChange* Snapshot::AddChangeItem(Entry* pentry, unsigned changeBits)
{
    EntryChange* pnode;

    if (pFreeChangeNodes)
    {
        pnode = pFreeChangeNodes;
        pFreeChangeNodes = pFreeChangeNodes->pNextFreeNode;
    }
    else
    {
        pnode = Changes.AddItem();
    }

    pnode->pNode = pentry;
    pnode->ChangeBits = changeBits;
    return pnode;
}

void Snapshot::Merge(Snapshot* pold)
{
    ChangeBuffer::Page* poldPage = pold->Changes.GetFirstPage();
    while (poldPage)
    {
        unsigned iitem;
        for (iitem = 0; iitem < poldPage->GetSize(); iitem++)
        {
            EntryChange& change = poldPage->GetItem(iitem);
            if (!change.pNode)
                continue;

            EntryRef entryRef(change.pNode);
            SnapshotPage* poldSSPage = entryRef.GetSnapshotPage()->pOlderSnapshotPage;
            EntryData* oldEntryData = poldSSPage->pData[entryRef.GetIndex()];

            if (entryRef.GetData() != oldEntryData)
            {
                if (!change.IsNewNode())
                {
                    if (entryRef.GetCleanData() == oldEntryData)
                    {
                        oldEntryData->CopyTo(change.pNode->GetNative());
                        entryRef.SetData_KeepDestroyedBit(change.pNode->GetNative());
                    }
                    oldEntryData->Destroy();
                }

                if (change.pNode->GetChange() && !entryRef.IsDestroyed())
                {
                    change.pNode->GetChange()->ChangeBits |=
                        (change.ChangeBits & ~Change_Context_NewNode);
                }
            }
            else
            {
                AddChangeItem(change.pNode, change.ChangeBits);
            }
        }
        poldPage = poldPage->pNext;
    }

    if (pold->ForceUpdateImagesFlag)
        ForceUpdateImagesFlag = pold->ForceUpdateImagesFlag;

    DestroyedNodes.PushListToFront(pold->DestroyedNodes);
    Heaps.PushListToFront(pold->Heaps);
}

}}}
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_Merge
