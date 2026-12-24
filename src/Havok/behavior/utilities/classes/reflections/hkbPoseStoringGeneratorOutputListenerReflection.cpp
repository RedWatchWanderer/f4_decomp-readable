// Functions of Havok/behavior/utilities/classes/reflections/hkbPoseStoringGeneratorOutputListenerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141deeac0
namespace ns_finishLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbPoseStoringGeneratorOutputListener_StoredPose_vftable;

void finishLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbPoseStoringGeneratorOutputListener_StoredPose_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose

// @f4 0x141deeae0
namespace ns_cleanupLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose

// @f4 0x141deeaf0
namespace ns_getVtablehkbPoseStoringGeneratorOutputListenerStoredPose {
extern unsigned char hkbPoseStoringGeneratorOutputListener_StoredPose_vftable[];

void* getVtablehkbPoseStoringGeneratorOutputListenerStoredPose()
{
    return hkbPoseStoringGeneratorOutputListener_StoredPose_vftable;
}
}   // namespace ns_getVtablehkbPoseStoringGeneratorOutputListenerStoredPose

// @f4 0x141deeb00
namespace ns_finishLoadedObjecthkbPoseStoringGeneratorOutputListener {
void hkbPoseStoringGeneratorOutputListener_ctor(void* object);

void finishLoadedObjecthkbPoseStoringGeneratorOutputListener(void* object)
{
    if (object != 0)
        hkbPoseStoringGeneratorOutputListener_ctor(object);
}
}   // namespace ns_finishLoadedObjecthkbPoseStoringGeneratorOutputListener

// @f4 0x141deeb20
namespace ns_cleanupLoadedObjecthkbPoseStoringGeneratorOutputListener {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbPoseStoringGeneratorOutputListener(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbPoseStoringGeneratorOutputListener

// @f4 0x141deeb30
namespace ns_getVtablehkbPoseStoringGeneratorOutputListener {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkbPoseStoringGeneratorOutputListener {
public:
    hkbPoseStoringGeneratorOutputListener(hkFinishLoadedObjectFlag flag) throw();
    uint8_t pad[0x30];
};

// src: PC_PDB_2019 0x141deeb30
const void* getVtablehkbPoseStoringGeneratorOutputListener() {
    union {
        void* ptr;
        char buf[sizeof(hkbPoseStoringGeneratorOutputListener)];
    } u;
    hkFinishLoadedObjectFlag flag;
    new (u.buf) hkbPoseStoringGeneratorOutputListener(flag);
    return u.ptr;
}
}   // namespace ns_getVtablehkbPoseStoringGeneratorOutputListener

// @f4 0x141deeba0
namespace ns_hkbPoseStoringGeneratorOutputListener_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141deeba0

extern "C" DWORD hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void* allocateFromNewSlab(int size);
    virtual void* allocate(int size);
};

struct hkThreadTls
{
    char m_padding[0x58];
    hkMemoryAllocator* m_heapAllocator;
};

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbGeneratorOutputListener
{
public:
    virtual ~hkbGeneratorOutputListener();
    hkbGeneratorOutputListener(hkFinishLoadedObjectFlag flag) {}
    char m_padBase[8];
};

class hkbNode;
class hkContainerHeapAllocator;

template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap
{
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;

    hkPointerMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}

    static void* operator new(size_t size)
    {
        hkThreadTls* tls = (hkThreadTls*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        return tls->m_heapAllocator->allocate((int)size);
    }
};

class hkbPoseStoringGeneratorOutputListener : public hkbGeneratorOutputListener
{
public:
    virtual ~hkbPoseStoringGeneratorOutputListener();
    hkbPoseStoringGeneratorOutputListener(hkFinishLoadedObjectFlag flag) throw();

    char m_pad10[0x18];
    hkPointerMap<const hkbNode*, int, hkContainerHeapAllocator>* m_nodeToIndexMap;
};

hkbPoseStoringGeneratorOutputListener::hkbPoseStoringGeneratorOutputListener(hkFinishLoadedObjectFlag flag) throw()
    : hkbGeneratorOutputListener(flag)
{
    if (flag.m_finishing)
    {
        m_nodeToIndexMap = new hkPointerMap<const hkbNode*, int, hkContainerHeapAllocator>();
    }
}
}   // namespace ns_hkbPoseStoringGeneratorOutputListener_ctor_hkFinishLoadedObjectFlag

// @f4 0x141deec10
namespace ns_hkArray_dtor_hkbPoseStoringGeneratorOutputListener {
// src: PC_PDB_2019 0x140060630 (twin 0x141deec10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkbPoseStoringGeneratorOutputListener

// @f4 0x141deec80
namespace ns_hkbPoseStoringGeneratorOutputListener_StoredPose_dtor {
class Object;

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

struct EntryBuffer {
    uint8_t unk00[48];
};

struct BufferEntry {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    EntryBuffer* entries;
    uint32_t unk20;
    int32_t count;
};

void hkbPoseStoringGeneratorOutputListener_StoredPose_dtor(BufferEntry* object)
{
    object->unk20 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 48;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(object->entries, bytes);
    }
    object->entries = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = reinterpret_cast<const void* const*>(&hkBaseObject_vftable);
}
}   // namespace ns_hkbPoseStoringGeneratorOutputListener_StoredPose_dtor

// @f4 0x141deecf0
namespace ns_hkPointerMap_hkbNode_int_hkContainerHeapAllocator_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkPointerMap_hkbNode_int_hkContainerHeapAllocator_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkPointerMap_hkbNode_int_hkContainerHeapAllocator_operator_new

// @f4 0x141deed40
namespace ns_hkbPoseStoringGeneratorOutputListener_StoredPose_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbPoseStoringGeneratorOutputListener_StoredPose_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbPoseStoringGeneratorOutputListener_StoredPose_operator_delete

// @f4 0x141deed90
namespace ns_hkbGeneratorOutputListener_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbGeneratorOutputListener_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbGeneratorOutputListener_operator_delete

// @f4 0x141deede0
namespace ns_hkbPoseStoringGeneratorOutputListener_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbPoseStoringGeneratorOutputListener_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbPoseStoringGeneratorOutputListener_operator_delete

// @f4 0x141deeed0
namespace ns_hkbGeneratorOutputListener_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbGeneratorOutputListener_scalar_deleting_dtor

// @f4 0x141deef30
namespace ns_hkbPoseStoringGeneratorOutputListener_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141deef30
// Deleting destructor: tears the listener down, frees it through the thread's Havok memory router unless the
// caller only wants the destructor to run, and hands the object pointer back.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);                 // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);      // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkbGeneratorOutputListener
{
public:
    virtual ~hkbGeneratorOutputListener();

    short m_referenceCount;             // 0x08
    unsigned short m_memSizeAndFlags;   // 0x0a
    int m_pad0c;                        // 0x0c
};

class hkbPoseStoringGeneratorOutputListener : public hkbGeneratorOutputListener
{
public:
    virtual ~hkbPoseStoringGeneratorOutputListener();

    struct StoredPoseArray
    {
        void* m_data;       // 0x10
        int m_size;         // 0x18
        int m_capacity;     // 0x1c
    };

    StoredPoseArray m_storedPoses;      // 0x10
    bool m_dirty;                       // 0x20
    uint8_t m_pad21[7];                 // 0x21
    void* m_nodeToIndexMap;             // 0x28
};

void* hkbPoseStoringGeneratorOutputListener_scalar_deleting_dtor(hkbPoseStoringGeneratorOutputListener* pThis, unsigned int auiFlags)
{
    pThis->hkbPoseStoringGeneratorOutputListener::~hkbPoseStoringGeneratorOutputListener();

    if (auiFlags & 1)
    {
        unsigned short memSizeAndFlags = pThis->m_memSizeAndFlags;
        unsigned int size = sizeof(hkbPoseStoringGeneratorOutputListener);
        if (memSizeAndFlags != 0xffff)
            size = memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(pThis, size);
    }

    return pThis;
}
}   // namespace ns_hkbPoseStoringGeneratorOutputListener_scalar_deleting_dtor

