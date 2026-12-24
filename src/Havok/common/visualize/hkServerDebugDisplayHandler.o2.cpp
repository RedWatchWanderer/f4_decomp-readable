// Functions of Havok/common/visualize/hkServerDebugDisplayHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x141a940b0
namespace ns_hkServerDebugDisplayHandler_processGeometryWithHashRequested {
// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;
class hkDisplayGeometryBuilder;

class hkProcess
{
public:
	virtual ~hkProcess();
	virtual int getProcessTag() = 0;

	hkBool m_selectable;
	hkDisplaySerializeIStream* m_inStream;
	hkDisplaySerializeOStream* m_outStream;
	hkDebugDisplayHandler* m_displayHandler;
	hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
public:
	typedef hkUint64 Hash;
	virtual ~hkDebugDisplayHandler();
};

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
protected:
	mutable class hkCriticalSection* m_outstreamLock;

	void processGeometryWithHashRequested(const Hash& hash);
	int findIndexForGeometryAwaitingRequest(const Hash& m_hash) const;

	struct UnbuiltGeometryInfo
	{
		Hash m_hash;
		const hkReferencedObject* m_source;
		hkDisplayGeometryBuilder* m_builder;
	};

	hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingRequests;
	hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingDeparture;
};

// src: PC_PDB_2019 0x141a940b0
void hkServerDebugDisplayHandler::processGeometryWithHashRequested(const Hash& hash)
{
	int index = findIndexForGeometryAwaitingRequest(hash);
	m_geometriesAwaitingDeparture.expandOne() = m_geometriesAwaitingRequests[index];
	m_geometriesAwaitingRequests.removeAt(index);
}
}   // namespace ns_hkServerDebugDisplayHandler_processGeometryWithHashRequested

// @f4 0x141a941b0
namespace ns_hkServerDebugDisplayHandler_processGeometryWithHashNotRequested {
class hkServerDebugDisplayHandler
{
public:
    struct UnbuiltGeometryInfo
    {
        hkUint64 m_hash;
        hkReferencedObject* m_geometry;
        hkReferencedObject* m_displayGeometry;
        __forceinline ~UnbuiltGeometryInfo()
        {
            m_displayGeometry->removeReference();
            m_geometry->removeReference();
        }
    };

protected:
    int findIndexForGeometryAwaitingRequest(const hkUint64& hash) const;
    void processGeometryWithHashNotRequested(const hkUint64& hash);

public:
    char m_pad[0x50];
    hkArray<UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingRequests;
    hkArray<UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingDeparture;
    hkReferencedObject* m_continueData;
    hkPointerMap<hkUint64, int, hkContainerHeapAllocator> m_hashCountMap;
};

// src: PC_PDB_2019 0x141a941b0
void hkServerDebugDisplayHandler::processGeometryWithHashNotRequested(const hkUint64& hash)
{
    hkPointerMap<hkUint64, int, hkContainerHeapAllocator>::Iterator it = m_hashCountMap.findKey(hash);
    int count = m_hashCountMap.getValue(it) - 1;
    m_hashCountMap.setValue(it, count);
    if (count == 0)
    {
        int index = findIndexForGeometryAwaitingRequest(hash);
        m_geometriesAwaitingRequests.removeAt(index);
        m_hashCountMap.remove(it);
    }
}
}   // namespace ns_hkServerDebugDisplayHandler_processGeometryWithHashNotRequested

// @f4 0x141a94760
namespace ns_hkServerDebugDisplayHandler_useGeometryForHash {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkDisplaySerializeOStream_writeHash(uint64_t, uint64_t);
extern void hkServerDebugDisplayHandler_sendGeometryData(uint64_t, uint64_t);
extern uint64_t getGeometryByteSize(uint64_t);

uint32_t * hkServerDebugDisplayHandler_useGeometryForHash(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, char argument5)
{
  bool value1;
  int value2;
  char *value3;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 0x48)));
  if (*(int64_t *)(argument1 + 0x28) != 0) {
    value2 = (int)getGeometryByteSize((uint64_t)(argument3));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint32_t)(value2 + 9));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint8_t)((argument5 != '\0') + '\x1c'));
    hkDisplaySerializeOStream_writeHash((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument4));
    hkServerDebugDisplayHandler_sendGeometryData((uint64_t)(argument1), (uint64_t)(argument3));
  }
  if (*(int64_t *)(argument1 + 0x28) != 0) {
    value3 = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + 0x28)), (uint64_t)(buffer8));
    if (*value3 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 0x48)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace ns_hkServerDebugDisplayHandler_useGeometryForHash

