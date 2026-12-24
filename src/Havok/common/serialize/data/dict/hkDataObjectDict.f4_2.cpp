// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ca5d0
namespace ns_hkDataWorldDict_ctor_void {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;

    static hkMemoryRouter& getInstance() {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator* heap() {
        return m_heap;
    }
};

class hkBaseObject {
public:
    virtual void vfn0();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint32_t m_memSizeAndRefCount;

    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001u) {}
};

class hkDataWorld : public hkReferencedObject {
public:
    hkDataWorld() {}
};

class hkTypeManager {
public:
    hkTypeManager();
    uint8_t m_pad[0x100];
};

class hkDataWorldDict : public hkDataWorld {
public:
    class ObjectTracker {
    public:
        ObjectTracker(hkMemoryAllocator* allocator);
        uint8_t m_pad[0xb8];

        static void* operator new(size_t size) {
            return hkMemoryRouter::getInstance().heap()->blockAlloc(static_cast<int>(size));
        }
        static void operator delete(void*) {}
    };

    hkDataWorldDict();

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
    hkTypeManager m_typeManager;
};

// src: PC_PDB_2019 0x1417ca5d0
hkDataWorldDict::hkDataWorldDict() {
    m_allocator = hkMemoryRouter::getInstance().heap();
    m_tracker = new ObjectTracker(m_allocator);
}
}   // namespace ns_hkDataWorldDict_ctor_void

// @f4 0x1417ca950
namespace ns_hkDataWorldDict_newArray {

class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataObject_Value;
struct hkStridedBasicArray;

// Havok 2014.1 hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
	public:
		enum SubType
		{
			SUB_TYPE_INVALID,
			SUB_TYPE_VOID,
			SUB_TYPE_BYTE,
			SUB_TYPE_REAL,
			SUB_TYPE_INT,
			SUB_TYPE_CSTRING,
			SUB_TYPE_CLASS,
			SUB_TYPE_POINTER,
			SUB_TYPE_ARRAY,
			SUB_TYPE_TUPLE,
			SUB_TYPE_COUNT_OF
		};

		struct Type
		{
			__forceinline Type* getParent() const { return m_parent; }
			__forceinline SubType getSubType() const { return m_subType; }

			protected:
			SubType m_subType;
			Type* m_parent;
		};
};

// Havok 2014.1 hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
typedef hkTypeManager::Type* hkDataObject_Type;

struct hkDataClass_MemberInfo
{
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void* m_valuePtr;
};

struct hkDataObject_Handle
{
	void* p0;
	void* p1;
};

// Havok 2014.1 hkDataObjectImpl.h
class hkDataRefCounted
{
	public:
		virtual ~hkDataRefCounted() {}

		void addReference() const
		{
			++m_count;
		}

		void removeReference() const
		{
			if (--m_count == 0)
			{
				delete this;
			}
		}

		void addExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) + 1) & 0xFFFF);
			addReference();
		}

		void removeExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
			removeReference();
		}

		mutable hkUint32 m_memSizeAndExternalCount;
		mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
	public:
		typedef hkDataObject_Iterator Iterator;
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Handle Handle;
		typedef hkDataObject_Value Value;

		virtual Handle getHandle() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual Value accessByName(const char* name) = 0;
		virtual hkBool32 hasMember(const char* name) const = 0;
		virtual Iterator getMemberIterator() const = 0;
		virtual hkBool32 isValid(Iterator it) const = 0;
		virtual Iterator getNextMember(Iterator it) const = 0;
		virtual const char* getMemberName(Iterator it) const = 0;
		virtual const Value getMemberValue(Iterator it) const = 0;
		virtual hkDataArrayImpl* asArray(MemberHandle handle) = 0;
		virtual const char* asString(MemberHandle handle) = 0;
		virtual hkInt64 asInt(MemberHandle handle) = 0;
		virtual hkDataObjectImpl* asObject(MemberHandle handle) = 0;
		virtual const hkReal* asVec(MemberHandle handle, int nreal) = 0;
		virtual hkReal asReal(MemberHandle handle) = 0;
		virtual void assign(MemberHandle handle, const Value& valueIn) = 0;
		virtual void assign(MemberHandle handle, hkDataObjectImpl* value) = 0;
		virtual void assign(MemberHandle handle, hkDataArrayImpl* value) = 0;
		virtual void assign(MemberHandle handle, const char* value) = 0;
		virtual void assign(MemberHandle handle, hkReal r) = 0;
		virtual void assign(MemberHandle handle, hkHalf r) = 0;
		virtual void assign(MemberHandle handle, const hkReal* r, int nreal) = 0;
		virtual void assign(MemberHandle handle, int valueIn) = 0;
		virtual void assign(MemberHandle handle, hkInt64 valueIn) = 0;
};

