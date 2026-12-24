// Functions of Scaleform/render/Render_DrawableImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include <stddef.h>

// @f4 0x1422d0be0
namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Render_DrawableImage {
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

Holder* Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Render_DrawableImage(Holder* holder, Source* source)
{
    RefObject* previous = source->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = source->ref;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Render_DrawableImage

// @f4 0x1422d0c50
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_ApplyFilter {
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
extern "C" void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void* command, const void* src) throw();
extern "C" void Scaleform_RefCountImpl_AddRef(void* obj) throw();

extern char Scaleform_Render_DICommand_ApplyFilter_vftable;

// src: PC_PDB_2019 0x1422d0c50
bool Scaleform::Render::DICommandQueue::AddCommand(const Scaleform::Render::DICommand_ApplyFilter& src) throw()
{
    void* command = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x38, &QueueLock);
    if (command != 0) {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(command, &src);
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
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_ApplyFilter

// @f4 0x1422d0cc0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Clear {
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
bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_Clear(Render::DICommandQueue* queue, const Render::DICommand_Clear& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_Clear), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_Clear(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Clear

// @f4 0x1422d0d40
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Compare {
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
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Compare

// @f4 0x1422d0db0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_CopyChannel {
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
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(Result* result, Source* source);

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_CopyChannel(AllocContext* context, Source* source)
{
    Result* result = reinterpret_cast<Result*>(Scaleform_Render_DICommandQueue_allocCommandFromPage(context, 0x38, &context->unk70));
    if (result != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(result, source);
        result->vtable = &Scaleform_Render_DICommand_CopyChannel_vftable;
        result->value1 = source->value1;
        result->value2 = source->value2;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_CopyChannel

// @f4 0x1422d0e20
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_CreateTexture {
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
bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_CreateTexture(Render::DICommandQueue* queue, const Render::DICommand_CreateTexture& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_CreateTexture), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_CreateTexture(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_CreateTexture

// @f4 0x1422d0e90
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Draw {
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

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_Draw(Creator* creator, void* arg)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Scaleform_Render_DICommand_Draw_ctor(created, arg);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Draw

// @f4 0x1422d0ed0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_FillRect {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect(void* entry, void* value);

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

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_FillRect(Object* object, void* value)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect(entry, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_FillRect

// @f4 0x1422d0f20
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_GetColorBoundsRect {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(void* entry, void* value);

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

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_GetColorBoundsRect(Object* object, void* value)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(entry, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_GetColorBoundsRect

// @f4 0x1422d0f70
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_GetPixels {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(void* object, void* arg);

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

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_GetPixels(Creator* creator, void* arg)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(created, arg);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_GetPixels

// @f4 0x1422d0fb0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Histogram {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(void* entry, void* value);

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

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_Histogram(Object* object, void* value)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(entry, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Histogram

// @f4 0x1422d0ff0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_HitTest {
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
bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_HitTest(Render::DICommandQueue* queue, const Render::DICommand_HitTest& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_HitTest), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_HitTest(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_HitTest

// @f4 0x1422d1030
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Merge {
struct DICommandQueue;
struct DICommand;
struct DICommand_SourceRect;
struct Lock;

struct DICommandQueue
{
    uint8_t pad0[0x70];
    void* m70;
};

struct DICommand
{
    unsigned char* m0;
    uint8_t pad8[0x28];
    int m30;
    int m34;
    int m38;
    int m3c;
};

struct DICommand_SourceRect
{
    uint8_t pad0[0x30];
    int m30;
    int m34;
    int m38;
    int m3c;
};

extern unsigned char Scaleform_Render_DICommand_Merge_vftable[];

void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_Merge(DICommandQueue* apArg1, DICommand_SourceRect* apArg2)
{
    void* result = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1, 0x40, &apArg1->m70);
    if (result != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(result, apArg2);
        ((DICommand*)result)->m0 = Scaleform_Render_DICommand_Merge_vftable;
        ((DICommand*)result)->m30 = apArg2->m30;
        ((DICommand*)result)->m34 = apArg2->m34;
        ((DICommand*)result)->m38 = apArg2->m38;
        ((DICommand*)result)->m3c = apArg2->m3c;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Merge

// @f4 0x1422d10a0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Noise {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(void* entry, void* value);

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

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_Noise(Object* object, void* value)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(entry, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Noise

// @f4 0x1422d10e0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_PaletteMap {
struct Object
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
    uint8_t unk70;
};
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap(void* result, void* arg);

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_PaletteMap(Object* obj, void* arg)
{
    void* result = Scaleform_Render_DICommandQueue_allocCommandFromPage((void*)obj, 0x40, &obj->unk70);
    if (result != 0)
    {
        Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap(result, arg);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_PaletteMap

// @f4 0x1422d1120
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_PerlinNoise {
struct AllocSite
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

void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* site, uint32_t size, void* storage);
void Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(void* item, void* value);

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_PerlinNoise(AllocSite* site, void* value)
{
    void* item = Scaleform_Render_DICommandQueue_allocCommandFromPage(site, 0xb0, &site->unk70);
    if (item != 0)
    {
        Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(item, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_PerlinNoise

// @f4 0x1422d1160
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_PixelDissolve {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70;
};

void Scaleform_Render_DICommand_PixelDissolve_ctor(void*, void*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(Object*, int, void*);

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_PixelDissolve(Object* apArg1, void* apArg2)
{
    void* result = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1, 0x48, &apArg1->m70);
    if (result != 0)
    {
        Scaleform_Render_DICommand_PixelDissolve_ctor(result, apArg2);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_PixelDissolve

// @f4 0x1422d11a0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Scroll {
struct Result;
struct Source;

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

struct LocalSource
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

struct LocalResult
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

extern uint8_t Scaleform_Render_DICommand_Scroll_vftable;
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, uint32_t, void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(Result*, Source*);

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_Scroll(AllocContext* context, LocalSource* source)
{
    LocalResult* result = reinterpret_cast<LocalResult*>(Scaleform_Render_DICommandQueue_allocCommandFromPage(context, 0x38, &context->unk70));
    if (result != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(reinterpret_cast<Result*>(result), reinterpret_cast<Source*>(source));
        result->vtable = &Scaleform_Render_DICommand_Scroll_vftable;
        result->value1 = source->value1;
        result->value2 = source->value2;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Scroll

// @f4 0x1422d1200
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_SetPixel32 {
struct LookupContext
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
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(void* entry, void* value);

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_SetPixel32(LookupContext* context, void* value)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(context, 0x20, (void*)&context->unk70);
    if (entry != 0) {
        Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(entry, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_SetPixel32

// @f4 0x1422d1240
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_SetPixels {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(void* object, void* arg);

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

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_SetPixels(Creator* creator, void* arg)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(created, arg);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_SetPixels

// @f4 0x1422d1290
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ApplyFilter {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x28];
    void* m30;
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30;
};

extern unsigned char Scaleform_Render_DICommand_ApplyFilter_vftable[];
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ApplyFilter(Object* apArg1, Object3* apArg2)
{
    Object2* result = (Object2*)(Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1, 0x38, &apArg1->m70));
    if (result != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(result, apArg2);
        result->m0 = Scaleform_Render_DICommand_ApplyFilter_vftable;
        if (apArg2->m30 != 0)
        {
            Scaleform_RefCountImpl_AddRef(apArg2->m30);
        }
        result->m30 = apArg2->m30;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ApplyFilter

// @f4 0x1422d1300
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Clear {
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

// src: PC_PDB_2019 0x1422d1300
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Clear(Render::DICommandQueue* queue, const Render::DICommand_Clear& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_Clear), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_Clear(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Clear

// @f4 0x1422d1370
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ColorTransform {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

extern char Scaleform_Render_DICommand_ColorTransform_vftable[];   // src: reasoned

struct DICommand_SourceRect {
    void* vtbl;
    char body[0x28];
    DICommand_SourceRect(const DICommand_SourceRect& src) throw();   // src: PDB
};

struct DICommand_ColorTransform : DICommand_SourceRect {
    struct CxT { unsigned long long a[4]; } Cx;
    DICommand_ColorTransform(const DICommand_ColorTransform& src) throw()
        : DICommand_SourceRect(src)
    {
        vtbl = Scaleform_Render_DICommand_ColorTransform_vftable;
        Cx = src.Cx;
    }
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1370
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ColorTransform(Render::DICommandQueue* queue, const Render::DICommand_ColorTransform& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_ColorTransform), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_ColorTransform(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ColorTransform

// @f4 0x1422d1450
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CopyChannel {
struct Result;
struct Source;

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

struct LocalSource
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

struct LocalResult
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
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(Result*, Source*);

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CopyChannel(AllocContext* context, LocalSource* source)
{
    LocalResult* result = reinterpret_cast<LocalResult*>(Scaleform_Render_DICommandQueue_allocCommandFromPage(context, 0x38, &context->unk70));
    if (result != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(reinterpret_cast<Result*>(result), reinterpret_cast<Source*>(source));
        result->vtable = &Scaleform_Render_DICommand_CopyChannel_vftable;
        result->value1 = source->value1;
        result->value2 = source->value2;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CopyChannel

// @f4 0x1422d1530
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CreateTexture {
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

// src: PC_PDB_2019 0x1422d1530
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CreateTexture(Render::DICommandQueue* queue, const Render::DICommand_CreateTexture& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_CreateTexture), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_CreateTexture(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CreateTexture

// @f4 0x1422d15a0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Draw {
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

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Draw(Creator* creator, void* arg)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Scaleform_Render_DICommand_Draw_ctor(created, arg);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Draw

// @f4 0x1422d1620
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_FloodFill {
struct Source
{
    uint64_t unk00;
    void* object;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Result
{
    void* vtable;
    void* object;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern uint8_t Scaleform_Render_DICommand_vftable;
extern "C" uint8_t Scaleform_Render_DICommand_FloodFill_vftable;

void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t size, void* allocator);

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_FloodFill(char* owner, Source* source)
{
    Result* result = (Result*)Scaleform_Render_DICommandQueue_allocCommandFromPage(owner, 0x20, owner + 0x70);
    if (result)
    {
        result->vtable = &Scaleform_Render_DICommand_vftable;

        void* object = source->object;
        if (object)
        {
            void** vtbl = *(void***)object;
            ((void (*)(void*))vtbl[1])(object);
        }

        result->object = source->object;
        result->vtable = &Scaleform_Render_DICommand_FloodFill_vftable;

        uint32_t field10 = source->unk10;
        uint32_t field14 = source->unk14;
        result->unk10 = field10;
        result->unk14 = field14;
        result->unk18 = source->unk18;

        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_FloodFill

// @f4 0x1422d16a0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetColorBoundsRect {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(void* entry, void* value);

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

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetColorBoundsRect(Object* object, void* value)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(entry, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetColorBoundsRect

// @f4 0x1422d16e0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetPixel32 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

class Lock
{
public:
    virtual void unknown000();
    virtual void unknown008();
};

namespace Render {

struct DICommand_GetPixel32
{
    void* unknown000;
    Lock* lock;
    uint32_t unknown010;
    uint32_t unknown014;
    uint64_t unknown018;
};

class DICommandQueue
{
    uint8_t unknown000[0x70];
    Lock queueLock;
protected:
    void* allocCommandFromPage(uint32_t size, Lock* lock);
public:
    bool AddCommand_NTS(const DICommand_GetPixel32& command);
};

}
}

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_GetPixel32_vftable[];

bool Scaleform::Render::DICommandQueue::AddCommand_NTS(const DICommand_GetPixel32& command)
{
    void* memory = allocCommandFromPage(0x20, &queueLock);
    if (memory != NULL)
    {
        DICommand_GetPixel32* target = (DICommand_GetPixel32*)memory;
        target->unknown000 = Scaleform_Render_DICommand_vftable;
        if (command.lock != NULL)
            command.lock->unknown008();
        target->lock = command.lock;
        target->unknown000 = Scaleform_Render_DICommand_GetPixel32_vftable;
        target->unknown010 = command.unknown010;
        target->unknown014 = command.unknown014;
        target->unknown018 = command.unknown018;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetPixel32

// @f4 0x1422d1760
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetPixels {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(void* object, void* arg);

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

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetPixels(Creator* creator, void* arg)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(created, arg);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetPixels

// @f4 0x1422d17a0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Histogram {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(void* entry, void* value);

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

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Histogram(Object* object, void* value)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(entry, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Histogram

// @f4 0x1422d17e0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_HitTest {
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
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_HitTest(Render::DICommandQueue* queue, const Render::DICommand_HitTest& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_HitTest), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_HitTest(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_HitTest

// @f4 0x1422d1820
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Merge {
// src: PC_PDB_2019 0x1422d1820 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_Render_DICommand_Merge_vftable[];
uint8_t* Scaleform_Render_DICommandQueue_allocCommandFromPage(uint8_t*, uint32_t, uint8_t*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(uint8_t*, uint8_t*);

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Merge(uint8_t* self, uint8_t* a1)
{
    uint8_t* r0 = Scaleform_Render_DICommandQueue_allocCommandFromPage(self, 0x40, (self + 0x70));
    if (((uint64_t)r0 != (uint64_t)0)) {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(r0, a1);
        *(uint64_t*)(r0) = (uint64_t)Scaleform_Render_DICommand_Merge_vftable;
        *(uint32_t*)(r0 + 0x30) = *(uint32_t*)(a1 + 0x30);
        *(uint32_t*)(r0 + 0x34) = *(uint32_t*)(a1 + 0x34);
        *(uint32_t*)(r0 + 0x38) = *(uint32_t*)(a1 + 0x38);
        *(uint32_t*)(r0 + 0x3c) = *(uint32_t*)(a1 + 0x3c);
        return (uint8_t)0x1 != 0;
    } else {
        return r0 != 0;
    }
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Merge

// @f4 0x1422d1890
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Noise {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(void* entry, void* value);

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

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Noise(Object* object, void* value)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(entry, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Noise

// @f4 0x1422d18d0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PaletteMap {
struct Object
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
    uint8_t unk70;
};
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap(void* result, void* arg);

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PaletteMap(Object* obj, void* arg)
{
    void* result = Scaleform_Render_DICommandQueue_allocCommandFromPage((void*)obj, 0x40, &obj->unk70);
    if (result != 0)
    {
        Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap(result, arg);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PaletteMap

// @f4 0x1422d1910
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PerlinNoise {
struct AllocSite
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

void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* site, uint32_t size, void* storage);
void Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(void* item, void* value);

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PerlinNoise(AllocSite* site, void* value)
{
    void* item = Scaleform_Render_DICommandQueue_allocCommandFromPage(site, 0xb0, &site->unk70);
    if (item != 0)
    {
        Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(item, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PerlinNoise

// @f4 0x1422d1950
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PixelDissolve {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

struct DICommand_PixelDissolve {
    DICommand_PixelDissolve(const DICommand_PixelDissolve& src) throw();   // src: PDB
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
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PixelDissolve(Render::DICommandQueue* queue, const Render::DICommand_PixelDissolve& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_PixelDissolve), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_PixelDissolve(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PixelDissolve

// @f4 0x1422d1990
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Scroll {
struct Result;
struct Source;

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

struct LocalSource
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

struct LocalResult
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

extern uint8_t Scaleform_Render_DICommand_Scroll_vftable;
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, uint32_t, void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(Result*, Source*);

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Scroll(AllocContext* context, LocalSource* source)
{
    LocalResult* result = reinterpret_cast<LocalResult*>(Scaleform_Render_DICommandQueue_allocCommandFromPage(context, 0x38, &context->unk70));
    if (result != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(reinterpret_cast<Result*>(result), reinterpret_cast<Source*>(source));
        result->vtable = &Scaleform_Render_DICommand_Scroll_vftable;
        result->value1 = source->value1;
        result->value2 = source->value2;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Scroll

// @f4 0x1422d19f0
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_SetPixel32 {
struct LookupContext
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
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(void* entry, void* value);

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_SetPixel32(LookupContext* context, void* value)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(context, 0x20, (void*)&context->unk70);
    if (entry != 0) {
        Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(entry, value);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_SetPixel32

// @f4 0x1422d1a30
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_SetPixels {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(void* object, void* arg);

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

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_SetPixels(Creator* creator, void* arg)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(created, arg);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_SetPixels

// @f4 0x1422d1a70
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Threshold {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

extern char Scaleform_Render_DICommand_Threshold_vftable[];   // src: reasoned

struct DICommand_SourceRect {
    void* vtbl;
    char body[0x28];
    DICommand_SourceRect(const DICommand_SourceRect& src) throw();   // src: PDB
};

struct DICommand_Fill : DICommand_SourceRect {
    unsigned a, b, c, d;
    unsigned char e;
    DICommand_Fill(const DICommand_Fill& src) throw()
        : DICommand_SourceRect(src)
    {
        vtbl = Scaleform_Render_DICommand_Threshold_vftable;
        a = src.a;
        b = src.b;
        c = src.c;
        d = src.d;
        e = src.e;
    }
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1a70
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Threshold(Render::DICommandQueue* queue, const Render::DICommand_Fill& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_Fill), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_Fill(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Threshold

// @f4 0x1422d1ae0
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_ApplyFilter {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern unsigned char Scaleform_Render_DICommand_ApplyFilter_vftable[];
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_ApplyFilter(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
        apArg1->m0 = Scaleform_Render_DICommand_ApplyFilter_vftable;
        if (apArg2->m30 != 0)
        {
            Scaleform_RefCountImpl_AddRef(apArg2->m30);
        }
        apArg1->m30 = apArg2->m30;
        return apArg1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_ApplyFilter

// @f4 0x1422d1b40
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Clear {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_Clear_vftable[];

void* Scaleform_Construct_Scaleform_Render_DICommand_Clear(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = Scaleform_Render_DICommand_vftable;
        if (apArg2->m8 != 0)
        {
            apArg2->m8->vf1(apArg2);
        }
        apArg1->m8 = apArg2->m8;
        apArg1->m0 = Scaleform_Render_DICommand_Clear_vftable;
        apArg1->m10 = apArg2->m10;
        return apArg1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Clear

// @f4 0x1422d1bb0
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_ColorTransform {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char Scaleform_Render_DICommand_ColorTransform_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_ColorTransform(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
        apArg1->m0 = Scaleform_Render_DICommand_ColorTransform_vftable;
        apArg1->m30 = apArg2->m30;
        apArg1->m38 = apArg2->m38;
        apArg1->m40 = apArg2->m40;
        apArg1->m48 = apArg2->m48;
        return apArg1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_ColorTransform

// @f4 0x1422d1c10
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Compare {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char Scaleform_Render_DICommand_Compare_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_Compare(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
        apArg1->m0 = Scaleform_Render_DICommand_Compare_vftable;
        if (apArg2->m30 != 0)
        {
            apArg2->m30->vf1();
        }
        apArg1->m30 = apArg2->m30;
        return apArg1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Compare

// @f4 0x1422d1c70
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_CopyChannel {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char Scaleform_Render_DICommand_CopyChannel_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_CopyChannel(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
        apArg1->m0 = Scaleform_Render_DICommand_CopyChannel_vftable;
        apArg1->m30 = apArg2->m30;
        apArg1->m34 = apArg2->m34;
        return apArg1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_CopyChannel

// @f4 0x1422d1cc0
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_CopyPixels {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char Scaleform_Render_DICommand_CopyPixels_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_CopyPixels(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
        apArg1->m0 = Scaleform_Render_DICommand_CopyPixels_vftable;
        if (apArg2->m30 != 0)
        {
            apArg2->m30->vf1();
        }
        apArg1->m30 = apArg2->m30;
        int value = apArg2->m3c;
        apArg1->m38 = apArg2->m38;
        apArg1->m3c = value;
        apArg1->m40 = apArg2->m40;
        return apArg1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_CopyPixels

// @f4 0x1422d1d30
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_CreateTexture {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_CreateTexture_vftable[];

void* Scaleform_Construct_Scaleform_Render_DICommand_CreateTexture(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = Scaleform_Render_DICommand_vftable;
        if (apArg2->m8 != 0)
        {
            apArg2->m8->vf1(apArg2);
        }
        apArg1->m8 = apArg2->m8;
        apArg1->m0 = Scaleform_Render_DICommand_CreateTexture_vftable;
        return apArg1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_CreateTexture

// @f4 0x1422d1db0
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_FloodFill {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_FloodFill_vftable[];

void* Scaleform_Construct_Scaleform_Render_DICommand_FloodFill(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = Scaleform_Render_DICommand_vftable;
        if (apArg2->m8 != 0)
        {
            apArg2->m8->vf1(apArg2);
        }
        apArg1->m8 = apArg2->m8;
        apArg1->m0 = Scaleform_Render_DICommand_FloodFill_vftable;
        int value = apArg2->m14;
        apArg1->m10 = apArg2->m10;
        apArg1->m14 = value;
        apArg1->m18 = apArg2->m18;
        return apArg1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_FloodFill

// @f4 0x1422d1e30
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_GetPixel32 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_GetPixel32_vftable[];

void* Scaleform_Construct_Scaleform_Render_DICommand_GetPixel32(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = Scaleform_Render_DICommand_vftable;
        if (apArg2->m8 != 0)
        {
            apArg2->m8->vf1(apArg2);
        }
        apArg1->m8 = apArg2->m8;
        apArg1->m0 = Scaleform_Render_DICommand_GetPixel32_vftable;
        apArg1->m10 = apArg2->m10;
        apArg1->m14 = apArg2->m14;
        apArg1->m18 = apArg2->m18;
        return apArg1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_GetPixel32

// @f4 0x1422d1ed0
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Merge {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

extern unsigned char Scaleform_Render_DICommand_Merge_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_Merge(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
        apArg1->m0 = Scaleform_Render_DICommand_Merge_vftable;
        apArg1->m30 = apArg2->m30;
        apArg1->m34 = apArg2->m34;
        apArg1->m38 = apArg2->m38;
        apArg1->m3c = apArg2->m3c;
        return apArg1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Merge

// @f4 0x1422d1f70
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Scroll {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char Scaleform_Render_DICommand_Scroll_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_Scroll(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
        apArg1->m0 = Scaleform_Render_DICommand_Scroll_vftable;
        apArg1->m30 = apArg2->m30;
        apArg1->m34 = apArg2->m34;
        return apArg1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Scroll

// @f4 0x1422d1fe0
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Threshold {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char Scaleform_Render_DICommand_Threshold_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_Threshold(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
        apArg1->m0 = Scaleform_Render_DICommand_Threshold_vftable;
        apArg1->m30 = apArg2->m30;
        apArg1->m34 = apArg2->m34;
        apArg1->m38 = apArg2->m38;
        apArg1->m3c = apArg2->m3c;
        apArg1->m40 = apArg2->m40;
        return apArg1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Threshold

// @f4 0x1422d2070
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_ApplyFilter {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_DICommand_ApplyFilter(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_ApplyFilter(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_DICommand_ApplyFilter(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_ApplyFilter

// @f4 0x1422d20e0
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Clear {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_DICommand_Clear(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_Clear(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_DICommand_Clear(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Clear

// @f4 0x1422d2150
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_ColorTransform {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ColorTransform(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_ColorTransform(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ColorTransform(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_ColorTransform

// @f4 0x1422d21c0
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Compare {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_DICommand_Compare(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_Compare(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_DICommand_Compare(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Compare

// @f4 0x1422d2230
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_CopyChannel {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char Scaleform_Render_DICommand_CopyChannel_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(Object5*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
Object5* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_CopyChannel(Object* apArg1, Object6* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        Object5* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x38, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(result2, apArg2);
            result2->m0 = Scaleform_Render_DICommand_CopyChannel_vftable;
            result2->m30 = apArg2->m30;
            result2->m34 = apArg2->m34;
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_CopyChannel

// @f4 0x1422d22e0
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_CopyPixels {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CopyPixels(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_CopyPixels(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CopyPixels(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_CopyPixels

// @f4 0x1422d2350
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_CreateTexture {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_DICommand_CreateTexture(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_CreateTexture(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_DICommand_CreateTexture(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_CreateTexture

// @f4 0x1422d23c0
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Draw {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_Draw_ctor(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_Draw(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x30, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_Draw_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Draw

// @f4 0x1422d2450
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_FillRect {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_FillRect(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x28, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_FillRect

// @f4 0x1422d24e0
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_FloodFill {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_FloodFill(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_FloodFill(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_FloodFill(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_FloodFill

// @f4 0x1422d2550
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_GetColorBoundsRect {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_GetColorBoundsRect(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x28, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_GetColorBoundsRect

// @f4 0x1422d25e0
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_GetPixel32 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetPixel32(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_GetPixel32(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetPixel32(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_GetPixel32

// @f4 0x1422d2650
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_GetPixels {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_GetPixels(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x30, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_GetPixels

// @f4 0x1422d26e0
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Histogram {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_Histogram(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x28, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Histogram

// @f4 0x1422d2770
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_HitTest {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_HitTest(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x48, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_HitTest

// @f4 0x1422d2800
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Merge {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_DICommand_Merge(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_Merge(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_DICommand_Merge(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Merge

// @f4 0x1422d2870
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Noise {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_Noise(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x28, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Noise

// @f4 0x1422d2900
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_PaletteMap {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_PaletteMap(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x40, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_PaletteMap

// @f4 0x1422d2990
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_PerlinNoise {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_PerlinNoise(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0xb0, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_PerlinNoise

// @f4 0x1422d2a20
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_PixelDissolve {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_PixelDissolve_ctor(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_PixelDissolve(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x48, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_PixelDissolve_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_PixelDissolve

// @f4 0x1422d2ab0
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Scroll {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char Scaleform_Render_DICommand_Scroll_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(Object5*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
Object5* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_Scroll(Object* apArg1, Object6* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        Object5* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x38, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(result2, apArg2);
            result2->m0 = Scaleform_Render_DICommand_Scroll_vftable;
            result2->m30 = apArg2->m30;
            result2->m34 = apArg2->m34;
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Scroll

// @f4 0x1422d2b60
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_SetPixel32 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_SetPixel32(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x20, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_SetPixel32

// @f4 0x1422d2bf0
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_SetPixels {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_SetPixels(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x30, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_SetPixels

// @f4 0x1422d2c80
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Threshold {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Threshold(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Scaleform_Render_DrawableImage_addCommand_DICommand_Threshold(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Threshold(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Threshold

// @f4 0x1422d2d70
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Clear {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_Clear[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_Clear(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_Clear;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Clear

// @f4 0x1422d2dc0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Clear_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_Clear[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_Clear_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_Clear);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Clear_DrawableImage

// @f4 0x1422d2e10
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_CreateTexture {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_CreateTexture[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_CreateTexture(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_CreateTexture;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_CreateTexture

// @f4 0x1422d2e60
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_CreateTexture_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_CreateTexture[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_CreateTexture_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_CreateTexture);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_CreateTexture_DrawableImage

// @f4 0x1422d2eb0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Draw {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_Draw[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_Draw(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_Draw;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Draw

// @f4 0x1422d2f00
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Draw_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_Draw[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_Draw_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_Draw);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Draw_DrawableImage

// @f4 0x1422d2f50
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FillRect {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_FillRect[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_FillRect(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_FillRect;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FillRect

// @f4 0x1422d2fa0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FillRect_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_FillRect[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_FillRect_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_FillRect);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FillRect_DrawableImage

// @f4 0x1422d2ff0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FloodFill {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_FloodFill[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_FloodFill(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_FloodFill;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FloodFill

// @f4 0x1422d3040
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FloodFill_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_FloodFill[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_FloodFill_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_FloodFill);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FloodFill_DrawableImage

// @f4 0x1422d3090
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetColorBoundsRect {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_GetColorBoundsRect[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_GetColorBoundsRect(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_GetColorBoundsRect;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetColorBoundsRect

// @f4 0x1422d30e0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetColorBoundsRect_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_GetColorBoundsRect[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_GetColorBoundsRect_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_GetColorBoundsRect);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetColorBoundsRect_DrawableImage

// @f4 0x1422d3130
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixel32 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixel32[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixel32(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixel32;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixel32

// @f4 0x1422d3180
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixel32_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixel32[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixel32_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixel32);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixel32_DrawableImage

// @f4 0x1422d31d0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixels {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixels[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixels(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixels;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixels

// @f4 0x1422d3220
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixels_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixels[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixels_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixels);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixels_DrawableImage

// @f4 0x1422d3270
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Histogram {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_Histogram[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_Histogram(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_Histogram;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Histogram

// @f4 0x1422d32c0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Histogram_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_Histogram[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_Histogram_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_Histogram);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Histogram_DrawableImage

// @f4 0x1422d3310
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_HitTest {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_HitTest[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_HitTest(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_HitTest;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_HitTest

// @f4 0x1422d3360
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_HitTest_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_HitTest[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_HitTest_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_HitTest);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_HitTest_DrawableImage

// @f4 0x1422d33b0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Noise {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_Noise[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_Noise(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_Noise;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Noise

// @f4 0x1422d3400
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Noise_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_Noise[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_Noise_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_Noise);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Noise_DrawableImage

// @f4 0x1422d3450
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PerlinNoise {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_PerlinNoise[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_PerlinNoise(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_PerlinNoise;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PerlinNoise

// @f4 0x1422d34a0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PerlinNoise_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_PerlinNoise[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_PerlinNoise_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_PerlinNoise);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PerlinNoise_DrawableImage

// @f4 0x1422d34f0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PixelDissolve {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_PixelDissolve[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_PixelDissolve(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_PixelDissolve;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PixelDissolve

// @f4 0x1422d3540
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PixelDissolve_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_PixelDissolve[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_PixelDissolve_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_PixelDissolve);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PixelDissolve_DrawableImage

// @f4 0x1422d3590
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixel32 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixel32[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixel32(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixel32;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixel32

// @f4 0x1422d35e0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixel32_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixel32[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixel32_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixel32);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixel32_DrawableImage

// @f4 0x1422d3630
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixels {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixels[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixels(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixels;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixels

// @f4 0x1422d3680
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixels_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixels[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixels_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixels);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixels_DrawableImage

// @f4 0x1422d36d0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ApplyFilter_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ApplyFilter[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ApplyFilter(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ApplyFilter;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ApplyFilter_DICommand_SourceRectImpl

// @f4 0x1422d3700
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ApplyFilter_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_SourceRectImpl<DICommand_ApplyFilter>'s vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ApplyFilter[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ApplyFilter;

// src: PC_PDB_2019 0x1422d3700
template <>
DICommand_SourceRectImpl<DICommand_ApplyFilter>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ApplyFilter;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ApplyFilter_DrawableImage

// @f4 0x1422d3730
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ColorTransform_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ColorTransform[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ColorTransform(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ColorTransform;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ColorTransform_DICommand_SourceRectImpl

// @f4 0x1422d3760
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ColorTransform_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_SourceRectImpl<DICommand_ColorTransform>'s vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ColorTransform[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ColorTransform;

// src: PC_PDB_2019 0x1422d3760
template <>
DICommand_SourceRectImpl<DICommand_ColorTransform>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ColorTransform;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ColorTransform_DrawableImage

// @f4 0x1422d3790
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Compare_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Compare[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Compare(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Compare;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Compare_DICommand_SourceRectImpl

// @f4 0x1422d37c0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Compare_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_SourceRectImpl<DICommand_Compare>'s vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Compare[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Compare;

// src: PC_PDB_2019 0x1422d37c0
template <>
DICommand_SourceRectImpl<DICommand_Compare>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Compare;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Compare_DrawableImage

// @f4 0x1422d37f0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyChannel_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyChannel[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyChannel(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyChannel;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyChannel_DICommand_SourceRectImpl

// @f4 0x1422d3820
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyChannel_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_SourceRectImpl<DICommand_CopyChannel>'s vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyChannel[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyChannel;

// src: PC_PDB_2019 0x1422d3820
template <>
DICommand_SourceRectImpl<DICommand_CopyChannel>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyChannel;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyChannel_DrawableImage

// @f4 0x1422d3850
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyPixels_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyPixels[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyPixels(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyPixels;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyPixels_DICommand_SourceRectImpl

// @f4 0x1422d3880
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyPixels_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_SourceRectImpl<DICommand_CopyPixels>'s vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyPixels[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyPixels;

// src: PC_PDB_2019 0x1422d3880
template <>
DICommand_SourceRectImpl<DICommand_CopyPixels>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyPixels;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyPixels_DrawableImage

// @f4 0x1422d38b0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Merge_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Merge[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Merge_DICommand_SourceRectImpl(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Merge;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Merge_DICommand_SourceRectImpl

// @f4 0x1422d38e0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Merge_DrawableImage {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Merge[];
void Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(void*, void*, void*, void*, void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DrawableImage(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(apArg1, apArg2, apArg3, apArg4, apArg5);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Merge;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Merge_DrawableImage

// @f4 0x1422d3910
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_PaletteMap_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_PaletteMap[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_PaletteMap(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_PaletteMap;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_PaletteMap_DICommand_SourceRectImpl

// @f4 0x1422d3940
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_PaletteMap_DrawableImage {
// src: PC_PDB_2019 0x1422d3940

namespace Scaleform
{
namespace Render
{

class DrawableImage
{
};

template <typename T>
class Rect
{
    T x1;
    T y1;
    T x2;
    T y2;
};

template <typename T>
class Point
{
    T x;
    T y;
};

class DICommand_SourceRect
{
public:
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
};

extern void* Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_PaletteMap;

template <typename T>
class DICommand_SourceRectImpl : public DICommand_SourceRect
{
public:
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
};

template <typename T>
DICommand_SourceRectImpl<T>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    *reinterpret_cast<void**>(this) = &Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_PaletteMap;
}

template class DICommand_SourceRectImpl<int>;

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_PaletteMap_DrawableImage

// @f4 0x1422d3970
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Scroll_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Scroll[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Scroll(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Scroll;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Scroll_DICommand_SourceRectImpl

// @f4 0x1422d39a0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Scroll_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_SourceRectImpl<DICommand_Scroll>'s vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Scroll[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Scroll;

// src: PC_PDB_2019 0x1422d39a0
template <>
DICommand_SourceRectImpl<DICommand_Scroll>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Scroll;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Scroll_DrawableImage

// @f4 0x1422d39d0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Threshold_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Threshold[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Threshold(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Threshold;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Threshold_DICommand_SourceRectImpl

// @f4 0x1422d3a00
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Threshold_DrawableImage {
// src: PC_PDB_2019 0x1422d3a00

namespace Scaleform {
namespace Render {

struct DICommand_Threshold {};

class DrawableImage {};

template<class T> class Point {
public:
    T x;
    T y;
};

template<class T> class RectData {
public:
    T Left;
    T Top;
    T Right;
    T Bottom;
};

template<class T> class Rect : public RectData<T> {};

class DICommand_SourceRect {
public:
    void* vptr;
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp);
};

extern void* Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Threshold;

template<class T>
class DICommand_SourceRectImpl : public DICommand_SourceRect {
public:
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp);
};

template<class T>
DICommand_SourceRectImpl<T>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    this->vptr = &Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Threshold;
}

template class DICommand_SourceRectImpl<DICommand_Threshold>;

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Threshold_DrawableImage

// @f4 0x1422d3a50
namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_DICommandQueue_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_ctor

// @f4 0x1422d3ab0
namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor {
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

Holder* Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor(Holder* holder, Source* source)
{
    RefObject* previous = source->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = source->ref;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor

// @f4 0x1422d3af0
namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_2 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_2(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_2

// @f4 0x1422d3b60
namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_ctor_Render_DrawableImage {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_Filter_ctor_Render_DrawableImage(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_ctor_Render_DrawableImage

// @f4 0x1422d3ba0
namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_ctor_Render_DrawableImage_2 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_Filter_ctor_Render_DrawableImage_2(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_ctor_Render_DrawableImage_2

// @f4 0x1422d3be0
namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Render_DrawableImage_2 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Render_DrawableImage_2(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Render_DrawableImage_2

// @f4 0x1422d3d00
namespace ns_Scaleform_Render_DICommand_ctor_Render_DrawableImage {
extern uint8_t Scaleform_Render_DICommand_vftable;

struct RefCounted
{
    virtual void unk00();
    virtual void unk08();
};

struct Source
{
    uint64_t unk00;
    RefCounted* object;
};

struct Target
{
    void* vtable;
    RefCounted* object;
};

Target* Scaleform_Render_DICommand_ctor_Render_DrawableImage(Target* self, Source* source)
{
    self->vtable = &Scaleform_Render_DICommand_vftable;

    RefCounted* object = source->object;
    if (object != 0)
        object->unk08();

    self->object = source->object;
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_ctor_Render_DrawableImage

// @f4 0x1422d3d40
namespace ns_Scaleform_Render_DICommand_ctor_DrawableImage {
struct RefCounted
{
    virtual void unk00();
    virtual void unk08();
};

struct Holder
{
    void* vtable;
    RefCounted* object;
};

extern uint8_t Scaleform_Render_DICommand_vftable;

Holder* Scaleform_Render_DICommand_ctor_DrawableImage(Holder* self, RefCounted* object)
{
    self->vtable = &Scaleform_Render_DICommand_vftable;

    if (object != 0)
        object->unk08();

    self->object = object;
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_ctor_DrawableImage

// @f4 0x1422d3d90
namespace ns_Scaleform_Render_DICommand_ApplyFilter_ctor_DICommand_ApplyFilter {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern unsigned char Scaleform_Render_DICommand_ApplyFilter_vftable[];
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_ApplyFilter_ctor_DICommand_ApplyFilter(Object* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_ApplyFilter_vftable;
    if (apArg2->m30 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m30);
    }
    apArg1->m30 = apArg2->m30;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_ApplyFilter_ctor_DICommand_ApplyFilter

// @f4 0x1422d3de0
namespace ns_Scaleform_Render_DICommand_ApplyFilter_ctor_DrawableImage {
extern uint8_t Scaleform_Render_DICommand_ApplyFilter_vftable;

void Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(void* self, void* arg2, void* arg3, void* arg4, void* arg5);
void Scaleform_RefCountImpl_AddRef(void* object);

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

Object* Scaleform_Render_DICommand_ApplyFilter_ctor_DrawableImage(Object* self, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(self, arg2, arg3, arg4, arg5);
    self->unk00 = &Scaleform_Render_DICommand_ApplyFilter_vftable;
    if (arg6 != 0)
        Scaleform_RefCountImpl_AddRef(arg6);
    self->unk30 = arg6;
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_ApplyFilter_ctor_DrawableImage

// @f4 0x1422d3e30
namespace ns_Scaleform_Render_DICommand_Clear_ctor_DICommand_Clear {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_Clear_vftable[];

void* Scaleform_Render_DICommand_Clear_ctor_DICommand_Clear(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_Clear_vftable;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Clear_ctor_DICommand_Clear

// @f4 0x1422d3e80
namespace ns_Scaleform_Render_DICommand_Clear_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_Clear_vftable[];

uint64_t * Scaleform_Render_DICommand_Clear_ctor_DrawableImage(uint64_t *argument1,int64_t *argument2,uint32_t *argument3)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_Clear_vftable);
  *(uint32_t *)(argument1 + 2) = *argument3;
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommand_Clear_ctor_DrawableImage

// @f4 0x1422d3ee0
namespace ns_Scaleform_Render_DICommand_ColorTransform_ctor_DICommand_ColorTransform {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char Scaleform_Render_DICommand_ColorTransform_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_ColorTransform_ctor_DICommand_ColorTransform(Object* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_ColorTransform_vftable;
    apArg1->m30 = apArg2->m30;
    apArg1->m38 = apArg2->m38;
    apArg1->m40 = apArg2->m40;
    apArg1->m48 = apArg2->m48;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_ColorTransform_ctor_DICommand_ColorTransform

// @f4 0x1422d3f30
namespace ns_Scaleform_Render_DICommand_ColorTransform_ctor_DrawableImage {
typedef void (*Callback)(__int64);
extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_SourceRect_vftable[];
extern unsigned char Scaleform_Render_DICommand_ColorTransform_vftable[];

__int64 Scaleform_Render_DICommand_ColorTransform_ctor_DrawableImage(__int64 obj, __int64 obj2, __int64 obj3, __int64 obj4)
{
    unsigned int value = *(int*)obj3;
    unsigned int value2 = *(int*)((char*)obj3 + 4);
    *(__int64*)obj = (__int64)Scaleform_Render_DICommand_vftable;
    if (obj2 != 0) {
        ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2);
    }
    *(__int64*)((char*)obj + 8) = obj2;
    *(__int64*)obj = (__int64)Scaleform_Render_DICommand_SourceRect_vftable;
    if (obj2 != 0) {
        ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2);
    }
    *(__int64*)((char*)obj + 0x10) = obj2;
    unsigned int value3 = *(int*)obj3;
    unsigned int value4 = *(int*)((char*)obj3 + 0xc);
    unsigned int value5 = *(int*)((char*)obj3 + 8);
    unsigned int value6 = *(int*)((char*)obj3 + 4);
    *(int*)((char*)obj + 0x18) = value3;
    *(int*)((char*)obj + 0x1c) = value6;
    *(int*)((char*)obj + 0x20) = value5;
    *(int*)((char*)obj + 0x24) = value4;
    *(int*)((char*)obj + 0x28) = value;
    *(int*)((char*)obj + 0x2c) = value2;
    *(__int64*)obj = (__int64)Scaleform_Render_DICommand_ColorTransform_vftable;
    _mm_storeu_ps((float*)((char*)obj + 0x30), *(__m128*)obj4);
    _mm_storeu_ps((float*)((char*)obj + 0x40), *(__m128*)((char*)obj4 + 0x10));
    return obj;
}
}   // namespace ns_Scaleform_Render_DICommand_ColorTransform_ctor_DrawableImage

// @f4 0x1422d3ff0
namespace ns_Scaleform_Render_DICommand_Compare_ctor_DICommand_Compare {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char Scaleform_Render_DICommand_Compare_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_Compare_ctor_DICommand_Compare(Object* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_Compare_vftable;
    if (apArg2->m30 != 0)
    {
        apArg2->m30->vf1();
    }
    apArg1->m30 = apArg2->m30;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Compare_ctor_DICommand_Compare

// @f4 0x1422d4040
namespace ns_Scaleform_Render_DICommand_Compare_ctor_DrawableImage {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object2
{
    int m0;
    int m4;
};

struct Object
{
    virtual void vf0();
    virtual void vf1() throw();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual Object2* vf5(Object2*, Object4*, Object5*) throw();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1() throw();
};

struct Object5
{
    virtual void vf0();
    virtual void vf1() throw();
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_SourceRect_vftable[];
extern unsigned char Scaleform_Render_DICommand_Compare_vftable[];

struct Object3
{
    void* volatile m0;
    void* volatile m8;
    void* volatile m10;
    void* volatile m18;
    volatile int m20;
    volatile int m24;
    void* volatile m28;
    void* volatile m30;

    Object3* Scaleform_Render_DICommand_Compare_ctor_DrawableImage(Object* apArg2, Object4* apArg3, Object5* apArg4);
};

static __forceinline Object4* addref4(Object4* p)
{
    if (p != 0)
    {
        p->vf1();
    }
    return p;
}

Object3* Object3::Scaleform_Render_DICommand_Compare_ctor_DrawableImage(Object* apArg2, Object4* apArg3, Object5* apArg4)
{
    Object2 tmp;
    Object2* result = apArg2->vf5(&tmp, apArg3, apArg4);
    int value2 = result->m0;
    int value3 = result->m4;
    this->m0 = Scaleform_Render_DICommand_vftable;
    apArg2->vf1();
    this->m8 = apArg2;
    this->m0 = Scaleform_Render_DICommand_SourceRect_vftable;
    this->m10 = addref4(apArg3);
    this->m20 = value2;
    this->m18 = 0;
    this->m24 = value3;
    this->m28 = 0;
    this->m0 = Scaleform_Render_DICommand_Compare_vftable;
    if (apArg4 != 0)
    {
        apArg4->vf1();
    }
    this->m30 = apArg4;
    return this;
}
}   // namespace ns_Scaleform_Render_DICommand_Compare_ctor_DrawableImage

// @f4 0x1422d4100
namespace ns_Scaleform_Render_DICommand_CopyChannel_ctor_DICommand_CopyChannel {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char Scaleform_Render_DICommand_CopyChannel_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_CopyChannel_ctor(Object* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_CopyChannel_vftable;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_CopyChannel_ctor_DICommand_CopyChannel

// @f4 0x1422d4140
namespace ns_Scaleform_Render_DICommand_CopyChannel_ctor_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_CopyChannel's vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_CopyChannel_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
public:
    enum ChannelBits
    {
        Channel_Red = 1,
        Channel_Green = 2,
        Channel_Blue = 4,
        Channel_Alpha = 8
    };
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
        : DICommand_SourceRect(image, source, sr, dp)
    {
    }
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyChannel : DICommand_SourceRectImpl<DICommand_CopyChannel>
{
    DICommand_CopyChannel(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp, DrawableImage::ChannelBits sourceChannel, DrawableImage::ChannelBits destChannel);
    DrawableImage::ChannelBits SourceChannel;
    DrawableImage::ChannelBits DestChannel;
};

// src: PC_PDB_2019 0x1422d4140
DICommand_CopyChannel::DICommand_CopyChannel(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp, DrawableImage::ChannelBits sourceChannel, DrawableImage::ChannelBits destChannel)
    : DICommand_SourceRectImpl<DICommand_CopyChannel>(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_CopyChannel_vftable;
    SourceChannel = sourceChannel;
    DestChannel = destChannel;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_CopyChannel_ctor_DrawableImage

// @f4 0x1422d4180
namespace ns_Scaleform_Render_DICommand_CopyPixels_ctor_DICommand_CopyPixels {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char Scaleform_Render_DICommand_CopyPixels_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_CopyPixels_ctor(Object* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_CopyPixels_vftable;
    if (apArg2->m30 != 0)
    {
        apArg2->m30->vf1();
    }
    apArg1->m30 = apArg2->m30;
    int value = apArg2->m3c;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = value;
    apArg1->m40 = apArg2->m40;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_ctor_DICommand_CopyPixels

// @f4 0x1422d41e0
namespace ns_Scaleform_Render_DICommand_CopyPixels_ctor_DrawableImage {
extern const void* const Scaleform_Render_DICommand_CopyPixels_vftable[];

namespace Scaleform {

template <class T>
class Ptr
{
public:
    explicit Ptr(T* object)
    {
        if (object)
            object->AddRef();
        pObject = object;
    }

private:
    T* pObject;
};

namespace Render {

class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
};

template <class T>
class Point
{
public:
    Point(T xValue, T yValue) : x(xValue), y(yValue) {}
    Point(const Point& other) : x(other.x), y(other.y) {}
    T x;
    T y;
};

template <class T>
class RectData
{
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T>
{
};

struct DICommand_SourceRect
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source,
        const Rect<long>& sourceRect, const Point<long>& destPoint);

    const void* const* commandOperations;
    DrawableImage* pImage;
    DrawableImage* pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class T>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source,
        const Rect<long>& sourceRect, const Point<long>& destPoint)
        : DICommand_SourceRect(image, source, sourceRect, destPoint)
    {
        commandOperations = Scaleform_Render_DICommand_CopyPixels_vftable;
    }
};

struct DICommand_CopyPixels : DICommand_SourceRectImpl<DICommand_CopyPixels>
{
    DICommand_CopyPixels(DrawableImage* image, DrawableImage* source,
        const Rect<long>& sourceRect, const Point<long>& destPoint,
        DrawableImage* alphaSource, const Point<long>* alphaPoint, bool mergeAlpha);

    Ptr<DrawableImage> pAlphaSource;
    Point<long> AlphaPoint;
    bool MergeAlpha;
};

// src: PC_PDB_2019 0x1422d41e0
DICommand_CopyPixels::DICommand_CopyPixels(DrawableImage* image, DrawableImage* source,
    const Rect<long>& sourceRect, const Point<long>& destPoint,
    DrawableImage* alphaSource, const Point<long>* alphaPoint, bool mergeAlpha)
    : DICommand_SourceRectImpl<DICommand_CopyPixels>(image, source, sourceRect, destPoint),
      pAlphaSource(alphaSource), AlphaPoint(alphaPoint ? *alphaPoint : Point<long>(0, 0)),
      MergeAlpha(mergeAlpha)
{
}

}
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_ctor_DrawableImage

// @f4 0x1422d4270
namespace ns_Scaleform_Render_DICommand_CreateTexture_ctor_DICommand_CreateTexture {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_CreateTexture_vftable[];

void* Scaleform_Render_DICommand_CreateTexture_ctor_DICommand_CreateTexture(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_CreateTexture_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_CreateTexture_ctor_DICommand_CreateTexture

// @f4 0x1422d42c0
namespace ns_Scaleform_Render_DICommand_CreateTexture_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_CreateTexture_vftable[];

uint64_t * Scaleform_Render_DICommand_CreateTexture_ctor_DrawableImage(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_CreateTexture_vftable);
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommand_CreateTexture_ctor_DrawableImage

// @f4 0x1422d4390
namespace ns_Scaleform_Render_DICommand_Draw_ctor_DrawableImage {
// Render::DICommandImpl<DICommand_Draw, DICommand> vftable
extern const void* const Scaleform_Render_DICommand_Draw_vftable[];

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        C* pObject;
    };

    namespace Render
    {
        class TreeRoot;

        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
            void SetRect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
        };

        // stand-in: only the reference count is reached here
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
        };

        struct DICommand
        {
            DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        // The game's DICommandImpl<DICommand_Draw, DICommand> vftable (Scaleform_Render_DICommand_Draw_vftable) has no
        // symbol-map name, so the derived ctor stores it by hand.
        template <class D, class B>
        struct __declspec(novtable) DICommandImpl : public B
        {
            DICommandImpl(DrawableImage* image) : B(image) {}
        };

        struct DICommand_Draw : public DICommandImpl<DICommand_Draw, DICommand>
        {
            DICommand_Draw(DrawableImage* image, TreeRoot* root, const Rect<long>* clipRect);

            TreeRoot* pRoot;
            Rect<long> ClipRect;
            bool HasClipRect;
        };

        // src: PC_PDB_2019 0x1422d4390
        DICommand_Draw::DICommand_Draw(DrawableImage* image, TreeRoot* root, const Rect<long>* clipRect)
            : DICommandImpl<DICommand_Draw, DICommand>(image), pRoot((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_DICommand_Draw_vftable, root)), HasClipRect(clipRect != 0)
        {
            if (clipRect)
                ClipRect.SetRect(clipRect->x1, clipRect->y1, clipRect->x2, clipRect->y2);
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_Draw_ctor_DrawableImage

// @f4 0x1422d4430
namespace ns_Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_FillRect_vftable[];

void* Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_FillRect_vftable;
    int value = apArg2->m1c;
    int value2 = apArg2->m18;
    int value3 = apArg2->m14;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = value3;
    apArg1->m18 = value2;
    apArg1->m1c = value;
    apArg1->m20 = apArg2->m20;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect

// @f4 0x1422d44a0
namespace ns_Scaleform_Render_DICommand_FillRect_ctor_DrawableImage {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object2*, void*, void*);
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};

struct Object4
{
    int m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_FillRect_vftable[];

void* Scaleform_Render_DICommand_FillRect_ctor_DrawableImage(Object* apArg1, Object2* apArg2, Object3* apArg3, Object4* apArg4)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2 != 0)
    {
        apArg2->vf1(apArg2, apArg3, apArg4);
    }
    apArg1->m8 = apArg2;
    apArg1->m0 = Scaleform_Render_DICommand_FillRect_vftable;
    int value = apArg3->mc;
    int value2 = apArg3->m8;
    int value3 = apArg3->m4;
    apArg1->m10 = apArg3->m0;
    apArg1->m14 = value3;
    apArg1->m18 = value2;
    apArg1->m1c = value;
    apArg1->m20 = apArg4->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_FillRect_ctor_DrawableImage

// @f4 0x1422d4520
namespace ns_Scaleform_Render_DICommand_FloodFill_ctor_DICommand_FloodFill {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_FloodFill_vftable[];

void* Scaleform_Render_DICommand_FloodFill_ctor_DICommand_FloodFill(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_FloodFill_vftable;
    int value = apArg2->m14;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = value;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_FloodFill_ctor_DICommand_FloodFill

// @f4 0x1422d4580
namespace ns_Scaleform_Render_DICommand_FloodFill_ctor_DrawableImage {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object2*, void*, void*);
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object4
{
    int m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_FloodFill_vftable[];

void* Scaleform_Render_DICommand_FloodFill_ctor_DrawableImage(Object* apArg1, Object2* apArg2, Object3* apArg3, Object4* apArg4)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2 != 0)
    {
        apArg2->vf1(apArg2, apArg3, apArg4);
    }
    apArg1->m8 = apArg2;
    apArg1->m0 = Scaleform_Render_DICommand_FloodFill_vftable;
    int value = apArg3->m4;
    apArg1->m10 = apArg3->m0;
    apArg1->m14 = value;
    apArg1->m18 = apArg4->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_FloodFill_ctor_DrawableImage

// @f4 0x1422d4600
namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect {
struct UnknownBase
{
    virtual void unknown000();
    virtual void unknown008();
};

struct Source
{
    uint8_t unknown000[8];
    UnknownBase* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    uint8_t unknown018;
    uint8_t unknown019[7];
    void* unknown020;
};

struct Target
{
    unsigned char* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    uint8_t unknown018;
    uint8_t unknown019[7];
    void* unknown020;
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_GetColorBoundsRect_vftable[];

Target* Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(Target* object, const Source& source)
{
    object->unknown000 = Scaleform_Render_DICommand_vftable;
    UnknownBase* base = source.unknown008;
    if (base != NULL)
    {
        base->unknown008();
    }
    object->unknown008 = source.unknown008;
    object->unknown000 = Scaleform_Render_DICommand_GetColorBoundsRect_vftable;
    object->unknown010 = source.unknown010;
    object->unknown014 = source.unknown014;
    object->unknown018 = source.unknown018;
    object->unknown020 = source.unknown020;
    return object;
}
}   // namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect

// @f4 0x1422d4670
namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_GetColorBoundsRect_vftable[];

uint64_t * Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DrawableImage(uint64_t *argument1,int64_t *argument2,uint32_t argument3,uint32_t argument4, uint8_t argument5,uint64_t argument6)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *(uint32_t *)(argument1 + 2) = argument3;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_GetColorBoundsRect_vftable);
  *(uint32_t *)((int64_t)argument1 + 0x14) = argument4;
  *(uint8_t *)(argument1 + 3) = argument5;
  argument1[4] = argument6;
  if ((char)argument2[9] == '\0') {
    *(uint8_t *)((int64_t)argument1 + 0x13) = 0;
  }
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DrawableImage

// @f4 0x1422d46f0
namespace ns_Scaleform_Render_DICommand_GetPixel32_ctor_DICommand_GetPixel32 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_GetPixel32_vftable[];

void* Scaleform_Render_DICommand_GetPixel32_ctor_DICommand_GetPixel32(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_GetPixel32_vftable;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixel32_ctor_DICommand_GetPixel32

// @f4 0x1422d4750
namespace ns_Scaleform_Render_DICommand_GetPixel32_ctor_DrawableImage {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object2*, int, int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_GetPixel32_vftable[];

void* Scaleform_Render_DICommand_GetPixel32_ctor_DrawableImage(Object* apArg1, Object2* apArg2, int apArg3, int apArg4, void* apArg5)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2 != 0)
    {
        apArg2->vf1(apArg2, apArg3, apArg4);
    }
    (&apArg1->m8)[0] = apArg2;
    apArg1->m10 = apArg3;
    apArg1->m0 = Scaleform_Render_DICommand_GetPixel32_vftable;
    apArg1->m18 = apArg5;
    apArg1->m14 = apArg4;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixel32_ctor_DrawableImage

// @f4 0x1422d47c0
namespace ns_Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels {
struct RefCounted {
    virtual void vf0();
    virtual void vf1();
};

struct DICommand_GetPixels {
    void* m0;
    RefCounted* m8;
    int m10;
    int m14;
    int m18;
    int m1c;
    void* m20;
    bool* m28;

    void* Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(const DICommand_GetPixels& that);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_GetPixels_vftable[];

void* DICommand_GetPixels::Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(const DICommand_GetPixels& that) {
    m0 = Scaleform_Render_DICommand_vftable;
    if (that.m8) {
        that.m8->vf1();
    }
    m8 = that.m8;
    m0 = Scaleform_Render_DICommand_GetPixels_vftable;
    int t10 = that.m10;
    int t1c = that.m1c;
    int t18 = that.m18;
    int t14 = that.m14;
    m10 = t10;
    m14 = t14;
    m18 = t18;
    m1c = t1c;
    m20 = that.m20;
    m28 = that.m28;
    return this;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels

// @f4 0x1422d4840
namespace ns_Scaleform_Render_DICommand_GetPixels_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_GetPixels_vftable[];

uint64_t * Scaleform_Render_DICommand_GetPixels_ctor_DrawableImage(uint64_t *argument1,int64_t *argument2,uint32_t *argument3,uint64_t argument4, uint64_t argument5)
{
  uint32_t value1;
  uint32_t value2;
  uint32_t value3;

  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_GetPixels_vftable);
  value1 = argument3[3];
  value2 = argument3[2];
  value3 = argument3[1];
  *(uint32_t *)(argument1 + 2) = *argument3;
  *(uint32_t *)((int64_t)argument1 + 0x14) = value3;
  *(uint32_t *)(argument1 + 3) = value2;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = value1;
  argument1[5] = argument5;
  argument1[4] = argument4;
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixels_ctor_DrawableImage

// @f4 0x1422d48d0
namespace ns_Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_Histogram_vftable[];

void* Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_Histogram_vftable;
    int value = apArg2->m1c;
    int value2 = apArg2->m18;
    int value3 = apArg2->m14;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = value3;
    apArg1->m18 = value2;
    apArg1->m1c = value;
    apArg1->m20 = apArg2->m20;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram

// @f4 0x1422d4940
namespace ns_Scaleform_Render_DICommand_Histogram_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_Histogram_vftable[];

uint64_t * Scaleform_Render_DICommand_Histogram_ctor_DrawableImage(uint64_t *argument1,int64_t *argument2,uint32_t *argument3,uint64_t argument4)
{
  uint32_t value1;
  uint32_t value2;
  uint32_t value3;

  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_Histogram_vftable);
  value1 = argument3[3];
  value2 = argument3[2];
  value3 = argument3[1];
  *(uint32_t *)(argument1 + 2) = *argument3;
  *(uint32_t *)((int64_t)argument1 + 0x14) = value3;
  *(uint32_t *)(argument1 + 3) = value2;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = value1;
  argument1[4] = argument4;
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommand_Histogram_ctor_DrawableImage

// @f4 0x1422d49c0
namespace ns_Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest {
typedef uint64_t vfunc_t(...);

extern uint8_t Scaleform_Render_DICommand_vftable;
extern uint8_t Scaleform_Render_DICommand_HitTest_vftable;

uint8_t * Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_vftable);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_HitTest_vftable);
    if (*(int64_t **)(a1 + 0x10) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 0x10) + 8)))(*(int64_t **)(a1 + 0x10));
    }
    *(uint64_t *)(self + 0x10) = *(uint64_t *)(a1 + 0x10);
    v2 = *(uint32_t *)(a1 + 0x24);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v3 = *(uint32_t *)(a1 + 0x20);
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint32_t *)(self + 0x20) = v3;
    *(uint32_t *)(self + 0x24) = v2;
    v1 = *(uint32_t *)(a1 + 0x2c);
    *(uint32_t *)(self + 0x28) = *(uint32_t *)(a1 + 0x28);
    *(uint32_t *)(self + 0x2c) = v1;
    v1 = *(uint32_t *)(a1 + 0x34);
    *(uint32_t *)(self + 0x30) = *(uint32_t *)(a1 + 0x30);
    *(uint32_t *)(self + 0x34) = v1;
    *(uint32_t *)(self + 0x38) = *(uint32_t *)(a1 + 0x38);
    *(uint32_t *)(self + 0x3c) = *(uint32_t *)(a1 + 0x3c);
    *(uint64_t *)(self + 0x40) = *(uint64_t *)(a1 + 0x40);
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest

// @f4 0x1422d4a70
namespace ns_Scaleform_Render_DICommand_HitTest_ctor_Rect {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int32_t m18; // +0x18
    unsigned int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    uint8_t pad30[0x8];
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    void* Scaleform_Render_DICommand_HitTest_ctor_Rect(Object2* apArg2, Object4* apArg3, Object3* apArg4, int apArg5, void* apArg6);
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object2*, void*, void*);
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};

struct Object4
{
    int m0; // +0x0
    int m4; // +0x4
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern bool Scaleform_Render_DICommand_HitTest_vftable[];

void* Object::Scaleform_Render_DICommand_HitTest_ctor_Rect(Object2* apArg2, Object4* apArg3, Object3* apArg4, int apArg5, void* __restrict apArg6)
{
    this->m0 = Scaleform_Render_DICommand_vftable;
    if (0 != apArg2)
    {
        apArg2->vf1(apArg2, apArg3, apArg4);
    }
    this->m8 = apArg2;
    this->m0 = Scaleform_Render_DICommand_HitTest_vftable;
    this->m10 = 0;
    int value2;
    int value3 = apArg4->mc;
    value2 = apArg4->m4;
    int value4 = apArg4->m8;
    this->m18 = apArg4->m0;
    this->m1c = value2;
    this->m20 = value4;
    this->m24 = value3;
    int value6 = apArg3->m4;
    this->m28 = apArg3->m0;
    this->m2c = value6;
    this->m38 = apArg5;
    this->m40 = apArg6;
    this->m3c = 0;
    return this;
}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_ctor_Rect

// @f4 0x1422d4b20
namespace ns_Scaleform_Render_DICommand_HitTest_ctor_ImageBase {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_HitTest_vftable[];

uint64_t * Scaleform_Render_DICommand_HitTest_ctor_ImageBase(uint64_t *argument1,int64_t *argument2,int64_t *argument3,uint32_t *argument4, uint32_t *argument5,uint32_t argument6,uint32_t argument7,uint64_t argument8)
{
  uint32_t value1;

  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_HitTest_vftable);
  if (argument3 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument3 + 8)))((uint64_t)(argument3));
  }
  argument1[2] = (uint64_t)argument3;
  argument1[3] = 0;
  argument1[4] = 0;
  value1 = argument4[1];
  *(uint32_t *)(argument1 + 5) = *argument4;
  *(uint32_t *)((int64_t)argument1 + 0x2c) = value1;
  value1 = argument5[1];
  *(uint32_t *)(argument1 + 6) = *argument5;
  *(uint32_t *)((int64_t)argument1 + 0x34) = value1;
  *(uint32_t *)(argument1 + 7) = argument6;
  *(uint32_t *)((int64_t)argument1 + 0x3c) = argument7;
  argument1[8] = argument8;
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_ctor_ImageBase

// @f4 0x1422d4bd0
namespace ns_Scaleform_Render_DICommand_Merge_ctor_DICommand_Merge {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

extern unsigned char Scaleform_Render_DICommand_Merge_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_Merge_ctor_DICommand_Merge(Object* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_Merge_vftable;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = apArg2->m3c;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Merge_ctor_DICommand_Merge

// @f4 0x1422d4c20
namespace ns_Scaleform_Render_DICommand_Merge_ctor_DrawableImage {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

extern unsigned char Scaleform_Render_DICommand_Merge_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(void*, void*, void*, void*, void*);

void* Scaleform_Render_DICommand_Merge_ctor_DrawableImage(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, int apArg7, int apArg8, int apArg9)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(apArg1, apArg2, apArg3, apArg4, apArg5);
    apArg1->m0 = Scaleform_Render_DICommand_Merge_vftable;
    apArg1->m30 = apArg6;
    apArg1->m34 = apArg7;
    apArg1->m38 = apArg8;
    apArg1->m3c = apArg9;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Merge_ctor_DrawableImage

// @f4 0x1422d4c70
namespace ns_Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_Noise_vftable[];

void* Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_Noise_vftable;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m20 = apArg2->m20;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise

// @f4 0x1422d4ce0
namespace ns_Scaleform_Render_DICommand_Noise_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_Noise_vftable[];

uint64_t * Scaleform_Render_DICommand_Noise_ctor_DrawableImage(uint64_t *argument1,int64_t *argument2,uint32_t argument3,uint32_t argument4, uint32_t argument5,uint32_t argument6,uint8_t argument7)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *(uint32_t *)(argument1 + 2) = argument3;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_Noise_vftable);
  *(uint32_t *)(argument1 + 3) = argument5;
  *(uint32_t *)((int64_t)argument1 + 0x14) = argument4;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = argument6;
  *(uint8_t *)(argument1 + 4) = argument7;
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommand_Noise_ctor_DrawableImage

// @f4 0x1422d4d60
namespace ns_Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap {
// src: PC_PDB_2019 0x1422d4d60

extern "C" char Scaleform_Render_DICommand_PaletteMap_vftable[];

namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void* Alloc(unsigned size, unsigned flags);
    virtual void v11();
    virtual void Free(void* p);
};

}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

struct DICommand_SourceRect {
    void* vptr;                  // +0x00
    void* pImage;                // +0x08
    void* pSource;               // +0x10
    int rect[4];                 // +0x18
    int pt[2];                   // +0x28
    unsigned long* Channels;     // +0x30
    unsigned int ChannelMask;    // +0x38

    DICommand_SourceRect(DICommand_SourceRect const& other);
};

struct DICommand_PaletteMap : DICommand_SourceRect {
    DICommand_PaletteMap(DICommand_PaletteMap const& other);
};

DICommand_PaletteMap::DICommand_PaletteMap(DICommand_PaletteMap const& other)
    : DICommand_SourceRect(other)
{
    vptr = Scaleform_Render_DICommand_PaletteMap_vftable;
    ChannelMask = other.ChannelMask;
    Channels = (unsigned long*)Scaleform_Memory_pGlobalHeap->Alloc(0x1000, 0);
    memcpy(Channels, other.Channels, 0x1000);
}

}
}
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap

// @f4 0x1422d4e30
namespace ns_Scaleform_Render_DICommand_PaletteMap_ctor_DrawableImage {
namespace Scaleform {
class MemoryHeap {
    struct Operations {
        void *beforeAlloc[10];
        void *(*Alloc)(MemoryHeap *, size_t, const void *);
    } *operations;
public:
    void *Alloc(size_t bytes) { return operations->Alloc(this, bytes, 0); }
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
namespace Render {
class DrawableImage;
template<class T> class Rect { T x1,y1,x2,y2; };
template<class T> class Point { T x,y; };
struct DICommand_SourceRect {
    const void *operations;
    DrawableImage *pImage, *pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
    DICommand_SourceRect(DrawableImage *, DrawableImage *, const Rect<long>&, const Point<long>&);
};
template<class Command> struct DICommand_SourceRectImpl : DICommand_SourceRect {
    DICommand_SourceRectImpl(DrawableImage *image, DrawableImage *source, const Rect<long>& sr, const Point<long>& dp)
        : DICommand_SourceRect(image,source,sr,dp) {}
};
extern const void *const Scaleform_Render_DICommand_PaletteMap_vftable[];
struct DICommand_PaletteMap : DICommand_SourceRectImpl<DICommand_PaletteMap> {
    unsigned long *Channels;
    unsigned ChannelMask;
    DICommand_PaletteMap(DrawableImage *,DrawableImage *,const Rect<long>&,const Point<long>&,unsigned long **);
};
// src: PC_PDB_2019 0x1422d4e30
DICommand_PaletteMap::DICommand_PaletteMap(DrawableImage *image, DrawableImage *source, const Rect<long>& sr,
                                           const Point<long>& dp, unsigned long **channels)
    : DICommand_SourceRectImpl<DICommand_PaletteMap>(image,source,sr,dp), ChannelMask(0) {
    operations = Scaleform_Render_DICommand_PaletteMap_vftable;
    Channels = static_cast<unsigned long *>(Scaleform_Memory_pGlobalHeap->Alloc(4096));
    memset(Channels,0,4096);
    for (unsigned i=0;i<4;++i) {
        if (channels[i]) {
            ChannelMask |= 1u << i;
            memcpy(Channels + 256*i, channels[i], 256*sizeof(unsigned long));
        }
    }
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_ctor_DrawableImage

// @f4 0x1422d50f0
namespace ns_Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    void* m8;
    int m10;
    int m14;
    int m18;
    int m1c;
    uint8_t m20;
    uint8_t m21;
    uint8_t pad22[0x2];
    int m24;
    uint8_t m28;
    uint8_t pad29[0x3];
    uint32_t m2c[32];
    uint32_t mac;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    int m10;
    int m14;
    int m18;
    int m1c;
    uint8_t m20;
    uint8_t m21;
    uint8_t pad22[0x2];
    int m24;
    uint8_t m28;
    uint8_t pad29[0x3];
    uint32_t m2c[32];
    uint32_t mac;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern "C" void* Scaleform_Render_DICommand_vftable;
extern "C" void* Scaleform_Render_DICommand_PerlinNoise_vftable;

void* Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = &Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = &Scaleform_Render_DICommand_PerlinNoise_vftable;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m20 = apArg2->m20;
    apArg1->m21 = apArg2->m21;
    apArg1->m24 = apArg2->m24;
    apArg1->m28 = apArg2->m28;
    apArg1->mac = apArg2->mac;
    if (apArg2->mac != 0)
    {
        uint64_t size = (uint64_t)apArg2->mac << 2;
        if (size > 0x80)
            size = 0x80;
        memcpy(apArg1->m2c, apArg2->m2c, size);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise

// @f4 0x1422d51b0
namespace ns_Scaleform_Render_DICommand_PerlinNoise_ctor_DrawableImage {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    float m10; // +0x10
    float m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    uint8_t pad22[0x2];
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x3];
    unsigned char m2c; // +0x2c
    uint8_t pad2d[0x7f];
    int mac; // +0xac
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_PerlinNoise_vftable[];
void* memcpy_2(void*, void*, unsigned __int64);

void* Scaleform_Render_DICommand_PerlinNoise_ctor_DrawableImage(Object* apArg1, Object2* apArg2, float apArg3, float apArg4, int apArg5, int apArg6, unsigned char apArg7, unsigned char apArg8, int apArg9, unsigned char apArg10, void* apArg11, int apArg12)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2 != 0)
    {
        apArg2->vf1();
    }
    (&apArg1->m8)[0] = apArg2;
    apArg1->m10 = apArg3;
    apArg1->m14 = apArg4;
    apArg1->m0 = Scaleform_Render_DICommand_PerlinNoise_vftable;
    apArg1->m18 = apArg5;
    apArg1->m1c = apArg6;
    apArg1->m20 = apArg7;
    apArg1->m21 = apArg8;
    apArg1->m24 = apArg9;
    apArg1->m28 = apArg10;
    apArg1->mac = ((unsigned int)apArg12 < 0x10 ? apArg12 : 0x10);
    if (apArg12 != 0)
    {
        memcpy_2(&apArg1->m2c, apArg11, ((unsigned __int64)(unsigned int)apArg12) << 2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_PerlinNoise_ctor_DrawableImage

// @f4 0x1422d5290
namespace ns_Scaleform_Render_DICommand_PixelDissolve_ctor_DICommand_PixelDissolve {
typedef uint64_t vfunc_t(...);

extern uint8_t Scaleform_Render_DICommand_vftable;
extern uint8_t Scaleform_Render_DICommand_PixelDissolve_vftable;

uint8_t * Scaleform_Render_DICommand_PixelDissolve_ctor(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_vftable);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_PixelDissolve_vftable);
    if (*(int64_t **)(a1 + 0x10) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 0x10) + 8)))(*(int64_t **)(a1 + 0x10));
    }
    *(uint64_t *)(self + 0x10) = *(uint64_t *)(a1 + 0x10);
    v2 = *(uint32_t *)(a1 + 0x24);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v3 = *(uint32_t *)(a1 + 0x20);
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint32_t *)(self + 0x20) = v3;
    *(uint32_t *)(self + 0x24) = v2;
    v1 = *(uint32_t *)(a1 + 0x2c);
    *(uint32_t *)(self + 0x28) = *(uint32_t *)(a1 + 0x28);
    *(uint32_t *)(self + 0x2c) = v1;
    *(uint32_t *)(self + 0x30) = *(uint32_t *)(a1 + 0x30);
    *(uint32_t *)(self + 0x34) = *(uint32_t *)(a1 + 0x34);
    *(uint32_t *)(self + 0x38) = *(uint32_t *)(a1 + 0x38);
    *(uint64_t *)(self + 0x40) = *(uint64_t *)(a1 + 0x40);
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_PixelDissolve_ctor_DICommand_PixelDissolve

// @f4 0x1422d53f0
namespace ns_Scaleform_Render_DICommand_Scroll_ctor_DICommand_Scroll {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char Scaleform_Render_DICommand_Scroll_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_Scroll_ctor(Object* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_Scroll_vftable;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Scroll_ctor_DICommand_Scroll

// @f4 0x1422d54e0
namespace ns_Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    unsigned char m1c; // +0x1c
    unsigned char m1d; // +0x1d
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    unsigned char m1c; // +0x1c
    unsigned char m1d; // +0x1d
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_SetPixel32_vftable[];

void* Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_SetPixel32_vftable;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m1d = apArg2->m1d;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32

// @f4 0x1422d5550
namespace ns_Scaleform_Render_DICommand_SetPixel32_ctor_DrawableImage {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    unsigned char m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object2*, int, int);
};

struct Object3
{
    int m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_SetPixel32_vftable[];

void* Scaleform_Render_DICommand_SetPixel32_ctor_DrawableImage(Object* apArg1, Object2* apArg2, int apArg3, int apArg4, Object3* apArg5, unsigned char apArg6)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2 != 0)
    {
        apArg2->vf1(apArg2, apArg3, apArg4);
    }
    (&apArg1->m8)[0] = apArg2;
    apArg1->m10 = apArg3;
    apArg1->m14 = apArg4;
    apArg1->m0 = Scaleform_Render_DICommand_SetPixel32_vftable;
    (&apArg1->m18)[0] = apArg5->m0;
    apArg1->m1c = apArg6;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixel32_ctor_DrawableImage

// @f4 0x1422d55d0
namespace ns_Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels {
typedef uint64_t vfunc_t(...);

extern uint8_t Scaleform_Render_DICommand_vftable;
extern uint8_t Scaleform_Render_DICommand_SetPixels_vftable;

uint8_t * Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_vftable);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_SetPixels_vftable);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v2 = *(uint32_t *)(a1 + 0x18);
    v3 = *(uint32_t *)(a1 + 0x14);
    *(uint32_t *)(self + 0x10) = *(uint32_t *)(a1 + 0x10);
    *(uint32_t *)(self + 0x14) = v3;
    *(uint32_t *)(self + 0x18) = v2;
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint64_t *)(self + 0x20) = *(uint64_t *)(a1 + 0x20);
    *(uint64_t *)(self + 0x28) = *(uint64_t *)(a1 + 0x28);
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels

// @f4 0x1422d5650
namespace ns_Scaleform_Render_DICommand_SetPixels_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_SetPixels_vftable[];

uint64_t * Scaleform_Render_DICommand_SetPixels_ctor_DrawableImage(uint64_t *argument1,int64_t *argument2,uint32_t *argument3,uint64_t argument4, uint64_t argument5)
{
  uint32_t value1;
  uint32_t value2;
  uint32_t value3;

  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_SetPixels_vftable);
  value1 = argument3[3];
  value2 = argument3[2];
  value3 = argument3[1];
  *(uint32_t *)(argument1 + 2) = *argument3;
  *(uint32_t *)((int64_t)argument1 + 0x14) = value3;
  *(uint32_t *)(argument1 + 3) = value2;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = value1;
  argument1[5] = argument5;
  argument1[4] = argument4;
  return argument1;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixels_ctor_DrawableImage

// @f4 0x1422d56e0
namespace ns_Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect {
typedef uint64_t vfunc_t(...);

extern uint8_t Scaleform_Render_DICommand_vftable;
extern uint8_t Scaleform_Render_DICommand_SourceRect_vftable;

uint8_t * Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_vftable);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_SourceRect_vftable);
    if (*(int64_t **)(a1 + 0x10) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 0x10) + 8)))(*(int64_t **)(a1 + 0x10));
    }
    *(uint64_t *)(self + 0x10) = *(uint64_t *)(a1 + 0x10);
    v2 = *(uint32_t *)(a1 + 0x24);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v3 = *(uint32_t *)(a1 + 0x20);
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint32_t *)(self + 0x20) = v3;
    *(uint32_t *)(self + 0x24) = v2;
    v1 = *(uint32_t *)(a1 + 0x2c);
    *(uint32_t *)(self + 0x28) = *(uint32_t *)(a1 + 0x28);
    *(uint32_t *)(self + 0x2c) = v1;
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect

// @f4 0x1422d5770
namespace ns_Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage {
namespace Scaleform {
namespace Render {

extern void* Scaleform_Render_DICommand_vftable;
extern void* Scaleform_Render_DICommand_SourceRect_vftable;

class DrawableImage {
public:
    virtual void Release();
    virtual void AddRef();
};

template<class T> class Ptr {
public:
    T* pObject;
    Ptr(T* p) { if (p) p->AddRef(); pObject = p; }
};

template<class T> class Point {
public:
    T x;
    T y;
    Point(T px, T py) : x(px), y(py) {}
};

template<class T> class RectData {
public:
    T Left;
    T Top;
    T Right;
    T Bottom;
    RectData(T l, T t, T r, T b) : Left(l), Top(t), Right(r), Bottom(b) {}
};

template<class T> class Rect : public RectData<T> {
public:
    Rect(T l, T t, T r, T b) : RectData<T>(l, t, r, b) {}
};

class DICommandBase {
public:
    void* vptr;
    DICommandBase() : vptr(&Scaleform_Render_DICommand_vftable) {}
};

class DICommand : public DICommandBase {
public:
    Ptr<DrawableImage> pImage;
    DICommand(DrawableImage* image, void* vt) : pImage(image) { vptr = vt; }
};

class DICommand_SourceRect : public DICommand {
public:
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp);
};

// src: PC_PDB_2019 0x1422d5770
DICommand_SourceRect::DICommand_SourceRect(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp)
    : DICommand(image, &Scaleform_Render_DICommand_SourceRect_vftable), pSource(source),
      SourceRect(sr.Left, sr.Top, sr.Right, sr.Bottom),
      DestPoint(dp.x, dp.y)
{
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage

// @f4 0x1422d5810
namespace ns_Scaleform_Render_DICommand_Threshold_ctor_DICommand_Threshold {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char Scaleform_Render_DICommand_Threshold_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_Threshold_ctor_DICommand_Threshold(Object* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_Threshold_vftable;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = apArg2->m3c;
    apArg1->m40 = apArg2->m40;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Threshold_ctor_DICommand_Threshold

// @f4 0x1422d5860
namespace ns_Scaleform_Render_DICommand_Threshold_ctor_DrawableImage {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char Scaleform_Render_DICommand_Threshold_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(void*, void*, void*, void*, void*);

void* Scaleform_Render_DICommand_Threshold_ctor_DrawableImage(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, int apArg7, int apArg8, int apArg9, unsigned char apArg10)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(apArg1, apArg2, apArg3, apArg4, apArg5);
    apArg1->m0 = Scaleform_Render_DICommand_Threshold_vftable;
    apArg1->m30 = apArg6;
    apArg1->m34 = apArg7;
    apArg1->m38 = apArg8;
    apArg1->m3c = apArg9;
    apArg1->m40 = apArg10;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Threshold_ctor_DrawableImage

// @f4 0x1422d5bc0
namespace ns_Scaleform_Render_DrawableImageContext_ctor {
// src: PC_PDB_2019 0x1422d5bc0 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_Render_DrawableImageContext_vftable_RefCountBase[];
extern uint8_t Scaleform_Render_DrawableImageContext_vftable_ContextImpl[];
uint8_t* Scaleform_Lock_ctor(uint8_t*, uint32_t);
uint8_t* Scaleform_Render_ContextImpl_Context_ctor(uint8_t*, uint8_t*);
uint8_t* Scaleform_Render_DICommandQueue_ctor(uint8_t*, uint8_t*);
void Scaleform_RefCountImpl_Release(uint8_t*);
void Scaleform_Render_ContextImpl_Context_AddCaptureNotify(uint8_t*, uint8_t*);

struct Vol_148_uint64_t
{
    uint8_t pad0[0x148];
    uint64_t volatile f;
};

struct Vol_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t Scaleform_Render_DrawableImageContext_ctor(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3)
{
    uint32_t h8;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint8_t* r4;
    uint64_t t5;
    uint64_t t6;
    uint64_t r7;
    uint8_t* t8;
    uint8_t* r9;
    *(uint64_t*)(a0) = (uint64_t)Scaleform_RefCountImplCore_vftable;
    ((Vol_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0 + 0x28) = (uint64_t)0;
    ((Vol_148_uint64_t*)(a0))->f = a1;
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint64_t*)(a0) = (uint64_t)Scaleform_Render_DrawableImageContext_vftable_RefCountBase;
    *(uint64_t*)(a0 + 0x150) = a2;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)Scaleform_Render_DrawableImageContext_vftable_ContextImpl;
    Scaleform_Lock_ctor((a0 + 0x158), 0);
    *(uint64_t*)(a0 + 0x180) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x188) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x190) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x198) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x1a0) = *(uint64_t*)((uint8_t*)(uint8_t*)a3);
    *(uint64_t*)(a0 + 0x1a8) = *(uint64_t*)((uint8_t*)(uint8_t*)a3 + 0x8);
    *(uint64_t*)(a0 + 0x1b0) = *(uint64_t*)((uint8_t*)(uint8_t*)a3 + 0x10);
    *(uint64_t*)(a0 + 0x1b8) = *(uint64_t*)((uint8_t*)(uint8_t*)a3 + 0x18);
    if (((uint64_t)(a0 + 0x38) != (uint64_t)0)) {
        t0 = Scaleform_Memory_pGlobalHeap;
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
        r2 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x78))(t0, a0);
        t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x78);
        r4 = Scaleform_Render_ContextImpl_Context_ctor((a0 + 0x38), (uint8_t*)r2);
        v0 = (a0 + 0x38);
        v1 = r4;
    } else {
        v0 = 0;
        v1 = 0;
    }
    *(uint64_t*)(a0 + 0x30) = (uint64_t)v1;
    t5 = Scaleform_Memory_pGlobalHeap;
    h8 = 2;
    t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5);
    r7 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x70))(t5, a0, 0xf0, (uint8_t*)&h8);
    t8 = *(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x70);
    if ((r7 != (uint64_t)0)) {
        r9 = Scaleform_Render_DICommandQueue_ctor((uint8_t*)r7, a0);
        v2 = r9;
        v3 = r9;
    } else {
        v2 = 0;
        v3 = 0;
    }
    if ((*(uint64_t*)(a0 + 0x198) != (uint64_t)0)) {
        Scaleform_RefCountImpl_Release((uint8_t*)*(uint64_t*)(a0 + 0x198));
    }
    *(uint64_t*)(a0 + 0x198) = (uint64_t)v2;
    if ((((uint64_t*)(a0 + 0x148))[0] != (uint64_t)0)) {
        Scaleform_Render_ContextImpl_Context_AddCaptureNotify((uint8_t*)*(uint64_t*)(a0 + 0x148), (a0 + 0x10));
    }
    return (uint64_t)a0;
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_ctor

// @f4 0x1422d62d0
namespace ns_Scaleform_Render_DICommand_ApplyFilter_dtor {
extern uint8_t Scaleform_Render_DICommand_vftable;

struct VirtualItem {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

void Scaleform_RefCountImpl_Release(void* item);

struct ResettableObject {
    void* vtable;
    VirtualItem* item08;
    VirtualItem* item10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* item30;
};

void Scaleform_Render_DICommand_ApplyFilter_dtor(ResettableObject* self)
{
    if (self->item30)
        Scaleform_RefCountImpl_Release(self->item30);

    if (self->item10)
        self->item10->unk10();

    void** slot = &self->vtable;
    *slot++ = &Scaleform_Render_DICommand_vftable;
    VirtualItem* item = (VirtualItem*)*slot;
    if (item)
        item->unk10();
}
}   // namespace ns_Scaleform_Render_DICommand_ApplyFilter_dtor

// @f4 0x1422d6380
namespace ns_Scaleform_Render_DICommand_Compare_dtor {
struct Interface
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

struct Owner
{
    void* vtable;
    Interface* field08;
    Interface* field10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Interface* field30;
};

extern uint8_t Scaleform_Render_DICommand_vftable;

void Scaleform_Render_DICommand_Compare_dtor(Owner* object)
{
    if (object->field30)
        object->field30->unk10();
    if (object->field10)
        object->field10->unk10();
    void** slot = &object->vtable;
    *slot = &Scaleform_Render_DICommand_vftable;
    Interface* child = object->field08;
    if (child)
        child->unk10();
}
}   // namespace ns_Scaleform_Render_DICommand_Compare_dtor

// @f4 0x1422d6410
namespace ns_Scaleform_Render_DICommand_CopyPixels_dtor {
struct Interface
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

struct Owner
{
    void* vtable;
    Interface* field08;
    Interface* field10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Interface* field30;
};

extern uint8_t Scaleform_Render_DICommand_vftable;

void Scaleform_Render_DICommand_CopyPixels_dtor(Owner* object)
{
    if (object->field30)
        object->field30->unk10();
    if (object->field10)
        object->field10->unk10();
    void** slot = &object->vtable;
    *slot = &Scaleform_Render_DICommand_vftable;
    Interface* child = object->field08;
    if (child)
        child->unk10();
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_dtor

// @f4 0x1422d6600
namespace ns_Scaleform_Render_DICommand_PaletteMap_dtor {
// src: PC_PDB_2019 0x1422d6600

namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* p);
};

}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" char Scaleform_Render_DICommand_PaletteMap_vftable[];
extern "C" char Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {

class RefCountImpl {
public:
    virtual void dtor();
    virtual void AddRef();
    virtual void Release();
};

struct Ptr {
    RefCountImpl* pObject;
    void Release() {
        if (pObject) {
            pObject->Release();
        }
    }
};

struct DICommand {
    void* vptr;                 // +0x00
    Ptr pImage;                 // +0x08
    Ptr pSource;                // +0x10
    int rect[4];                // +0x18
    int pt[2];                  // +0x28
    unsigned long* Channels;    // +0x30
    unsigned int ChannelMask;   // +0x38
};

struct DICommand_PaletteMap {
    void* vptr;                 // +0x00
    Ptr pImage;                 // +0x08
    Ptr pSource;                // +0x10
    int rect[4];                // +0x18
    int pt[2];                  // +0x28
    unsigned long* Channels;    // +0x30
    unsigned int ChannelMask;   // +0x38

    ~DICommand_PaletteMap();
};

}
}

// src: PC_PDB_2019 0x1422d6600
Scaleform::Render::DICommand_PaletteMap::~DICommand_PaletteMap() {
    unsigned long* ch = Channels;
    vptr = Scaleform_Render_DICommand_PaletteMap_vftable;
    if (ch) {
        Scaleform_Memory_pGlobalHeap->Free(ch);
    }
    Channels = 0;
    pSource.Release();
    vptr = Scaleform_Render_DICommand_vftable;
    pImage.Release();
}
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_dtor

// @f4 0x1422d69c0
namespace ns_Scaleform_Render_DrawableImageContext_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x18];
    void* m30; // +0x30
    uint8_t pad38[0x110];
    void* m148; // +0x148
    uint8_t pad150[0x8];
    unsigned char m158; // +0x158
    uint8_t pad159[0x27];
    void* m180; // +0x180
    uint8_t pad188[0x10];
    void* m198; // +0x198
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
extern unsigned char Scaleform_Render_DrawableImageContext_vftable_RefCountBase[];
extern unsigned char Scaleform_Render_DrawableImageContext_vftable_ContextImpl[];
void Scaleform_RefCountImplCore_dtor(Object*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_Lock_dtor(void*);
void Scaleform_Render_ContextImpl_Context_dtor(void*);
void Scaleform_Render_ContextImpl_ContextCaptureNotify_dtor(void*);
void Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify(void*, void*);
void Scaleform_Render_DrawableImageContext_processTreeRootKillList(Object*);

void Scaleform_Render_DrawableImageContext_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_Render_DrawableImageContext_vftable_RefCountBase;
    apArg1->m10 = Scaleform_Render_DrawableImageContext_vftable_ContextImpl;
    if (apArg1->m30 != 0)
    {
        Scaleform_Render_DrawableImageContext_processTreeRootKillList(apArg1);
        Scaleform_Render_ContextImpl_Context_dtor(apArg1->m30);
        apArg1->m30 = 0;
    }
    if (apArg1->m148 != 0)
    {
        Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify(apArg1->m148, &apArg1->m10);
    }
    if (apArg1->m198 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m198);
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m180);
    Scaleform_Lock_dtor(&apArg1->m158);
    Scaleform_Render_ContextImpl_ContextCaptureNotify_dtor(&apArg1->m10);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_dtor

// @f4 0x1422d6a80
namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_operator_assign_Render_DrawableImage {
// src: PC_PDB_2019 0x1422d6a80
namespace Scaleform
{
	namespace Render
	{
		class DICommandQueue;
	}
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

	template class Ptr<Render::DICommandQueue>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_operator_assign_Render_DrawableImage

// @f4 0x1422d6ac0
namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_operator_assign_Render_DrawableImage_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_DICommandQueue_operator_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_operator_assign_Render_DrawableImage_2

// @f4 0x1422d6b00
namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_operator_assign {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object*);
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void* Scaleform_Ptr_Scaleform_Render_DrawableImage_operator_assign(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf1(apArg2);
    }
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2();
    }
    apArg1->m0 = (Object4*)apArg2->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_operator_assign

// @f4 0x1422d6b40
namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_operator_assign_2 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_DrawableImage_operator_assign_2(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_operator_assign_2

// @f4 0x1422d6b80
namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImageContext_operator_assign {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_DrawableImageContext_operator_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImageContext_operator_assign

// @f4 0x1422d6cb0
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Clear {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Clear(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Clear

// @f4 0x1422d6d00
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_CreateTexture {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_CreateTexture(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_CreateTexture

// @f4 0x1422d6d50
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Draw {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Draw(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Draw

// @f4 0x1422d6da0
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_FillRect {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_FillRect(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_FillRect

// @f4 0x1422d6df0
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_FloodFill {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_FloodFill(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_FloodFill

// @f4 0x1422d6e40
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetColorBoundsRect {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetColorBoundsRect(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetColorBoundsRect

// @f4 0x1422d6e90
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetPixel32 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetPixel32(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetPixel32

// @f4 0x1422d6ee0
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetPixels {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetPixels(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetPixels

// @f4 0x1422d6f30
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Histogram {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Histogram(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Histogram

// @f4 0x1422d6f80
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_HitTest {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_HitTest(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_HitTest

// @f4 0x1422d6fd0
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Noise {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Noise(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Noise

// @f4 0x1422d7020
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_PerlinNoise {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_PerlinNoise(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_PerlinNoise

// @f4 0x1422d7070
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_PixelDissolve {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_PixelDissolve(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_PixelDissolve

// @f4 0x1422d70c0
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_SetPixel32 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_SetPixel32(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_SetPixel32

// @f4 0x1422d7110
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_SetPixels {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_SetPixels(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_SetPixels

// @f4 0x1422d74c0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_DrawableImageContext {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_DrawableImageContext(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_DrawableImageContext

// @f4 0x1422d7500
namespace ns_Scaleform_Render_ContextImpl_Context_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_Render_ContextImpl_Context_dtor(void*, int);

void* Scaleform_Render_ContextImpl_Context_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_ContextImpl_Context_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_scalar_deleting_dtor

// @f4 0x1422d7530
namespace ns_Scaleform_Render_DICommand_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_scalar_deleting_dtor

// @f4 0x1422d7580
namespace ns_Scaleform_Render_DICommand_ApplyFilter_scalar_deleting_dtor {
struct Filter;

struct RefCounted
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void Release() = 0;
};

struct DICommand_ApplyFilter
{
    void* vftable;
    RefCounted* pImage;
    RefCounted* pSource;
    uint8_t pad18[0x18];
    Filter* pFilter;

    void* Scaleform_Render_DICommand_ApplyFilter_scalar_deleting_dtor(uint32_t flags);
};

extern void* Scaleform_Render_DICommand_vftable[];
void Scaleform_RefCountImpl_Release(Filter*);
void operator_delete_BGSAIWorldLocation(void*);

void* DICommand_ApplyFilter::Scaleform_Render_DICommand_ApplyFilter_scalar_deleting_dtor(uint32_t flags)
{
    if (pFilter != 0)
        Scaleform_RefCountImpl_Release(pFilter);
    if (pSource != 0)
        pSource->Release();
    ((void**)this)[0] = Scaleform_Render_DICommand_vftable;
    if (pImage != 0)
        pImage->Release();
    if ((flags & 1u) != 0u)
        operator_delete_BGSAIWorldLocation(this);
    return this;
}
}   // namespace ns_Scaleform_Render_DICommand_ApplyFilter_scalar_deleting_dtor

// @f4 0x1422d75f0
namespace ns_Scaleform_Render_DICommand_Clear_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_Clear_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Clear_scalar_deleting_dtor

// @f4 0x1422d76a0
namespace ns_Scaleform_Render_DICommand_Compare_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    Object4* m8;
    Object3* m10;
    uint8_t pad18[0x18];
    Object2* m30;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern "C" void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_Compare_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        apArg1->m30->vf2(apArg2);
    }
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2();
    }
    (&apArg1->m0)[0] = &Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2();
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Compare_scalar_deleting_dtor

// @f4 0x1422d7770
namespace ns_Scaleform_Render_DICommand_CopyPixels_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* apMemory);

namespace Scaleform {
namespace Render {

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();
};

// Holder that releases its image when cleared.
struct DrawableImagePtr {
    DrawableImage* pObject;

    void Clear()
    {
        if (pObject)
            pObject->Release();
    }
};

// Vtable of DICommand.
extern const void* Scaleform_Render_DICommand_vftable[];

struct DICommand_CopyPixels {
    const void* const* vtable;
    DrawableImagePtr pImage;        // 08
    DrawableImagePtr pSource;       // 10
    int32_t SourceRect[4];          // 18
    int32_t DestPoint[2];           // 28
    DrawableImagePtr pAlphaSource;  // 30
    int32_t AlphaPoint[2];          // 38
    bool MergeAlpha;                // 40

    void* Scaleform_Render_DICommand_CopyPixels_scalar_deleting_dtor(unsigned int flags);
};

// Scalar deleting destructor: releases the alpha source, the source and the target image, then frees the command.
void* DICommand_CopyPixels::Scaleform_Render_DICommand_CopyPixels_scalar_deleting_dtor(unsigned int flags)
{
    pAlphaSource.Clear();
    pSource.Clear();
    vtable = Scaleform_Render_DICommand_vftable;
    pImage.Clear();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}

}
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_scalar_deleting_dtor

// @f4 0x1422d77e0
namespace ns_Scaleform_Render_DICommand_CreateTexture_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_CreateTexture_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_CreateTexture_scalar_deleting_dtor

// @f4 0x1422d7830
namespace ns_Scaleform_Render_DICommand_Draw_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_Draw_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Draw_scalar_deleting_dtor

// @f4 0x1422d7880
namespace ns_Scaleform_Render_DICommand_FillRect_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_FillRect_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_FillRect_scalar_deleting_dtor

// @f4 0x1422d78d0
namespace ns_Scaleform_Render_DICommand_FloodFill_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_FloodFill_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_FloodFill_scalar_deleting_dtor

// @f4 0x1422d7920
namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_GetColorBoundsRect_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_scalar_deleting_dtor

// @f4 0x1422d7970
namespace ns_Scaleform_Render_DICommand_GetPixel32_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_GetPixel32_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixel32_scalar_deleting_dtor

// @f4 0x1422d79c0
namespace ns_Scaleform_Render_DICommand_GetPixels_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_GetPixels_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixels_scalar_deleting_dtor

// @f4 0x1422d7a10
namespace ns_Scaleform_Render_DICommand_Histogram_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_Histogram_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Histogram_scalar_deleting_dtor

// @f4 0x1422d7b20
namespace ns_Scaleform_Render_DICommand_Noise_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_Noise_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Noise_scalar_deleting_dtor

// @f4 0x1422d7b70
namespace ns_Scaleform_Render_DICommand_PaletteMap_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_Render_DICommand_PaletteMap_dtor(void*, int);

void* Scaleform_Render_DICommand_PaletteMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_DICommand_PaletteMap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_scalar_deleting_dtor

// @f4 0x1422d7ba0
namespace ns_Scaleform_Render_DICommand_PerlinNoise_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_PerlinNoise_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_PerlinNoise_scalar_deleting_dtor

// @f4 0x1422d7cb0
namespace ns_Scaleform_Render_DICommand_SetPixel32_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_SetPixel32_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixel32_scalar_deleting_dtor

// @f4 0x1422d7d00
namespace ns_Scaleform_Render_DICommand_SetPixels_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_SetPixels_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixels_scalar_deleting_dtor

// @f4 0x1422d7e10
namespace ns_Scaleform_Render_DestroyDrawableImageThreadCommand_scalar_deleting_dtor {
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

void* Scaleform_Render_DestroyDrawableImageThreadCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DestroyDrawableImageThreadCommand_scalar_deleting_dtor

// @f4 0x1422d7e50
namespace ns_Scaleform_Render_DrawableImage_scalar_deleting_dtor {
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
void Scaleform_Render_DrawableImage_dtor(void*, int);

void* Scaleform_Render_DrawableImage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_DrawableImage_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DrawableImage_scalar_deleting_dtor

// @f4 0x1422d7e90
namespace ns_Scaleform_Render_DrawableImageContext_scalar_deleting_dtor {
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
void Scaleform_Render_DrawableImageContext_dtor(void*, int);

void* Scaleform_Render_DrawableImageContext_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_DrawableImageContext_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_scalar_deleting_dtor

// @f4 0x1422d7ed0
namespace ns_Scaleform_Render_ShapeDataFloatMP_AddFillStyle {
namespace Scaleform {

class RefCountVImpl;

}

void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::AddRef

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorLH
{
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heapAddr, size_t newSize) throw();
    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        new (Data + Size - 1) T(val);
    }

    T* Data;
    size_t Size;
    Policy policy;
};

namespace Render {

struct FillStyleType
{
    FillStyleType(const FillStyleType& src) throw() : Color(src.Color)
    {
        if (src.pFill)
            Scaleform_RefCountImpl_AddRef(src.pFill);
        pFill = src.pFill;
    }

    uint32_t Color;
    RefCountVImpl* pFill;
};

struct ShapeDataFloat
{
    char pad00[0x18];
    ArrayDataBase<FillStyleType, AllocatorLH<FillStyleType, 2>, ArrayDefaultPolicy> FillStyles;    // 0x18
};

class ShapeDataFloatMP
{
public:
    unsigned int AddFillStyle(const FillStyleType& fill);

    char pad00[0x88];
    ShapeDataFloat* pData;      // 0x88
};

// src: PC_PDB_2019 0x1422d7ed0
unsigned int ShapeDataFloatMP::AddFillStyle(const FillStyleType& fill)
{
    ShapeDataFloat* d = pData;
    d->FillStyles.PushBack(fill);
    return (unsigned int)d->FillStyles.Size;
}

}}
}   // namespace ns_Scaleform_Render_ShapeDataFloatMP_AddFillStyle

// @f4 0x1422d8270
namespace ns_Scaleform_ArrayBase_Clear_TreeRoot {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_TreeRoot(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_TreeRoot

// @f4 0x1422d82d0
namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_Clear {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Ptr_Scaleform_Render_DICommandQueue_Clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_Clear

// @f4 0x1422d8300
namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_Clear {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void Scaleform_Ptr_Scaleform_Render_ImageBase_Clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2();
    }
    apArg1->m0 = 0;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_Clear

// @f4 0x1422d8a60
namespace ns_Scaleform_Render_DrawableImage_Decode {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DrawableImage_Decode()
{
    return false;
}
}   // namespace ns_Scaleform_Render_DrawableImage_Decode

// @f4 0x1422d8a70
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_TreeRoot_Destruct {
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Scaleform_Render_TreeRoot_Destruct() {
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_TreeRoot_Destruct

// @f4 0x1422d8a80
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_TreeRoot_DestructArray {
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Scaleform_Render_TreeRoot_DestructArray() {
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_TreeRoot_DestructArray

// @f4 0x1422d9190
namespace ns_Scaleform_Render_DICommand_CopyPixels_Execute {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_CopyPixels_Execute() {
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_Execute

// @f4 0x1422d91a0
namespace ns_Scaleform_Render_DestroyDrawableImageThreadCommand_Execute {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{

struct DrawableImage
{
    virtual void unknown000(int);
};

struct DestroyDrawableImageThreadCommand
{
    uint8_t unknown000[0x10];
    DrawableImage* unknown010;
};

}
}

void Scaleform_Render_DestroyDrawableImageThreadCommand_Execute(Scaleform::Render::DestroyDrawableImageThreadCommand* object)
{
    Scaleform::Render::DrawableImage* image = object->unknown010;
    if (image != NULL)
        image->unknown000(1);
}
}   // namespace ns_Scaleform_Render_DestroyDrawableImageThreadCommand_Execute

// @f4 0x1422d91c0
namespace ns_Scaleform_Render_DICommand_ExecuteDiscard {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_ExecuteDiscard() {
}
}   // namespace ns_Scaleform_Render_DICommand_ExecuteDiscard

// @f4 0x1422d91d0
namespace ns_Scaleform_Render_DICommand_ExecuteHW {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_ExecuteHW() {
}
}   // namespace ns_Scaleform_Render_DICommand_ExecuteHW

// @f4 0x1422d91e0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_ApplyFilter {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_ApplyFilter() {
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_ApplyFilter

// @f4 0x1422d91f0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_ColorTransform {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_ColorTransform() {
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_ColorTransform

// @f4 0x1422d9200
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Compare {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Compare() {
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Compare

// @f4 0x1422d9210
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_CopyChannel {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_CopyChannel() {
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_CopyChannel

// @f4 0x1422d9220
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_CopyPixels {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_CopyPixels() {
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_CopyPixels

// @f4 0x1422d9230
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Merge {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Merge() {
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Merge

// @f4 0x1422d9240
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_PaletteMap {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_PaletteMap() {
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_PaletteMap

// @f4 0x1422d9250
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Scroll {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Scroll() {
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Scroll

// @f4 0x1422d9260
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Threshold {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Threshold() {
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Threshold

// @f4 0x1422d9270
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_ApplyFilter {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9270
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_ApplyFilter;
        template void DICommand_SourceRectImpl<DICommand_ApplyFilter>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_ApplyFilter

// @f4 0x1422d9300
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_ColorTransform {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9300
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_ColorTransform;
        template void DICommand_SourceRectImpl<DICommand_ColorTransform>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_ColorTransform

// @f4 0x1422d9390
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Compare {
namespace Scaleform { namespace Render {

class DrawableImage;

// Width/Height pair as used for image sizes.
template<class T>
class Size
{
public:
    T Width;
    T Height;
};

// Command base: the interface slots the derived drawable-image commands are
// entered through. Only the query slot used below is called from this file.
class DICommand
{
public:
    virtual ~DICommand();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    // True when the command holds two source rectangles instead of one.
    virtual bool HasSecondSourceRect() const;
};

// A source-rectangle drawable-image command: the two images it draws from and
// the size each of them is read back as.
class DICommand_SourceRect : public DICommand
{
public:
    DrawableImage* pImageFirst;   // 0x08
    DrawableImage* pImageSecond;  // 0x10
    Size<int>      SecondSize;    // 0x18
    int            Reserved0;     // 0x20
    int            Reserved1;     // 0x24
    Size<int>      FirstSize;     // 0x28
};

struct DICommand_Compare
{
};

template<class T>
class DICommand_SourceRectImpl : public DICommand_SourceRect
{
public:
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
};

// src: PC_PDB_2019 0x1422d9390
template<class T>
void DICommand_SourceRectImpl<T>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
{
    Size<float>* __restrict offsets = readOffsets;
    unsigned index = 0;

    // A command with two source rectangles yields its first image first.
    if (HasSecondSourceRect())
    {
        images[0] = pImageFirst;
        offsets[0].Width = (float)FirstSize.Width;
        offsets[0].Height = (float)FirstSize.Height;
        index = 1;
    }
    images[index] = pImageSecond;
    offsets[index].Width = (float)SecondSize.Width;
    offsets[index].Height = (float)SecondSize.Height;
}

template class DICommand_SourceRectImpl<DICommand_Compare>;

}}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Compare

// @f4 0x1422d9420
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_CopyChannel {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9420
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_CopyChannel;
        template void DICommand_SourceRectImpl<DICommand_CopyChannel>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_CopyChannel

// @f4 0x1422d94b0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_CopyPixels {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d94b0
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_CopyPixels;
        template void DICommand_SourceRectImpl<DICommand_CopyPixels>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_CopyPixels

// @f4 0x1422d9540
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Merge {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9540
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_Merge;
        template void DICommand_SourceRectImpl<DICommand_Merge>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Merge

// @f4 0x1422d95d0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_PaletteMap {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d95d0
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_PaletteMap;
        template void DICommand_SourceRectImpl<DICommand_PaletteMap>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_PaletteMap

// @f4 0x1422d9660
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Scroll {
namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template <class T>
        class Size
        {
        public:
            Size(T width, T height) : Width(width), Height(height) {}
            Size& operator=(const Size& other)
            {
                Width = other.Width;
                Height = other.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VSlot01();
            virtual void VSlot02();
            virtual void VSlot03();
            virtual void VSlot04();
            virtual void VSlot05();
            virtual void VSlot06();
            virtual void VSlot07();
            virtual void VSlot08();
            virtual void VSlot09();
            virtual void VSlot10();
            virtual bool RequiresSourceImage() const;
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;

            Ptr<DrawableImage> pImage;  // +0x08
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;  // +0x10
            Rect<int> SourceRect;        // +0x18
            Point<int> DestPoint;        // +0x28
        };

        struct DICommand_Scroll;

        template <class T>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // src: PC_PDB_2019 0x1422d9660
        template <>
        void DICommand_SourceRectImpl<DICommand_Scroll>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned int index = 0;
            if (RequiresSourceImage())
            {
                images[0] = pImage.GetPtr();
                readOffsets[0] = Size<float>(static_cast<float>(DestPoint.x), static_cast<float>(DestPoint.y));
                index = 1;
            }
            images[index] = pSource.GetPtr();
            readOffsets[index] = Size<float>(static_cast<float>(SourceRect.x1), static_cast<float>(SourceRect.y1));
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Scroll

// @f4 0x1422d96f0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Threshold {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d96f0
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_Threshold;
        template void DICommand_SourceRectImpl<DICommand_Threshold>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Threshold

// @f4 0x1422d9780
namespace ns_Scaleform_Render_DrawableImageContext_ExecuteNextCapture {
struct Holder
{
    uint8_t unk00[0x30];
    void* ptr;
};

void Scaleform_Render_ContextImpl_Context_NextCapture(void* ptr, void* arg, int flags);

void Scaleform_Render_DrawableImageContext_ExecuteNextCapture(Holder* holder, void* arg)
{
    void* ptr = holder->ptr;
    if (ptr != 0)
        Scaleform_Render_ContextImpl_Context_NextCapture(ptr, arg, 0);
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_ExecuteNextCapture

// @f4 0x1422d97a0
namespace ns_Scaleform_Render_DICommand_ExecuteSW {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_ExecuteSW() {
}
}   // namespace ns_Scaleform_Render_DICommand_ExecuteSW

// @f4 0x1422d9a30
namespace ns_Scaleform_Render_DrawableImage_GetAsImage {
void* Scaleform_Render_DrawableImage_GetAsImage(void* value)
{
    return value;
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetAsImage

// @f4 0x1422d9a40
namespace ns_Scaleform_Render_DICommand_ApplyFilter_GetCPUCaps {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_DICommand_ApplyFilter_GetCPUCaps();
};

int BGSActionData::Scaleform_Render_DICommand_ApplyFilter_GetCPUCaps() {
    return 0;
}
}   // namespace ns_Scaleform_Render_DICommand_ApplyFilter_GetCPUCaps

// @f4 0x1422d9a50
namespace ns_Scaleform_Render_DICommand_Clear_GetCPUCaps {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_Clear_GetCPUCaps()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_Clear_GetCPUCaps

// @f4 0x1422d9a60
namespace ns_Scaleform_Render_DICommand_ColorTransform_GetCPUCaps {
namespace Scaleform { namespace Render {
struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetCPUCaps() const;
};
template <class T>
struct DICommand_SourceRectImpl : public DICommand {
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
struct DICommand_ColorTransform : public DICommand_SourceRectImpl<DICommand_ColorTransform> {
    virtual unsigned GetCPUCaps() const;
};
}}

// src: PC_PDB_2019 0x1422d9a60
unsigned Scaleform::Render::DICommand_ColorTransform::GetCPUCaps() const {
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_ColorTransform_GetCPUCaps

// @f4 0x1422d9a70
namespace ns_Scaleform_Render_DICommand_Compare_GetCPUCaps {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_Compare_GetCPUCaps()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_Compare_GetCPUCaps

// @f4 0x1422d9a80
namespace ns_Scaleform_Render_DICommand_CopyChannel_GetCPUCaps {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_CopyChannel_GetCPUCaps()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_CopyChannel_GetCPUCaps

// @f4 0x1422d9a90
namespace ns_Scaleform_Render_DICommand_CopyPixels_GetCPUCaps {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_CopyPixels_GetCPUCaps()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_GetCPUCaps

// @f4 0x1422d9aa0
namespace ns_Scaleform_Render_DICommand_CreateTexture_GetCPUCaps {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_DICommand_CreateTexture_GetCPUCaps();
};

int BGSActionData::Scaleform_Render_DICommand_CreateTexture_GetCPUCaps() {
    return 0;
}
}   // namespace ns_Scaleform_Render_DICommand_CreateTexture_GetCPUCaps

// @f4 0x1422d9ab0
namespace ns_Scaleform_Render_DICommand_Draw_GetCPUCaps {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_DICommand_Draw_GetCPUCaps();
};

int BGSActionData::Scaleform_Render_DICommand_Draw_GetCPUCaps() {
    return 0;
}
}   // namespace ns_Scaleform_Render_DICommand_Draw_GetCPUCaps

// @f4 0x1422d9ac0
namespace ns_Scaleform_Render_DICommand_FillRect_GetCPUCaps {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_FillRect_GetCPUCaps()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_FillRect_GetCPUCaps

// @f4 0x1422d9ad0
namespace ns_Scaleform_Render_DICommand_FloodFill_GetCPUCaps {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_FloodFill_GetCPUCaps()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_FloodFill_GetCPUCaps

// @f4 0x1422d9ae0
namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_GetCPUCaps {
namespace Scaleform { namespace Render {
class DICommand_GetPixels { public: virtual unsigned int GetCPUCaps() const; };
// src: PC_PDB_2019 0x1422d9ae0
unsigned int DICommand_GetPixels::GetCPUCaps() const { return 0x31; }
} }
}   // namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_GetCPUCaps

// @f4 0x1422d9af0
namespace ns_Scaleform_Render_DICommand_GetPixel32_GetCPUCaps {
namespace Scaleform { namespace Render {
class DICommand_GetPixel32 { public: virtual unsigned int GetCPUCaps() const; };
// src: PC_PDB_2019 0x1422d9af0
unsigned int DICommand_GetPixel32::GetCPUCaps() const { return 0x31; }
} }
}   // namespace ns_Scaleform_Render_DICommand_GetPixel32_GetCPUCaps

// @f4 0x1422d9b00
namespace ns_Scaleform_Render_DICommand_GetPixels_GetCPUCaps {
namespace Scaleform
{
namespace Render
{

// Hit-test command of the drawable-image command queue; declares only what this file needs.
struct DICommand_HitTest
{
    virtual unsigned int GetCPUCaps() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422d9b00
unsigned int Scaleform::Render::DICommand_HitTest::GetCPUCaps() const
{
    return 0x31;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixels_GetCPUCaps

// @f4 0x1422d9b10
namespace ns_Scaleform_Render_DICommand_Histogram_GetCPUCaps {
// src: PC_PDB_2019 0x1422d9b10
// Returns the CPU capability mask (constant for this build).
unsigned int Scaleform_Render_DICommand_Histogram_GetCPUCaps()
{
    return 0x31u;
}
}   // namespace ns_Scaleform_Render_DICommand_Histogram_GetCPUCaps

// @f4 0x1422d9b20
namespace ns_Scaleform_Render_DICommand_HitTest_GetCPUCaps {
// src: PC_PDB_2019 0x1422d9b20
// Scaleform::Render::DICommand_Noise::GetCPUCaps() const
unsigned int Scaleform_Render_DICommand_HitTest_GetCPUCaps()
{
    return 0x31u;
}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_GetCPUCaps

// @f4 0x1422d9b30
namespace ns_Scaleform_Render_DICommand_Merge_GetCPUCaps {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_Merge_GetCPUCaps()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_Merge_GetCPUCaps

// @f4 0x1422d9b40
namespace ns_Scaleform_Render_DICommand_Noise_GetCPUCaps {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_Noise_GetCPUCaps()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_Noise_GetCPUCaps

// @f4 0x1422d9b50
namespace ns_Scaleform_Render_DICommand_PaletteMap_GetCPUCaps {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_PaletteMap_GetCPUCaps()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_GetCPUCaps

// @f4 0x1422d9b60
namespace ns_Scaleform_Render_DICommand_PerlinNoise_GetCPUCaps {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_PerlinNoise_GetCPUCaps()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_PerlinNoise_GetCPUCaps

// @f4 0x1422d9b70
namespace ns_Scaleform_Render_DICommand_PixelDissolve_GetCPUCaps {
// src: PC_PDB_2019 0x1422d9b70
// Returns the CPU capability mask reported by the pixel-dissolve draw command.
unsigned int Scaleform_Render_DICommand_PixelDissolve_GetCPUCaps()
{
    return 0x11u;
}
}   // namespace ns_Scaleform_Render_DICommand_PixelDissolve_GetCPUCaps

// @f4 0x1422d9b80
namespace ns_Scaleform_Render_DICommand_Scroll_GetCPUCaps {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_Scroll_GetCPUCaps()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_Scroll_GetCPUCaps

// @f4 0x1422d9b90
namespace ns_Scaleform_Render_DICommand_SetPixel32_GetCPUCaps {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_SetPixel32_GetCPUCaps()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixel32_GetCPUCaps

// @f4 0x1422d9ba0
namespace ns_Scaleform_Render_DICommand_SetPixels_GetCPUCaps {
// Scaleform::Render::DICommand_Threshold::GetCPUCaps
// Returns the CPU capability mask reported to the Scaleform renderer.
unsigned int Scaleform_Render_DICommand_SetPixels_GetCPUCaps() // src: PC_PDB_2019 0x1422d9ba0
{
    return 0x11;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixels_GetCPUCaps

// @f4 0x1422d9bb0
namespace ns_Scaleform_Render_DICommand_Threshold_GetCPUCaps {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_Threshold_GetCPUCaps()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_Threshold_GetCPUCaps

// @f4 0x1422d9bc0
namespace ns_Scaleform_ArrayDataBase_GetCapacity_TreeRoot {
// Scaleform_ArrayDataBase_GetCapacity_TreeRoot: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_TreeRoot(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_TreeRoot

// @f4 0x1422d9d40
namespace ns_Scaleform_Render_DrawableImage_GetFormat {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    int value;
};
int Scaleform_Render_DrawableImage_GetFormat(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetFormat

// @f4 0x1422d9d50
namespace ns_Scaleform_Render_HAL_GetHALState {
// src: PC_PDB_2019 0x1422d9d50
namespace Scaleform {
namespace Render {
class HAL {
public:
    unsigned int GetHALState() const;
};
}
}

unsigned int Scaleform::Render::HAL::GetHALState() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x10);
}
}   // namespace ns_Scaleform_Render_HAL_GetHALState

// @f4 0x1422d9d60
namespace ns_Scaleform_Render_DrawableImage_GetImageType {
namespace Scaleform {
namespace Render {

class DrawableImage
{
public:
    virtual unsigned int GetMipmapCount() const;
};

// src: PC_PDB_2019 0x1422d9d60
unsigned int DrawableImage::GetMipmapCount() const
{
    return 6;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DrawableImage_GetImageType

// @f4 0x1422d9d70
namespace ns_Scaleform_Render_DrawableImage_GetMipmapCount {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DrawableImage_GetMipmapCount()
{
    return 1;
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetMipmapCount

// @f4 0x1422d9ef0
namespace ns_Scaleform_Render_DrawableImage_GetPixel {
struct Object;

struct Object
{
    uint8_t pad0[0x3];
    unsigned char m3; // +0x3
};

void Scaleform_Render_DrawableImage_GetPixel32(void*, void*);

void* Scaleform_Render_DrawableImage_GetPixel(void* apArg1, Object* apArg2)
{
    Scaleform_Render_DrawableImage_GetPixel32(apArg1, apArg2);
    apArg2->m3 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetPixel

// @f4 0x1422da0d0
namespace ns_Scaleform_Render_DrawableImageContext_GetRenderInterfacesRT {
struct SubObject {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Source {
    uint8_t unk000[0x150];
    SubObject* sub;
    uint8_t unk158[0x48];
    void* field1a0;
    void* field1a8;
    void* field1b0;
    void* field1b8;
};

struct Dest {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
};

void Scaleform_Render_DrawableImageContext_GetRenderInterfacesRT(Source* source, Dest* dest)
{
    source->sub->unk10();

    if (source->field1a0 != 0)
        dest->field00 = source->field1a0;
    if (source->field1a8 != 0)
        dest->field08 = source->field1a8;
    if (source->field1b0 != 0)
        dest->field10 = source->field1b0;
    if (source->field1b8 != 0)
        dest->field18 = source->field1b8;
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_GetRenderInterfacesRT

// @f4 0x1422da140
namespace ns_Scaleform_Render_DrawableImage_GetRenderTarget {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};


void* Scaleform_Render_DrawableImage_GetRenderTarget(Object* apArg1)
{
    return apArg1->mb8;
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetRenderTarget

// @f4 0x1422da150
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_ApplyFilter {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_ApplyFilter()
{
    return false;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_ApplyFilter

// @f4 0x1422da160
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_ColorTransform {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_ColorTransform()
{
    return false;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_ColorTransform

// @f4 0x1422da170
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Compare {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Compare()
{
    return false;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Compare

// @f4 0x1422da180
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_CopyChannel {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_CopyChannel()
{
    return false;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_CopyChannel

// @f4 0x1422da190
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_CopyPixels {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_CopyPixels()
{
    return false;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_CopyPixels

// @f4 0x1422da1a0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Merge {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Merge()
{
    return false;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Merge

// @f4 0x1422da1b0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_PaletteMap {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_PaletteMap()
{
    return false;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_PaletteMap

// @f4 0x1422da1c0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Scroll {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Scroll()
{
    return false;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Scroll

// @f4 0x1422da1d0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Threshold {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Threshold()
{
    return false;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Threshold

// @f4 0x1422da1e0
namespace ns_Scaleform_Render_DICommand_ApplyFilter_GetRequireSourceRead {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_ApplyFilter_GetRequireSourceRead()
{
    return false;
}
}   // namespace ns_Scaleform_Render_DICommand_ApplyFilter_GetRequireSourceRead

// @f4 0x1422da1f0
namespace ns_Scaleform_Render_DICommand_ColorTransform_GetRequireSourceRead {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_DICommand_ColorTransform_GetRequireSourceRead()
{
    return true;
}
}   // namespace ns_Scaleform_Render_DICommand_ColorTransform_GetRequireSourceRead

// @f4 0x1422da200
namespace ns_Scaleform_Render_DICommand_Compare_GetRequireSourceRead {
// src: PC_PDB_2019 0x1422da200
// A compare command needs its source image read for the blend stage when the
// image it samples is one of the two images taking part in the comparison.


namespace Scaleform { namespace Render {

class Image
{
public:
    virtual ~Image();
};

class DrawableImage : public Image
{
public:
    virtual ~DrawableImage();
};

// Smart pointer: the wrapped object sits at offset 0.
template<class T>
class Ptr
{
public:
    T* pObject;                          // 0x00
    operator T*() const { return pObject; }
};

class DICommand_SourceRectImpl
{
public:
    DrawableImage* pSource;              // 0x08
    DrawableImage* pImage;               // 0x10
    int            iRectLeft;            // 0x18
    int            iRectTop;             // 0x1c
    int            iRectRight;           // 0x20
    int            iRectBottom;          // 0x24
    int            iUnknown28;           // 0x28
    int            iUnknown2c;           // 0x2c
};

class DICommand_Compare : public DICommand_SourceRectImpl
{
public:
    virtual bool GetRequireSourceRead() const;

    Ptr<DrawableImage> pImageCompare1;   // 0x30
};

bool DICommand_Compare::GetRequireSourceRead() const
{
    return pImage == pSource || pImageCompare1 == pSource;
}

}} // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_DICommand_Compare_GetRequireSourceRead

// @f4 0x1422da220
namespace ns_Scaleform_Render_DICommand_CopyChannel_GetRequireSourceRead {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_DICommand_CopyChannel_GetRequireSourceRead()
{
    return true;
}
}   // namespace ns_Scaleform_Render_DICommand_CopyChannel_GetRequireSourceRead

// @f4 0x1422da230
namespace ns_Scaleform_Render_DICommand_CopyPixels_GetRequireSourceRead {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_DICommand_CopyPixels_GetRequireSourceRead()
{
    return true;
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_GetRequireSourceRead

// @f4 0x1422da240
namespace ns_Scaleform_Render_DICommand_Merge_GetRequireSourceRead {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_DICommand_Merge_GetRequireSourceRead()
{
    return true;
}
}   // namespace ns_Scaleform_Render_DICommand_Merge_GetRequireSourceRead

// @f4 0x1422da250
namespace ns_Scaleform_Render_DICommand_PaletteMap_GetRequireSourceRead {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};


bool Scaleform_Render_DICommand_PaletteMap_GetRequireSourceRead(Object* apArg1)
{
    return (apArg1->m8 == apArg1->m10);
}
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_GetRequireSourceRead

// @f4 0x1422da260
namespace ns_Scaleform_Render_DICommand_Scroll_GetRequireSourceRead {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_DICommand_Scroll_GetRequireSourceRead()
{
    return true;
}
}   // namespace ns_Scaleform_Render_DICommand_Scroll_GetRequireSourceRead

// @f4 0x1422da270
namespace ns_Scaleform_Render_DICommand_Threshold_GetRequireSourceRead {
struct Obj
{
    char pad[64];
    unsigned char f;
};

unsigned char Scaleform_Render_DICommand_Threshold_GetRequireSourceRead(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_Render_DICommand_Threshold_GetRequireSourceRead

// @f4 0x1422da280
namespace ns_Scaleform_ArrayBase_GetSize_TreeRoot {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_TreeRoot();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_TreeRoot()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_TreeRoot

// @f4 0x1422da290
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_Clear {
namespace Scaleform { namespace Render {
class DICommand_Draw; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da290
template<> unsigned int DICommandImpl<DICommand_Draw,DICommand>::GetSize() const { return 24; }
} }
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_Clear

// @f4 0x1422da2a0
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_CreateTexture {
namespace Scaleform { namespace Render {

struct DICommand_CreateTexture {};

struct DICommand
{
    virtual ~DICommand() {}
    virtual unsigned int GetSize() const = 0;
};

template <typename T, typename Base>
class DICommandImpl : public Base
{
public:
    // src: PC_PDB_2019 0x1422da2a0
    virtual unsigned int GetSize() const;
};

template <typename T, typename Base>
unsigned int DICommandImpl<T, Base>::GetSize() const
{
    return 16u;
}

template class DICommandImpl<DICommand_CreateTexture, DICommand>;

} }
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_CreateTexture

// @f4 0x1422da2b0
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_Draw {
namespace Scaleform {
namespace Render {

struct DICommand
{
    virtual unsigned int GetSize() const = 0;
};

struct DICommand_FloodFill : DICommand
{
};

template <typename T, typename Base>
struct DICommandImpl : Base
{
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da2b0
unsigned int DICommandImpl<DICommand_FloodFill, DICommand>::GetSize() const
{
    return 0x30;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_Draw

// @f4 0x1422da2c0
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_FillRect {
namespace Scaleform { namespace Render {
class DICommand_FillRect; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da2c0
template<> unsigned int DICommandImpl<DICommand_FillRect,DICommand>::GetSize() const { return 40; }
} }
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_FillRect

// @f4 0x1422da2d0
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_FloodFill {
// Size in bytes of a DICommand_GetPixel32 command record.
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_FloodFill()
{
    return 0x20u;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_FloodFill

// @f4 0x1422da2e0
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_GetColorBoundsRect {
namespace Scaleform { namespace Render {
class DICommand_GetColorBoundsRect; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da2e0
template<> unsigned int DICommandImpl<DICommand_GetColorBoundsRect,DICommand>::GetSize() const { return 40; }
} }
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_GetColorBoundsRect

// @f4 0x1422da2f0
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_GetPixel32 {
// Scaleform_Render_DICommandImpl_GetSize_DICommand_GetPixel32: returns the fixed size of the command record.
// src: PC_PDB_2019 0x1422da2f0
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_GetPixel32()
{
    return 0x20;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_GetPixel32

// @f4 0x1422da300
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_GetPixels {
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_GetPixels()
{
    return 0x30u;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_GetPixels

// @f4 0x1422da310
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_Histogram {
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise,
// Scaleform::Render::DICommand>::GetSize() const
// Returns the fixed command size (0x28 bytes).
// src: PC_PDB_2019 0x1422da310
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_Histogram()
{
    return 40u;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_Histogram

// @f4 0x1422da320
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_HitTest {
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_HitTest()
{
    return 0x48u;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_HitTest

// @f4 0x1422da330
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_Noise {
// 6 bytes: mov eax, 0x28; ret. Returns the fixed command size.
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_Noise()
{
    return 40u;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_Noise

// @f4 0x1422da340
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_PerlinNoise {
namespace Scaleform { namespace Render {
class DICommand_PerlinNoise; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da340
template<> unsigned int DICommandImpl<DICommand_PerlinNoise,DICommand>::GetSize() const { return 176; }
} }
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_PerlinNoise

// @f4 0x1422da350
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_PixelDissolve {
namespace Scaleform {
namespace Render {

struct DICommand {
    virtual ~DICommand();
};

struct DICommand_SetPixels : DICommand {
};

template <typename T, typename B>
class DICommandImpl : public B {
public:
    virtual unsigned int GetSize() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422da350
unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels,
                                              Scaleform::Render::DICommand>::GetSize() const
{
    return 0x48u;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_PixelDissolve

// @f4 0x1422da360
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_SetPixel32 {
// src: PC_PDB_2019 0x1422da360
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32,Scaleform::Render::DICommand>::GetSize() const
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_SetPixel32()
{
    return 32u;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_SetPixel32

// @f4 0x1422da370
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_SetPixels {
namespace Scaleform { namespace Render {
class DICommand_ColorTransform;
template<class Command> class DICommand_SourceRectImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da370
template<> unsigned int DICommand_SourceRectImpl<DICommand_ColorTransform>::GetSize() const { return 48; }
} }
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_SetPixels

// @f4 0x1422da380
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_ApplyFilter {
// Returns the size reported by the source-rectangle command.
unsigned int Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_ApplyFilter()
{
    return 0x38;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_ApplyFilter

// @f4 0x1422da390
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_ColorTransform {
namespace Scaleform {
namespace Render {

struct DICommand_CopyChannel {};

template <class Channel>
struct DICommand_SourceRectImpl {
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da390
unsigned int DICommand_SourceRectImpl<DICommand_CopyChannel>::GetSize() const {
    return 0x50;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_ColorTransform

// @f4 0x1422da3a0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Compare {
// Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Compare: returns the size of a DICommand_SourceRectImpl draw command.
// src: PC_PDB_2019 0x1422da3a0
unsigned int Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Compare()
{
    return 0x38;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Compare

// @f4 0x1422da3b0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_CopyChannel {
namespace Scaleform { namespace Render {
class DICommand_Merge;
template<class Command> class DICommand_SourceRectImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da3b0
template<> unsigned int DICommand_SourceRectImpl<DICommand_Merge>::GetSize() const { return 56; }
} }
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_CopyChannel

// @f4 0x1422da3c0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_CopyPixels {
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::GetSize
// Returns the fixed byte size of this draw-image command (0x48).
// src: PC_PDB_2019 0x1422da3c0
unsigned int Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_CopyPixels()
{
    return 0x48u;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_CopyPixels

// @f4 0x1422da3d0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Merge {
namespace Scaleform {
namespace Render {

struct DICommand_Scroll {
    uint8_t data[0x40];
};

template <typename T>
struct DICommand_SourceRectImpl {
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da3d0
template <typename T>
unsigned int DICommand_SourceRectImpl<T>::GetSize() const {
    return sizeof(T);
}

template unsigned int DICommand_SourceRectImpl<DICommand_Scroll>::GetSize() const;

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Merge

// @f4 0x1422da3e0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_PaletteMap {
// src: PC_PDB_2019 0x1422da3e0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::GetSize() const
// Virtual accessor returning the (constant) command size.
unsigned int Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_PaletteMap()
{
    return 0x40;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_PaletteMap

// @f4 0x1422da3f0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Scroll {
namespace Scaleform { namespace Render {
class DICommand_Threshold;
template<class Command> class DICommand_SourceRectImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da3f0
template<> unsigned int DICommand_SourceRectImpl<DICommand_Threshold>::GetSize() const { return 56; }
} }
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Scroll

// @f4 0x1422da400
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Threshold {
namespace Scaleform {
namespace Render {

struct DICommand_Threshold {};

struct DICommand_SourceRect {
    unsigned char data[48];
};

template <class T>
struct DICommand_SourceRectImpl : DICommand_SourceRect {
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da400
unsigned int DICommand_SourceRectImpl<DICommand_Threshold>::GetSize() const {
    return 72u;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Threshold

// @f4 0x1422da410
namespace ns_Scaleform_Render_DrawableImage_GetSize {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x3c];
    int m3c; // +0x3c
    int m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};


Object2* Scaleform_Render_DrawableImage_GetSize(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m3c;
    apArg2->m4 = apArg1->m40;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetSize

// @f4 0x1422da420
namespace ns_Scaleform_Render_DICommand_GetSourceImages {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_DICommand_GetSourceImages();
};

int BGSActionData::Scaleform_Render_DICommand_GetSourceImages() {
    return 0;
}
}   // namespace ns_Scaleform_Render_DICommand_GetSourceImages

// @f4 0x1422da430
namespace ns_Scaleform_Render_DICommand_Compare_GetSourceImages {
// src: PC_PDB_2019 0x1422da430
// Reports the source images of a drawable-image compare command: the image
// being compared and the image it is compared against, in that order.


namespace Scaleform { namespace Render {

class Image
{
public:
    virtual ~Image();
};

class DrawableImage : public Image
{
public:
    virtual ~DrawableImage();
};

// Smart pointer: the wrapped object sits at offset 0.
template<class T>
class Ptr
{
public:
    T* pObject;                          // 0x00
    operator T*() const { return pObject; }
};

// The source images of one command, filled in by GetSourceImages.
struct DISourceImages
{
    Image* pImages[2];                   // 0x00
};

class DICommand_SourceRectImpl
{
public:
    int    iCommand;                     // 0x08
    int    iFlags;                       // 0x0c
    Ptr<Image> pImage;                   // 0x10
    int    iRectLeft;                    // 0x18
    int    iRectTop;                     // 0x1c
    int    iRectRight;                   // 0x20
    int    iRectBottom;                  // 0x24
    int    iUnknown28;                   // 0x28
    int    iUnknown2c;                   // 0x2c
};

class DICommand_Compare : public DICommand_SourceRectImpl
{
public:
    virtual unsigned int GetSourceImages(DISourceImages* ps) const;

    Ptr<DrawableImage> pImageCompare1;   // 0x30
};

unsigned int DICommand_Compare::GetSourceImages(DISourceImages* ps) const
{
    ps->pImages[0] = pImage;
    ps->pImages[1] = pImageCompare1;
    return 2;
}

}} // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_DICommand_Compare_GetSourceImages

// @f4 0x1422da450
namespace ns_Scaleform_Render_DICommand_CopyPixels_GetSourceImages {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x18];
    void* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


int Scaleform_Render_DICommand_CopyPixels_GetSourceImages(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m10;
    if (apArg1->m30 != 0)
    {
        apArg2->m8 = apArg1->m30;
        return 2;
    }
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_GetSourceImages

// @f4 0x1422da470
namespace ns_Scaleform_Render_DICommand_HitTest_GetSourceImages {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

struct Image;

struct DISourceImages
{
    Image* unknown000;
};

struct DICommand_HitTest
{
    uint8_t unknown000[0x10];
    Image* SecondImage;

    unsigned int GetSourceImages(DISourceImages* ps) const;
};

unsigned int DICommand_HitTest::GetSourceImages(DISourceImages* ps) const
{
    if (SecondImage != nullptr)
    {
        ps->unknown000 = SecondImage;
        return 1;
    }
    return 0;
}

}
}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_GetSourceImages

// @f4 0x1422da490
namespace ns_Scaleform_Render_DICommand_PixelDissolve_GetSourceImages {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


int Scaleform_Render_DICommand_PixelDissolve_GetSourceImages(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m10;
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_PixelDissolve_GetSourceImages

// @f4 0x1422da4a0
namespace ns_Scaleform_Render_DICommand_SourceRect_GetSourceImages {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


int Scaleform_Render_DICommand_SourceRect_GetSourceImages(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m10;
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRect_GetSourceImages

// @f4 0x1422da4b0
namespace ns_Scaleform_Render_DrawableImage_GetTexture {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

class Texture;
class TextureManager;

class Image
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual int unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual Texture* unknown0a8(TextureManager* manager);
};

class DrawableImage
{
public:
    uint8_t unknown000[0x10];
    Texture* texture;
    uint8_t unknown018[0x90];
    Image* image;
};

}
}

Scaleform::Render::Texture* Scaleform_Render_DrawableImage_GetTexture(Scaleform::Render::DrawableImage* object, Scaleform::Render::TextureManager* manager)
{
    if (object->image != NULL && object->image->unknown018() != 0 && object->image->unknown018() != 7)
        return object->image->unknown0a8(manager);
    return object->texture;
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetTexture

// @f4 0x1422da520
namespace ns_Scaleform_Render_DICommand_ApplyFilter_GetType {
// Fixed result: always reports four.
int Scaleform_Render_DICommand_ApplyFilter_GetType()
{
    return 4;
}
}   // namespace ns_Scaleform_Render_DICommand_ApplyFilter_GetType

// @f4 0x1422da530
namespace ns_Scaleform_Render_DICommand_Clear_GetType {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int Scaleform_Render_DICommand_Clear_GetType()
{
    return 3;
}
}   // namespace ns_Scaleform_Render_DICommand_Clear_GetType

// @f4 0x1422da540
namespace ns_Scaleform_Render_DICommand_ColorTransform_GetType {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int Scaleform_Render_DICommand_ColorTransform_GetType()
{
    return 8;
}
}   // namespace ns_Scaleform_Render_DICommand_ColorTransform_GetType

// @f4 0x1422da550
namespace ns_Scaleform_Render_DICommand_Compare_GetType {
// Returns the command type of a compare command.
int Scaleform_Render_DICommand_Compare_GetType()
{
    return 9;
}
}   // namespace ns_Scaleform_Render_DICommand_Compare_GetType

// @f4 0x1422da560
namespace ns_Scaleform_Render_DICommand_CopyChannel_GetType {
// src: PC_PDB_2019 0x1422da560
// Scaleform::Render::DICommand_CreateTexture::GetType() const
// Returns the DICommandType constant for a texture-creation command.
unsigned int Scaleform_Render_DICommand_CopyChannel_GetType()
{
    return 6u;
}
}   // namespace ns_Scaleform_Render_DICommand_CopyChannel_GetType

// @f4 0x1422da570
namespace ns_Scaleform_Render_DICommand_CopyPixels_GetType {
namespace Scaleform { namespace Render {
enum DICommandType { CopyPixels = 7 };
class DICommand_CopyPixels { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da570
DICommandType DICommand_CopyPixels::GetType() const { return CopyPixels; }
} }
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_GetType

// @f4 0x1422da580
namespace ns_Scaleform_Render_DICommand_CreateTexture_GetType {
// Scaleform_Render_DICommand_CreateTexture_GetType: 6 bytes, original name
// Scaleform::Render::DICommand_FillRect::GetType (PC_PDB_2019 0x1422da580).
// Returns the DICommandType enum value for a filled-rectangle command.
int Scaleform_Render_DICommand_CreateTexture_GetType()
{
    return 2;
}
}   // namespace ns_Scaleform_Render_DICommand_CreateTexture_GetType

// @f4 0x1422da590
namespace ns_Scaleform_Render_DICommand_Draw_GetType {
// The command type ids used by the display-list command enum.
enum DICommandType {
    DICT_Draw = 5
};

// Scaleform_Render_DICommand_Draw_GetType: return the command-type id for a draw command.
int Scaleform_Render_DICommand_Draw_GetType()
{
    return DICT_Draw;
}
}   // namespace ns_Scaleform_Render_DICommand_Draw_GetType

// @f4 0x1422da5a0
namespace ns_Scaleform_Render_DICommand_FillRect_GetType {
// src: PC_PDB_2019 0x1422da5a0

namespace Scaleform {
namespace Render {

enum DICommandType {
    DICT_GetColorBoundsRect = 10
};

struct DICommand {
    virtual ~DICommand() {}
    virtual DICommandType GetType() const = 0;
};

struct DICommand_GetColorBoundsRect : DICommand {
    unsigned long Mask;
    unsigned long SearchColor;
    bool FindColor;
    void* Result;

    virtual DICommandType GetType() const;
};

DICommandType DICommand_GetColorBoundsRect::GetType() const
{
    return DICT_GetColorBoundsRect;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_FillRect_GetType

// @f4 0x1422da5b0
namespace ns_Scaleform_Render_DICommand_FloodFill_GetType {
// Scaleform_Render_DICommand_FloodFill_GetType: virtual getter returning the FloodFill command type constant.
// src: PC_PDB_2019 0x1422da5b0
int Scaleform_Render_DICommand_FloodFill_GetType()
{
    return 0xb;
}
}   // namespace ns_Scaleform_Render_DICommand_FloodFill_GetType

// @f4 0x1422da5c0
namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_GetType {
namespace Scaleform { namespace Render {
enum DICommandType { GetPixels = 12 };
class DICommand_GetPixels { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da5c0
DICommandType DICommand_GetPixels::GetType() const { return GetPixels; }
} }
}   // namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_GetType

// @f4 0x1422da5d0
namespace ns_Scaleform_Render_DICommand_GetPixel32_GetType {
namespace Scaleform { namespace Render {
enum DICommandType { GetPixel32 = 13 };
class DICommand_GetPixel32 { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da5d0
DICommandType DICommand_GetPixel32::GetType() const { return GetPixel32; }
} }
}   // namespace ns_Scaleform_Render_DICommand_GetPixel32_GetType

// @f4 0x1422da5e0
namespace ns_Scaleform_Render_DICommand_GetPixels_GetType {
// Returns the DICommandType value 14 (DICommand_HitTest's command type).
int Scaleform_Render_DICommand_GetPixels_GetType()
{
    return 14;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixels_GetType

// @f4 0x1422da5f0
namespace ns_Scaleform_Render_DICommand_Histogram_GetType {
// Scaleform::Render::DICommand_Histogram::GetType
// Returns the Histogram command type (DICommandType value 15).
// src: PC_PDB_2019 0x1422da5f0
int Scaleform_Render_DICommand_Histogram_GetType()
{
    return 15;
}
}   // namespace ns_Scaleform_Render_DICommand_Histogram_GetType

// @f4 0x1422da600
namespace ns_Scaleform_Render_DICommand_HitTest_GetType {
// Scaleform::Render::DICommand_Noise::GetType returns the DICommandType
// constant for the noise draw command (value 0x10).
int Scaleform_Render_DICommand_HitTest_GetType()
{
    return 0x10;
}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_GetType

// @f4 0x1422da610
namespace ns_Scaleform_Render_DICommand_Merge_GetType {
// src: PC_PDB_2019 0x1422da610
// Scaleform::Render::DICommand_Merge::GetType
enum DICommandType {
    DICT_Merge = 0x11
};

DICommandType Scaleform_Render_DICommand_Merge_GetType()
{
    return DICT_Merge;
}
}   // namespace ns_Scaleform_Render_DICommand_Merge_GetType

// @f4 0x1422da620
namespace ns_Scaleform_Render_DICommand_Noise_GetType {
// src: PC_PDB_2019 0x1422da620
// Scaleform::Render::DICommand_PerlinNoise::GetType
enum DICommandType {
    DICT_PerlinNoise = 0x12
};

DICommandType Scaleform_Render_DICommand_Noise_GetType()
{
    return DICT_PerlinNoise;
}
}   // namespace ns_Scaleform_Render_DICommand_Noise_GetType

// @f4 0x1422da630
namespace ns_Scaleform_Render_DICommand_PaletteMap_GetType {
namespace Scaleform { namespace Render {
enum DICommandType { PaletteMap = 19 };
class DICommand_PaletteMap { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da630
DICommandType DICommand_PaletteMap::GetType() const { return PaletteMap; }
} }
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_GetType

// @f4 0x1422da640
namespace ns_Scaleform_Render_DICommand_PerlinNoise_GetType {
// src: PC_PDB_2019 0x1422da640

namespace Scaleform
{
namespace Render
{

enum class DICommandType
{
    Scroll = 0x14,
};

class DICommand_Scroll
{
public:
    virtual DICommandType GetType() const;
};

} // namespace Render
} // namespace Scaleform

Scaleform::Render::DICommandType Scaleform::Render::DICommand_Scroll::GetType() const
{
    return Scaleform::Render::DICommandType::Scroll;
}
}   // namespace ns_Scaleform_Render_DICommand_PerlinNoise_GetType

// @f4 0x1422da650
namespace ns_Scaleform_Render_DICommand_PixelDissolve_GetType {
namespace Scaleform {
namespace Render {

enum DICommandType {
    DICT_PixelDissolve = 0x15
};

struct DICommand_PixelDissolve {
    virtual DICommandType GetType() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422da650
Scaleform::Render::DICommandType Scaleform::Render::DICommand_PixelDissolve::GetType() const
{
    return DICT_PixelDissolve;
}
}   // namespace ns_Scaleform_Render_DICommand_PixelDissolve_GetType

// @f4 0x1422da660
namespace ns_Scaleform_Render_DICommand_Scroll_GetType {
namespace Scaleform {
namespace Render {

enum DICommandType {
    DICommandType_SetPixels = 0x18
};

class DICommand_SetPixels {
public:
    virtual DICommandType GetType() const;
};

// src: PC_PDB_2019 0x1422da660
DICommandType DICommand_SetPixels::GetType() const
{
    return DICommandType_SetPixels;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_Scroll_GetType

// @f4 0x1422da670
namespace ns_Scaleform_Render_DICommand_SetPixel32_GetType {
namespace Scaleform { namespace Render {
enum DICommandType { SetPixel32 = 22 };
class DICommand_SetPixel32 { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da670
DICommandType DICommand_SetPixel32::GetType() const { return SetPixel32; }
} }
}   // namespace ns_Scaleform_Render_DICommand_SetPixel32_GetType

// @f4 0x1422da680
namespace ns_Scaleform_Render_DICommand_SetPixels_GetType {
namespace Scaleform { namespace Render {
enum DICommandType { Threshold = 23 };
class DICommand_Threshold { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da680
DICommandType DICommand_Threshold::GetType() const { return Threshold; }
} }
}   // namespace ns_Scaleform_Render_DICommand_SetPixels_GetType

// @f4 0x1422da690
namespace ns_Scaleform_Render_DICommand_Threshold_GetType {
namespace Scaleform {
namespace Render {

enum DICommandType {
    DICommandType_Threshold = 0x19
};

class DICommand_Threshold {
public:
    virtual DICommandType GetType() const;
};

// src: PC_PDB_2019 0x1422da690
DICommandType DICommand_Threshold::GetType() const
{
    return DICommandType_Threshold;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_Threshold_GetType

// @f4 0x1422da6a0
namespace ns_Scaleform_Render_DrawableImage_GetUse {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_DrawableImage_GetUse();
};

int BGSActionData::Scaleform_Render_DrawableImage_GetUse() {
    return 0;
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetUse

// @f4 0x1422daf20
namespace ns_Scaleform_Render_DrawableImage_Noise {
struct Context;

struct ContextVtable
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t (*unk18)(Context* context);
};

struct AllocBlock
{
    uint8_t unk00[0x70];
    uint8_t unk70;
};

struct InnerC
{
    uint8_t unk00[0x93];
    uint8_t flag;
};

struct InnerB
{
    uint8_t unk00[0x148];
    InnerC* innerC;
};

struct MainObj
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    uint8_t unk20[0x48];
    AllocBlock* allocator;
    uint8_t unk58[0x58];
    InnerB* inner;
};

struct Context
{
    const ContextVtable* header;
    MainObj* obj;
    uint32_t a2;
    uint32_t a3;
    uint32_t a4;
    uint32_t a5;
    uint8_t a6;
};

extern uint8_t Scaleform_Render_DICommand_vftable;
extern "C" const ContextVtable Scaleform_Render_DICommand_Noise_vftable;

extern bool Scaleform_Render_DICommand_ExecuteSWOnAddCommand(Context* context, MainObj* obj);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);

void Scaleform_Render_DrawableImage_Noise(MainObj* obj, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint8_t a6)
{
    Context context;
    context.header = reinterpret_cast<const ContextVtable*>(&Scaleform_Render_DICommand_vftable);
    if (obj != 0)
        obj->unk08();
    context.obj = obj;
    context.a5 = a5;
    context.header = &Scaleform_Render_DICommand_Noise_vftable;
    context.a6 = a6;
    context.a2 = a2;
    context.a3 = a3;
    context.a4 = a4;

    InnerB* inner = obj->inner;
    if (inner != 0 && inner->innerC != 0)
        inner->innerC->flag = 1;

    if (!Scaleform_Render_DICommand_ExecuteSWOnAddCommand(&context, obj))
    {
        AllocBlock* alloc = obj->allocator;
        Context* entry = (Context*)Scaleform_Render_DICommandQueue_allocCommandFromPage((void*)alloc, 0x28, (void*)&alloc->unk70);
        if (entry != 0)
        {
            entry->header = reinterpret_cast<const ContextVtable*>(&Scaleform_Render_DICommand_vftable);
            if (context.obj != 0)
                context.obj->unk08();
            entry->obj = context.obj;
            entry->header = &Scaleform_Render_DICommand_Noise_vftable;
            entry->a2 = context.a2;
            entry->a3 = context.a3;
            entry->a4 = context.a4;
            entry->a5 = context.a5;
            entry->a6 = context.a6;
        }
        uint8_t flags = context.header->unk18(&context);
        if ((flags & 0x10) != 0)
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait((void*)obj->allocator);
    }

    MainObj* toRelease = context.obj;
    context.header = reinterpret_cast<const ContextVtable*>(&Scaleform_Render_DICommand_vftable);
    if (toRelease != 0)
        toRelease->unk10();
}
}   // namespace ns_Scaleform_Render_DrawableImage_Noise

// @f4 0x1422db070
namespace ns_Scaleform_Render_DrawableImageContext_OnCapture {
void Scaleform_Render_ContextImpl_Context_Capture(void* ptr);
void Scaleform_Render_DICommandQueue_OnCapture(void* ptr);
void* Scaleform_Render_DrawableImageContext_processTreeRootKillList(void* ptr);

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* first;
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
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    void* second;
};

void* Scaleform_Render_DrawableImageContext_OnCapture(Owner* owner)
{
    if (owner->first)
        Scaleform_Render_ContextImpl_Context_Capture(owner->first);

    if (owner->second)
        Scaleform_Render_DICommandQueue_OnCapture(owner->second);

    return Scaleform_Render_DrawableImageContext_processTreeRootKillList(reinterpret_cast<char*>(owner) - 0x10);
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_OnCapture

// @f4 0x1422db0b0
namespace ns_Scaleform_Render_DrawableImageContext_OnNextCapture {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x160];
    void* m188; // +0x188
};

void Scaleform_Render_ContextImpl_Context_NextCapture(void*, void*, int);
void Scaleform_Render_DICommandQueue_OnNextCapture(void*, void*);

void Scaleform_Render_DrawableImageContext_OnNextCapture(Object* apArg1, void* apArg2)
{
    if (apArg1->m20 != 0)
    {
        Scaleform_Render_ContextImpl_Context_NextCapture(apArg1->m20, apArg2, 0);
    }
    if (apArg1->m188 != 0)
    {
        Scaleform_Render_DICommandQueue_OnNextCapture(apArg1->m188, apArg2);
    }
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_OnNextCapture

// @f4 0x1422db0f0
namespace ns_Scaleform_Render_DrawableImageContext_OnShutdown {
struct Owner;

void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void* resource);
void Scaleform_Render_DICommandQueue_DiscardCommands(void* resource);
void Scaleform_RefCountImpl_Release(void* resource);
void* Scaleform_Render_DrawableImageContext_processTreeRootKillList(void*);
void Scaleform_Render_ContextImpl_Context_dtor(void* handle);
void Scaleform_Render_ContextImpl_Context_Shutdown(void* handle, uint32_t flags);

struct Owner {
    uint8_t unk00[0x20];
    void* handle;
    uint8_t unk28[0x110];
    void* unk138;
    uint8_t unk140[0x48];
    void* resource;
};

void Scaleform_Render_DrawableImageContext_OnShutdown(Owner* owner, bool release)
{
    void* resource = owner->resource;
    bool doRelease = release;
    if (resource) {
        if (release)
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(resource);
        else
            Scaleform_Render_DICommandQueue_DiscardCommands(resource);
        resource = owner->resource;
        if (resource)
            Scaleform_RefCountImpl_Release(resource);
        owner->resource = 0;
    }

    owner->unk138 = 0;
    if (owner->handle) {
        Scaleform_Render_DrawableImageContext_processTreeRootKillList((void*)((Owner*)((uint8_t*)owner - 0x10)));
        void* handle = owner->handle;
        if (doRelease) {
            Scaleform_Render_ContextImpl_Context_dtor(handle);
            owner->handle = 0;
        } else {
            Scaleform_Render_ContextImpl_Context_Shutdown(handle, 0);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_OnShutdown

// @f4 0x1422db5e0
namespace ns_Scaleform_ArrayData_PushBack_TreeRoot {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { class TreeRoot; }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422db5e0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<Render::TreeRoot*, AllocatorLH<Render::TreeRoot*, 2>, ArrayDefaultPolicy>::PushBack(Render::TreeRoot* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_TreeRoot

// @f4 0x1422db660
namespace ns_Scaleform_Render_ShapeDataFloatMP_RectanglePath {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int Stat, class Policy> class Array;

namespace Render {

template <class Container>
class ShapeDataFloatTempl
{
public:
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
    void EndPath();
    void ClosePath()
    {
        if (LastX != StartX || LastY != StartY)
            LineTo(StartX, StartY);
    }

    char pad00[0x54];
    float StartX;       // 0x54
    float StartY;       // 0x58
    float LastX;        // 0x5c
    float LastY;        // 0x60
};

typedef ShapeDataFloatTempl<Array<unsigned char, 2, ArrayDefaultPolicy> > ShapeDataFloat;

class ShapeDataFloatMP
{
public:
    void RectanglePath(float x1, float y1, float x2, float y2);

    char pad00[0x88];
    ShapeDataFloat* pData;      // 0x88
};

// src: PC_PDB_2019 0x1422db660
void ShapeDataFloatMP::RectanglePath(float x1, float y1, float x2, float y2)
{
    pData->MoveTo(x1, y1);
    pData->LineTo(x2, y1);
    pData->LineTo(x2, y2);
    pData->LineTo(x1, y2);
    pData->ClosePath();
    pData->EndPath();
}

}}
}   // namespace ns_Scaleform_Render_ShapeDataFloatMP_RectanglePath

// @f4 0x1422db890
namespace ns_Scaleform_ArrayDataBase_Reserve_TreeRoot {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace Render {
class TreeRoot;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422db890
template <>
void ArrayDataBase<Scaleform::Render::TreeRoot*, AllocatorLH<Scaleform::Render::TreeRoot*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::TreeRoot*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::TreeRoot**)Allocator::Realloc(Data, sizeof(Scaleform::Render::TreeRoot*) * newCapacity);
        } else {
            Data = (Scaleform::Render::TreeRoot**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::TreeRoot*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_TreeRoot

// @f4 0x1422db930
namespace ns_Scaleform_ArrayData_Resize_TreeRoot {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { class TreeRoot; }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422db930
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<Render::TreeRoot*, AllocatorLH<Render::TreeRoot*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_TreeRoot

// @f4 0x1422db9b0
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TreeRoot {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_TreeRoot(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_TreeRoot(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_TreeRoot(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TreeRoot

// @f4 0x1422dc0f0
namespace ns_Scaleform_Render_DrawableImage_TextureLost {
struct Owner
{
    uint8_t unk00[0xb8];
    void* unkB8;
};

struct Handler
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

void Scaleform_Render_DrawableImage_TextureLost(Owner* owner, int mode)
{
    if (mode == 1)
    {
        Handler* handler = (Handler*)owner->unkB8;
        if (handler != 0)
            handler->unk10();
        owner->unkB8 = 0;
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_TextureLost

// @f4 0x1422dc4d0
namespace ns_Scaleform_Render_DrawableImage_createTextureFromManager {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::createTextureFromManager
//      Kernel/SF_Alg.h (Max, UpperPowerOfTwo)
// src: PC_PDB_2019 0x1422dc4d0

namespace Scaleform {

typedef unsigned int   UInt32;
typedef unsigned short UInt16;

namespace Alg
{
    template<typename T> inline const T Max(const T a, const T b) { return (a < b) ? b : a; }
    template<typename T> inline const T UpperPowerOfTwo(T val)
    {
        T n(1);
        while (n < val)
            n *= T(2);
        return n;
    }
    template<> inline const UInt32 UpperPowerOfTwo(UInt32 val)
    {
        val--;
        val |= val >> 1;
        val |= val >> 2;
        val |= val >> 4;
        val |= val >> 8;
        val |= val >> 16;
        val++;
        return val;
    }
}

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
    const Ptr<C>& operator=(C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
};

namespace Render {

typedef int ImageFormat;

enum ImageUse
{
    ImageUse_RenderTarget    = 0x0080,
    ImageUse_MapRenderThread = 0x0400
};

template<class T> struct Size
{
    T Width, Height;
    Size() {}
    Size(T w, T h) : Width(w), Height(h) {}
    void SetWidth(T w) { Width = w; }
    void SetHeight(T h) { Height = h; }
};
typedef Size<UInt32> ImageSize;

class RenderTarget { public: virtual void r0(); virtual void r1(); virtual void Release(); };
class Image;
class ImageBase;
class Texture;

class TextureManager
{
public:
    virtual void t0();
    virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const ImageSize& size,
                                   unsigned use, ImageBase* pimage, Image* image = 0);
    virtual void t2(); virtual void t3();
    virtual bool IsNonPow2Supported(ImageFormat format, UInt16 use);
    virtual void t5(); virtual void t6(); virtual void t7(); virtual void t8(); virtual void t9();
    virtual void t10(); virtual void t11(); virtual void t12();
    virtual ImageFormat GetDrawableImageFormat();
};

class HAL
{
public:
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6(); virtual void h7(); virtual void h8(); virtual void h9();
    virtual void h10(); virtual void h11(); virtual void h12(); virtual void h13(); virtual void h14();
    virtual void h15(); virtual void h16(); virtual void h17(); virtual void h18(); virtual void h19();
    virtual void h20();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil);
};

class ImageBase { public: virtual ~ImageBase(); };

class Image : public ImageBase
{
public:
    char pad[0x20];
    void initTexture_NoAddRef(Texture* ptexture);
};

class DrawableImage : public Image
{
public:
    char        listNode[16];
    ImageFormat Format;
    ImageSize   ISize;
    char        pad1[0xa8 - 0x44];
    Ptr<ImageBase>   pDelegateImage;
    char        pad2[8];
    Ptr<RenderTarget> pRT;
    char        pad3[16];
    bool createTextureFromManager(HAL* phal, TextureManager* tmanager);
};

bool DrawableImage::createTextureFromManager(HAL* phal, TextureManager* tmanager)
{
    ImageSize texSize = ImageSize(Alg::Max<unsigned>(ISize.Width, 1u), Alg::Max<unsigned>(ISize.Height, 1u));

    bool forcePOT = !tmanager->IsNonPow2Supported(tmanager->GetDrawableImageFormat(), ImageUse_RenderTarget|ImageUse_MapRenderThread);

    if (forcePOT)
    {
        texSize.SetWidth(Alg::UpperPowerOfTwo(texSize.Width));
        texSize.SetHeight(Alg::UpperPowerOfTwo(texSize.Height));
    }

    Texture* texture =
        tmanager->CreateTexture(Format, 1, texSize,
                                ImageUse_RenderTarget|ImageUse_MapRenderThread,
                                pDelegateImage ? pDelegateImage.GetPtr() : this);
    if (!texture)
        return false;
    initTexture_NoAddRef(texture);

    pRT = *phal->CreateRenderTarget(texture, false);
    if (!pRT)
        return false;

    return true;
}

}}
}   // namespace ns_Scaleform_Render_DrawableImage_createTextureFromManager

// @f4 0x1422dcad0
namespace ns_Scaleform_Render_DrawableImage_getMappedData {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x67];
    Object2* mc0; // +0xc0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned char ma; // +0xa
};

unsigned char Scaleform_Render_FenceImpl_IsPending(void*, int);
void Scaleform_Render_Fence_Release(void*);
void Scaleform_Render_FenceImpl_WaitFence(void*, int);

void* Scaleform_Render_DrawableImage_getMappedData(Object* apArg1)
{
    if (apArg1->mc0 != 0)
    {
        if (apArg1->mc0->ma != 0)
        {
            if (apArg1->mc0->m0 != 0)
            {
                if ((Scaleform_Render_FenceImpl_IsPending(apArg1->mc0->m0, 1)) != 0)
                {
                    if (apArg1->mc0->ma != 0)
                    {
                        if (apArg1->mc0->m0 != 0)
                        {
                            Scaleform_Render_FenceImpl_WaitFence(apArg1->mc0->m0, 1);
                        }
                    }
                }
            }
        }
    }
    if (apArg1->mc0 != 0)
    {
        Scaleform_Render_Fence_Release(apArg1->mc0);
    }
    apArg1->mc0 = 0;
    return &apArg1->m58;
}
}   // namespace ns_Scaleform_Render_DrawableImage_getMappedData

// @f4 0x1422dcdd0
namespace ns_Scaleform_Render_DrawableImage_isMapped {
// src: PC_PDB_2019 0x1422dcdd0
// Scaleform::Render::DrawableImage::isMapped
// Tells whether the image currently holds mapped system memory.

namespace Scaleform
{
namespace Render
{
    class DrawableImage
    {
    protected:
        bool isMapped() const;

    private:
        // The Render::Image base and the DrawableImage list node that precede the
        // state word in the object; this accessor reads only the state word.
        unsigned char m_inheritedState[0x44];
        volatile unsigned int DrawableImageState;   // 0x44
    };
}
}

bool Scaleform::Render::DrawableImage::isMapped() const
{
    return (DrawableImageState & 3) != 0;
}
}   // namespace ns_Scaleform_Render_DrawableImage_isMapped

// @f4 0x1422dd210
namespace ns_Scaleform_Render_DrawableImage_updateRenderTargetRT {
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

// Stand-in for the render manager. The two virtual functions used here occupy
// vftable slots 14 (0x70) and 15 (0x78).
struct RenderManager {
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void invalidateSurfaces() {}
    virtual void updateRenderTargetSurface(void* surface, void* info) {}
};

struct CommandQueue {
    char reserved[0x70];
    char lock[0x28];
};

// Object at DrawableImageContext + 0x150; slot 2 fills in the render info.
struct RenderInfoProvider {
    virtual void p00() {}
    virtual void p01() {}
    virtual void getRenderInfo(void* rifs) {}
};

struct DrawableImageContext {
    char reserved0[0x150];
    RenderInfoProvider* provider;
    char reserved1[0x48];
    void* override0;
    void* override1;
    void* override2;
    void* override3;
};

struct RenderTarget {
    char reserved[0x20];
    void* surface;
};

struct RenderInfo {
    void* f0;
    void* f1;
    void* f2;
    void* f3;
};

namespace Scaleform { namespace Render {

struct DrawableImage {
    char reserved0[0x10];
    RenderManager* volatile pManager;         // 0x10
    char reserved1[0x2c];
    volatile uint32_t DrawableImageState;     // 0x44
    char reserved2[0x8];
    CommandQueue* pQueue;                     // 0x50
    char reserved3[0x58];
    DrawableImageContext* pContext;           // 0xb0
    RenderTarget* pRT;                        // 0xb8
    char reserved4[0x40];

    // src: PC_PDB_2019 0x1422dd210
protected: void updateRenderTargetRT();
};

void DrawableImage::updateRenderTargetRT()
{
    if (!this->pManager)
        return;

    CommandQueue* queue = this->pQueue;
    EnterCriticalSection(&queue->lock);
    if (this->DrawableImageState & 3u) {
        if (this->pManager) {
            this->pManager->invalidateSurfaces();
            this->DrawableImageState &= ~3u;
        }
    }
    LeaveCriticalSection(&queue->lock);

    DrawableImageContext* context = this->pContext;
    RenderInfo rifs = {};
    RenderInfo* info = &rifs;
    context->provider->getRenderInfo(info);
    if (context->override0)
        info->f0 = context->override0;
    if (context->override1)
        info->f1 = context->override1;
    if (context->override2)
        info->f2 = context->override2;
    if (context->override3)
        info->f3 = context->override3;

    this->pManager->updateRenderTargetSurface(this->pRT->surface, info->f1);
}

} }
}   // namespace ns_Scaleform_Render_DrawableImage_updateRenderTargetRT

// @f4 0x142b24130
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_DrawableImage {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_Render_DrawableImage()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_DrawableImage

// @f4 0x142b24170
namespace ns_init_Scaleform_Render_Matrix4x4_float_Identity_Render_DrawableImage {
struct Matrix {
    float m[4][4];
};
extern Matrix Scaleform_Render_Matrix4x4_float_Identity;

// Sets the global matrix at 0x1465819b0 to the identity.
void init_Scaleform_Render_Matrix4x4_float_Identity_Render_DrawableImage()
{
    memset(&Scaleform_Render_Matrix4x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix4x4_float_Identity));
    Scaleform_Render_Matrix4x4_float_Identity.m[0][0] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[1][1] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[2][2] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[3][3] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix4x4_float_Identity_Render_DrawableImage