// @f4 0x141a94830
namespace ns_hkServerDebugDisplayHandler_findIndexForGeometryAwaitingRequest {
struct LookupTable {
    uint8_t unk00[0x50];
    uint8_t* entries;
    int32_t count;
};

int32_t hkServerDebugDisplayHandler_findIndexForGeometryAwaitingRequest(LookupTable* table, void** key)
{
    int64_t count = table->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0)
    {
        void* target = *key;
        uint8_t* entry = table->entries;
        do {
            if (target == *(void**)entry)
                return index;
            ++i;
            ++index;
            entry += 0x18;
        } while (i < count);
    }
    return -1;
}
}   // namespace ns_hkServerDebugDisplayHandler_findIndexForGeometryAwaitingRequest

// @f4 0x141a94870
namespace ns_getGeometryByteSize {
struct EntryList {
    void** entries;
    int count;
};

int hkDisplaySerializeOStream_computeBytesRequired_hkDisplayGeometry(void* entry);

int getGeometryByteSize(EntryList* list)
{
    int total = 4;
    for (int i = 0; i < list->count; ++i) {
        void** entries = list->entries;
        void* entry = entries[i];
        total += hkDisplaySerializeOStream_computeBytesRequired_hkDisplayGeometry(entry);
    }
    return total;
}
}   // namespace ns_getGeometryByteSize

// @f4 0x141a948e0
namespace ns_updateGeometry {
void hkOArchive_write8u(void*, unsigned char);
void hkOArchive_write32(void*, int);
void hkOArchive_write32u(void*, int, void*, int);
void hkOArchive_write64u(void*, void*);
void hkDisplaySerializeOStream_writeTransform(void*, void*);

void updateGeometry_hkServerDebugDisplayHandler(void* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    hkOArchive_write32u(apArg1, 0x29, apArg3, apArg4);
    hkOArchive_write8u(apArg1, 2);
    hkDisplaySerializeOStream_writeTransform(apArg1, apArg2);
    hkOArchive_write64u(apArg1, apArg3);
    hkOArchive_write32(apArg1, apArg4);
}
}   // namespace ns_updateGeometry

// @f4 0x141a94a00
namespace ns_hkArray_dtor_hkServerDebugDisplayHandler {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a94a00)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_dtor_hkServerDebugDisplayHandler

