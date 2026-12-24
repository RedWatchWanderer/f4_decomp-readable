// Functions of Havok/common/serialize/data/util/hkDataObjectUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1417db800
namespace ns_hkDataObjectUtil_toResource {
extern void* hkSingleton_hkBuiltinTypeRegistry_s_instance;

void hkDataObjectUtil_toResourceWithRegistry(void* self, void* value, uint32_t index);

struct Provider
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* unk28();
};

void hkDataObjectUtil_toResource(void* self, uint32_t index)
{
    Provider* provider = (Provider*)hkSingleton_hkBuiltinTypeRegistry_s_instance;
    void* value = provider->unk28();
    return hkDataObjectUtil_toResourceWithRegistry(self, value, index);
}
}   // namespace ns_hkDataObjectUtil_toResource

// @f4 0x1417dbac0
namespace ns_hkDataObjectUtil_toObject {
typedef uint64_t (*Callback1R)(uint64_t);
extern int64_t * hkSingleton_hkBuiltinTypeRegistry_s_instance;
extern void hkDataObjectUtil_toObjectWithRegistry(uint64_t, uint64_t, uint64_t, uint64_t);

void hkDataObjectUtil_toObject(uint64_t argument1,uint32_t argument2)
{
  int64_t *value1;
  uint64_t value2;
  uint64_t value3;

  value1 = hkSingleton_hkBuiltinTypeRegistry_s_instance;
  value2 = ((Callback1R)(*(uint64_t *)(*hkSingleton_hkBuiltinTypeRegistry_s_instance + 0x20)))((uint64_t)(hkSingleton_hkBuiltinTypeRegistry_s_instance));
  value3 = ((Callback1R)(*(uint64_t *)(*value1 + 0x28)))((uint64_t)(value1));
  hkDataObjectUtil_toObjectWithRegistry((uint64_t)(argument1), (uint64_t)(value3), (uint64_t)(value2), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkDataObjectUtil_toObject

// @f4 0x1417dbc10
namespace ns_hkDataObjectUtil_getBasicType {
class hkTypeManager
{
public:
	struct Type;

	Type* makePointer(Type* type);
	Type* addClass(const char* name);
	Type* makeTuple(Type* type, int size);

	uint8_t unk00[0x10];
	Type* m_homogeneousClass;  // 10
	Type* m_builtInTypes[8];   // 18
};

class hkClassMember
{
public:
	enum Type {};
};

struct BasicTypeInfo
{
	uint8_t m_kind;       // 00
	uint8_t m_subType;    // 01
	uint8_t m_tupleSize;  // 02
	uint8_t pad03;        // 03
};

extern const BasicTypeInfo s_lut_hkDataObjectUtil[];  // per hkClassMember::Type

class hkDataObjectUtil
{
public:
	static hkTypeManager::Type* getBasicType(hkTypeManager& typeManager, hkClassMember::Type type, const char* typeName);
};

// src: PC_PDB_2019 0x1417dbc10
hkTypeManager::Type* hkDataObjectUtil::getBasicType(hkTypeManager& typeManager, hkClassMember::Type type, const char* typeName)
{
	const BasicTypeInfo& info = s_lut_hkDataObjectUtil[type];
	switch (info.m_kind) {
	case 1:
		return typeManager.m_builtInTypes[info.m_subType];
	case 4:
		{
			const unsigned subType = info.m_subType;
			const int tupleSize = info.m_tupleSize;
			return typeManager.makeTuple(typeManager.m_builtInTypes[subType], tupleSize);
		}
	case 5:
		if (typeName)
			return typeManager.makePointer(typeManager.addClass(typeName));
		return typeManager.makePointer(typeManager.m_homogeneousClass);
	case 6:
		return typeManager.addClass(typeName);
	case 7:
		return typeManager.makePointer(typeManager.m_homogeneousClass);
	default:
		return 0;
	}
}
}   // namespace ns_hkDataObjectUtil_getBasicType

// @f4 0x1417dbcd0
namespace ns_hkDataObjectUtil_getTypeFromMemberType {
class hkClass
{
public:
    const char* getName() const;
};
namespace hkClassMember
{
enum Type { TYPE_VOID };
}
class hkTypeManager
{
public:
    struct Type;
};
namespace hkDataObjectUtil
{
hkTypeManager::Type* getTypeFromMemberTypeClassName(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, const char* className, int count);
hkTypeManager::Type* getTypeFromMemberType(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, hkClass const* klass, int count);
}
// src: PC_PDB_2019 0x1417dbcd0
hkTypeManager::Type* hkDataObjectUtil::getTypeFromMemberType(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, hkClass const* klass, int count)
{
    hkTypeManager::Type* pType;
    if (klass)
        pType = getTypeFromMemberTypeClassName(typeManager, mtype, stype, klass->getName(), count);
    else
        pType = getTypeFromMemberTypeClassName(typeManager, mtype, stype, 0, count);
    return pType;
}
}   // namespace ns_hkDataObjectUtil_getTypeFromMemberType

// @f4 0x1417dbe50
namespace ns_hkDataObjectUtil_deepCopyWorld {
extern char hkContainerHeapAllocator_s_alloc;

void* hkDataWorldCloner_ctor(void* local);
void hkDataWorldCloner_clone(void* context, void* object);
void hkMapBase_clearAndDeallocate_hkDataObjectUtil_2(void* local, void* data);

void* hkDataObjectUtil_deepCopyWorld(void* object)
{
    uint8_t buffer[0x20];

    void* context = hkDataWorldCloner_ctor(&buffer[0x00]);
    hkDataWorldCloner_clone(context, object);

    hkMapBase_clearAndDeallocate_hkDataObjectUtil_2(&buffer[0x10], &hkContainerHeapAllocator_s_alloc);

    return object;
}
}   // namespace ns_hkDataObjectUtil_deepCopyWorld

// @f4 0x1417dc1c0
namespace ns_hkMap_ctor_hkDataObjectUtil {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve_hkDataObjectUtil(void* self, const char* name, uint32_t length);

struct State
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State* hkMap_ctor_hkDataObjectUtil(State* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        hkMapBase_reserve_hkDataObjectUtil(self, &hkContainerHeapAllocator_s_alloc, length);

    return self;
}
}   // namespace ns_hkMap_ctor_hkDataObjectUtil

// @f4 0x1417dc200
namespace ns_hkMap_ctor_hkDataObjectUtil_2 {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve_hkDataObjectUtil_2(void* self, const char* name, uint32_t length);

struct State
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State* hkMap_ctor_hkDataObjectUtil_2(State* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        hkMapBase_reserve_hkDataObjectUtil_2(self, &hkContainerHeapAllocator_s_alloc, length);

    return self;
}
}   // namespace ns_hkMap_ctor_hkDataObjectUtil_2

// @f4 0x1417dc240
namespace ns_hkMap_ctor_void_int_hkDataObjectUtil {
void hkMapBase_ctor_hkDataObjectUtil(void*);

void* hkMap_ctor_void_int_hkDataObjectUtil(void* apArg1)
{
    hkMapBase_ctor_hkDataObjectUtil(apArg1);
    return apArg1;
}
}   // namespace ns_hkMap_ctor_void_int_hkDataObjectUtil

// @f4 0x1417dc270
namespace ns_hkMap_ctor_hkDataObjectUtil_3 {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve_hkDataObjectUtil_3(void* self, const char* name, uint32_t length);

struct State
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State* hkMap_ctor_hkDataObjectUtil_3(State* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        hkMapBase_reserve_hkDataObjectUtil_3(self, &hkContainerHeapAllocator_s_alloc, length);

    return self;
}
}   // namespace ns_hkMap_ctor_hkDataObjectUtil_3

// @f4 0x1417dc2e0
namespace ns_hkMapBase_ctor_hkDataObjectUtil {
void hkMapBase_init_hkDataObjectUtil(void*);

void* hkMapBase_ctor_hkDataObjectUtil(void* apArg1)
{
    hkMapBase_init_hkDataObjectUtil(apArg1);
    return apArg1;
}
}   // namespace ns_hkMapBase_ctor_hkDataObjectUtil

// @f4 0x1417dc490
namespace ns_hkDataObjectToNative_CopyInfoOut_ctor {
// src: PC_PDB_2019 0x1417dc490
// hkDataObjectToNative::CopyInfoOut::CopyInfoOut() (Havok hkDataObjectUtil.cpp): two empty temp-allocator arrays,
// with room reserved for 32 pointer fix-ups.

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc

// src: Havok (hkContainerTempAllocator)
struct hkContainerTempAllocator
{
    struct Allocator
    {
        hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
    };
};

// src: Havok (hkArrayBase<T>)
template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef typename Allocator::Allocator AllocatorType;

    void reserve(int n)
    {
        const int capacity = this->getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(AllocatorType().get(this), this, newSize, sizeof(T));
        }
    }
};

class hkDataObjectToNative
{
public:
    // src: Havok (hkDataObjectToNative::PointerInfo), 32 bytes
    struct PointerInfo
    {
        void* addr;
        void* object;
        const char* className;
        bool isVariant;
    };

    // src: Havok (hkDataObjectToNative::Alloc)
    struct Alloc
    {
        void* addr;
        int size;
    };

    struct CopyInfoOut
    {
        CopyInfoOut();

        hkArray<PointerInfo, hkContainerTempAllocator> pointersOut;   // 00
        hkArray<Alloc, hkContainerTempAllocator> allocs;              // 10
    };
};

hkDataObjectToNative::CopyInfoOut::CopyInfoOut()
{
    pointersOut.reserve(32);
}
}   // namespace ns_hkDataObjectToNative_CopyInfoOut_ctor

// @f4 0x1417dc550
namespace ns_hkArray_hkDataObjectToNative_Alloc_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dc550)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDataObjectToNative_Alloc_hkContainerTempAllocator_dtor

