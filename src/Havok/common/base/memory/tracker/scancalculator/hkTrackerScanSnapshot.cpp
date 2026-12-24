// Functions of Havok/common/base/memory/tracker/scancalculator/hkTrackerScanSnapshot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141aba020
namespace ns_hkTrackerScanSnapshot_addBlock {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const T& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        m_data[m_size++] = e;
    }
};

template <typename K>
struct hkMapOperations {};

template <typename K, typename V, typename Ops = hkMapOperations<K>>
class hkMapBase {
public:
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);
    unsigned char pad00[0x10];
};

template <typename K, typename V>
class hkPointerMap {
public:
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>> m_map;

    void insert(K key, V val) {
        m_map.insert(hkContainerHeapAllocator_s_alloc, reinterpret_cast<unsigned __int64>(key), reinterpret_cast<unsigned __int64>(val));
    }
};

class hkFreeList {
public:
    struct Element {
        Element* m_next;
    };

    Element* m_free;
    unsigned __int64 m_elementSize;
    unsigned char pad10[0x30];
    unsigned char* m_top;
    unsigned char* m_blockEnd;
    unsigned char pad50[0x18];
    unsigned __int64 m_numFreeElements;

    void* alloc() {
        Element* el = m_free;
        if (el) {
            m_numFreeElements--;
            m_free = el->m_next;
            return el;
        }
        unsigned char* top = m_top;
        if (top >= m_blockEnd) {
            return addSpace();
        }
        m_numFreeElements--;
        m_top = top + m_elementSize;
        return top;
    }

protected:
    void* addSpace();
};

class hkTrackerTypeTreeNode;

class hkTrackerScanSnapshot {
public:
    struct Block {
        const hkTrackerTypeTreeNode* m_type;
        const unsigned char* m_start;
        unsigned __int64 m_size;
        int m_arraySize;
        int m_startReferenceIndex;
        int m_numReferences;

        Block(const hkTrackerTypeTreeNode* type, const void* start, unsigned __int64 size)
            : m_type(type),
              m_start(static_cast<const unsigned char*>(start)),
              m_size(size),
              m_arraySize(-1),
              m_startReferenceIndex(0),
              m_numReferences(0) {}
    };

    unsigned char pad00[0x10];
    hkArray<Block*> m_blocks;
    hkPointerMap<const void*, Block*> m_blockMap;
    unsigned char pad30[0xa0 - 0x30];
    hkFreeList m_blockFreeList;

    Block* addBlock(const hkTrackerTypeTreeNode* type, const void* start, unsigned __int64 size);
};

// src: PC_PDB_2019 0x141aba020
hkTrackerScanSnapshot::Block* hkTrackerScanSnapshot::addBlock(const hkTrackerTypeTreeNode* type, const void* start, unsigned __int64 size) {
    Block* block = new (m_blockFreeList.alloc()) Block(type, start, size);
    m_blocks.pushBack(block);
    m_blockMap.insert(start, block);
    return block;
}
}   // namespace ns_hkTrackerScanSnapshot_addBlock

// @f4 0x141aba120
namespace ns_hkTrackerScanSnapshot_findBlock {
extern uint64_t hkMapBase_getWithDefault_uint64(uint64_t, uint64_t, uint64_t);

void hkTrackerScanSnapshot_findBlock(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = hkMapBase_getWithDefault_uint64((uint64_t)(argument1 + 0x20), (uint64_t)(argument2), (uint64_t)(0));
  if (value1 == 0) {
    hkMapBase_getWithDefault_uint64((uint64_t)(argument1 + 0x20), (uint64_t)(argument2 - 0x10U & 0xfffffffffffffffe), (uint64_t)(0));
  }
  return;
}
}   // namespace ns_hkTrackerScanSnapshot_findBlock

// @f4 0x141aba170
namespace ns_hkTrackerScanSnapshot_clear {
struct Allocator
{
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" void hkMapBase_clear_uint64(void*);
extern "C" void hkFreeList_freeAll(void*);

struct hkArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;

