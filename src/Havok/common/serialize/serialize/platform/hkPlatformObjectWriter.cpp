// Functions of Havok/common/serialize/serialize/platform/hkPlatformObjectWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x141934e00
namespace ns_hkPlatformObjectWriter_Cache_ctor {
// src: PC_PDB_2019 0x141934e00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkPointerMap_void_const_void_hkContainerHeapAllo_3f5
{
    hkPointerMap_void_const_void_hkContainerHeapAllo_3f5() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676
{
    hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_void_hkContainerHeapAllocator
{
    hkArray_void_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

namespace hkPlatformObjectWriter {
class Cache : public hkReferencedObject
{
public:
    Cache();

    hkPointerMap_void_const_void_hkContainerHeapAllo_3f5 m_platformClassFromHostClass;   // 10 hkPointerMap<void const *,void *,hkContainerHeapAllocator>
    hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676 m_platformClassComputed;   // 20 hkPointerMap<hkClass const *,int,hkContainerHeapAllocator>
    hkArray_void_hkContainerHeapAllocator m_allocations;   // 30 hkArray<void *,hkContainerHeapAllocator>
};
}


hkPlatformObjectWriter::Cache::Cache()
    : m_platformClassFromHostClass(), m_platformClassComputed(), m_allocations()
{
}
}   // namespace ns_hkPlatformObjectWriter_Cache_ctor

// @f4 0x141934f30
namespace ns_hkPlatformObjectWriter_Cache_get {
// Havok 2014.1: hkObjectCopier.h
class hkObjectCopier
{
	public:
		enum ObjectCopierFlagBits
		{
			FLAG_NONE = 0,
			FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 1,
			FLAG_RESPECT_SERIALIZE_IGNORED = 2
		};
		typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;
};

class hkTypeInfoRegistry;

// Havok 2014.1: hkDeepCopier.h
namespace hkDeepCopier
{
	typedef hkPointerMap<const void*, void*> CopyFromOriginal;

	void* __cdecl deepCopy( const void* dataIn, const hkClass& klassIn, CopyFromOriginal* copyFromOriginal,
		hkVtableClassRegistry* vtableClassRegistry = 0, hkTypeInfoRegistry* loadedObjectRegistry = 0,
		hkObjectCopier::ObjectCopierFlags flags = hkObjectCopier::FLAG_NONE );
}

// Havok 2014.1: hkStructureLayout.h
class hkStructureLayout
{
	public:
		void computeMemberOffsetsInplace( hkClass& klass, hkPointerMap<const hkClass*, int>& classesDone, hkBool32 recurse = true ) const;
};

// hkClass reflection data for hkClass itself (hkClassClass)
extern "C" const hkClass hkClassClass;

// Havok 2014.1: hkPlatformObjectWriter.h
class hkPlatformObjectWriter
{
	public:
		class Cache : public hkReferencedObject
		{
			public:
				virtual ~Cache();

				hkClass* get( const hkClass* klass, const hkStructureLayout& layout );

				hkPointerMap<const void*, void*> m_platformClassFromHostClass;
				hkPointerMap<const hkClass*, int> m_platformClassComputed;
				hkArray<void*> m_allocations;
		};
};

// src: PC_PDB_2019 0x141934f30
hkClass* hkPlatformObjectWriter::Cache::get( const hkClass* klass, const hkStructureLayout& layout )
{
	void* platformClass;
	if ( m_platformClassFromHostClass.get( klass, &platformClass ) == HK_SUCCESS )
	{
		return static_cast<hkClass*>( platformClass );
	}
	hkClass* k = static_cast<hkClass*>( hkDeepCopier::deepCopy( klass, hkClassClass, &m_platformClassFromHostClass ) );
	m_allocations.pushBack( k );
	layout.computeMemberOffsetsInplace( *k, m_platformClassComputed, true );
	return k;
}
}   // namespace ns_hkPlatformObjectWriter_Cache_get

// @f4 0x141935140
namespace ns_hkPlatformObjectWriter_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
};


extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkPlatformObjectWriter_vftable[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkPlatformObjectWriter_dtor(Object* apArg1)
{
    apArg1->m0 = hkPlatformObjectWriter_vftable;
    HkRemoveReference(apArg1->m10);
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkPlatformObjectWriter_dtor

// @f4 0x141935400
namespace ns_hkPlatformObjectWriter_writeRaw {
// A one-word status value; zero means success.
struct hkResult
{
    int m_enum;
};

// Stream sink: writes a run of bytes and reports how many it accepted.
class hkStreamWriter
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int write(void const* data, int dataLen);
};

class hkPlatformObjectWriter
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    hkResult* writeRaw(hkResult* result, hkStreamWriter* writer, void const* data, int dataLen);
};

// src: PC_PDB_2019 0x141935400
hkResult* hkPlatformObjectWriter::writeRaw(hkResult* result, hkStreamWriter* writer, void const* data, int dataLen)
{
    result->m_enum = writer->write(data, dataLen) != dataLen;
    return result;
}
}   // namespace ns_hkPlatformObjectWriter_writeRaw

// @f4 0x141935440
namespace ns_hkPlatformObjectWriter_getLayout {
// src: PC_PDB_2019 0x141935440

// The layout rules a structure is serialized with.
class hkStructureLayout
{
public:
    enum LayoutRules
    {
        RULES_UNKNOWN
    };

    LayoutRules m_rules; // 0x00
};

// Havok's object copier: it owns the layout the serializers ask it for.
class hkObjectCopier
{
public:
    unsigned char unknown_00[0x14]; // 0x00: copier state
    hkStructureLayout m_layout;     // 0x14
};

class hkPlatformObjectWriter
{
public:
    hkStructureLayout const& getLayout() const;

private:
    unsigned char unknown_00[0x10]; // 0x00: writer base state
    hkObjectCopier* m_copier;       // 0x10
    void* m_cache;                  // 0x18
};

// The layout rules the writer's copier carries.
hkStructureLayout const& hkPlatformObjectWriter::getLayout() const
{
    return m_copier->m_layout;
}
}   // namespace ns_hkPlatformObjectWriter_getLayout

// @f4 0x141935450
namespace ns_hkObjectWriter_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkObjectWriter_vftable[];

Object* hkObjectWriter_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkObjectWriter_vftable;
    return apArg1;
}
}   // namespace ns_hkObjectWriter_ctor

// @f4 0x141935470
namespace ns_hkObjectWriter_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkObjectWriter_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkObjectWriter_dtor

// @f4 0x141935480
namespace ns_hkPlatformObjectWriter_Cache_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkPlatformObjectWriter_Cache_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkPlatformObjectWriter_Cache_operator_new

// @f4 0x1419354b0
namespace ns_hkObjectCopier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkObjectCopier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkObjectCopier_operator_new

// @f4 0x1419354e0
namespace ns_hkPlatformObjectWriter_Cache_operator_delete {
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

void hkPlatformObjectWriter_Cache_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkPlatformObjectWriter_Cache_operator_delete

// @f4 0x141935530
namespace ns_hkObjectWriter_operator_delete {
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

void hkObjectWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkObjectWriter_operator_delete

// @f4 0x141935580
namespace ns_hkPlatformObjectWriter_operator_delete {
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

void hkPlatformObjectWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkPlatformObjectWriter_operator_delete

// @f4 0x1419355d0
namespace ns_hkPlatformObjectWriter_Cache_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkPlatformObjectWriter_Cache_dtor(void* self);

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
    hkPlatformObjectWriter_Cache_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkPlatformObjectWriter_Cache_scalar_deleting_dtor

// @f4 0x141935630
namespace ns_hkObjectWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkObjectWriter : public hkReferencedObject {
public:
    virtual ~hkObjectWriter() {}
    void* hkObjectWriter_scalar_deleting_dtor(unsigned int flags);
};

// src: PC_PDB_2019 0x141935630 (hkObjectWriter::`vector deleting destructor')
void* hkObjectWriter::hkObjectWriter_scalar_deleting_dtor(unsigned int flags) {
    this->hkObjectWriter::~hkObjectWriter();
    if (flags & 1)
        hkObjectWriter::operator delete(this, sizeof(hkObjectWriter));
    return this;
}
}   // namespace ns_hkObjectWriter_scalar_deleting_dtor

// @f4 0x141935690
namespace ns_hkPlatformObjectWriter_scalar_deleting_dtor {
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

extern void hkPlatformObjectWriter_dtor(hkReferencedObject* self);

void* hkPlatformObjectWriter_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkPlatformObjectWriter_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkPlatformObjectWriter_scalar_deleting_dtor

// @f4 0x1419356f0
namespace ns_hkPointerMap_void_void_hkContainerHeapAllocator_get {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1419356f0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

typedef const void* ConstVoidPtr;
typedef void* VoidPtr;

template hkResult hkPointerMap<ConstVoidPtr, VoidPtr, hkContainerHeapAllocator>::get(ConstVoidPtr key, VoidPtr* out) const;
}   // namespace ns_hkPointerMap_void_void_hkContainerHeapAllocator_get