// @f4 0x141deef90
namespace ns_hkArrayBase_clearAndDeallocate_hkbPoseStoringGeneratorOutputListener {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_hkbPoseStoringGeneratorOutputListener(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkbPoseStoringGeneratorOutputListener

// @f4 0x141def000
namespace ns_hkArray_clearAndDeallocate_hkbPoseStoringGeneratorOutputListener {
// src: PC_PDB_2019 0x140060630 (twin 0x141def000)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbPoseStoringGeneratorOutputListener

// @f4 0x142b04ea0
namespace ns_init_hkbPoseStoringGeneratorOutputListenerClass {
extern unsigned char hkbPoseStoringGeneratorOutputListener_Members[];
extern unsigned char hkbGeneratorOutputListenerClass[];
extern unsigned char hkbPoseStoringGeneratorOutputListenerClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbPoseStoringGeneratorOutputListenerClass()
{
    hkClass_ctor(hkbPoseStoringGeneratorOutputListenerClass, "hkbPoseStoringGeneratorOutputListener", hkbGeneratorOutputListenerClass, 48, 0, 0, 0, 0, hkbPoseStoringGeneratorOutputListener_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbPoseStoringGeneratorOutputListenerClass

// @f4 0x142b04f10
namespace ns_init_hkbPoseStoringGeneratorOutputListenerStoredPoseClass {
extern unsigned char hkbPoseStoringGeneratorOutputListener_StoredPoseClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbPoseStoringGeneratorOutputListenerStoredPoseClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbPoseStoringGeneratorOutputListenerStoredPoseClass()
{
    hkClass_ctor(hkbPoseStoringGeneratorOutputListenerStoredPoseClass, "hkbPoseStoringGeneratorOutputListenerStoredPose", hkReferencedObjectClass_2, 112, 0, 0, 0, 0, hkbPoseStoringGeneratorOutputListener_StoredPoseClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbPoseStoringGeneratorOutputListenerStoredPoseClass

// @f4 0x142b04f80
namespace ns_init_hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo {
extern const void* hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo;
extern const void* hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_scopedName;
extern void (*hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_vtable;
extern unsigned __int64 hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_size;
extern char str_hkbPoseStoringGeneratorOutputListenerSto[];
extern char str_hkbPoseStoringGeneratorOutputListener_St[];
void* getVtablehkbPoseStoringGeneratorOutputListenerStoredPose();
void finishLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose();
void cleanupLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose();

void init_hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo()
{
	void* pResult = getVtablehkbPoseStoringGeneratorOutputListenerStoredPose();
	hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo = str_hkbPoseStoringGeneratorOutputListenerSto;
	hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_scopedName = str_hkbPoseStoringGeneratorOutputListener_St;
	hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose;
	hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose;
	hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_vtable = pResult;
	hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_size = 0x70;
}
}   // namespace ns_init_hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo

// @f4 0x142b04fe0
namespace ns_init_hkbPoseStoringGeneratorOutputListenerTypeInfo {
// src: modding community (Havok hkTypeInfo)
struct LocalHkTypeInfo
{
    const char* typeName;       // 0x00
    const char* scopedName;     // 0x08
    void (*finishLoaded)();     // 0x10
    void (*cleanupLoaded)();    // 0x18
    const void* vtable;         // 0x20
    uint64_t    size;           // 0x28
};

extern LocalHkTypeInfo hkbPoseStoringGeneratorOutputListenerTypeInfo;

const void* getVtablehkbPoseStoringGeneratorOutputListener(); // the class's vtable
void        finishLoadedObjecthkbPoseStoringGeneratorOutputListener(); // finishes a loaded object
void        cleanupLoadedObjecthkbPoseStoringGeneratorOutputListener(); // cleans up a loaded object

// Static initialiser: the type info of hkbPoseStoringGeneratorOutputListener.
void init_hkbPoseStoringGeneratorOutputListenerTypeInfo()
{
    const void* vtable = getVtablehkbPoseStoringGeneratorOutputListener();
    hkbPoseStoringGeneratorOutputListenerTypeInfo.typeName = "hkbPoseStoringGeneratorOutputListener";
    hkbPoseStoringGeneratorOutputListenerTypeInfo.scopedName = "!hkbPoseStoringGeneratorOutputListener";
    hkbPoseStoringGeneratorOutputListenerTypeInfo.finishLoaded = finishLoadedObjecthkbPoseStoringGeneratorOutputListener;
    hkbPoseStoringGeneratorOutputListenerTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbPoseStoringGeneratorOutputListener;
    hkbPoseStoringGeneratorOutputListenerTypeInfo.vtable = vtable;
    hkbPoseStoringGeneratorOutputListenerTypeInfo.size = 0x30;
}
}   // namespace ns_init_hkbPoseStoringGeneratorOutputListenerTypeInfo