    void clearAndDeallocate()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            ((Allocator*)&hkContainerHeapAllocator_s_alloc)->Free(data, (capacityAndFlags & 0x3fffffff) * 8);
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Object
{
    uint8_t pad0[0x10];
    hkArray m10;
    uint8_t m20;
    uint8_t pad21[0x6f];
    hkArray m90;
    uint8_t ma0;
    uint8_t pada1[0x9f];
    int32_t m140;

    void hkTrackerScanSnapshot_clear();
};

void Object::hkTrackerScanSnapshot_clear()
{
    hkFreeList_freeAll(&ma0);
    m90.clearAndDeallocate();
    m10.clearAndDeallocate();
    hkMapBase_clear_uint64(&m20);
    m140 = 0;
}
}   // namespace ns_hkTrackerScanSnapshot_clear

// @f4 0x141aba280
namespace ns_hkTrackerScanSnapshot_findBlocksByType {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
class hkContainerHeapAllocator { public: static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } static hkMemoryAllocator hkContainerHeapAllocator_s_alloc; };

class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkSubString
{
    hkBool operator==(const char* str) const;
    const char* m_start;
    const char* m_end;
};

class hkTrackerTypeTreeNode
{
public:
    hkBool isNamedType() const;
    char pad00[8];
    hkSubString m_name;     // 0x08
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

template <class T>
class hkArray
{
public:
    void pushBack(const T& t)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;
};

class hkTrackerScanSnapshot : public hkReferencedObject
{
public:
    struct Block
    {
        const hkTrackerTypeTreeNode* m_type;
    };
    void findBlocksByType(const char* name, hkArray<Block*>& blocksOut) const;

    hkArray<Block*> m_blocks;       // 0x10
};

// src: PC_PDB_2019 0x141aba280
void hkTrackerScanSnapshot::findBlocksByType(const char* name, hkArray<Block*>& blocksOut) const
{
    blocksOut.m_size = 0;
    for (int i = 0; i < m_blocks.m_size; ++i)
    {
        Block* block = m_blocks.m_data[i];
        if (block->m_type && block->m_type->isNamedType() && block->m_type->m_name == name)
            blocksOut.pushBack(block);
    }
}
}   // namespace ns_hkTrackerScanSnapshot_findBlocksByType

// @f4 0x141aba380
namespace ns_hkTrackerScanSnapshot_getTraceText {
struct LookupTable {
    char unk00[0x118];
    void* table;
    char unk120[0x8];
    uint8_t* base;
};

int hkMapBase_getWithDefault_uint64(void* container, const char* key, uint64_t length);

uint8_t* hkTrackerScanSnapshot_getTraceText(LookupTable* table, const char* key)
{
    int index = hkMapBase_getWithDefault_uint64(&table->table, key, (uint64_t)-1);
    if (index >= 0)
        return table->base + index;
    return 0;
}
}   // namespace ns_hkTrackerScanSnapshot_getTraceText

// @f4 0x141aba3c0
namespace ns_hkTrackerScanSnapshot_setTraceText {
class hkTrackerLayoutCalculator;
class hkTrackerTypeTreeNode;

// Havok 2014.1: hkStackTracer.h
class hkStackTracer
{
	public:
		class CallTree
		{
			public:
				struct Node;

			protected:
				hkArrayBase<Node> m_nodes;
				hkMemoryAllocator* m_allocator;
				int m_rootNode;
				int m_firstFreeNode;
		};
};

// Havok 2014.1: hkMemorySnapshot.h
class hkMemorySnapshot
{
	public:
		typedef int ProviderId;
		struct Allocation;
		struct Provider;

	protected:
		hkMemoryAllocator* m_mem;
		hkArrayBase<Allocation> m_allocations;
		hkArrayBase<Provider> m_providers;
		ProviderId m_routerWiring[5];
		hkStackTracer::CallTree m_callTree;
};

// Havok 2014.1: hkFreeList.h
class hkFreeList
{
	public:
		struct Element;
		struct Block;

	protected:
		Element* m_free;
		hk_size_t m_elementSize;
		Block* m_lastIncrementalBlock;
		Block* m_activeBlocks;
		Block* m_freeBlocks;
		hk_size_t m_blockSize;
		hk_size_t m_align;
		hk_size_t m_numBlockElements;
		hkUint8* m_top;
		hkUint8* m_blockEnd;
		hkMemoryAllocator* m_elementAllocator;
		hkMemoryAllocator* m_blockAllocator;
		hk_size_t m_totalNumElements;

