// Functions of bsshader/shaders/BSParticleShaderEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14284b650
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSFlattenedBoneRef_BSFlattenedBoneRef {
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long m_uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    unsigned DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
        return newRefCount;
    }
};

template<class T>
struct NiPointer {
    T* pointer;
    NiPointer(const NiPointer& other) : pointer(other.pointer) {
        T* object = other.pointer;
        if (object)
            object->IncRefCount();
        pointer = object;
    }
    ~NiPointer() {
        T* object = pointer;
        if (object)
            object->DecRefCount();
    }
};

class BSFlattenedBoneRef {
public:
    NiPointer<NiAVObject> spBaseObj;
    int iBone;
    BSFlattenedBoneRef(const BSFlattenedBoneRef& other)
        : spBaseObj(other.spBaseObj), iBone(other.iBone)
    {
        if (spBaseObj.pointer)
            spBaseObj.pointer->IncRefCount();
    }
};

class BSParticleShaderGeometryEmitter {
public:
    struct BonePair {
        BSFlattenedBoneRef first, second;
        BonePair(const BSFlattenedBoneRef& a, const BSFlattenedBoneRef& b)
            : first(a), second(b) {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

typedef BSParticleShaderGeometryEmitter::BonePair BonePair;
template<>
template<>
// src: PC_PDB_2019 0x14284b650
void BSTArray<BonePair, BSTArrayHeapAllocator>::ConstructItems<BSFlattenedBoneRef, BSFlattenedBoneRef>(
    unsigned aiStartIndex, unsigned aiCount, BSFlattenedBoneRef aP0, BSFlattenedBoneRef aP1)
{
    BonePair* next = static_cast<BonePair*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BonePair(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSFlattenedBoneRef_BSFlattenedBoneRef

// @f4 0x14284bd60
namespace ns_BSTArray_ConstructDefaultItems_BSParticleShaderEmitter {
struct ArrayAllocatorStorage
{
	void BSTArrayHeapAllocator_ctor();  // construct

	void*    data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
};

struct ArraySizeStorage
{
	void BSTArrayBase_ctor();  // construct

	uint32_t size;   // 00
	uint32_t pad04;  // 04
};

struct ListEntry
{
	ListEntry() : owner(0)
	{
		items.BSTArrayHeapAllocator_ctor();
		itemCount.BSTArrayBase_ctor();
	}

	void*                 owner;      // 00
	ArrayAllocatorStorage items;      // 08
	ArraySizeStorage      itemCount;  // 18
};

struct EntryArray
{
	void BSTArray_ConstructDefaultItems_BSParticleShaderEmitter(uint32_t a_start, uint32_t a_count);

	ListEntry* data;  // 00
};

void EntryArray::BSTArray_ConstructDefaultItems_BSParticleShaderEmitter(uint32_t a_start, uint32_t a_count)
{
	ListEntry* entry = data + a_start;
	for (uint32_t i = 0; i < a_count; ++i, ++entry)
		new (entry) ListEntry();
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSParticleShaderEmitter

// @f4 0x14284c530
namespace ns_NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetSize {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Changes the capacity: items past the new size are released, the rest are moved to a new block.
// src: PC_PDB_2019 0x14284c530
template <>
void NiTArray<NiPointer<NiNode>, NiTNewInterface<NiPointer<NiNode> > >::SetSize(unsigned int newSize)
{
    uint16_t newMax = static_cast<uint16_t>(newSize);
    if (newMax == maxSize) {
        return;
    }
    if (newMax < size) {
        for (uint16_t i = newMax; i < size; i++) {
            if (base[i] != NiPointer<NiNode>(0)) {
                base[i] = NiPointer<NiNode>(0);
                emptyCount--;
            }
        }
        size = newMax;
    }
    NiPointer<NiNode>* saved = base;
    maxSize = newMax;
    if (newMax) {
        base = NiTNewInterface<NiPointer<NiNode> >::Allocate(maxSize);
        for (uint16_t i = 0; i < size; i++) {
            base[i] = saved[i];
        }
        for (uint16_t i = size; i < maxSize; i++) {
            base[i] = NiPointer<NiNode>(0);
        }
    } else {
        base = 0;
    }
    NiTNewInterface<NiPointer<NiNode> >::Deallocate(saved);
}
}   // namespace ns_NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetSize
