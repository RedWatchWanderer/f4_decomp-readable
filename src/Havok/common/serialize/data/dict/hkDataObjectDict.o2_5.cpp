// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <windows.h>

// @f4 0x1417d8030
namespace ns_ArrayOfTuplesImplementation_View_setString {
// src: reasoned; the object the view forwards to
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14(int index, void* value);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 14 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setString(const View* view, int index, void* value)
{
    view->owner->target->Slot14(index + view->base, value);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setString

// @f4 0x1417d8050
namespace ns_hkDataArrayImpl_setString {
void hkDataArrayImpl_setString()
{
}
}   // namespace ns_hkDataArrayImpl_setString

// @f4 0x1417d8060
namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_setValue {
// src: reasoned; a 16-byte entry (pointer, then a 64-bit value)
struct Entry {
    void* pointer;    // 00
    long long value;  // 08
};

struct Array {
    Entry* entries;  // 00
};

// src: reasoned; stores the value of entry i. Name unknown.
void hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_setValue(Array* array, int i, int value)
{
    array->entries[i].value = value;
}
}   // namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_setValue

// @f4 0x1417d8080
namespace ns_VecArrayImplementation_setVec {
// src: PC_PDB_2019 0x1417d8080 VecArrayImplementation::setVec
struct hkTypeManagerType;
int hkTypeManager_Type_getTupleSize(hkTypeManagerType* t);
struct VecArrayImplementation { char pad[0x10]; float* m_data; int m_size; int m_cap; void* m_world; hkTypeManagerType* m_type; };
void VecArrayImplementation_setVec(VecArrayImplementation* self, int index, const float* val)
{
  int n = hkTypeManager_Type_getTupleSize(self->m_type);
  for (int i = 0; i < n; i++) {
    self->m_data[index * n + i] = val[i];
  }
}
}   // namespace ns_VecArrayImplementation_setVec

// @f4 0x1417d8190
namespace ns_ArrayOfTuplesImplementation_View_setVec {
// src: reasoned; the object the view forwards to
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12(int index, void* value);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 12 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setVec(const View* view, int index, void* value)
{
    view->owner->target->Slot12(index + view->base, value);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setVec

// @f4 0x1417d81b0
namespace ns_hkDataArrayImpl_setVec {
struct Obj
{
    void hkDataArrayImpl_setVec();
};

void Obj::hkDataArrayImpl_setVec()
{
}
}   // namespace ns_hkDataArrayImpl_setVec

// @f4 0x1417d81c0
namespace ns_hkDataClassDict_setVersion {
struct Object
{
    uint8_t unk00[0x20];
    uint32_t value; // 0x20
};

// Sets the 32-bit field at offset 0x20.
void hkDataClassDict_setVersion(Object* object, uint32_t value)
{
    object->value = value;
}
}   // namespace ns_hkDataClassDict_setVersion

// @f4 0x1417d81d0
namespace ns_ArrayOfTuplesImplementation_swizzleObjectMember {
class hkDataWorldDict;

class hkDataRefCounted {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_externalCount;
    int m_count;

    hkDataRefCounted() : m_memSizeAndFlags(0), m_externalCount(0xffff), m_count(0) {}
    virtual ~hkDataRefCounted();

    void addExternalReference() {
        ++m_count;
    }

    void removeExternalReference() {
        if (--m_count == 0) {
            delete this;
        }
    }

    static void* operator new(size_t nbytes) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkDataRefCounted));
        }
    }
};

class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const = 0;
};

struct ArrayOfTuplesImplementation : public hkDataArrayImpl {
    hkDataWorldDict* m_world;
    hkDataArrayImpl* m_impl;
    int m_tupleCount;
    mutable ArrayOfTuplesImplementation* m_swizzle;

    ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* impl, int tupleCount)
        : m_world(world)
        , m_impl(impl)
        , m_tupleCount(tupleCount)
        , m_swizzle(0)
    {}

    void setImpl(hkDataArrayImpl* impl) {
        if (impl) {
            impl->addExternalReference();
        }
        if (m_impl) {
            m_impl->removeExternalReference();
        }
        m_impl = impl;
    }

    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const;
};

// src: PC_PDB_2019 0x1417d81d0
hkDataArrayImpl* ArrayOfTuplesImplementation::swizzleObjectMember(const char* name) const {
    if (!m_swizzle) {
        m_swizzle = new ArrayOfTuplesImplementation(m_world, 0, m_tupleCount);
        m_swizzle->addExternalReference();
    }
    m_swizzle->setImpl(m_impl->swizzleObjectMember(name));
    return m_swizzle;
}
}   // namespace ns_ArrayOfTuplesImplementation_swizzleObjectMember

// @f4 0x1417d82a0
namespace ns_StructArrayImplementation_swizzleObjectMember {
int StructArrayImplementation_find(void* object);

struct Entry {
    void* unk00;   // 00
    void* value;   // 08
};

struct Object {
    void* unk00;               // 00
    void* unk08;               // 08
    Entry* entries;  // 10
};

// src: reasoned; the value of the entry StructArrayImplementation_find selects. Name unknown.
void* StructArrayImplementation_swizzleObjectMember(Object* object)
{
    return object->entries[StructArrayImplementation_find(object)].value;
}
}   // namespace ns_StructArrayImplementation_swizzleObjectMember

// @f4 0x1417d82d0
namespace ns_ArrayOfTuplesImplementation_View_swizzleObjectMember {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long idx);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_memSizeAndRefCount(0xFFFF0000), pad0c(0) {}
    virtual ~hkDataRefCounted() throw();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }

    void* operator new(size_t, void* p) { return p; }

    uint32_t m_memSizeAndRefCount;      // 0x08
    uint32_t pad0c;
};

class ImplBase
{
public:
    virtual void Dummy00();
    virtual void Dummy08();
    virtual void Dummy10();
    virtual void Dummy18();
    virtual void Dummy20();
    virtual void Dummy28();
    virtual void Dummy30();
    virtual void Dummy38();
    virtual void Dummy40();
    virtual void Dummy48();
    virtual void* GetImpl();            // 0x50
};

namespace ArrayOfTuplesImplementation
{
    class View : public hkDataRefCounted
    {
    public:
        View(void* i, uint32_t idx) : impl((ImplBase*)i), index(idx) {}
        virtual ~View();
        virtual void Dummy10();
        virtual void Dummy18();
        virtual void Dummy20();
        virtual void Dummy28();
        virtual void Dummy30();
        virtual void Dummy38();
        virtual void Dummy40();
        virtual void Dummy48();
        virtual void Dummy50();
        virtual View* swizzleObjectMember();  // slot 10

        ImplBase* impl;       // 0x10
        uint32_t index;                 // 0x18
    };
}

ArrayOfTuplesImplementation::View* ArrayOfTuplesImplementation::View::swizzleObjectMember()
{
    void* source = impl->GetImpl();
    void* memory = hkDataRefCounted::operator new(sizeof(View));
    if (memory)
        return new (memory) View(source, index);
    return (View*)memory;
}
}   // namespace ns_ArrayOfTuplesImplementation_View_swizzleObjectMember

// @f4 0x1417d8350
namespace ns_hkDataArrayImpl_swizzleObjectMember {
struct Obj
{
    void* hkDataArrayImpl_swizzleObjectMember();
};

void* Obj::hkDataArrayImpl_swizzleObjectMember()
{
    return 0;
}
}   // namespace ns_hkDataArrayImpl_swizzleObjectMember

// @f4 0x1417d8360
namespace ns_hkDataWorldDict_ObjectTracker_trackClass {
// src: PC_PDB_2019 0x1417d8360

struct hkStringMapOperations;
class hkDataWorldDict;

class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual hkDataWorldDict* getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl* getParent() const;
};

class hkDataClassDict : public hkDataClassImpl {
};

// src: PC_PDB_2019 0x1417c8ad0
template <typename OPS, typename ALLOC>
class hkCachedHashMap {
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    void insert(hkUlong key, hkUlong val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    int unk10;
};

template <typename V, typename ALLOC = hkContainerHeapAllocator>
class hkStringMap {
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, ALLOC>::Iterator Iterator;

    Iterator findKey(const char* key) const { return m_map.findKey(hkUlong(key)); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }
    void insert(const char* key, V val) { m_map.insert(hkUlong(key), hkUlong(val)); }