	public:
		hk_size_t m_numFreeElements;
};

// Havok 2014.1: hkTrackerScanSnapshot.h
class hkTrackerScanSnapshot : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;
		struct Block;

		void setTraceText( hkUlong addr, const char* text );

	protected:
		hkArray<Block*> m_blocks;
		hkPointerMap<const void*, Block*> m_blockMap;
		hkMemorySnapshot m_rawSnapshot;
		hkArray<Block*> m_references;
		hkFreeList m_blockFreeList;
		hkRefPtr<hkTrackerLayoutCalculator> m_layoutCalc;
		hkPointerMap<hkUlong, int> m_traceMap;
		hkArray<char> m_traceText;
		hkArray<char> m_typeText;
		hkArray<char> m_memSysStatistics;
};

// src: PC_PDB_2019 0x141aba3c0
void hkTrackerScanSnapshot::setTraceText( hkUlong addr, const char* text )
{
	const int index = m_traceMap.getWithDefault( addr, -1 );
	if ( index >= 0 )
	{
		return;
	}
	const int start = m_traceText.getSize();
	hkString::strCpy( m_traceText.expandBy( hkString::strLen( text ) + 1 ), text );
	m_traceMap.insert( addr, start );
}
}   // namespace ns_hkTrackerScanSnapshot_setTraceText

// @f4 0x141aba4a0
namespace ns_hkTrackerScanSnapshot_getMemorySystemStatistics {
struct Object;

struct Object
{
    uint8_t pad0[0x148];
    void* m148; // +0x148
    int m150; // +0x150
};


void* hkTrackerScanSnapshot_getMemorySystemStatistics(Object* apArg1)
{
    if (apArg1->m150 == 0)
    {
        return 0;
    }
    return apArg1->m148;
}
}   // namespace ns_hkTrackerScanSnapshot_getMemorySystemStatistics

