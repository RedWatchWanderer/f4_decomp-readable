// Functions of Havok/common/serialize/packfile/hkPackfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1417c6800
namespace ns_hkPackfileWriter_setContentsWithRegistry {
// src: PC_PDB_2019 0x1417c6800
// hkPackfileWriter::setContentsWithRegistry (Havok/Common/Serialize/Packfile/hkPackfileWriter.cpp): adds the
// top-level object (using its exact class when it has a vtable) and remembers the pending-write indices of
// the contents pointer and of its class.

// src: Havok (hkBool)
class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

// src: PC_PDB_2019 (hkClass, reduced)
class hkClass
{
public:
    hkBool hasVtable() const;
};

// src: PC_PDB_2019 (hkVtableClassRegistry, reduced)
class hkVtableClassRegistry
{
public:
    virtual ~hkVtableClassRegistry();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;   // 06
};

// src: PC_PDB_2019 (hkBuiltinTypeRegistry, reduced)
class hkBuiltinTypeRegistry
{
public:
    virtual ~hkBuiltinTypeRegistry();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual hkVtableClassRegistry* getVtableClassRegistry();   // 06
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;   // hkSingleton<hkBuiltinTypeRegistry>::s_instance
extern const char* hkPackfileWriter_SECTION_TAG_DATA;              // hkPackfileWriter section tag for data

// src: PC_PDB_2019 (hkMapOperations, hkMapBase)
template <class KEY>
struct hkMapOperations
{
};

template <class KEY, class VAL, class OPS>
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;

    void* m_elem;            // 00
    int m_numElems;          // 08
    int m_hashMod;           // 0C
};

// src: PC_PDB_2019 (hkPointerMap, reduced to its map)
template <class K, class V>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const
    {
        return (V)m_map.getWithDefault((unsigned __int64)key, (unsigned __int64)def);
    }

    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_map;   // 00
};

// src: PC_PDB_2019 (hkPackfileWriter, reduced)
class hkPackfileWriter
{
public:
    class AddObjectListener;

    virtual ~hkPackfileWriter();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void setContentsWithRegistry(const void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener);

protected:
    void addObject(const void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener, const char* sectionTag);

public:
    unsigned int m_memSizeAndRefCount;              // 08
    char unk10[0x20 - 0x10];
    hkPointerMap<const void*, int> m_knownObjects;  // 20
    char unk30[0xb0 - 0x30];
    int m_contentsPtrPWIndex;                       // B0
    int m_contentsClassPWIndex;                     // B4
};

void hkPackfileWriter::setContentsWithRegistry(const void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener)
{
    const hkVtableClassRegistry* registry = classRegistry ? classRegistry : hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry();
    const hkClass* k = klass.hasVtable() ? registry->getClassFromVirtualInstance(pointer) : &klass;

    addObject(pointer, *k, classRegistry, addListener, hkPackfileWriter_SECTION_TAG_DATA);
    m_contentsPtrPWIndex = m_knownObjects.getWithDefault(pointer, -1);
    m_contentsClassPWIndex = m_knownObjects.getWithDefault(k, -1);
}
}   // namespace ns_hkPackfileWriter_setContentsWithRegistry

// @f4 0x1417c68d0
namespace ns_hkPackfileWriter_setContents {
// src: PC_PDB_2019 0x1417c68d0
// hkPackfileWriter::setContents

class hkClass;
class hkVtableClassRegistry;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void calcContentStatistics(void* gatherer, const hkClass* klass) const;
    virtual void* slot3();
};

class hkBuiltinTypeRegistry;
extern "C" hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    static hkBuiltinTypeRegistry& getInstance()
    {
        return *hkSingleton_hkBuiltinTypeRegistry_s_instance;
    }
    virtual void* getTypeInfoRegistry();
    virtual void* getClassNameRegistry();
    virtual hkVtableClassRegistry* getVtableClassRegistry();
};

class hkPackfileWriter : public hkReferencedObject
{
public:
    class AddObjectListener
    {
    public:
        virtual ~AddObjectListener();
    };

    virtual void setContentsWithRegistry(void const* object, hkClass const& klass, hkVtableClassRegistry const* registry, AddObjectListener* addListen);
    virtual void setContents(void const* object, hkClass const& klass, AddObjectListener* addListen);
};

void hkPackfileWriter::setContents(void const* object, hkClass const& klass, hkPackfileWriter::AddObjectListener* addListen)
{
    setContentsWithRegistry(object, klass, hkBuiltinTypeRegistry::getInstance().getVtableClassRegistry(), addListen);
}
}   // namespace ns_hkPackfileWriter_setContents

// @f4 0x1417c6940
namespace ns_hkPackfileWriter_addImport {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

template <class K> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    V getWithDefault(K key, V def) const;
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class A>
class hkPointerMap : public hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >
{
public:
    V getWithDefault(K key, V def) const
    {
        return (V)hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::getWithDefault((unsigned __int64)key, (unsigned __int64)def);
    }
    void insert(K key, V val)
    {
        hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::insert(A::get(), (unsigned __int64)key, (unsigned __int64)val);
    }
};

struct PendingWrite
{
    char pad00[0x20];
    int m_pointerIndex;         // 0x20
    char pad24[4];
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkPackfileWriter : public hkReferencedObject
{
public:
    virtual void vf4();
    virtual void vf5();
    virtual void addImport(const void* object, const char* id);

    hkArray<PendingWrite> m_pendingWrites;                                           // 0x10
    hkPointerMap<const void*, int, hkContainerHeapAllocator> m_knownObjects;         // 0x20
    hkPointerMap<const void*, const char*, hkContainerHeapAllocator> m_imports;      // 0x30
};

// src: PC_PDB_2019 0x1417c6940
void hkPackfileWriter::addImport(const void* object, const char* id)
{
    int index = m_knownObjects.getWithDefault(object, -1);
    if (index >= 0)
        m_pendingWrites.m_data[index].m_pointerIndex = -2;
    m_knownObjects.insert(object, -2);
    m_imports.insert(object, id);
}
}   // namespace ns_hkPackfileWriter_addImport

// @f4 0x1417c69d0
namespace ns_hkPackfileWriter_addExport {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(void*, void*, void*, void*);

void hkPackfileWriter_addExport(Object* apArg1, void* apArg2, void* apArg3)
{
    hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(&apArg1->m40, hkContainerHeapAllocator_s_alloc, apArg2, apArg3);
}
}   // namespace ns_hkPackfileWriter_addExport

// @f4 0x1417c69f0
namespace ns_hkPackfileWriter_addSection {
void hkPackfileWriter_sectionTagToIndex();

void hkPackfileWriter_addSection(void)
{
    hkPackfileWriter_sectionTagToIndex();
    return;
}
}   // namespace ns_hkPackfileWriter_addSection

// @f4 0x1417c6a00
namespace ns_hkPackfileWriter_setSectionForPointer {
extern uint8_t hkContainerHeapAllocator_s_alloc;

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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
};

uint32_t hkPackfileWriter_sectionTagToIndex(Object* self, void* arg);
void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(void* self, void* data, void* arg, uint32_t value);

void hkPackfileWriter_setSectionForPointer(Object* self, void* arg2, void* arg3)
{
    uint32_t value = hkPackfileWriter_sectionTagToIndex(self, arg3);
    hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(&self->unkC0, &hkContainerHeapAllocator_s_alloc, arg2, value);
}
}   // namespace ns_hkPackfileWriter_setSectionForPointer

// @f4 0x1417c6a50
namespace ns_hkPackfileWriter_setSectionForClass {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void* hkClass_getName(void*);
int hkPackfileWriter_sectionTagToIndex(void*, void*, void*);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, void*, int);

void hkPackfileWriter_setSectionForClass(Object* apArg1, void* apArg2, void* apArg3)
{
    int result = hkPackfileWriter_sectionTagToIndex(apArg1, apArg3, apArg3);
    void* result2 = hkClass_getName(apArg2);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&apArg1->md0, result2, result);
}
}   // namespace ns_hkPackfileWriter_setSectionForClass

// @f4 0x1417c6aa0
namespace ns_hkPackfileWriter_getCurrentVersion {
void hkString_snprintf(void*, void*, const char*, const char*);

void hkPackfileWriter_getCurrentVersion(void* apArg1, void* apArg2)
{
    hkString_snprintf(apArg1, apArg2, "%s", "hk_2014.1.0-r1");
}
}   // namespace ns_hkPackfileWriter_getCurrentVersion

// @f4 0x1417c6ac0
namespace ns_hkPackfileWriter_findSectionFor {
// Havok 2014.1 hkClass.h
class hkClass
{
	public:
		const char* getName() const;
};

// hkClass::getParent (not in the shared symbol map)
extern "C" const hkClass* hkClass_getParent_hkClass( const hkClass* klass );

// Havok 2014.1 hkCachedHashMap.h
struct hkStringMapOperations {};

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
	public:
		hkUlong getWithDefault( hkUlong key, hkUlong def ) const;

	protected:
		struct Elem
		{
			hkUlong hash;
			hkUlong key;
			hkUlong value;
		};

		Elem* m_elem;
		int m_numElems;
		int m_hashMod;
		Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	public:
		__forceinline V getWithDefault( const char* key, V def ) const
		{
			return (V)m_map.getWithDefault( hkUlong(key), hkUlong(def) );
		}

	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkPackfileWriter.h
class hkPackfileWriter : public hkReferencedObject
{
	public:
		typedef const char* SectionTag;

		struct PendingWrite
		{
			const void* m_pointer;
			const hkClass* m_klass;
			const void* m_origPointer;
			const hkClass* m_origClass;
			int m_sectionIndex;
			int m_dataSize;
		};

	protected:
		hkUint32 findSectionFor( const void* obj, const hkClass& k, SectionTag tag );
		hkUint32 sectionTagToIndex( SectionTag sectionTag );

	protected:
		hkArray<PendingWrite> m_pendingWrites;
		hkPointerMap<const void*, int> m_knownObjects;
		hkPointerMap<const void*, const char*> m_imports;
		hkPointerMap<const void*, const char*> m_exports;
		hkStringMap<const hkClass*> m_knownClasses;
		hkPointerMap<const void*, const void*> m_replacements;
		hkArray<char*> m_knownSections;
		hkStringMap<int> m_sectionTagToIndex;
		hkArray<hkVariant> m_objectsWithUnregisteredClass;

		hkInt32 m_contentsPtrPWIndex;
		hkInt32 m_contentsClassPWIndex;
		int m_numDataInstances;
		int m_numClassInstances;

		hkPointerMap<const void*, hkUint32> m_sectionOverrideByPointer;
		hkStringMap<hkUint32> m_sectionOverrideByType;
};

// src: PC_PDB_2019 0x1417c6ac0
hkUint32 hkPackfileWriter::findSectionFor( const void* obj, const hkClass& k, SectionTag tag )
{
	hkUint32 sectionIndex = m_sectionOverrideByPointer.getWithDefault( obj, hkUint32(-1) );
	if ( sectionIndex != hkUint32(-1) )
	{
		return sectionIndex;
	}

	const hkClass* c = &k;
	sectionIndex = m_sectionOverrideByType.getWithDefault( c->getName(), hkUint32(-1) );
	while ( sectionIndex == hkUint32(-1) )
	{
		c = hkClass_getParent_hkClass( c );
		if ( c == nullptr )
		{
			return sectionTagToIndex( tag );
		}
		sectionIndex = m_sectionOverrideByType.getWithDefault( c->getName(), hkUint32(-1) );
	}
	return sectionIndex;
}
}   // namespace ns_hkPackfileWriter_findSectionFor

// @f4 0x1417c6fb0
namespace ns_hkPackfileWriter_addPendingWrite {
// Havok: queues an object for writing into the packfile and counts it as a class or a data object.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7200
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417c8810
    void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        }
        new (m_data + m_size) T(t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkClass;

// The class descriptor of hkClass itself.
extern const hkClass hkClassClass_2;

// src: Havok (class name)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;  // src: Havok
    int16_t m_referenceCount;    // src: Havok
};

// src: Havok (class name)
class hkPackfileWriter : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (class name)
    struct PendingWrite {
        const void* m_pointer;      // src: reasoned name
        const hkClass* m_klass;     // src: reasoned name
        const void* m_pointerIn;    // src: reasoned name
        const hkClass* m_klassIn;   // src: reasoned name
        uint32_t m_sectionIndex;    // src: reasoned name
        int m_dataSize;             // src: reasoned name
    };

protected:
    // src: PC_PDB_2019 0x1417c6ac0
    uint32_t findSectionFor(const void* pointer, const hkClass& klass, const char* sectionHint);
    // src: PC_PDB_2019 0x1417c6fb0
    void addPendingWrite(const void* pointer, const hkClass& klass, const void* pointerIn, const hkClass& klassIn,
                         const char* sectionHint);

    hkArray<PendingWrite> m_pendingWrites;  // src: reasoned name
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    int m_numDataObjects;   // src: reasoned name
    int m_numClassObjects;  // src: reasoned name
};

// src: PC_PDB_2019 0x1417c6fb0
void hkPackfileWriter::addPendingWrite(const void* pointer, const hkClass& klass, const void* pointerIn,
                                       const hkClass& klassIn, const char* sectionHint)
{
    PendingWrite pend;
    pend.m_pointer = pointer;
    pend.m_klass = &klass;
    pend.m_pointerIn = pointerIn;
    pend.m_klassIn = &klassIn;
    pend.m_sectionIndex = findSectionFor(pointerIn, klassIn, sectionHint);
    pend.m_dataSize = -1;
    m_pendingWrites.pushBack(pend);
    m_numClassObjects += (&klass == &hkClassClass_2);
    m_numDataObjects += (&klass != &hkClassClass_2);
}
}   // namespace ns_hkPackfileWriter_addPendingWrite