// @f4 0x141a94a70
namespace ns_hkServerDebugDisplayHandler_operator_delete {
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

void hkServerDebugDisplayHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkServerDebugDisplayHandler_operator_delete

// @f4 0x141a94af0
namespace ns_hkServerDebugDisplayHandler_vector_deleting_dtor {
struct hkServerDebugDisplayHandlerPrimaryBase {
    virtual ~hkServerDebugDisplayHandlerPrimaryBase();
    char pad[0x8];
};

struct hkServerDebugDisplayHandlerSecondaryBase {
    virtual ~hkServerDebugDisplayHandlerSecondaryBase();
};

class hkServerDebugDisplayHandler : public hkServerDebugDisplayHandlerPrimaryBase, public hkServerDebugDisplayHandlerSecondaryBase {
public:
    // src: RTTI 0x141a94af0
    virtual ~hkServerDebugDisplayHandler();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<hkServerDebugDisplayHandler>();
}   // namespace ns_hkServerDebugDisplayHandler_vector_deleting_dtor

// @f4 0x141a94afc
namespace ns_hkServerDebugDisplayHandler_vector_deleting_dtor_2 {
struct hkServerDebugDisplayHandlerPrimaryBase {
    virtual ~hkServerDebugDisplayHandlerPrimaryBase();
    char pad[0x38];
};

struct hkServerDebugDisplayHandlerSecondaryBase {
    virtual ~hkServerDebugDisplayHandlerSecondaryBase();
};

class hkServerDebugDisplayHandler : public hkServerDebugDisplayHandlerPrimaryBase, public hkServerDebugDisplayHandlerSecondaryBase {
public:
    // src: RTTI 0x141a94afc
    virtual ~hkServerDebugDisplayHandler();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<hkServerDebugDisplayHandler>();
}   // namespace ns_hkServerDebugDisplayHandler_vector_deleting_dtor_2

// @f4 0x141a94b10
namespace ns_hkServerDebugDisplayHandler_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkServerDebugDisplayHandler_dtor(void* self);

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
    hkServerDebugDisplayHandler_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkServerDebugDisplayHandler_scalar_deleting_dtor

// @f4 0x141a94b70
namespace ns_hkArrayBase_clearAndDeallocate_hkServerDebugDisplayHandler {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

namespace hkServerDebugDisplayHandler
{
    struct UnbuiltGeometryInfo // src: PDB 1.10.155
    {
        char data[24];
    };
}

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc); // src: PC_PDB_2019 0x141a94b70
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    int capacityAndFlags = m_capacityAndFlags;
    if (capacityAndFlags >= 0)
        alloc.bufFree(m_data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}

template void hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::_clearAndDeallocate(hkMemoryAllocator&);
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkServerDebugDisplayHandler

// @f4 0x141a94bc0
namespace ns_hkArrayBase_hkServerDebugDisplayHandler_UnbuiltGeometryInfo_expandOne {
// src: PC_PDB_2019 0x141a94bc0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkServerDebugDisplayHandler
{
	struct UnbuiltGeometryInfo
	{
		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141a94bc0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>;
}   // namespace ns_hkArrayBase_hkServerDebugDisplayHandler_UnbuiltGeometryInfo_expandOne

// @f4 0x141a94c20
namespace ns_hkArray_clearAndDeallocate_hkServerDebugDisplayHandler {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a94c20)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_clearAndDeallocate_hkServerDebugDisplayHandler

// @f4 0x141a94c80
namespace ns_hkArray_expandOne_hkServerDebugDisplayHandler {
class hkReferencedObject;
class hkDisplayGeometryBuilder;

class hkServerDebugDisplayHandler
{
public:
    struct UnbuiltGeometryInfo
    {
        unsigned __int64 m_hash;
        const hkReferencedObject* m_source;
        hkDisplayGeometryBuilder* m_builder;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141a94c80
template <>
hkServerDebugDisplayHandler::UnbuiltGeometryInfo& hkArray<hkServerDebugDisplayHandler::UnbuiltGeometryInfo, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkServerDebugDisplayHandler::UnbuiltGeometryInfo));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_expandOne_hkServerDebugDisplayHandler

// @f4 0x141a94d20
namespace ns_hkServerDebugDisplayHandler_getProcessTag {
// src: PC_PDB_2019 0x141a94d20
int hkServerDebugDisplayHandler_getProcessTag()
{
    return -1;
}
}   // namespace ns_hkServerDebugDisplayHandler_getProcessTag

// @f4 0x141a94d30
namespace ns_hkArrayBase_hkServerDebugDisplayHandler_UnbuiltGeometryInfo_getSize {
// src: PC_PDB_2019 0x141a94d30  int hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkServerDebugDisplayHandler_UnbuiltGeometryInfo_getSize

// @f4 0x141a94d40
namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_getValue {
// src: PC_PDB_2019 0x141a94d40

class Dummy;

struct hkContainerHeapAllocator
{
};

template <typename K, typename V>
struct hkMapPair
{
    K key;
    V value;
};

template <typename K, typename V>
class hkMapOperations
{
};

template <typename K, typename V, typename Ops, typename Alloc>
class hkMap
{
public:
    hkMapPair<K, V>* m_items;
};

template <typename K, typename V, typename Alloc>
class hkPointerMap
{
public:
    int getValue(Dummy* i) const
    {
        return (int)m_map.m_items[(int)i].value;
    }

private:
    hkMap<K, V, hkMapOperations<K, V>, Alloc> m_map;
};

template class hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>;
}   // namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_getValue

// @f4 0x141a94d50
namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_remove_Dummy {
void hkMapBase_remove_hkMap();

void hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_remove_Dummy(void)
{
    hkMapBase_remove_hkMap();
    return;
}
}   // namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_remove_Dummy

// @f4 0x141a94e10
namespace ns_hkServerDebugDisplayHandler_setGeometryVisibility {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkServerDebugDisplayHandler_setGeometryVisibility(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkServerDebugDisplayHandler_setGeometryVisibility

// @f4 0x141a94e20
namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_setValue {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Dummy
{
    uint64_t* entries;
};

void hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_setValue(Dummy* object, int index, int value)
{
    object->entries[index * 2 + 1] = value;
}
}   // namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_setValue