// @f4 0x1417dc5b0
namespace ns_hkArray_hkDataObjectToNative_PointerInfo_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dc5b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDataObjectToNative_PointerInfo_hkContainerTempAllocator_dtor

// @f4 0x1417dc610
namespace ns_hkArray_dtor_hkDataObjectUtil {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417dc610)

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
}   // namespace ns_hkArray_dtor_hkDataObjectUtil

// @f4 0x1417dc670
namespace ns_hkArray_hkDataObject_Handle_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dc670)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_hkDataObject_Handle_hkContainerHeapAllocator_dtor

// @f4 0x1417dc770
namespace ns_hkRefPtr_hkPackfileData_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkPackfileData_dtor

// @f4 0x1417dc7d0
namespace ns_hkSerializeMultiMap_dtor_hkDataObjectUtil {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_hkDataObjectUtil(void* object, Allocator* allocator);

struct Object {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint8_t unk10[16];
};

void hkSerializeMultiMap_dtor_hkDataObjectUtil(Object* buffer)
{
    Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
    hkMapBase_clearAndDeallocate_hkDataObjectUtil(&buffer->unk10, allocator);
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t masked = static_cast<uint32_t>(count) & 0x3fffffffu;
        uint32_t scaled = masked + (masked << 1);
        allocator->unk20(buffer->data, scaled << 3);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkSerializeMultiMap_dtor_hkDataObjectUtil

// @f4 0x1417dc9c0
namespace ns_hkDataObjectToNative_CopyInfoOut_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern "C" {
    extern void* hkContainerTempAllocator_s_alloc;
}

struct CountCell {
    int32_t value;
};

struct TailPart {
    void* data;
    uint32_t unk;
    int32_t count;
};

struct HeadPart {
    void* data;
    uint32_t unk;
    int32_t count;
};

struct DualBuffer {
    HeadPart head;
    TailPart tail;
};

void hkDataObjectToNative_CopyInfoOut_dtor(DualBuffer* buffer)
{
    TailPart* tail = &buffer->tail;
    int32_t count2 = tail->count;
    tail->unk = 0;
    if (count2 >= 0)
    {
        uint32_t bytes2 = static_cast<uint32_t>(count2 & 0x3fffffff) * 16;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerTempAllocator_s_alloc);
        allocator->unk20(tail->data, bytes2);
    }
    tail->data = 0;
    tail->count = static_cast<int32_t>(0x80000000u);

    HeadPart* head = &buffer->head;
    int32_t count1 = head->count;
    head->unk = 0;
    if (count1 >= 0)
    {
        uint32_t bytes1 = static_cast<uint32_t>(count1 & 0x3fffffff) * 32;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerTempAllocator_s_alloc);
        allocator->unk20(head->data, bytes1);
    }
    CountCell* countCell = reinterpret_cast<CountCell*>(&head->count);
    countCell->value = static_cast<int32_t>(0x80000000u);
    head->data = 0;
}
}   // namespace ns_hkDataObjectToNative_CopyInfoOut_dtor