class hkDataArrayImpl : public hkDataRefCounted
{
};

// Havok 2014.1 hkDataObject.h
class hkDataObject
{
	public:
		typedef hkDataObject_MemberHandle MemberHandle;

		hkDataObjectImpl* getImplementation() { return m_impl; }

	protected:
		hkDataObjectImpl* m_impl;
};

class hkDataArray
{
	public:
		explicit __forceinline hkDataArray(hkDataArrayImpl* i) : m_impl(i)
		{
			if (m_impl)
			{
				m_impl->addExternalReference();
			}
		}

		__forceinline ~hkDataArray()
		{
			if (m_impl)
			{
				m_impl->removeExternalReference();
			}
		}

		hkDataArrayImpl* getImplementation() { return m_impl; }

	protected:
		hkDataArrayImpl* m_impl;
};

class hkDataWorld : public hkReferencedObject
{
};

// Havok 2014.1 hkDataObjectDict.h
class hkDataWorldDict : public hkDataWorld
{
	public:
		virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass_MemberInfo& minfo) const;
};

// hkTypeManager::Type::getTupleSize (name missing from the shared map)
int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);
// static creator of the dict array impl in hkDataObjectDict.cpp (name missing from the shared map)
hkDataArrayImpl* hkDataArrayDict_create_hkDataObjectDict(const hkDataWorldDict* world, const hkTypeManager::Type* type, int tupleCount);

// src: PC_PDB_2019 0x1417ca950
hkDataArrayImpl* hkDataWorldDict::newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass_MemberInfo& minfo) const
{
	hkTypeManager::Type* type = minfo.m_type;
	hkDataArrayImpl* a;
	if (type->getSubType() == hkTypeManager::SUB_TYPE_TUPLE)
	{
		int tupleSize = hkTypeManager_Type_getTupleSize(type);
		a = hkDataArrayDict_create_hkDataObjectDict(this, type->getParent(), tupleSize);
	}
	else
	{
		a = hkDataArrayDict_create_hkDataObjectDict(this, type->getParent(), 0);
	}
	hkDataObjectImpl* impl = obj.getImplementation();
	hkDataArray arr(a);
	impl->assign(handle, arr.getImplementation());
	return a;
}
}   // namespace ns_hkDataWorldDict_newArray

// @f4 0x1417cbf90
namespace ns_hkDataWorldDict_ObjectTracker_ctor {
struct hkStringMapOperations {};
template<class Ops,class Allocator> class hkCachedHashMap {
public:
    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
    hkCachedHashMap(Ops operations);
};
template<class V,class Allocator=hkContainerHeapAllocator> class hkStringMap:public hkCachedHashMap<hkStringMapOperations,Allocator> {
public:
    hkStringMap():hkCachedHashMap<hkStringMapOperations,Allocator>(hkStringMapOperations()) {}
};
template<class K,class V,class Map=hkPointerMap<K,int> > class hkSerializeMultiMap {
public:
    struct Value { V m_value; int m_next; };
    hkArray<Value> m_valueChain;
    Map m_indexMap;
    int m_freeChainStart;
    hkSerializeMultiMap():m_freeChainStart(-1) {}
};
class hkDataClassDict;
class hkDataObjectDict;
class InternedStringRefCounted;
class hkDataArrayImpl;
class hkDataWorldDict {
public:
    class ObjectTracker {
    public:
        hkMemoryAllocator* m_allocator;
        hkStringMap<hkDataClassDict*> m_classes;
        hkSerializeMultiMap<hkDataClassDict*,hkDataClassDict*> m_derivedFromParent;
        hkDataObjectDict* m_topLevelObject;
        hkSerializeMultiMap<hkDataClassDict*,hkDataObjectDict*> m_objectsFromClass;
        hkStringMap<char*> m_interns;
        hkStringMap<InternedStringRefCounted*> m_internedClassNames;
        hkPointerMap<hkDataClassDict*,hkPointerMap<hkDataArrayImpl*,int>*> m_arraysFromClass;
        ObjectTracker(hkMemoryAllocator* allocator);
    };
};
// src: PC_PDB_2019 0x1417cbf90
hkDataWorldDict::ObjectTracker::ObjectTracker(hkMemoryAllocator* allocator)
    :m_allocator(allocator),m_topLevelObject(0) {}
}   // namespace ns_hkDataWorldDict_ObjectTracker_ctor

// @f4 0x1417cc040
namespace ns_hkDataWorldDict_ObjectTracker_dtor {
// src: PC_PDB_2019 0x1417cc040
// Written after the Havok 2013.2.0 SDK source (Common/Serialize/Data/Dict/hkDataObjectDict.cpp) and the
// Havok 2014.1.0 SDK headers for the container, memory and ref-counted layouts.

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorld;

struct hkStringMapOperations
{
};

// hkCachedHashMap.h (the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
	typedef class Dummy* Iterator;

	~hkCachedHashMap();

	Iterator getIterator() const;
	hkBool isValid(Iterator i) const;
	hkUlong getValue(Iterator i) const;
	Iterator getNext(Iterator i) const;

	int getSize() const { return m_numElems; }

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
	MapOps m_ops;
};

// hkStringMap.h
template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
	typedef typename hkCachedHashMap<hkStringMapOperations, MapAlloc>::Iterator Iterator;

	Iterator getIterator() const { return m_map.getIterator(); }
	hkBool isValid(Iterator i) const { return m_map.isValid(i); }
	StoredData getValue(Iterator i) const { return (StoredData)m_map.getValue(i); }
	Iterator getNext(Iterator i) const { return m_map.getNext(i); }
	int getSize() const { return m_map.getSize(); }

private:
	hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkSerializeMultiMap.h
template <typename KeyType, typename ItemType, typename IndexMapType = hkPointerMap<KeyType, int> >
class hkSerializeMultiMap
{
public:
	struct Value
	{
		ItemType value;
		int next;
	};

	void clear();
	int getFirstIndex(KeyType k) const;
	const ItemType& getValue(int i) const { return m_valueChain[i].value; }
	int getNextIndex(int i) const { return m_valueChain[i].next; }
	void removeKey(KeyType k);

	hkArray<Value> m_valueChain;
	IndexMapType m_indexMap;
	int m_freeChainStart;
};

// hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : (T*)0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	bool wasReallocated() const { return m_localMemory != this->m_data; }

	~hkLocalArray()
	{
		if (!wasReallocated())
		{
			hkArray<T>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
	virtual ~hkDataRefCounted();

	void removeReference() const
	{
		if (--m_count == 0)
		{
			delete this;
		}
	}

	int getExternalReferenceCount() const { return m_memSizeAndExternalCount & 0xFFFF; }

	mutable hkUint32 m_memSizeAndExternalCount;
	mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
	virtual const hkDataWorld* getWorld() const = 0;
	virtual const char* getName() const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
	virtual hkUint64 getHandle() const = 0;
	virtual const hkDataClassImpl* getClass() const = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
	void selfDestruct();
};

class hkDataClassDict : public hkDataClassImpl
{
};

namespace
{
	class InternedStringRefCounted : public hkReferencedObject
	{
	public:
		const char* m_cachedString;
	};
}

class hkDataWorldDict
{
public:
	class ObjectTracker
	{
	public:
		~ObjectTracker();

	private:
		typedef hkPointerMap<hkDataArrayImpl*, int, hkContainerHeapAllocator> ArrayMap;
		typedef hkPointerMap<hkDataClassDict*, ArrayMap*, hkContainerHeapAllocator> ClassToArraysMap;

		hkMemoryAllocator* m_allocator;
		hkStringMap<hkDataClassDict*> m_classes;
		hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_derivedFromParent;
		hkDataObjectDict* m_topLevelObject;
		hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;
		hkStringMap<char*> m_interns;
		hkStringMap<InternedStringRefCounted*> m_internedClassNames;
		ClassToArraysMap m_arraysFromClass;
	};
};

// hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*>::getFirstIndex (the shared map has no name at this address).
int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict_2(const hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> >* map, hkDataClassDict* k);

// hkError::messageWarning (the shared map has no name at this address).
int hkError_messageWarning(int id, const char* text, const char* file, int line);

// hkString::strFree (the shared map has no name at this address).
void hkString_strFree_char(char* s);

hkDataWorldDict::ObjectTracker::~ObjectTracker()
{
	hkLocalArray<hkDataObjectDict*> objs(m_objectsFromClass.m_valueChain.getSize());
	hkLocalArray<hkDataClassDict*> classes(m_classes.getSize());
	m_derivedFromParent.clear();
	m_topLevelObject = 0;

	for (hkStringMap<hkDataClassDict*>::Iterator it = m_classes.getIterator(); m_classes.isValid(it); it = m_classes.getNext(it))
	{
		hkDataClassDict* c = m_classes.getValue(it);
		classes.pushBackUnchecked(c);
		int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict_2(&m_objectsFromClass, c);
		if (i != -1)
		{
			for (; i != -1; i = m_objectsFromClass.getNextIndex(i))
			{
				hkDataObjectDict* obj = m_objectsFromClass.getValue(i);
				objs.pushBack(obj);
			}
			m_objectsFromClass.removeKey(c);
		}
	}
	for (int i = 0; i < objs.getSize(); ++i)
	{
		hkDataObjectDict* obj = objs[i];

		if (obj->getExternalReferenceCount() > 0)
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "The object of class " << obj->getClass()->getName() << " is about to be removed and all references to it will be invalid.\nHowever, the object is referenced (" << obj->getExternalReferenceCount() << ") from outside the world and it will lead to unexpected behavior or crash.";
			hkError_messageWarning(0x760d3795, assertBuf, "Data\\Dict\\hkDataObjectDict.cpp", 0xafd);
		}

		obj->selfDestruct();
	}
	for (int i = 0; i < objs.getSize(); ++i)
	{
		objs[i]->removeReference();
	}

	for (int i = 0; i < classes.getSize(); ++i)
	{
		classes[i]->removeReference();
	}

	for (hkStringMap<InternedStringRefCounted*>::Iterator it = m_internedClassNames.getIterator(); m_internedClassNames.isValid(it); it = m_internedClassNames.getNext(it))
	{
		m_internedClassNames.getValue(it)->removeReference();
	}

	for (hkStringMap<char*>::Iterator it = m_interns.getIterator(); m_interns.isValid(it); it = m_interns.getNext(it))
	{
		hkString_strFree_char(m_interns.getValue(it));
	}

	{
		ClassToArraysMap::Iterator iter = m_arraysFromClass.getIterator();
		for (; m_arraysFromClass.isValid(iter); iter = m_arraysFromClass.getNext(iter))
		{
			ArrayMap* map = m_arraysFromClass.getValue(iter);
			delete map;
		}
	}
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_dtor

// @f4 0x1417d0070
namespace ns_StructArrayImplementation_addMember_hkDataClassDict_MemberInfo_int {
class hkDataWorld;
class hkDataWorldDict;
class hkDataClassImpl;
class hkDataArrayImpl;
class hkDataObjectImpl;
class hkDataObject;
class hkDataClass;

// src: PC_PDB_2019 type symbols and member dispatch.
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_TUPLE = 9
    };

    struct Type
    {
        SubType m_subType;
        Type* m_parent;

        Type* findTerminal();
    };
};

const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* type);

// src: PC_PDB_2019 reference-counted data implementation symbols.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    void addReference() const { ++m_refCount; }

    void addExternalReference() const
    {
        ++m_externalRefCount;
        addReference();
    }

    void removeReference() const
    {
        if (--m_refCount == 0)
            delete this;
    }

    void removeExternalReference() const
    {
        --m_externalRefCount;
        removeReference();
    }

private:
    mutable unsigned short m_externalRefCount;
    mutable int m_refCount;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

// src: PC_PDB_2019 array implementation symbols.
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual hkTypeManager::Type* getType() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual int getSize() const = 0;
    virtual void setSize(int size) = 0;
    virtual void reserve(int size) = 0;
    virtual void clear() = 0;
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const = 0;
    virtual hkDataArrayImpl* asArray(int index) const;
    virtual void setArray(int index, hkDataArrayImpl* array) = 0;
    virtual int getUnderlyingIntegerSize() const;
    virtual const float* asVec(int index) const;
    virtual void setVec(int index, const float* value);
    virtual const char* asString(int index) const;
    virtual void setString(int index, const char* value);
    virtual float asReal(int index) const;
    virtual void setReal(int index, float value);
    virtual int asInt(int index) const;
    virtual void setInt(int index, int value);
    virtual hkInt64 asInt64(int index) const;
    virtual void setInt64(int index, hkInt64 value);
    virtual hkDataObjectImpl* asObject(int index) const;
    virtual void setObject(int index, hkDataObjectImpl* value);
};

// src: Reasoned names for the data handles and their ownership.
class hkDataClass
{
public:
    explicit hkDataClass(const hkDataClassImpl* impl) : m_impl(impl) {}

private:
    const hkDataClassImpl* m_impl;
};

class hkDataObject
{
public:
    explicit hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }

    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }

    hkDataObjectImpl* getImplementation() const { return m_impl; }

private:
    hkDataObjectImpl* m_impl;
};

struct hkStringMapOperations;
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong defaultValue) const;
};

// src: Reasoned layout from class lookup and allocation.
struct ClassTracker
{
    hkUlong m_worldId;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classes;

    hkDataClassImpl* findClass(const char* name) const
    {
        return name ? reinterpret_cast<hkDataClassImpl*>(
                          m_classes.getWithDefault(reinterpret_cast<hkUlong>(name), 0))
                    : 0;
    }
};

class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual int getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual hkDataClassImpl* newClass(const void* info) = 0;
    virtual hkDataArrayImpl* newArray(hkDataObject& object, const void* member,
                                      const void* info) const = 0;
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const = 0;
};

class hkDataWorldDict : public hkDataWorld
{
public:
    hkTypeManager* m_typeManager;
    ClassTracker* m_tracker;
    hkMemoryAllocator* m_allocator;

    hkDataClassImpl* findClass(const char* name) const { return m_tracker->findClass(name); }
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual const hkDataWorldDict* getWorld() const = 0;
};

// src: PC_PDB_2019 member information layout.
class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        const char* m_name;
        hkUint64 m_default;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    const hkDataWorldDict* m_world;
};

hkDataArrayImpl* hkDataArrayDict_create_hkDataObjectDict(hkDataWorldDict* world, hkTypeManager::Type* type, int tupleSize);

// src: PC_PDB_2019 array implementation layout.
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        MemberData() : m_name(0) {}

        const char* m_name;
        hkDataArrayImpl* m_array;
    };

    hkArrayBase<MemberData> m_memberData;
    hkRefPtr<const hkDataClassDict> m_class;
    hkTypeManager::Type* m_type;
    int m_size;
    hkDataWorldDict* m_world;

    int _addMember(const hkDataClassDict::MemberInfo& mi, int size);
};

// src: PC_PDB_2019 0x1417d0070
int StructArrayImplementation::_addMember(const hkDataClassDict::MemberInfo& mi, int size)
{
    if (mi.m_type->m_subType == hkTypeManager::SUB_TYPE_VOID)
        return -1;

    MemberData& member = m_memberData._expandOne(*m_world->m_allocator);
    member.m_name = mi.m_name;
    hkTypeManager::Type* type = mi.m_type;
    hkTypeManager::Type* terminal = type->findTerminal();
    if (terminal->m_subType == hkTypeManager::SUB_TYPE_CLASS)
        hkTypeManager_Type_getTypeName(terminal);

    member.m_array = hkDataArrayDict_create_hkDataObjectDict(m_world, type, 0);
    member.m_array->addReference();
    member.m_array->setSize(size);

    if (mi.m_valuePtr || type->m_subType == hkTypeManager::SUB_TYPE_CLASS)
    {
        for (int i = 0; i < size; ++i)
        {
            if (type->m_subType == hkTypeManager::SUB_TYPE_BYTE ||
                type->m_subType == hkTypeManager::SUB_TYPE_INT)
            {
                member.m_array->setInt64(i, *static_cast<const hkInt64*>(mi.m_valuePtr));
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_REAL)
            {
                member.m_array->setReal(i, *static_cast<const float*>(mi.m_valuePtr));
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_TUPLE)
            {
                if (type->m_parent->m_subType == hkTypeManager::SUB_TYPE_REAL)
                    member.m_array->setVec(i, static_cast<const float*>(mi.m_valuePtr));
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_CLASS)
            {
                hkDataClass klass(m_class->getWorld()->findClass(hkTypeManager_Type_getTypeName(type)));
                hkDataObject object(m_class->m_world->newObject(klass, false));
                member.m_array->setObject(i, object.getImplementation());
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_CSTRING)
            {
                member.m_array->setString(i, static_cast<const char*>(mi.m_valuePtr));
            }
        }
    }

    return m_memberData.getSize() - 1;
}
}   // namespace ns_StructArrayImplementation_addMember_hkDataClassDict_MemberInfo_int

// @f4 0x1417d1060
namespace ns_VariableIntArrayImplementation_reallocateArray {

// hkError::messageAssert (PC_PDB_2019 0x1416ddfb0; the symbol map has no name for it, so it is called by its address name)
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// src: reasoned layout (the data object's reference-counted base: 16 bytes before the first PDB field)
class hkDataArrayImpl : public hkBaseObject
{
public:
    int m_count;
    int m_externalCount;
};

// src: PC_PDB_2019 (hkDataWorld, 16 bytes)
class hkDataWorld : public hkReferencedObject
{
};

// src: PC_PDB_2019 (hkDataWorldDict, the members up to the allocator)
class hkDataWorldDict : public hkDataWorld
{
public:
    struct ObjectTracker;

    ObjectTracker* m_tracker;           // 10
    hkMemoryAllocator* m_allocator;     // 18
};

// src: PC_PDB_2019 (VariableIntArrayImplementation)
struct VariableIntArrayImplementation : public hkDataArrayImpl
{
    hkDataWorldDict* m_world;           // 10
    int m_arrayType;                    // 18
    hkArrayBase<int> m_int32Array;      // 20
    hkArrayBase<__int64> m_int64Array;  // 30
    hkBool m_assigned;                  // 40

    void _reallocateArray();
};

// src: PC_PDB_2019 0x1417d1060
void VariableIntArrayImplementation::_reallocateArray()
{
    if (m_assigned)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << "Converting DataObjectArray from 32-bit to 64-bit. If this is intended, always use 64-bit values";
        hkError_messageWarning(0x3599e1ed, assertBuf, "Data\\Dict\\hkDataObjectDict.cpp", 1511);
    }

    const hkArrayBase<int>& int32Array = m_int32Array;
    const int size = int32Array.getSize();
    m_int64Array._reserve(*m_world->m_allocator, size);
    m_int64Array.setSizeUnchecked(size);

    for (int i = 0; i < m_int32Array.getSize(); i++)
    {
        m_int64Array[i] = m_int32Array[i];
    }

    m_int32Array._clearAndDeallocate(*m_world->m_allocator);
    m_arrayType = 1;
}
}   // namespace ns_VariableIntArrayImplementation_reallocateArray
