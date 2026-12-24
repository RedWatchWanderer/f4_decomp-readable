// Functions of Scaleform/render/Render_DrawableImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1422d0be0
namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Scaleform_Ptr_Scaleform_Render_ImageBase {
struct RefObject {
    virtual void unk00();
    virtual void unk08();
};

struct Source {
    RefObject* ref;
};

struct Holder {
    RefObject* ref;
};

Holder* Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Scaleform_Ptr_Scaleform_Render_ImageBase(Holder* holder, Source* source)
{
    RefObject* previous = source->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = source->ref;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Scaleform_Ptr_Scaleform_Render_ImageBase

// @f4 0x1422d0c50
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_ApplyFilter {
namespace Scaleform {
namespace Render {

class Lock;

struct DICommand_SourceRect_2d0c50
{
    uint8_t pad00[0x30];
};

struct Filter;

template <class T>
struct Ptr_2d0c50
{
    T* pV;
};

struct DICommand_ApplyFilter
{
    DICommand_SourceRect_2d0c50 base;
    uint8_t pad30[0x18];
    Ptr_2d0c50<Filter> pFilter;
};

class DICommandQueue
{
public:
    bool AddCommand(const DICommand_ApplyFilter& src) throw();

private:
    uint8_t pad00[0x70];
    Lock* QueueLock;
    uint8_t pad78[0x68];
};

}
}

extern "C" void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* queue, unsigned int size, void* lock) throw();
extern "C" void Scaleform_Render_DICommand_SourceRect_ctor_Scaleform_Render_DICommand_SourceRect(void* command, const void* src) throw();
extern "C" void Scaleform_RefCountImpl_AddRef(void* obj) throw();

extern char Scaleform_Render_DICommand_ApplyFilter_vftable;

// src: PC_PDB_2019 0x1422d0c50
bool Scaleform::Render::DICommandQueue::AddCommand(const Scaleform::Render::DICommand_ApplyFilter& src) throw()
{
    void* command = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x38, &QueueLock);
    if (command != 0) {
        Scaleform_Render_DICommand_SourceRect_ctor_Scaleform_Render_DICommand_SourceRect(command, &src);
        *(void**)command = &Scaleform_Render_DICommand_ApplyFilter_vftable;
        void* filter = *(void**)((uint8_t*)&src + 0x30);
        if (filter != 0) {
            Scaleform_RefCountImpl_AddRef(filter);
        }
        *(void**)((uint8_t*)command + 0x30) = *(void**)((uint8_t*)&src + 0x30);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_ApplyFilter

// @f4 0x1422d0cc0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_Clear {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char Scaleform_Render_DICommand_vftable[];   // src: reasoned
extern char Scaleform_Render_DICommand_Clear_vftable[];   // src: reasoned

struct DICommand_Clear {
    void* vtbl;
    RefObj* pTexture; unsigned FillColor;
    DICommand_Clear(const DICommand_Clear& src) throw()
    {
        vtbl = Scaleform_Render_DICommand_vftable;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = Scaleform_Render_DICommand_Clear_vftable;
        FillColor = src.FillColor;
    }
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0cc0
bool Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_Clear(Render::DICommandQueue* queue, const Render::DICommand_Clear& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_Clear), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_Clear(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_Clear

// @f4 0x1422d0d40
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_Compare {
// Stand-ins for the render module's own headers: the layouts this function depends on.
// src: PC_PDB_2019 (class layouts from the symbols of the 2019 development build)

namespace Scaleform {

// The platform mutex the queue guards its command sets with.
class Mutex
{
public:
    Mutex();
    ~Mutex();
    void DoLock();
    void Unlock();
private:
    void*    OSMutex[5];
};

class WaitCondition
{
public:
    WaitCondition();
    ~WaitCondition();
    void Wait();
    void NotifyAll();
private:
    void*    Handle;
};

// A lock that keeps its own mutex, for the fine-grained guards around the queue's page list.
class Lock
{
public:
    Lock();
    ~Lock();
    void DoLock();
    void Unlock();
private:
    Mutex    MutexObject;
    unsigned int  LockCount;
    unsigned int  ThreadId;
    void*    pContext;
    void*    pEvent;
};

template<class T>
class ListNode
{
public:
    ListNode*   pPrev;
    ListNode*   pNext;
};

// The reference count every render object starts with.
template<class T, int StatType = 2>
class RefCountBase
{
public:
    RefCountBase();
    virtual ~RefCountBase();
    void AddRef();
    void Release();
private:
    int     RefCount;
};

namespace Render {

class DICommandSet;
class ThreadCommandQueue;

class DrawableImage
{
public:
    virtual void Release();
    virtual void AddRef();
};

template<class T> class Rect  { public: T x1, y1, x2, y2; };
template<class T> class Point { public: T x, y; };

// A counted pointer: taking it on adds a reference to the object it points at.
template<class T>
class Ptr
{
public:
    Ptr() {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
        return *this;
    }
    T* GetPtr() const { return pObject; }
private:
    T*      pObject;
};

// The virtual table the render module publishes for a compare command.
extern const void* const Scaleform_Render_DICommand_Compare_vftable[];

// A queued image command: its virtual table, the images and the rectangle it reads.
struct DICommand_SourceRect
{
    DICommand_SourceRect(const DICommand_SourceRect& src);

    const void* const*   pVftable;              // 0x00
    Ptr<DrawableImage>   pSourceImage1;         // 0x08
    Ptr<DrawableImage>   pSourceImage2;         // 0x10
    Rect<int>            SourceRect;            // 0x18
    Point<int>           SourcePoint;           // 0x28
};

// Compares two images against each other and writes the result into the destination.
struct DICommand_Compare : public DICommand_SourceRect
{
    DICommand_Compare(const DICommand_Compare& src) throw()
        : DICommand_SourceRect(src)
    {
        pVftable = Scaleform_Render_DICommand_Compare_vftable;
        pImageCompare1 = src.pImageCompare1;
    }

    Ptr<DrawableImage>   pImageCompare1;        // 0x30
};

class DICommandQueue : public RefCountBase<DICommandQueue>, public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand(const C& src);

protected:
    void* allocCommandFromPage(unsigned int size, Lock* plock);

private:
    Mutex                CommandSetMutex;          // 0x20
    WaitCondition        CommandSetWC;             // 0x48
    DICommandSet*        pRTCommands;              // 0x50
    Ptr<DrawableImage>   pCPUModifiedImageList;    // 0x58
    Ptr<DrawableImage>   pGPUModifiedImageList;    // 0x60
    ThreadCommandQueue*  pRTCommandQueue;          // 0x68
public:
    Lock                 QueueLock;                // 0x70
};

// Allocates room for one more command in the current page of the queue and copies the given
// command into it. The page is owned by the queue, so the command is built in place and nothing
// is freed when the queue runs dry.
// src: PC_PDB_2019 0x1422d0d40
template<class C>
bool DICommandQueue::AddCommand(const C& src)
{
    C* pcmd = (C*)allocCommandFromPage(sizeof(C), &QueueLock);
    if (pcmd)
    {
        new (pcmd) C(src);
        return true;
    }
    return false;
}

template bool DICommandQueue::AddCommand<DICommand_Compare>(const DICommand_Compare& src);

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_Compare

// @f4 0x1422d0db0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_CopyChannel {
struct AllocContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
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
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t value1;
    uint32_t value2;
};

struct Result
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t value1;
    uint32_t value2;
};

extern uint8_t Scaleform_Render_DICommand_CopyChannel_vftable;
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, uint32_t, void*);
void Scaleform_Render_DICommand_SourceRect_ctor_Scaleform_Render_DICommand_SourceRect(Result* result, Source* source);

bool Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_CopyChannel(AllocContext* context, Source* source)
{
    Result* result = reinterpret_cast<Result*>(Scaleform_Render_DICommandQueue_allocCommandFromPage(context, 0x38, &context->unk70));
    if (result != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_Scaleform_Render_DICommand_SourceRect(result, source);
        result->vtable = &Scaleform_Render_DICommand_CopyChannel_vftable;
        result->value1 = source->value1;
        result->value2 = source->value2;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_CopyChannel

// @f4 0x1422d0e20
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_CreateTexture {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char Scaleform_Render_DICommand_vftable[];   // src: reasoned
extern char Scaleform_Render_DICommand_CreateTexture_vftable[];   // src: reasoned

struct DICommand_CreateTexture {
    void* vtbl;
    RefObj* pTexture;
    DICommand_CreateTexture(const DICommand_CreateTexture& src) throw()
    {
        vtbl = Scaleform_Render_DICommand_vftable;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = Scaleform_Render_DICommand_CreateTexture_vftable;
    }
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0e20
bool Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_CreateTexture(Render::DICommandQueue* queue, const Render::DICommand_CreateTexture& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_CreateTexture), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_CreateTexture(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_CreateTexture

// @f4 0x1422d0e90
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_Draw {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Scaleform_Render_DICommand_Draw_ctor(void* object, void* arg);

struct Creator
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

bool Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_Draw(Creator* creator, void* arg)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Scaleform_Render_DICommand_Draw_ctor(created, arg);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_Draw

// @f4 0x1422d0ed0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_FillRect {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_FillRect_ctor_Scaleform_Render_DICommand_FillRect(void* entry, void* value);

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_FillRect(Object* object, void* value)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_FillRect_ctor_Scaleform_Render_DICommand_FillRect(entry, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_FillRect

// @f4 0x1422d0f20
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_GetColorBoundsRect {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_GetColorBoundsRect_ctor_Scaleform_Render_DICommand_GetColorBoundsRect(void* entry, void* value);

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_GetColorBoundsRect(Object* object, void* value)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_GetColorBoundsRect_ctor_Scaleform_Render_DICommand_GetColorBoundsRect(entry, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_GetColorBoundsRect

// @f4 0x1422d0f70
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_GetPixels {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Scaleform_Render_DICommand_GetPixels_ctor_Scaleform_Render_DICommand_GetPixels(void* object, void* arg);

struct Creator
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

bool Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_GetPixels(Creator* creator, void* arg)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Scaleform_Render_DICommand_GetPixels_ctor_Scaleform_Render_DICommand_GetPixels(created, arg);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_GetPixels

// @f4 0x1422d0fb0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_Histogram {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_Histogram_ctor_Scaleform_Render_DICommand_Histogram(void* entry, void* value);

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_Histogram(Object* object, void* value)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_Histogram_ctor_Scaleform_Render_DICommand_Histogram(entry, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_Histogram

// @f4 0x1422d0ff0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_HitTest {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

struct DICommand_HitTest {
    DICommand_HitTest(const DICommand_HitTest& src) throw();   // src: PDB
    char data[0x48];
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0ff0
bool Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_HitTest(Render::DICommandQueue* queue, const Render::DICommand_HitTest& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_HitTest), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_HitTest(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_Scaleform_Render_DICommand_HitTest