// @f4 0x141aba4c0
namespace ns_hkTrackerScanSnapshot_ctor_hkTrackerSnapshot {
extern unsigned char hkTrackerScanSnapshot_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
int hkString_strLen(const char*);
void hkArrayBase_char_append(void*, void*, const char*, int);
uint64_t hkFreeList_ctor(void*, uint64_t, uint64_t, uint64_t, void*, void*);
void* hkMemorySnapshot_ctor(void*, void*);
void hkMemorySnapshot_swap(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1() throw();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

struct MemorySnapshot
{
    uint64_t data[12];
};

struct FreeList
{
    uint64_t data[14];
};

struct PointerMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

struct TrackerSnapshot
{
    uint64_t m0[3];
    MemorySnapshot m_rawSnapshot;
    const char* m_memSysStatistics;
    int m_numPasses;
};

struct TrackerLayoutCalculator : public hkReferencedObject
{
};

struct TrackerScanSnapshot : public hkReferencedObject
{
    hkArray<void*, hkContainerHeapAllocator> m_blocks;
    PointerMap m_blockMap;
    MemorySnapshot m_rawSnapshot;
    hkArray<void*, hkContainerHeapAllocator> m_references;
    FreeList m_blockFreeList;
    void* m_layoutCalc;
    PointerMap m_traceMap;
    hkArray<char, hkContainerHeapAllocator> m_traceText;
    hkArray<char, hkContainerHeapAllocator> m_typeText;
    hkArray<char, hkContainerHeapAllocator> m_memSysStatistics;
};

TrackerScanSnapshot* hkTrackerScanSnapshot_ctor(TrackerScanSnapshot* self, const TrackerSnapshot* snapshot, TrackerLayoutCalculator* layoutCalc)
{
    *(uint32_t*)((uint8_t*)self + 8) = 0xffff0001;
    ((void**)self)[0] = hkTrackerScanSnapshot_vftable;
    self->m_blocks._setDataUnchecked(0, 0, 0x80000000);
    self->m_blockMap.m_elem = 0;
    self->m_blockMap.m_numElems = 0;
    self->m_blockMap.m_hashMod = -1;
    hkMemorySnapshot_ctor(&self->m_rawSnapshot, 0);
    self->m_references._setDataUnchecked(0, 0, 0x80000000);
    hkFreeList_ctor(&self->m_blockFreeList, 0x28, 8, 0x1000, 0, 0);
    if (layoutCalc)
    {
        HkAddReference(layoutCalc);
    }
    self->m_layoutCalc = layoutCalc;
    self->m_traceMap.m_elem = 0;
    self->m_traceMap.m_numElems = 0;
    self->m_traceMap.m_hashMod = -1;
    self->m_traceText._setDataUnchecked(0, 0, 0x80000000);
    self->m_typeText._setDataUnchecked(0, 0, 0x80000000);
    self->m_memSysStatistics._setDataUnchecked(0, 0, 0x80000000);
    hkMemorySnapshot_swap(&self->m_rawSnapshot, (void*)&snapshot->m_rawSnapshot);
    if (snapshot->m_numPasses != 0)
    {
        const char* p = snapshot->m_memSysStatistics;
        if (p != 0)
        {
            int len = hkString_strLen(p);
            hkArrayBase_char_append(&self->m_memSysStatistics, hkContainerHeapAllocator_s_alloc, p, len + 1);
        }
    }
    return self;
}
}   // namespace ns_hkTrackerScanSnapshot_ctor_hkTrackerSnapshot

// @f4 0x141aba750
namespace ns_hkTrackerScanSnapshot_dtor {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};
struct Map{void* data;unsigned size,cap;void hkMapBase_clearAndDeallocate_uint64(Heap*);void hkMapBase_dtor_uint64();void Clear(){hkMapBase_clearAndDeallocate_uint64(&hkContainerHeapAllocator_s_alloc);hkMapBase_dtor_uint64();}};
struct Snapshot{unsigned long long unk00,unk08,unk10,unk18,unk20,unk28,unk30,unk38,unk40,unk48,unk50,unk58;void hkMemorySnapshot_dtor();};struct FreeList{unsigned long long unk00,unk08,unk10,unk18,unk20,unk28,unk30,unk38,unk40,unk48,unk50,unk58,unk60,unk68;void hkFreeList_freeAllMemory();};
extern void* hkTrackerScanSnapshot_vftable;extern void* hkBaseObject_vftable;
class hkTrackerScanSnapshot{public:void* vt;unsigned refs,unk0c;Array blocks;Map blockMap;Snapshot snapshot;Array references;FreeList freeList;Ref* calculator;Map traceMap;Array trace,type,statistics;~hkTrackerScanSnapshot();void hkTrackerScanSnapshot_clear();};
// src: PC_PDB_2019 0x141aba750
hkTrackerScanSnapshot::~hkTrackerScanSnapshot(){vt=&hkTrackerScanSnapshot_vftable;hkTrackerScanSnapshot_clear();statistics.Clear(1);type.Clear(1);trace.Clear(1);traceMap.Clear();if(calculator)calculator->Drop();calculator=0;freeList.hkFreeList_freeAllMemory();references.Clear(8);snapshot.hkMemorySnapshot_dtor();blockMap.Clear();blocks.Clear(8);vt=&hkBaseObject_vftable;}
}   // namespace ns_hkTrackerScanSnapshot_dtor

// @f4 0x141abaa40
namespace ns_hkTrackerScanSnapshot_calcOrderedTotalUsed {
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t hkTrackerScanSnapshot_calcOrderedTotalUsed(Node** nodes, int count)
{
    if (count == 0)
        return 0;

    Node* current = nodes[0];
    uint64_t total = current->unk10;
    int i = 1;
    int n = count;

    while (i < n)
    {
        Node* node = nodes[i];
        uint64_t nodeStart = node->unk08;
        uint64_t currentStart = current->unk08;
        if (nodeStart >= currentStart && nodeStart < currentStart + current->unk10)
        {
        }
        else
        {
            total += node->unk10;
            current = node;
        }
        ++i;
    }

    return total;
}
}   // namespace ns_hkTrackerScanSnapshot_calcOrderedTotalUsed

// @f4 0x141abaab0
namespace ns_hkTrackerScanSnapshot_orderBlocks {
void hkAlgorithm_quickSortRecursive_hkTrackerScanSnapshot(void* object, int start, int count, void (*fn)(void*, int));

void orderBlocks(void* object, int index);

void hkTrackerScanSnapshot_orderBlocks(void* object, int count)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive_hkTrackerScanSnapshot(object, 0, count - 1, orderBlocks);
}
}   // namespace ns_hkTrackerScanSnapshot_orderBlocks

// @f4 0x141abaad0
namespace ns_orderBlocks {
struct Block {
    unsigned long long unk00;
    unsigned long long m_key;
    unsigned long long m_size;
};

struct CompareKey {
    bool m_result;
};

// src: PC_PDB_2019 0x141abaad0
CompareKey* orderBlocks(CompareKey* a,
                                   const Block* b,
                                   const Block* c)
{
    if (b->m_key == c->m_key) {
        a->m_result = b->m_size > c->m_size;
        return a;
    }
    a->m_result = b->m_key < c->m_key;
    return a;
}
}   // namespace ns_orderBlocks

// @f4 0x141abab00
namespace ns_hkPointerMap_LoadCast_hkTrackerScanSnapshot {
// src: PC_PDB_2019 0x141abab00  static unsigned __int64 hkPointerMap<void const*,hkTrackerScanSnapshot::Block*,hkContainerHeapAllocator>::StoreCast<void const*>(void const* t)
struct hkPointerMap_LoadCast_hkTrackerScanSnapshot
{
    hkPointerMap_LoadCast_hkTrackerScanSnapshot();
};

hkPointerMap_LoadCast_hkTrackerScanSnapshot::hkPointerMap_LoadCast_hkTrackerScanSnapshot()
{
}
}   // namespace ns_hkPointerMap_LoadCast_hkTrackerScanSnapshot

// @f4 0x141abab10
namespace ns_hkPointerMap_StoreCast_hkTrackerScanSnapshot_Block_hkTrackerScanSnapshot {
// src: PC_PDB_2019 0x141abab10  static unsigned __int64 hkPointerMap<void const*,hkTrackerScanSnapshot::Block*,hkContainerHeapAllocator>::StoreCast<hkTrackerScanSnapshot::Block*>(hkTrackerScanSnapshot::Block* t)
struct hkPointerMap_StoreCast_hkTrackerScanSnapshot_Block_hkTrackerScanSnapshot
{
    hkPointerMap_StoreCast_hkTrackerScanSnapshot_Block_hkTrackerScanSnapshot();
};

hkPointerMap_StoreCast_hkTrackerScanSnapshot_Block_hkTrackerScanSnapshot::hkPointerMap_StoreCast_hkTrackerScanSnapshot_Block_hkTrackerScanSnapshot()
{
}
}   // namespace ns_hkPointerMap_StoreCast_hkTrackerScanSnapshot_Block_hkTrackerScanSnapshot

// @f4 0x141abab20
namespace ns_hkPointerMap_StoreCast_hkTrackerScanSnapshot_Block_hkTrackerScanSnapshot_2 {
// src: PC_PDB_2019 0x141abab20  static unsigned __int64 hkPointerMap<void const*,hkTrackerScanSnapshot::Block*,hkContainerHeapAllocator>::StoreCast<void const*>(void const* t)
struct hkPointerMap_StoreCast_hkTrackerScanSnapshot_Block_hkTrackerScanSnapshot_2
{
    hkPointerMap_StoreCast_hkTrackerScanSnapshot_Block_hkTrackerScanSnapshot_2();
};

hkPointerMap_StoreCast_hkTrackerScanSnapshot_Block_hkTrackerScanSnapshot_2::hkPointerMap_StoreCast_hkTrackerScanSnapshot_Block_hkTrackerScanSnapshot_2()
{
}
}   // namespace ns_hkPointerMap_StoreCast_hkTrackerScanSnapshot_Block_hkTrackerScanSnapshot_2

// @f4 0x141abab30
namespace ns_hkArrayUtil_construct_hkTrackerScanSnapshot_Block {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_construct_hkTrackerScanSnapshot_Block() {
}
}   // namespace ns_hkArrayUtil_construct_hkTrackerScanSnapshot_Block

