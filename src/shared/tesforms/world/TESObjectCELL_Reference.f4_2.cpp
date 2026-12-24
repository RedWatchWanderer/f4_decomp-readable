// Functions of shared/tesforms/world/TESObjectCELL_Reference in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1403e7710
namespace ns_QueuedCellAttachManager_dtor {
class TESObjectREFR;

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class H>
class BSPointerHandle {
public:
    uint32_t value;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

struct BSTScatterTableDefaultKVStorage {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        RefHandle,
        uint32_t,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<RefHandle>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<RefHandle, uint32_t, BSTScatterTableDefaultKVStorage>
        >,
        8
    >
> MapBase;

struct Map : public MapBase {
    ~Map() {}
};

extern "C" void BSTArray_Clear_QueuedNodeAttaches(void*, bool);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" void BSTArrayBase_dtor(void*);

extern uint64_t BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ~ArrWrap() {
        BSTArray_Clear_QueuedNodeAttaches(this, true);
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }
};

struct SingletonBase {
    ~SingletonBase() {
        BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager = 0;
    }
};

struct RefTracker : public SingletonBase {
    uint64_t pad00;
    ArrWrap arr;
    uint8_t pad20[8];
    Map map;

    ~RefTracker();
};

RefTracker::~RefTracker() {}
}   // namespace ns_QueuedCellAttachManager_dtor

// @f4 0x1403e8980
namespace ns_BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Destroy {
class TESObjectREFR;

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class H>
class BSPointerHandle {
public:
    uint32_t value;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

struct BSTScatterTableDefaultKVStorage {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        RefHandle,
        uint32_t,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<RefHandle>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<RefHandle, uint32_t, BSTScatterTableDefaultKVStorage>
        >,
        8
    >
> MapBase;

struct Map : public MapBase {
    ~Map() {}
};

extern "C" void BSTArray_Clear_QueuedNodeAttaches(void*, bool);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" void BSTArrayBase_dtor(void*);

extern uint64_t BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ~ArrWrap() {
        BSTArray_Clear_QueuedNodeAttaches(this, true);
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }
};

struct SingletonBase {
    ~SingletonBase() {
        BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager = 0;
    }
};

struct RefTracker2 : public SingletonBase {
    uint64_t pad00;
    ArrWrap arr;
    uint8_t pad20[8];
    Map map;

    ~RefTracker2();
};

RefTracker2::~RefTracker2() {}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Destroy
