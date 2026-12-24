// Functions of Havok/common/serialize/packfile/hkPackfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1417c70a0
namespace ns_hkPackfileWriter_notDuplicateMetaData {
extern const char* hkClass_getName(void* object);
extern int hkString_strCmp(const char* name, const char* kind);
extern void* hkCachedHashMap_getWithDefault_hkStringMap(void* table, const char* name, uint32_t index);
extern uint32_t hkClass_getSignature(void* object, uint32_t index);
extern void hkErrStream_ctor(void* string, void* buffer, uint32_t capacity);
extern void* hkOstream_operator_shl_hkOStream_2(void* string, const char* text);
extern int hkError_messageError(uint32_t code, void* buffer, const char* file, uint32_t line);
extern void hkErrStream_dtor(void* string);
extern int hkMapBase_getWithDefault_u_int64_u_int64(void* list, void* object, int64_t index);
extern void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(void* list, void* key, void* value, int64_t param);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* table, const char* name, void* object);

extern const char string_1482;
extern const char string_1483;
extern const char string_1484;
extern const char string_1485;
extern const char hkContainerHeapAllocator_s_alloc;

struct PackfileWriter
{
    uint8_t unk00[0x20];
    void* list20;
    uint8_t unk28[0x28];
    void* table50;
    uint8_t unk58[0x10];
    void* list68;
};

struct Message
{
    uint8_t unk00[0x20];
};

int hkPackfileWriter_notDuplicateMetaData(PackfileWriter* writer, void* metadata, void* candidate)
{
    if (!hkString_strCmp(hkClass_getName(candidate), &string_1482))
    {
        void* found = hkCachedHashMap_getWithDefault_hkStringMap(&writer->table50, hkClass_getName(metadata), 0);
        if (found != 0)
        {
            uint32_t existing = hkClass_getSignature(found, 0);
            uint32_t current = hkClass_getSignature(metadata, 0);
            if (current != existing)
            {
                Message message;
                char buffer[0x200];
                hkErrStream_ctor(&message, buffer, 0x200);
                const char* name = hkClass_getName(metadata);
                void* msg = hkOstream_operator_shl_hkOStream_2(&message, &string_1483);
                msg = hkOstream_operator_shl_hkOStream_2(msg, name);
                hkOstream_operator_shl_hkOStream_2(msg, &string_1484);
                if (hkError_messageError(0x2518721c, buffer, &string_1485, 0xb8) != 0)
                    __debugbreak();
                hkErrStream_dtor(&message);
            }
            int index = hkMapBase_getWithDefault_u_int64_u_int64(&writer->list20, found, -1);
            hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(&writer->list20, (void *)(&hkContainerHeapAllocator_s_alloc), metadata, (int64_t)index);
            hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(&writer->list68, (void *)(&hkContainerHeapAllocator_s_alloc), metadata, (int64_t)found);
            return 0;
        }
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&writer->table50, hkClass_getName(metadata), metadata);
        return 1;
    }
    return 1;
}
}   // namespace ns_hkPackfileWriter_notDuplicateMetaData

// @f4 0x1417c7230
namespace ns_hkPackfileWriter_sectionTagToIndex {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
};

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

struct hkResult
{
    hkResult() : m_enum(0) {}
    int m_enum;
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    hkResult get(uint64_t key, uint64_t* out) const;
    void insert(uint64_t key, uint64_t value);
    char m_storage[0x18];
};

template <typename V, typename Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
};

char* hkString_strDup_char(const char* s);   // hkString::strDup

class hkPackfileWriter
{
public:
    unsigned int sectionTagToIndex(const char* sectionTag);

    char pad00[0x78];
    hkArray<char*> m_knownSections;                                          // 0x78
    hkStringMap<int, hkContainerHeapAllocator> m_sectionTagToIndex;          // 0x88
};

// src: PC_PDB_2019 0x1417c7230
unsigned int hkPackfileWriter::sectionTagToIndex(const char* sectionTag)
{
    uint64_t index;
    if (m_sectionTagToIndex.get((uint64_t)sectionTag, &index).m_enum == 0)
        return (unsigned int)index;
    char* dup = hkString_strDup_char(sectionTag);
    int newIndex = m_knownSections.getSize();
    m_sectionTagToIndex.insert((uint64_t)dup, newIndex);
    m_knownSections.pushBack(dup);
    return newIndex;
}
}   // namespace ns_hkPackfileWriter_sectionTagToIndex

// @f4 0x1417c72f0
namespace ns_getExactClass {
// hkPlanarPrelude.h only forward-declares hkClass; the exact-class query needs its hasVtable().
class hkClass
{
public:
    hkBool hasVtable() const;
};

// The engine's vtable-to-class registry; the headers only forward-declare it. getClassFromVirtualInstance
// is the seventh vtable slot (offset 0x30) behind the destructor and five other virtuals.
class hkVtableClassRegistry
{
public:
    virtual ~hkVtableClassRegistry();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual const hkClass* getClassFromVirtualInstance(const void* instance) const;
};

// src: PDB 1.10.155 getExactClass
const hkClass* getExactClass_hkPackfileWriter(const void* instance, const hkClass* klass, const hkVtableClassRegistry* registry)
{
    if (klass->hasVtable())
    {
        if (registry)
            return registry->getClassFromVirtualInstance(instance);
        else
            return 0;
    }

    return klass;
}
}   // namespace ns_getExactClass

// @f4 0x1417c7810
namespace ns_hkStringMap_unsigned_int_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1417c7810

struct hkStringMapOperations
{
    bool m_caseSensitive;
};

struct hkContainerHeapAllocator
{
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(Ops ops);

private:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
};

template <typename T, typename Alloc>
class hkStringMap
{
public:
    hkStringMap()
    {
        m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(hkStringMapOperations());
    }

private:
    hkCachedHashMap<hkStringMapOperations, Alloc> m_map;
};

template class hkStringMap<unsigned int, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_unsigned_int_hkContainerHeapAllocator_ctor