// @f4 0x141abab40
namespace ns_hkArrayUtil_constructWithCopy_hkTrackerScanSnapshot_Block {
// src: PC_PDB_2019 0x141abab40
// hkArrayUtil::constructWithCopy<hkTrackerScanSnapshot::Block*>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait

class hkTrackerScanSnapshot
{
public:
	struct Block
	{
	};
};

struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hkTrackerScanSnapshot::Block*>(hkTrackerScanSnapshot::Block** t, int n, hkTrackerScanSnapshot::Block* const& tcopy, hkTrait::TraitBool<1>);
}   // namespace ns_hkArrayUtil_constructWithCopy_hkTrackerScanSnapshot_Block

// @f4 0x141abab70
namespace ns_hkArrayUtil_destruct_hkTrackerScanSnapshot_Block {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hkTrackerScanSnapshot_Block() {
}
}   // namespace ns_hkArrayUtil_destruct_hkTrackerScanSnapshot_Block

// @f4 0x141abab80
namespace ns_hkArrayUtil_destruct_hkTrackerScanSnapshot_Block_2 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hkTrackerScanSnapshot_Block_2() {
}
}   // namespace ns_hkArrayUtil_destruct_hkTrackerScanSnapshot_Block_2

// @f4 0x141abab90
namespace ns_hkAlgorithm_quickSort_hkTrackerScanSnapshot_Block_hkBool_hkTrackerScanSnapshot {
class hkBool {
public:
    bool m_bool;
};

class hkTrackerScanSnapshot {
public:
    struct Block;
};

namespace hkAlgorithm {

template <class T, class Compare>
void quickSort(T* array, int n, Compare compare);

template <class T, class Compare>
void quickSortRecursive(T* array, int lb, int ub, Compare compare);

// The comparator that orders a snapshot's blocks.
typedef hkBool (*BlockCompare)(const hkTrackerScanSnapshot::Block*, const hkTrackerScanSnapshot::Block*);

} // namespace hkAlgorithm

// src: PC_PDB_2019 0x141abab90
template <>
void hkAlgorithm::quickSort<const hkTrackerScanSnapshot::Block*, hkAlgorithm::BlockCompare>(
    const hkTrackerScanSnapshot::Block** array, int n, hkAlgorithm::BlockCompare compare)
{
    if (n > 1)
        hkAlgorithm::quickSortRecursive((hkTrackerScanSnapshot::Block**)array, 0, n - 1, compare);
}
}   // namespace ns_hkAlgorithm_quickSort_hkTrackerScanSnapshot_Block_hkBool_hkTrackerScanSnapshot

// @f4 0x141ababb0
namespace ns_hkAlgorithm_quickSort_hkTrackerScanSnapshot_Block_hkBool_hkTrackerScanSnapshot_2 {
struct Block;

typedef bool (*BlockCompareFn)(const Block*, const Block*);

void hkAlgorithm_quickSortRecursive_hkTrackerScanSnapshot(const Block** pArr, int iLow, int iHigh, BlockCompareFn comparator);

void hkAlgorithm_quickSort_hkTrackerScanSnapshot(const Block** pArr, int iSize, BlockCompareFn comparator)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_hkTrackerScanSnapshot(pArr, 0, iSize - 1, comparator);
}
}   // namespace ns_hkAlgorithm_quickSort_hkTrackerScanSnapshot_Block_hkBool_hkTrackerScanSnapshot_2

// @f4 0x141ababd0
namespace ns_hkAlgorithm_quickSortRecursive_hkTrackerScanSnapshot_Block_hkBool_hkTrackerScanSnapshot {
// src: PC_PDB_2019 0x141ababd0

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

class hkTrackerScanSnapshot { public: struct Block; };
typedef hkBool (*CmpFn)(const hkTrackerScanSnapshot::Block*, const hkTrackerScanSnapshot::Block*);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkTrackerScanSnapshot::Block*, CmpFn>(hkTrackerScanSnapshot::Block** pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkTrackerScanSnapshot::Block* str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkTrackerScanSnapshot::Block* zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkTrackerScanSnapshot_Block_hkBool_hkTrackerScanSnapshot

// @f4 0x141abad90
namespace ns_hkAlgorithm_quickSortRecursive_hkTrackerScanSnapshot_Block_hkBool_hkTrackerScanSnapshot_2 {
// src: PC_PDB_2019 0x141abad90

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

class hkTrackerScanSnapshot { public: struct Block; };
typedef hkBool (*CmpFn)(const hkTrackerScanSnapshot::Block*, const hkTrackerScanSnapshot::Block*);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<const hkTrackerScanSnapshot::Block*, CmpFn>(const hkTrackerScanSnapshot::Block** pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) const hkTrackerScanSnapshot::Block* str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                const hkTrackerScanSnapshot::Block* zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkTrackerScanSnapshot_Block_hkBool_hkTrackerScanSnapshot_2

// @f4 0x141abb070
namespace ns_hkArray_hkTrackerScanSnapshot_Block_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141abb070)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_hkTrackerScanSnapshot_Block_hkContainerHeapAllocator_dtor

// @f4 0x141abb0d0
namespace ns_hkArray_hkTrackerScanSnapshot_Block_hkContainerHeapAllocator_dtor_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141abb0d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_hkTrackerScanSnapshot_Block_hkContainerHeapAllocator_dtor_2

// @f4 0x141abb150
namespace ns_hkPointerMap_dtor_hkTrackerScanSnapshot_Block_hkContainerHeapAllocator {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkTrackerScanSnapshot_Block_hkContainerHeapAllocator(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkTrackerScanSnapshot_Block_hkContainerHeapAllocator

// @f4 0x141abb180
namespace ns_hkRefPtr_hkTrackerLayoutCalculator_dtor {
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
}   // namespace ns_hkRefPtr_hkTrackerLayoutCalculator_dtor

// @f4 0x141abb1f0
namespace ns_hkTrackerScanSnapshot_operator_delete {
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

void hkTrackerScanSnapshot_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkTrackerScanSnapshot_operator_delete

// @f4 0x141abb240
namespace ns_hkTrackerScanSnapshot_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkTrackerScanSnapshot_dtor(void* self);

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
    hkTrackerScanSnapshot_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x158 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerScanSnapshot_scalar_deleting_dtor

// @f4 0x141abb2c0
namespace ns_hkArrayBase_hkTrackerScanSnapshot_Block_clearAndDeallocate {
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

void hkArrayBase_hkTrackerScanSnapshot_Block_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkTrackerScanSnapshot_Block_clearAndDeallocate

// @f4 0x141abb320
namespace ns_hkArrayBase_hkTrackerScanSnapshot_Block_clearAndDeallocate_2 {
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

void hkArrayBase_hkTrackerScanSnapshot_Block_clearAndDeallocate_2(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkTrackerScanSnapshot_Block_clearAndDeallocate_2

// @f4 0x141abb380
namespace ns_hkArrayBase_hkTrackerScanSnapshot_Block_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkTrackerScanSnapshot { struct Block; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141abb380
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkTrackerScanSnapshot::Block*>::_pushBack(hkMemoryAllocator& alloc, hkTrackerScanSnapshot::Block* const& t);
}   // namespace ns_hkArrayBase_hkTrackerScanSnapshot_Block_pushBack

// @f4 0x141abb3d0
namespace ns_hkArrayBase_hkTrackerScanSnapshot_Block_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkTrackerScanSnapshot_Block_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkTrackerScanSnapshot_Block_reserve

// @f4 0x141abb420
namespace ns_hkArrayBase_hkTrackerScanSnapshot_Block_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141abb420
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkTrackerScanSnapshot_Block_setSize

// @f4 0x141abb4d0
namespace ns_hkArray_clearAndDeallocate_hkTrackerScanSnapshot {
// src: PC_PDB_2019 0x140060630 (twin 0x141abb4d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_hkTrackerScanSnapshot

// @f4 0x141abb530
namespace ns_hkArray_clearAndDeallocate_hkTrackerScanSnapshot_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141abb530)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_hkTrackerScanSnapshot_2

// @f4 0x141abb630
namespace ns_hkArray_hkTrackerScanSnapshot_Block_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkTrackerScanSnapshot_Block_hkContainerHeapAllocator_pushBack

// @f4 0x141abb690
namespace ns_hkArray_hkTrackerScanSnapshot_Block_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141abb690
template <>
void hkArray<Elem, LocalAlloc>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkTrackerScanSnapshot_Block_hkContainerHeapAllocator_setSize