    hkCachedHashMap<hkStringMapOperations, ALLOC> m_map;
};

// src: PC_PDB_2019 0x1417d4ff0
template <typename K, typename V, typename M>
class hkSerializeMultiMap {
public:
    // Q14: noalias keeps the address-taken parameter in its register across the calls before it (the game's build knew this of the callee)
    unsigned int __declspec(noalias) insert(K k, const V& v);
};

// src: PC_PDB_2019 0x1417d8360
class hkDataWorldDict {
public:
    class ObjectTracker {
    public:
        void trackClass(hkDataClassDict* klass);

        hkMemoryAllocator* m_allocator;
        hkStringMap<hkDataClassDict*> m_classes;
        hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_derivedFromParent;
    };
};

// src: PC_PDB_2019 0x1417d8360
void hkDataWorldDict::ObjectTracker::trackClass(hkDataClassDict* klass)
{
    hkDataClassDict* parent = static_cast<hkDataClassDict*>(klass->getParent());
    if (!m_classes.isValid(m_classes.findKey(klass->getName()))) {
        m_classes.insert(klass->getName(), klass);
        if (parent) {
            m_derivedFromParent.insert(parent, klass);
        }
    }
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_trackClass

// @f4 0x1417d83f0
namespace ns_hkDataWorldDict_ObjectTracker_trackObject {
// addr: 0x1417d83f0
// src: reasoned; adds a class dictionary entry for an object and remembers the first object

class hkDataClassDict;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class DictObjBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual hkDataClassDict* getClass();
};

class hkDataObjectDict : public DictObjBase
{
};

class MapBase
{
public:
    void* storage;
};

template <class K, class V, class M>
class hkSerializeMultiMap : public MapBase
{
public:
    unsigned int insert(K key, V const& value);
};

typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > ClassMap;

struct Holder
{
    unsigned char unk00[0x48];
    hkDataObjectDict* first;
    ClassMap map;
};

void hkDataWorldDict_ObjectTracker_trackObject(Holder* self, hkDataObjectDict* obj)
{
    hkDataObjectDict* o = obj;
    self->map.insert(obj->getClass(), obj);
    if (self->first == 0)
        self->first = o;
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_trackObject

// @f4 0x1417d8440
namespace ns_hkDataWorldDict_ObjectTracker_trackStructArray {
struct Key
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void* unk30();
};

struct Object
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Map
{
    uint8_t unk00[0xa8];
    uint8_t table[1];
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc;

void* hkMapBase_getWithDefault_u_int64_u_int64(void* map, void* key, uint32_t flags);
void* hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(void* map, void* keyType, void* key, Object* entry);

void* hkDataWorldDict_ObjectTracker_trackStructArray(Map* map, Key* key)
{
    void* hash = key->unk30();
    Object* entry = (Object*)hkMapBase_getWithDefault_u_int64_u_int64(map->table, hash, 0);

    if (entry == 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = *(void**)((uint8_t*)tls + 0x58);
        void* vtable = *(void**)allocator;
        typedef void* (__fastcall *AllocFn)(void*, int);
        entry = (Object*)((AllocFn)(*(void**)((uint8_t*)vtable + 8)))(allocator, 0x10);

        if (entry != 0)
        {
            entry->unk00 = 0;
            entry->unk08 = 0;
            entry->unk0c = 0xffffffff;
        }
        else
        {
            entry = 0;
        }

        hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(map->table, &hkContainerHeapAllocator_s_alloc, hash, entry);
    }

    return hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(entry, &hkContainerHeapAllocator_s_alloc, key, 0);
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_trackStructArray

// @f4 0x1417d87d0
namespace ns_hkDataWorldDict_ObjectTracker_untrackStructArray {
// addr: 0x1417d87d0
// src: reasoned from the pointer map lookup and removal calls

struct Result
{
    int m_enum;
};

struct PointerMap
{
    unsigned __int64 hkMapBase_getWithDefault_u_int64_u_int64(unsigned __int64 key, unsigned __int64 def) const;
    Result hkMapBase_remove_u_int64(unsigned __int64 key);
};

struct Keyed
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual unsigned __int64 getKey();
};

struct Owner
{
    char pad[0xa8];
    PointerMap m_map;
};

void hkDataWorldDict_ObjectTracker_untrackStructArray(Owner* self, Keyed* obj)
{
    PointerMap* inner = (PointerMap*)self->m_map.hkMapBase_getWithDefault_u_int64_u_int64(obj->getKey(), 0);
    inner->hkMapBase_remove_u_int64((unsigned __int64)obj);
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_untrackStructArray
