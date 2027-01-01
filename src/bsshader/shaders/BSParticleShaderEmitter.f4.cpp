// Functions of bsshader/shaders/BSParticleShaderEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/NiNode.h"

// @f4 0x14284b650  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_BSParticleShaderGeometryEmitter {

template<class T>
struct NiPointer {
    T* m_pObject;
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        T* object = other.m_pObject;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }
    ~NiPointer() {
        T* object = m_pObject;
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
        if (spBaseObj.m_pObject)
            spBaseObj.m_pObject->IncRefCount();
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
    BonePair* ploc = static_cast<BonePair*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) BonePair(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_BSParticleShaderGeometryEmitter

// @f4 0x14284bd60  bscore/BSTArray.inl:1313
struct ArrayAllocatorStorage
{
	void BSTArrayHeapAllocator_ctor();  // construct

	void*    pBuffer;      // 00
	uint32_t iAllocSize;  // 08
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
	ListEntry() : geom(0)
	{
		items.BSTArrayHeapAllocator_ctor();
		itemCount.BSTArrayBase_ctor();
	}

	void*                 geom;      // 00
	ArrayAllocatorStorage items;      // 08
	ArraySizeStorage      itemCount;  // 18
};

struct EntryArray
{
	void BSTArray_ConstructDefaultItems_BSParticleShaderGeometryEmitter(uint32_t a_start, uint32_t a_count);

	ListEntry* pBuffer;  // 00
};

void EntryArray::BSTArray_ConstructDefaultItems_BSParticleShaderGeometryEmitter(uint32_t a_start, uint32_t a_count)
{
	ListEntry* entry = pBuffer + a_start;
	for (uint32_t i = 0; i < a_count; ++i, ++entry)
		new (entry) ListEntry();
}

// @f4 0x14284c530  gamebryo/corelibs/nimain/NiTArray.inl:77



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

    T* m_pBase;               // +08
    uint16_t m_usMaxSize;      // +10
    uint16_t m_usSize;         // +12 (one past the last used slot)
    uint16_t m_usESize;   // +14 (used slots)
    uint16_t m_usGrowBy;       // +16
};

// Changes the capacity: items past the new size are released, the rest are moved to a new block.
// src: PC_PDB_2019 0x14284c530
template <>
void NiTArray<NiPointer<NiNode>, NiTNewInterface<NiPointer<NiNode> > >::SetSize(unsigned int newSize)
{
    uint16_t newMax = static_cast<uint16_t>(newSize);
    if (newMax == m_usMaxSize) {
        return;
    }
    if (newMax < m_usSize) {
        for (uint16_t i = newMax; i < m_usSize; i++) {
            if (m_pBase[i] != NiPointer<NiNode>(0)) {
                m_pBase[i] = NiPointer<NiNode>(0);
                m_usESize--;
            }
        }
        m_usSize = newMax;
    }
    NiPointer<NiNode>* saved = m_pBase;
    m_usMaxSize = newMax;
    if (newMax) {
        m_pBase = NiTNewInterface<NiPointer<NiNode> >::Allocate(m_usMaxSize);
        for (uint16_t i = 0; i < m_usSize; i++) {
            m_pBase[i] = saved[i];
        }
        for (uint16_t i = m_usSize; i < m_usMaxSize; i++) {
            m_pBase[i] = NiPointer<NiNode>(0);
        }
    } else {
        m_pBase = 0;
    }
    NiTNewInterface<NiPointer<NiNode> >::Deallocate(saved);
}