// @f4 0x1417c7880
namespace ns_hkArray_char_hkContainerHeapAllocator_dtor_hkPackfileWriter {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void blockFree(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator {
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <class T, class A>
class hkArray {
public:
    ~hkArray();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c7880
template <>
hkArray<char*, hkContainerHeapAllocator>::~hkArray()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(char*));
    }
    m_data = nullptr;
    m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_dtor_hkPackfileWriter

// @f4 0x1417c78e0
namespace ns_hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class Object
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, int bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// A 16-byte array element.
struct Element
{
    float components[4];
};

// A heap array: its block, the number of elements in use, and the capacity
// with the top bit set when the array does not own the block.
struct Object2
{
    Element* data;
    int size;
    int capacityAndFlags;
};

// Empties the array and returns its block to the heap when the array owns it.
void hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_dtor(Object2* array)
{
    int capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        int bytes = (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element);
        Object* allocator = reinterpret_cast<Object*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_dtor

// @f4 0x1417c7940
namespace ns_hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1417c7940
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkRelocationInfo
{
	struct Global
	{
		char m_pad[32];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1417c7940
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1417c7940
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_dtor

// @f4 0x1417c79a0
namespace ns_hkArray_hkRelocationInfo_Import_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1417c79a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkRelocationInfo
{
	struct Import
	{
	public:
		char m_pad[16];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1417c79a0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkRelocationInfo_Import_hkContainerHeapAllocator_dtor

// @f4 0x1417c7a00
namespace ns_hkArray_hkRelocationInfo_Local_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_hkRelocationInfo_Local_hkContainerHeapAllocator_dtor(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object* allocator = reinterpret_cast<Object*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkRelocationInfo_Local_hkContainerHeapAllocator_dtor

// @f4 0x1417c7a60
namespace ns_hkArray_hkPackfileWriter_PendingWrite_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {
    };
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hkPackfileWriter {
public:
    // A write that is waiting for its target (40 bytes).
    struct PendingWrite {
        const void* m_pointer;
        const void* m_class;
        const void* m_target;
        int m_offset;
        int m_section;
        int m_kind;
        int m_padding;
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x1417c7a60
template <>
hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator>::~hkArray()
{
    this->m_size = 0;
    if (this->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkPackfileWriter::PendingWrite)));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkPackfileWriter_PendingWrite_hkContainerHeapAllocator_dtor

// @f4 0x1417c7ac0
namespace ns_hkArray_dtor_hkPackfileWriter {
// The heap every array's block comes from: an object with a virtual free entry.
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_dtor_hkPackfileWriter(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object* allocator = reinterpret_cast<Object*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_hkPackfileWriter

// @f4 0x1417c7b90
namespace ns_hkPointerMap_void_int_hkContainerHeapAllocator_dtor_hkPackfileWriter {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_void_int_hkContainerHeapAllocator_dtor_hkPackfileWriter(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_void_int_hkContainerHeapAllocator_dtor_hkPackfileWriter

// @f4 0x1417c7bc0
namespace ns_hkPointerMap_void_unsigned_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_void_unsigned_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_void_unsigned_int_hkContainerHeapAllocator_dtor

// @f4 0x1417c7bf0
namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_dtor_hkPackfileWriter {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_void_char_hkContainerHeapAllocator_dtor_hkPackfileWriter(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_dtor_hkPackfileWriter

// @f4 0x1417c7c20
namespace ns_hkPointerMap_void_void_hkContainerHeapAllocator_dtor_hkPackfileWriter {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_void_void_hkContainerHeapAllocator_dtor_hkPackfileWriter(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_void_void_hkContainerHeapAllocator_dtor_hkPackfileWriter

// @f4 0x1417c7c50
namespace ns_hkSerializeMultiMap_dtor_hkPackfileWriter {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_hkMap(void* obj, void* allocator);
void hkMapBase_dtor_hkMap(void* obj);

struct BufferOwner {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void hkSerializeMultiMap_dtor_hkPackfileWriter(BufferOwner* buffer)
{
    hkMapBase_clearAndDeallocate_hkMap(&buffer->unk10, reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc));
    hkMapBase_dtor_hkMap(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkSerializeMultiMap_dtor_hkPackfileWriter

// @f4 0x1417c7ce0
namespace ns_hkPackfileWriter_operator_delete {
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

void hkPackfileWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkPackfileWriter_operator_delete

// @f4 0x1417c7d70
namespace ns_hkPackfileWriter_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsContext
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
    void* unk58;
};

struct TlsDispatcher
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t value);
};

struct Object
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

void hkPackfileWriter_dtor(Object* object);

Object* hkPackfileWriter_scalar_deleting_dtor(Object* object, uint32_t flag)
{
    hkPackfileWriter_dtor(object);

    if (flag & 1)
    {
        uint32_t value = 0x138;
        if (object->unk0a != 0xffff)
            value = object->unk0a;

        TlsContext* context = (TlsContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TlsDispatcher* dispatcher = (TlsDispatcher*)context->unk58;
        dispatcher->unk10(object, value);
    }

    return object;
}
}   // namespace ns_hkPackfileWriter_scalar_deleting_dtor

// @f4 0x1417c7de0
namespace ns_hkArrayBase_char_clearAndDeallocate_hkPackfileWriter {
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

template <class T>
class hkArrayBase
{
public:
	int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c7de0
template <>
void hkArrayBase<char*>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(char*)));
	m_data = 0;
	m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace ns_hkArrayBase_char_clearAndDeallocate_hkPackfileWriter

// @f4 0x1417c7e40
namespace ns_hkArrayBase_hkRelocationInfo_Finish_clearAndDeallocate {
// src: PC_PDB_2019 0x1417c7e40
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkRelocationInfo
{
	struct Finish
	{
		char m_pad[16];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417c7e40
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

template class hkArrayBase<hkRelocationInfo::Finish>;
}   // namespace ns_hkArrayBase_hkRelocationInfo_Finish_clearAndDeallocate

// @f4 0x1417c7ea0
namespace ns_hkArrayBase_hkRelocationInfo_Global_clearAndDeallocate {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

class hkRelocationInfo
{
public:
	struct Global
	{
		uint32_t m_fromOffset;  // 00
		uint32_t pad04;         // 04
		void* m_toAddress;      // 08
		const void* m_toClass;  // 10
		uint64_t unk18;         // 18
	};
};

template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c7ea0
template <>
void hkArrayBase<hkRelocationInfo::Global>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hkRelocationInfo::Global));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_Global_clearAndDeallocate

// @f4 0x1417c7f00
namespace ns_hkArrayBase_hkRelocationInfo_Import_clearAndDeallocate {
// src: PC_PDB_2019 0x1417c7f00
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkRelocationInfo
{
	struct Import
	{
		char m_pad[16];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417c7f00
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

template class hkArrayBase<hkRelocationInfo::Import>;
}   // namespace ns_hkArrayBase_hkRelocationInfo_Import_clearAndDeallocate

// @f4 0x1417c7f60
namespace ns_hkArrayBase_hkRelocationInfo_Local_clearAndDeallocate {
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

void hkArrayBase_hkRelocationInfo_Local_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkRelocationInfo_Local_clearAndDeallocate

// @f4 0x1417c7fc0
namespace ns_hkArrayBase_hkPackfileWriter_PendingWrite_clearAndDeallocate {
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_hkPackfileWriter_PendingWrite_clearAndDeallocate(Object2* buffer, Object* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace ns_hkArrayBase_hkPackfileWriter_PendingWrite_clearAndDeallocate