// @f4 0x1417dca60
namespace ns_hkMap_operator_new_hkDataObjectUtil {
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

void* hkMap_operator_new_hkDataObjectUtil()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMap_operator_new_hkDataObjectUtil

// @f4 0x1417dcaa0
namespace ns_hkMapBase_operator_new_hkDataObjectUtil {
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

void* hkMapBase_operator_new_hkDataObjectUtil()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMapBase_operator_new_hkDataObjectUtil

// @f4 0x1417dcae0
namespace ns_hkObjectResource_operator_new {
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

void hkObjectResource_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkObjectResource_operator_new

// @f4 0x1417dcb10
namespace ns_hkPackfileData_operator_new {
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

void hkPackfileData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkPackfileData_operator_new

// @f4 0x1417dcb50
namespace ns_hkMap_operator_delete_hkDataObjectUtil {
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

void hkMap_operator_delete_hkDataObjectUtil(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMap_operator_delete_hkDataObjectUtil

// @f4 0x1417dcba0
namespace ns_hkMapBase_operator_delete_hkDataObjectUtil {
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

void hkMapBase_operator_delete_hkDataObjectUtil(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMapBase_operator_delete_hkDataObjectUtil

// @f4 0x1417dcbe0
namespace ns_hkRefPtr_hkPackfileData_operator_assign {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1417dcbe0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkPackfileData_operator_assign

// @f4 0x1417dcce0
namespace ns_hkDataObject_operator_index_hkDataObjectUtil {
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
    virtual void vf3(void*);
};


void* hkDataObject_operator_index_hkDataObjectUtil(Object* apArg1, void* apArg2)
{
    apArg1->m0->vf3(apArg2);
    return apArg2;
}
}   // namespace ns_hkDataObject_operator_index_hkDataObjectUtil

// @f4 0x1417dcd70
namespace ns_hkArrayBase_hkDataObjectToNative_Alloc_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417dcd70)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkDataObjectToNative_Alloc_clearAndDeallocate

// @f4 0x1417dcdd0
namespace ns_hkArrayBase_hkDataObjectToNative_PointerInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417dcdd0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkDataObjectToNative_PointerInfo_clearAndDeallocate

// @f4 0x1417dce30
namespace ns_hkArrayBase_clearAndDeallocate_hkDataObjectUtil {
// src: PC_PDB_2019 0x1417dce30

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkDataObjectUtil

// @f4 0x1417dce80
namespace ns_hkArrayBase_hkDataObject_Handle_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417dce80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkDataObject_Handle_clearAndDeallocate

// @f4 0x1417dcee0
namespace ns_hkArrayBase_expandOne_hkDataObjectUtil {
struct PointerArray;

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Table
{
    Object* entries;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,PointerArray*,uint32_t);

Object* hkArrayBase_expandOne_hkDataObjectUtil(Table* table, void* lock)
{
    if (table->size == (int32_t)(table->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (PointerArray*)table, 0x18);

    Object* slot = &table->entries[table->size];
    if (slot != 0)
        slot->unk10 = 0xffffffff;

    return &table->entries[table->size++];
}
}   // namespace ns_hkArrayBase_expandOne_hkDataObjectUtil

// @f4 0x1417dcf40
namespace ns_hkArrayBase_hkPackfileData_Chunk_pushBack {
// addr: 0x1417dcf40
// src: reasoned name -- Havok array push-back for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct Pair16
{
    uint64_t first;
    uint64_t second;
};

struct hkArray
{
    Pair16* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

void hkArrayBase_hkPackfileData_Chunk_pushBack(hkArray* array, hkMemoryAllocator& allocator, const Pair16* value)
{
    if (array->size == (int32_t)(array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Pair16));

    Pair16* slot = array->data + array->size;
    if (slot != 0)
        *slot = *value;

    array->size++;
}
}   // namespace ns_hkArrayBase_hkPackfileData_Chunk_pushBack

// @f4 0x1417dcfa0
namespace ns_hkArrayBase_hkDataObject_Handle_pushBack {
struct PointerArray;

struct TwoQwordEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray
{
    TwoQwordEntry* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,PointerArray*,uint32_t);

void hkArrayBase_hkDataObject_Handle_pushBack(TwoQwordEntryArray* array, void* lock, const TwoQwordEntry* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (PointerArray*)array, 0x10);

    TwoQwordEntry* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_hkArrayBase_hkDataObject_Handle_pushBack

// @f4 0x1417dd000
namespace ns_hkArrayBase_hkDataObjectToNative_PointerInfo_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkDataObjectToNative_PointerInfo_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkDataObjectToNative_PointerInfo_reserve

// @f4 0x1417dd050
namespace ns_Copier_abortDeepCopy {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void hkMapBase_clear_hkDataObjectUtil_3(void*);
void hkSerializeMultiMap_clear_hkDataObjectUtil(void*, void*);

void* Copier_abortDeepCopy(Object* apArg1, Object2* apArg2)
{
    hkSerializeMultiMap_clear_hkDataObjectUtil(&apArg1->m10, apArg2);
    apArg1->m8 = 0;
    hkMapBase_clear_hkDataObjectUtil_3(&apArg1->m38);
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Copier_abortDeepCopy

// @f4 0x1417dd0a0
namespace ns_hkPackfileData_addAllocation {
struct PointerArray {
    uint64_t* data;
    uint32_t count;
    uint32_t capacityBits;
};

struct Owner {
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
    PointerArray array;
};

extern char hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, PointerArray* array, uint32_t allocatorTag);

void hkPackfileData_addAllocation(Owner* owner, uint64_t value)
{
    PointerArray* array = &owner->array;

    if (array->count == (array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    array->data[(int64_t)(int32_t)array->count] = value;
    array->count++;
}
}   // namespace ns_hkPackfileData_addAllocation

// @f4 0x1417dd0f0
namespace ns_hkPackfileData_addChunk {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        ::new (static_cast<void*>(m_data + m_size)) T(t);
        m_size++;
    }
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
enum HK_MEMORY_CLASS { HK_MEMORY_CLASS_BASE };
class hkPackfileData {
public:
    struct Chunk {
        Chunk(void* p, int n, HK_MEMORY_CLASS c) : pointer(p), numBytes(n), memClass(c) {}
        void* pointer;
        int numBytes;
        HK_MEMORY_CLASS memClass;
    };
    void addChunk(void* p, int n, HK_MEMORY_CLASS c);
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
    hkArray<Chunk, hkContainerHeapAllocator> m_memory;   // 68
};

// src: PC_PDB_2019 0x1417dd0f0
void hkPackfileData::addChunk(void* p, int n, HK_MEMORY_CLASS c) {
    m_memory._pushBack(hkContainerHeapAllocator::get(), Chunk(p, n, c));
}
}   // namespace ns_hkPackfileData_addChunk

// @f4 0x1417dd160
namespace ns_hkDataObject_Value_asArray {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * hkDataObject_Value_asArray(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0x50)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument1[1]));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace ns_hkDataObject_Value_asArray

// @f4 0x1417dd200
namespace ns_hkMapBase_clear_hkDataObjectUtil {
void hkMapBase_clear_hkDataObjectUtil(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x18;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace ns_hkMapBase_clear_hkDataObjectUtil

// @f4 0x1417dd230
namespace ns_hkMapBase_clear_hkDataObjectUtil_2 {
void hkMapBase_clear_hkDataObjectUtil_2(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x20;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace ns_hkMapBase_clear_hkDataObjectUtil_2

// @f4 0x1417dd260
namespace ns_hkMapBase_clear_hkDataObjectUtil_3 {
void hkMapBase_clear_hkDataObjectUtil_3(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x28;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace ns_hkMapBase_clear_hkDataObjectUtil_3

// @f4 0x1417dd290
namespace ns_hkSerializeMultiMap_clear_hkDataObjectUtil {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned int m20; // +0x20
};

void hkMapBase_clear_hkDataObjectUtil(void*);

void hkSerializeMultiMap_clear_hkDataObjectUtil(Object* apArg1)
{
    apArg1->m8 = 0;
    hkMapBase_clear_hkDataObjectUtil(&apArg1->m10);
    apArg1->m20 = 0xffffffff;
}
}   // namespace ns_hkSerializeMultiMap_clear_hkDataObjectUtil

// @f4 0x1417dd2c0
namespace ns_hkArray_clearAndDeallocate_hkDataObjectUtil {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dd2c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkDataObjectUtil

// @f4 0x1417dd320
namespace ns_hkArray_clearAndDeallocate_hkDataObjectUtil_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dd320)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkDataObjectUtil_2

// @f4 0x1417dd380
namespace ns_hkArray_clearAndDeallocate_hkDataObjectUtil_3 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417dd380)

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
}   // namespace ns_hkArray_clearAndDeallocate_hkDataObjectUtil_3

// @f4 0x1417dd3e0
namespace ns_hkArray_hkDataObject_Handle_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dd3e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_hkDataObject_Handle_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417dd440
namespace ns_hkMapBase_clearAndDeallocate_hkDataObjectUtil {
// src: Havok 2014.1.0 SDK, Common/Base/Container/PointerMap/hkMap.h and hkMap.cxx,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h, Common/Serialize/Data/hkDataObjectDeclarations.h

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template <typename KEY>
struct hkMapOperations;

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    // src: PC_PDB_2019 0x1417dd440
    void clearAndDeallocate(hkMemoryAllocator& alloc);

protected:
    enum
    {
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::clear (src: PDB 1.10.155)
void hkMapBase_clear_hkDataObjectUtil(hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >* map);

// src: PC_PDB_2019 0x1417dd440 (function name)
template <typename KEY, typename VAL, typename OPS>
void hkMapBase<KEY, VAL, OPS>::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkMapBase_clear_hkDataObjectUtil(this);
    if ((m_numElems & DONT_DEALLOCATE_FLAG) == 0)
    {
        alloc.blockFree(m_elem, sizeof(Pair) * (m_hashMod + 1));
    }
    m_elem = 0;
    m_numElems = 0;
    m_hashMod = -1;
}

template void hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::clearAndDeallocate(
    hkMemoryAllocator& alloc);
}   // namespace ns_hkMapBase_clearAndDeallocate_hkDataObjectUtil

// @f4 0x1417dd4a0
namespace ns_hkMapBase_clearAndDeallocate_hkDataObjectUtil_2 {
struct Writer {
    virtual void unk00();
    virtual void unk08();
    virtual void Append(void* data, uint32_t size);
};

struct Buffer {
    void* data;
    uint32_t flags;
    int count;
};

void hkMapBase_clear_hkDataObjectUtil_2(Buffer* buffer);

void hkMapBase_clearAndDeallocate_hkDataObjectUtil_2(Buffer* buffer, Writer* writer)
{
    hkMapBase_clear_hkDataObjectUtil_2(buffer);

    if ((buffer->flags & 0x80000000) == 0) {
        uint32_t elementCount = (uint32_t)buffer->count;
        ++elementCount;
        writer->Append(buffer->data, elementCount << 5);
    }

    buffer->count = -1;
    buffer->data = 0;
    buffer->flags = 0;
}
}   // namespace ns_hkMapBase_clearAndDeallocate_hkDataObjectUtil_2

// @f4 0x1417dd4f0
namespace ns_hkMapBase_clearAndDeallocate_hkDataObjectUtil_3 {
struct BuilderState
{
    void* buffer;
    uint32_t flags;
    int32_t count;
};

struct Sink
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* buffer, uint32_t bytes) = 0;
};

void hkMapBase_clear_hkDataObjectUtil_3(BuilderState* state, Sink* sink);

void hkMapBase_clearAndDeallocate_hkDataObjectUtil_3(BuilderState* state, Sink* sink)
{
    hkMapBase_clear_hkDataObjectUtil_3(state, sink);

    if (!(state->flags & 0x80000000))
    {
        uint32_t bytes = ((uint32_t)state->count + 1) * 40u;
        sink->unk10(state->buffer, bytes);
    }

    state->count = -1;
    state->buffer = 0;
    state->flags = 0;
}
}   // namespace ns_hkMapBase_clearAndDeallocate_hkDataObjectUtil_3

// @f4 0x1417dd8e0
namespace ns_hkArray_expandOne_hkDataObjectUtil {
struct PointerArray;

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct EntryArray {
    Object* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PointerArray*,uint32_t);

Object* hkArray_expandOne_hkDataObjectUtil(EntryArray* array)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PointerArray*)array, 0x18);

    Object* slot = &array->items[array->size];
    if (slot != 0)
        slot->unk10 = 0xffffffff;

    Object* result = &array->items[array->size];
    ++array->size;
    return result;
}
}   // namespace ns_hkArray_expandOne_hkDataObjectUtil

// @f4 0x1417dd950
namespace ns_hkMapBase_findKey_hkDataObjectUtil {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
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

    typedef class Dummy* Iterator;

    // The slot holding key, or the end iterator (m_hashMod + 1).
    // src: PC_PDB_2019 0x1417dd950
    Iterator findKey(KEY key) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return reinterpret_cast<Iterator>(hkUlong(i));
                }
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(m_hashMod + 1));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::findKey(hkDataObject_Handle key) const;
}   // namespace ns_hkMapBase_findKey_hkDataObjectUtil

// @f4 0x1417dd9b0
namespace ns_hkMapBase_findKey_hkDataObjectUtil_2 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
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

    typedef class Dummy* Iterator;

    // The slot holding key, or the end iterator (m_hashMod + 1).
    // src: PC_PDB_2019 0x1417dd9b0
    Iterator findKey(KEY key) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return reinterpret_cast<Iterator>(hkUlong(i));
                }
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(m_hashMod + 1));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::findKey(hkDataObject_Handle key) const;
}   // namespace ns_hkMapBase_findKey_hkDataObjectUtil_2

// @f4 0x1417dda10
namespace ns_hkMapBase_findKey_hkDataObjectUtil_3 {
struct Slot {
    uint64_t key0;
    uint64_t key1;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct HashTable {
    Slot* slots;
    uint32_t unk08;
    int32_t mask;
};

struct Key {
    uint64_t key0;
    uint64_t key1;
};

int64_t hkMapBase_findKey_hkDataObjectUtil_2(HashTable* table, const Key* key)
{
    int32_t mask = table->mask;
    if (mask > 0) {
        uint64_t first = key->key0;
        Slot* slots = table->slots;
        uint32_t index = (uint32_t)(first >> 4) * 0x9E3779B1u & (uint32_t)mask;
        while (slots[index].key0 != (uint64_t)-1) {
            Slot* slot = &slots[index];
            if (slot->key0 == first && slot->key1 == key->key1)
                return index;
            index = (index + 1) & (uint32_t)mask;
        }
    }
    return mask + 1;
}
}   // namespace ns_hkMapBase_findKey_hkDataObjectUtil_3

// @f4 0x1417dda70
namespace ns_hkMap_findOrInsertKey_hkDataObject_Handle_hkDataObject_Handle {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkDataObject_Handle
{
    uint64_t data[2];
};

class hkMemoryAllocator;
class Dummy;
struct hkContainerHeapAllocator;

template <typename Key>
struct hkMapOperations;

template <typename Key, typename Value, typename Operations>
class hkMapBase
{
public:
    Dummy* findOrInsertKey(hkMemoryAllocator& allocator, hkDataObject_Handle key, hkDataObject_Handle def);
};

template <typename Key, typename Value, typename Operations, typename Allocator>
class hkMap : public hkMapBase<Key, Value, Operations>
{
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

Dummy* hkMap_findOrInsertKey_hkDataObject_Handle_hkDataObject_Handle(hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>* const object, hkDataObject_Handle key, hkDataObject_Handle def)
{
    hkDataObject_Handle keyCopy = key;
    hkDataObject_Handle defCopy = def;
    return object->hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey((hkMemoryAllocator&)hkContainerHeapAllocator_s_alloc, keyCopy, defCopy);
}
}   // namespace ns_hkMap_findOrInsertKey_hkDataObject_Handle_hkDataObject_Handle

// @f4 0x1417ddaa0
namespace ns_hkMapBase_findOrInsertKey_hkMemoryAllocator_hkDataObject_Handle_hkDataObject_Handle {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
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

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1417ddaa0
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey(hkMemoryAllocator& alloc, hkDataObject_Handle key, hkDataObject_Handle def);
}   // namespace ns_hkMapBase_findOrInsertKey_hkMemoryAllocator_hkDataObject_Handle_hkDataObject_Handle

// @f4 0x1417dde40
namespace ns_hkMapBase_get_hkDataObject_Handle_hkDataObject_Handle {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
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

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1417dde40
    hkResult get(KEY key, VAL* out) const
    {
        Iterator it = findKey(key);
        if (isValid(it))
        {
            *out = getValue(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::get(hkDataObject_Handle key, hkDataObject_Handle* out) const;
}   // namespace ns_hkMapBase_get_hkDataObject_Handle_hkDataObject_Handle

// @f4 0x1417ddf20
namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataObject_Handle {
// src: PC_PDB_2019 0x1417ddf20

struct hkDataObject_Handle
{
    void* p0; // 0x00
    void* p1; // 0x08
};

class hkMap
{
public:
    void* m_table[2]; // 0x00
};

class hkSerializeMultiMap
{
public:
    void* m_valueChain[2]; // 0x00
    hkMap m_indexMap;      // 0x10
};

extern "C" int hkMapBase_getWithDefault_hkDataObject_Handle_int(const void*, hkDataObject_Handle, int);

extern "C" int hkSerializeMultiMap_getFirstIndex_hkDataObject_Handle(const hkSerializeMultiMap* self, hkDataObject_Handle k)
{
    return hkMapBase_getWithDefault_hkDataObject_Handle_int(&self->m_indexMap, k, -1);
}
}   // namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataObject_Handle

// @f4 0x1417ddf50
namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataObjectUtil {
class hkMemoryAllocator;

// The container heap allocator object.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct hkDataObject_Handle {
    void* p0;
};

namespace Copier {
    struct PointerPatch {
        void* p0;
    };
}

template <class K>
struct hkMapOperations {
};

struct hkContainerHeapAllocator {
};

template <class K, class V, class Ops, class Allocator>
class hkMap {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class T>
class hkContainerArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
};

template <class K, class V, class Map>
class hkSerializeMultiMap {
public:
    struct Value {
        K key;
        V value;
        int next;

        Value() : next(-1) {}
    };

protected:
    int getFreeIndex();

public:
    hkContainerArray<Value> m_valueChain;
    Map m_indexMap;
    int m_freeChainStart;
};

// Takes a value slot from the free chain, or appends a new empty one.
// src: PC_PDB_2019 0x1417ddf50
template <>
int hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> >::getFreeIndex()
{
    int index = m_freeChainStart;
    if (index != -1) {
        m_freeChainStart = m_valueChain.m_data[index].next;
        return index;
    }
    index = m_valueChain.m_size;
    if (index == m_valueChain.getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &m_valueChain, sizeof(Value));
    new (m_valueChain.m_data + m_valueChain.m_size) Value();
    m_valueChain.m_size++;
    return index;
}
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataObjectUtil
