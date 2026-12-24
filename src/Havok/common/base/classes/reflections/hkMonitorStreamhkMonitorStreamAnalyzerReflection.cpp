// Functions of Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141aa9190
namespace ns_finishLoadedObjecthkMonitorStreamColorTableColorPair {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkMonitorStreamColorTableColorPair(void* object)
{
    if (object != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkMonitorStreamColorTableColorPair

// @f4 0x141aa91b0
namespace ns_cleanupLoadedObjecthkMonitorStreamColorTableColorPair {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkMonitorStreamColorTableColorPair(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkMonitorStreamColorTableColorPair

// @f4 0x141aa91c0
namespace ns_finishLoadedObjecthkMonitorStreamColorTable {
extern uint8_t hkMonitorStreamColorTable_vftable;

void finishLoadedObjecthkMonitorStreamColorTable(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkMonitorStreamColorTable_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkMonitorStreamColorTable

// @f4 0x141aa91e0
namespace ns_cleanupLoadedObjecthkMonitorStreamColorTable {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMonitorStreamColorTable(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMonitorStreamColorTable

// @f4 0x141aa91f0
namespace ns_getVtablehkMonitorStreamColorTable {
extern unsigned char hkMonitorStreamColorTable_vftable[];

void* getVtablehkMonitorStreamColorTable()
{
    return hkMonitorStreamColorTable_vftable;
}
}   // namespace ns_getVtablehkMonitorStreamColorTable

// @f4 0x141aa9200
namespace ns_finishLoadedObjecthkMonitorStreamFrameInfo {
extern void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* obj);

void finishLoadedObjecthkMonitorStreamFrameInfo(void* obj) {
    if (obj) {
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(obj);
    }
}
}   // namespace ns_finishLoadedObjecthkMonitorStreamFrameInfo

// @f4 0x141aa9220
namespace ns_cleanupLoadedObjecthkMonitorStreamFrameInfo {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkMonitorStreamFrameInfo(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkMonitorStreamFrameInfo

// @f4 0x141aa9230
namespace ns_finishLoadedObjecthkMonitorStreamStringMapStringMap {
void hkMonitorStreamStringMap_StringMap_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkMonitorStreamStringMapStringMap(void* object)
{
    if (object != 0)
        hkMonitorStreamStringMap_StringMap_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkMonitorStreamStringMapStringMap

// @f4 0x141aa9250
namespace ns_cleanupLoadedObjecthkMonitorStreamStringMapStringMap {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkMonitorStreamStringMapStringMap(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
}
}   // namespace ns_cleanupLoadedObjecthkMonitorStreamStringMapStringMap

// @f4 0x141aa9260
namespace ns_finishLoadedObjecthkMonitorStreamStringMap {
void hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkMonitorStreamStringMap(void* object)
{
    if (object != 0)
        hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkMonitorStreamStringMap

// @f4 0x141aa9280
namespace ns_cleanupLoadedObjecthkMonitorStreamStringMap {
void hkMonitorStreamStringMap_dtor();

void cleanupLoadedObjecthkMonitorStreamStringMap(void)
{
    hkMonitorStreamStringMap_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkMonitorStreamStringMap

// @f4 0x141aa9290
namespace ns_hkArrayUtil_destruct_hkMonitorStreamColorTable_ColorPair {
// src: PC_PDB_2019 0x141aa9290
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkMonitorStreamColorTable
{
	class ColorPair
	{
	public:
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

}

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~ColorPair();
}

template void hkArrayUtil::destruct<hkMonitorStreamColorTable::ColorPair>(hkMonitorStreamColorTable::ColorPair* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkMonitorStreamColorTable_ColorPair

// @f4 0x141aa9300
namespace ns_hkMonitorStreamColorTable_ColorPair_ctor_hkFinishLoadedObjectFlag {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkMonitorStreamColorTable_ColorPair_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}
}   // namespace ns_hkMonitorStreamColorTable_ColorPair_ctor_hkFinishLoadedObjectFlag

// @f4 0x141aa9330
namespace ns_hkMonitorStreamFrameInfo_ctor_hkFinishLoadedObjectFlag {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkMonitorStreamFrameInfo_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}
}   // namespace ns_hkMonitorStreamFrameInfo_ctor_hkFinishLoadedObjectFlag

// @f4 0x141aa94c0
namespace ns_hkMonitorStreamColorTable_ColorPair_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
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
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMonitorStreamColorTable_ColorPair_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMonitorStreamColorTable_ColorPair_operator_delete

// @f4 0x141aa9500
namespace ns_hkMonitorStreamColorTable_operator_delete {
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

void hkMonitorStreamColorTable_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkMonitorStreamColorTable_operator_delete

// @f4 0x141aa9550
namespace ns_hkMonitorStreamStringMap_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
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
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMonitorStreamStringMap_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMonitorStreamStringMap_operator_delete

// @f4 0x141aa9590
namespace ns_hkMonitorStreamColorTable_ColorPair_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkMonitorStreamColorTable_ColorPair_scalar_deleting_dtor

// @f4 0x141aa95e0
namespace ns_hkMonitorStreamColorTable_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMonitorStreamColorTable_dtor(void* self);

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
    hkMonitorStreamColorTable_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMonitorStreamColorTable_scalar_deleting_dtor

// @f4 0x141aa9640
namespace ns_hkMonitorStreamStringMap_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMonitorStreamStringMap_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkMonitorStreamStringMap_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkMonitorStreamStringMap_scalar_deleting_dtor

// @f4 0x141aa9690
namespace ns_hkArrayBase_hkMonitorStreamColorTable_ColorPair_clearAndDeallocate {
// src: PC_PDB_2019 0x141aa9690
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkMonitorStreamColorTable
{
	struct ColorPair
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

	void hknpShapeScalingUtil_ShapePair_dtor(void* apElement);

}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkMonitorStreamColorTable::ColorPair>;
}   // namespace ns_hkArrayBase_hkMonitorStreamColorTable_ColorPair_clearAndDeallocate

// @f4 0x141aa9720
namespace ns_hkArrayBase_hkMonitorStreamColorTable_ColorPair_clear {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141aa9720
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkMonitorStreamColorTable
{
    struct ColorPair
    {
        hkStringPtr m_colorName;
        uint32_t    m_color;
    };
}

template void hkArrayBase<hkMonitorStreamColorTable::ColorPair>::clear();
}   // namespace ns_hkArrayBase_hkMonitorStreamColorTable_ColorPair_clear

// @f4 0x142aea1d0
namespace ns_init_hkMonitorStreamColorTableClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkMonitorStreamColorTableClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkMonitorStreamColorTableClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkMonitorStreamColorTableClass()
{
    hkClass_ctor(hkMonitorStreamColorTableClass, "hkMonitorStreamColorTable", hkReferencedObjectClass_2, 40,
                  0, 0, 0, 0, hkMonitorStreamColorTableClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMonitorStreamColorTableClass

// @f4 0x142aea240
namespace ns_init_hkMonitorStreamColorTableColorPairClass {
extern unsigned char hkMonitorStreamColorTable_ColorPairClass_Members[];
extern unsigned char hkMonitorStreamColorTableColorPairClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamColorTableColorPairClass()
{
    hkClass_ctor(hkMonitorStreamColorTableColorPairClass, "hkMonitorStreamColorTableColorPair", 0, 16, 0, 0, 0, 0, hkMonitorStreamColorTable_ColorPairClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMonitorStreamColorTableColorPairClass

// @f4 0x142aea2a0
namespace ns_init_hkMonitorStreamColorTableTypeInfo {
// Havok's description of a serializable class.  src: Havok SDK naming (reasoned from the fields this code fills)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void* object, int finishing);
    void (*m_cleanupLoadedObjectFunction)(void* object);
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo hkMonitorStreamColorTableTypeInfo;

void finishLoadedObjecthkMonitorStreamColorTable(void* object, int finishing);
void cleanupLoadedObjecthkMonitorStreamColorTable(void* object);
const void* getVtablehkMonitorStreamColorTable();

// Start-up construction of the type description of hkMonitorStreamColorTable.
// src: STRING "hkMonitorStreamColorTable"
void init_hkMonitorStreamColorTableTypeInfo()
{
    const void* vtable = getVtablehkMonitorStreamColorTable();
    hkMonitorStreamColorTableTypeInfo.m_typeName = "hkMonitorStreamColorTable";
    hkMonitorStreamColorTableTypeInfo.m_scopedName = "!hkMonitorStreamColorTable";
    hkMonitorStreamColorTableTypeInfo.m_finishLoadedObjectFunction = finishLoadedObjecthkMonitorStreamColorTable;
    hkMonitorStreamColorTableTypeInfo.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMonitorStreamColorTable;
    hkMonitorStreamColorTableTypeInfo.m_vtable = vtable;
    hkMonitorStreamColorTableTypeInfo.m_size = 0x28;
}
}   // namespace ns_init_hkMonitorStreamColorTableTypeInfo

// @f4 0x142aea300
namespace ns_init_hkMonitorStreamFrameInfoClass {
extern unsigned char hkMonitorStreamFrameInfoEnums[];
extern unsigned char hkMonitorStreamFrameInfoClass_Members[];
extern unsigned char hkMonitorStreamFrameInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamFrameInfoClass()
{
    hkClass_ctor(hkMonitorStreamFrameInfoClass, "hkMonitorStreamFrameInfo", 0, 40, 0, 0, hkMonitorStreamFrameInfoEnums, 1, hkMonitorStreamFrameInfoClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMonitorStreamFrameInfoClass

// @f4 0x142aea370
namespace ns_init_hkMonitorStreamFrameInfoClass_Members {
extern uint64_t hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum;
extern uint64_t hkMonitorStreamFrameInfoClass_Members_3_m_enum;

void init_hkMonitorStreamFrameInfoClass_Members()
{
    hkMonitorStreamFrameInfoClass_Members_3_m_enum = hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum;
}
}   // namespace ns_init_hkMonitorStreamFrameInfoClass_Members

// @f4 0x142aea380
namespace ns_init_hkMonitorStreamStringMapClass {
extern unsigned char hkMonitorStreamStringMapClass_Members[];
extern unsigned char hkMonitorStreamStringMapClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamStringMapClass()
{
    hkClass_ctor(hkMonitorStreamStringMapClass, "hkMonitorStreamStringMap", 0, 16, 0, 0, 0, 0, hkMonitorStreamStringMapClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMonitorStreamStringMapClass

// @f4 0x142aea3e0
namespace ns_init_hkMonitorStreamStringMapStringMapClass {
extern unsigned char hkMonitorStreamStringMap_StringMapClass_Members[];
extern unsigned char hkMonitorStreamStringMapStringMapClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamStringMapStringMapClass()
{
    hkClass_ctor(hkMonitorStreamStringMapStringMapClass, "hkMonitorStreamStringMapStringMap", 0, 16, 0, 0, 0, 0, hkMonitorStreamStringMap_StringMapClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMonitorStreamStringMapStringMapClass
