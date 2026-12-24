// Functions of Havok/behavior/behavior/statemachine/hkbStateMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1418a3090
namespace ns_hkArrayBase_hkbEventProperty_clear {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class hkbEventProperty {
public:
    uint8_t pad00[0x8];  // src: reasoned (the pointer's offset)
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbEventProperty>::clear()
{
    hkbEventProperty* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkbEventProperty();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkbEventProperty_clear

// @f4 0x1418a3180
namespace ns_hkArray_clearAndDeallocate_hkbStateMachine {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_hkbStateMachine();
};

void BufferStub::hkArray_clearAndDeallocate_hkbStateMachine()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbStateMachine

// @f4 0x1418a31e0
namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_clearAndDeallocate {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkbBindable_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkbBindable_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418a3240
namespace ns_hkArray_clearAndDeallocate_hkbStateMachine_2 {
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ListArray {
    Item* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkbStateMachine_ActiveTransitionInfo_dtor(Item* item);

void hkArray_clearAndDeallocate_hkbStateMachine_2(ListArray* array)
{
    Item* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index)
        hkbStateMachine_ActiveTransitionInfo_dtor(&items[index]);

    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0) {
        MemoryAllocator* allocator = reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, (capacity & 0x3fffffff) * 40);
    }
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbStateMachine_2

// @f4 0x1418a32c0
namespace ns_hkArray_clearAndDeallocate_hkbStateMachine_3 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hkbStateMachine_3(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 24);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbStateMachine_3

// @f4 0x1418a3320
namespace ns_hkArray_clearAndDeallocate_hkbStateMachine_4 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hkbStateMachine_4(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 6);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbStateMachine_4

// @f4 0x1418a3380
namespace ns_hkArray_clearAndDeallocate_hkbStateMachine_5 {
struct _1418a3380_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _1418a3380_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1418a3380_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1418a3380_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x48);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbStateMachine_5

// @f4 0x1418a33e0
namespace ns_hkArray_hkbEventProperty_hkContainerHeapAllocator_clearAndDeallocate {
typedef volatile long hkAtomicCount;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v01();
    virtual void v02();
    virtual void deleteThisReferencedObject();

    __forceinline void removeReference() {
        if (memSize != 0) {
            long old, next;
            do {
                old = memSizeAndRefCount;
                next = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, old) != old);
            if (static_cast<uint16_t>(next) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        hkAtomicCount memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

template<class T> struct hkRefPtr {
    __forceinline ~hkRefPtr() {
        if (object) {
            object->removeReference();
        }
        object = 0;
    }

    T* object;
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* memory, int32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct NamedRef {
    uint64_t name;
    hkRefPtr<hkReferencedObject> ref;
};

template<class T> __forceinline void destructElements(T* elements, int32_t count) {
    for (int64_t i = count - 1; i >= 0; --i) {
        elements[i].~T();
    }
}

struct NamedRefArray {
    void hkArray_hkbEventProperty_hkContainerHeapAllocator_clearAndDeallocate();

    NamedRef* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// src: Havok hkArray<T>::clearAndDeallocate
void NamedRefArray::hkArray_hkbEventProperty_hkContainerHeapAllocator_clearAndDeallocate() {
    destructElements(data, size);
    size = 0;
    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(NamedRef)));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkbEventProperty_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418a34e0
namespace ns_hkArrayBase_hkbStateListener_copyFromArray {
struct Allocator;struct Vtable {void* slots[3];void* (*Allocate)(Allocator*,int&);void (*Free)(Allocator*,void*,int);};struct Allocator{Vtable* vtable;void* Allocate(int& n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};
struct Array{unsigned long long* data;int count,capacity;Array& hkArrayBase_hkbStateListener_copyFromArray(Allocator&,const Array&);};
Array& Array::hkArrayBase_hkbStateListener_copyFromArray(Allocator& allocator,const Array& other){
 int cap=capacity&0x3fffffff;
 if(cap<other.count){if(capacity>=0)allocator.Free(data,cap*8);int bytes=other.count*8;data=(unsigned long long*)allocator.Allocate(bytes);capacity=bytes/8;}
 int n=other.count;count=n;
 unsigned long long* destination=data;const unsigned long long* source=other.data;
 for(int i=0;i<n;++i)destination[i]=source[i];
 return *this;
}
}   // namespace ns_hkArrayBase_hkbStateListener_copyFromArray

// @f4 0x1418a35a0
namespace ns_hkbStateMachine_createTransitionEffect {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbNodeInternalStateInfo;
class hkbStateMachine;
class hkbTransitionEffect;
class hkbVariableBindingSet;
struct hkbNodeChildInfo;
struct hkbSyncVariableSetup;

class hkbCharacter : public hkReferencedObject
{
public:
    char m_characterData[0x70];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph* getBehavior() const
    {
        hkbBehaviorGraph* behavior = m_behavior;
        if (!behavior) {
            behavior = m_character->m_behaviorGraph;
        }
        return behavior;
    }

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph, bool copyAll);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
};

class hkbNode : public hkbBindable
{
public:
    struct ChildrenInfo;

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timestep);
    virtual void updateInternal(const hkbContext& context, float timestep);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, ChildrenInfo& children);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& error) const;
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& state,
                                      hkPointerMap<short, const hkbNodeInternalStateInfo*>& nodeStates);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& graph) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& state) const;
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual void setInternalState(const hkReferencedObject& state);
    virtual void getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const;
    virtual void getChildrenInternal(int flags, ChildrenInfo& children);
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool>& variables) const;

    char m_nodeData[0x28];
    unsigned short m_id;
};

class hkbGenerator : public hkbNode
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** inputs, hkbGeneratorOutput& output,
                          float timeOffset) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext& context);
    virtual void setLocalTime(const hkbContext& context, float time);
    virtual void startEcho(const hkbContext& context, float duration);
    virtual void preUpdate(const hkbContext& context, float timestep);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo>& children, const hkbContext& context);
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    virtual bool isDone();
    virtual float getTimeRemaining() const;
    virtual float getDuration() const;
    virtual void setParentStateMachine(const hkbContext& context, const hkbStateMachine& parent);
    virtual void computePatchedBindings(const hkbContext& context, const hkbBehaviorGraph& graph);
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct TransitionInfoReference
    {
        short m_fromStateIndex;
        short m_transitionIndex;
        short m_stateMachineId;
    };

    class TransitionInfo
    {
    public:
        char m_intervals[0x20];
        hkbTransitionEffect* m_transition;
        char m_transitionData[0x20];
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    class StateInfo : public hkReferencedObject
    {
    public:
        char m_stateData[0x40];
        hkRefPtr<TransitionInfoArray> m_transitions;
    };

    TransitionInfo* getTransitionInfo(const hkbBehaviorGraph& graph, const TransitionInfoReference& reference) const;
    hkbTransitionEffect* createTransitionEffect(const hkbContext& context, const TransitionInfoReference& reference) const;

    char m_stateMachineData[0x88];
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    struct StateMachineInfo
    {
        const hkbStateMachine* m_stateMachine;
        const hkbBehaviorGraph* m_behavior;
        char m_stateMachineData[0x20];
    };

    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo> m_stateMachineInfos;
        char m_globalTransitionState[0x10];
        hkPointerMap<const hkbNode*, int> m_nodeToStateMachineIndex;
        char m_stateMachineIdState[0x10];
        hkPointerMap<hkUlong, hkbStateMachine*> m_idToStateMachine;
    };

    hkbNode* getNodeTemplate(const hkbNode* node) const;
    unsigned short getUniqueIdForTransitionEffect();

    char m_graphData[0xa0];
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
};

__forceinline hkbStateMachine::TransitionInfo* hkbStateMachine::getTransitionInfo(
    const hkbBehaviorGraph& graph, const TransitionInfoReference& reference) const
{
    if (reference.m_fromStateIndex == -1) {
        const hkbStateMachine* machine = reference.m_stateMachineId == -1 ? this :
            graph.m_globalTransitionData->m_idToStateMachine.getWithDefault(
                static_cast<unsigned short>(reference.m_stateMachineId), 0);
        return &machine->m_wildcardTransitions->m_transitions.begin()[reference.m_transitionIndex];
    }
    return &m_states[reference.m_fromStateIndex]->m_transitions->m_transitions.begin()[reference.m_transitionIndex];
}

// src: PC_PDB_2019 0x1418a35a0
hkbTransitionEffect* hkbStateMachine::createTransitionEffect(const hkbContext& context,
                                                             const TransitionInfoReference& reference) const
{
    hkbBehaviorGraph& graph = *context.getBehavior();
    hkbTransitionEffect* effect = static_cast<hkbTransitionEffect*>(getTransitionInfo(graph, reference)->m_transition->cloneNode(graph));
    effect->setParentStateMachine(context, *this);
    if (reference.m_stateMachineId != -1 && effect->m_variableBindingSet) {
        const hkbNode* parentTemplate = graph.getNodeTemplate(this);
        int parentIndex = graph.m_globalTransitionData->m_nodeToStateMachineIndex.getWithDefault(parentTemplate, -1);
        const hkbBehaviorGraph* parentGraph = graph.m_globalTransitionData->m_stateMachineInfos[parentIndex].m_behavior;
        const hkbStateMachine* source = graph.m_globalTransitionData->m_idToStateMachine.getWithDefault(
            static_cast<unsigned short>(reference.m_stateMachineId), 0);
        int transitionIndex = graph.m_globalTransitionData->m_nodeToStateMachineIndex.getWithDefault(source, -1);
        const hkbBehaviorGraph* sourceGraph = graph.m_globalTransitionData->m_stateMachineInfos[transitionIndex].m_behavior;
        if (sourceGraph != parentGraph) {
            effect->computePatchedBindings(context, *sourceGraph);
        }
    }
    effect->addReference();
    effect->m_id = graph.getUniqueIdForTransitionEffect();
    return effect;
}
}   // namespace ns_hkbStateMachine_createTransitionEffect

// @f4 0x1418a3770
namespace ns_hkbEventQueue_enqueueWithInternalId_hkbEventProperty_hkbNode_hkbSymbolIdMap {
extern "C" void hkQueue_hkbEvent_enqueue(void* self, void* value);

struct hkbEventQueue_enqueueWithInternalId_hkbEventProperty_hkbNode_hkbSymbolIdMap_Value {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
};

struct hkbEventQueue_enqueueWithInternalId_hkbEventProperty_hkbNode_hkbSymbolIdMap_VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t (*func20)(void* self, uint32_t value);
};

struct hkbEventQueue_enqueueWithInternalId_hkbEventProperty_hkbNode_hkbSymbolIdMap_Obj {
    hkbEventQueue_enqueueWithInternalId_hkbEventProperty_hkbNode_hkbSymbolIdMap_VTable* vtable;
};

extern "C" void hkbEventQueue_enqueueWithInternalId_hkbEventProperty_hkbNode_hkbSymbolIdMap(void* self, hkbEventQueue_enqueueWithInternalId_hkbEventProperty_hkbNode_hkbSymbolIdMap_Value* value, void* arg3, hkbEventQueue_enqueueWithInternalId_hkbEventProperty_hkbNode_hkbSymbolIdMap_Obj* obj)
{
    uint32_t v0 = value->unk00;
    uint64_t v8 = value->unk08;
    uint8_t local[0x18];
    *reinterpret_cast<void**>(local + 0x10) = arg3;
    *reinterpret_cast<uint32_t*>(local + 0x00) = v0;
    *reinterpret_cast<uint64_t*>(local + 0x08) = v8;
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(local + 0x00) = obj->vtable->func20(obj, v0);
    }
    hkQueue_hkbEvent_enqueue(self, local);
}
}   // namespace ns_hkbEventQueue_enqueueWithInternalId_hkbEventProperty_hkbNode_hkbSymbolIdMap

// @f4 0x1418a37c0
namespace ns_hkArray_expandOne_hkbStateMachine {
struct Element
{
    Element() throw() : a(-2), b(-1), c(-1), d(-2), e(-1), f(-1) {}
    int16_t a, b, c, d, e, f;
    char pad0c[4];
};

struct Array
{
    Element* data;        // 0x00
    int size;                       // 0x08
    uint32_t capacityAndFlags;      // 0x0c

    Element* hkArray_expandOne_hkbStateMachine();
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(const void* allocator, Array* array, uint32_t itemSize);

Element* Array::hkArray_expandOne_hkbStateMachine()
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(Element));
    new (&data[size]) Element();
    return &data[size++];
}
}   // namespace ns_hkArray_expandOne_hkbStateMachine

// @f4 0x1418a3830
namespace ns_hkArray_expandOne_hkbStateMachine_2 {
// hkArray<6-byte element>::expandOne: grows the array when full, default-constructs a new element at the end
// (-2, -1, -1) and returns it.

struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Element6
{
	Element6() : unk00(-2), unk02(-1), unk04(-1) {}

	int16_t unk00;  // 00
	int16_t unk02;  // 02
	int16_t unk04;  // 04
};

struct hkArray6
{
	Element6* hkArray_expandOne_hkbStateMachine_2();

	Element6* data;            // 00
	int32_t size;              // 08
	int32_t capacityAndFlags;  // 0C
};

void hkArrayUtil_reserveMore(hkContainerHeapAllocator* a_allocator, hkArray6* a_array, int32_t a_elementSize);

Element6* hkArray6::hkArray_expandOne_hkbStateMachine_2()
{
	if (size == (capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(Element6));
	new (&data[size]) Element6();
	return &data[size++];
}
}   // namespace ns_hkArray_expandOne_hkbStateMachine_2

// @f4 0x1418a38a0
namespace ns_hkbBehaviorGraph_getBehaviorTemplateFromStateMachineTemplate {
uint64_t hkMapBase_getWithDefault_u_int64_u_int64(uint64_t, uint64_t, uint64_t);

uint64_t hkbBehaviorGraph_getBehaviorTemplateFromStateMachineTemplate(int64_t argument1,uint64_t argument2)

{
  int value1;

  value1 = (int)(hkMapBase_getWithDefault_u_int64_u_int64((uint64_t)(*(int64_t *)(argument1 + 0xe8) + 0x30),(uint64_t)(argument2),(uint64_t)(0xffffffffffffffff)));
  return *(uint64_t *)
          (*(int64_t *)(*(int64_t *)(argument1 + 0xe8) + 0x10) + 8 + (int64_t)value1 * 0x30);
}
}   // namespace ns_hkbBehaviorGraph_getBehaviorTemplateFromStateMachineTemplate

// @f4 0x1418a3c10
namespace ns_hkArray_hkbStateMachine_StateInfo_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkbStateMachine_StateInfo_hkContainerHeapAllocator_pushBack

// @f4 0x1418a3c70
namespace ns_hkArray_pushBack_hkbStateMachine_ProspectiveTransitionInfo {
// hkArray_pushBack_hkbStateMachine_ProspectiveTransitionInfo: appends a 16-byte record to a growable array, growing it through the array
// allocator when it is full.

struct ArrayAllocator
{
    unsigned char pad00[0x8];
};

extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct Record16
{
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
};

struct RecordArray
{
    void hkArray_pushBack_hkbStateMachine_ProspectiveTransitionInfo(const Record16& a_value);

    Record16* data;
    int size;
    unsigned int capacity;
};

void hkArrayUtil_reserveMore(ArrayAllocator* a_allocator, RecordArray* a_array, unsigned int a_elementSize);

void RecordArray::hkArray_pushBack_hkbStateMachine_ProspectiveTransitionInfo(const Record16& a_value)
{
    if (size == static_cast<int>(capacity & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x10);
    }
    new (data + size) Record16(a_value);
    ++size;
}
}   // namespace ns_hkArray_pushBack_hkbStateMachine_ProspectiveTransitionInfo

// @f4 0x1418a3ce0
namespace ns_hkArray_hkbStateMachine_TransitionInfo_hkContainerHeapAllocator_pushBack {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;struct Element{void* field0;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;Element(const Element& e){field0=e.field0;field08=e.field08;field10=e.field10;field18=e.field18;field20=e.field20;field28=e.field28;field30=e.field30;field38=e.field38;field40=e.field40;}};struct Array;void hkArrayUtil_reserveMore(Allocator*,Array*,int);struct Array{Element* data;int count,capacity;void hkArray_hkbStateMachine_TransitionInfo_hkContainerHeapAllocator_pushBack(const Element&);};void Array::hkArray_hkbStateMachine_TransitionInfo_hkContainerHeapAllocator_pushBack(const Element& e){if(count==(capacity&0x3fffffff))hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc,this,72);new(data+count)Element(e);++count;}
}   // namespace ns_hkArray_hkbStateMachine_TransitionInfo_hkContainerHeapAllocator_pushBack

// @f4 0x1418a3d80
namespace ns_hkArray_hkbEventProperty_hkContainerHeapAllocator_pushBack {
extern char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void*, void*, int);

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m_memSizeAndRefCount;
};

struct hkRefPtr
{
    hkReferencedObject* m_pntr;
};

struct hkbEventBase
{
    int m_id;
    hkRefPtr m_payload;
};

struct hkbEventProperty : hkbEventBase
{
};

struct hkArrayBase
{
    hkbEventProperty* m_data;
    int m_size;
    int m_capacityAndFlags;
};

static inline void HkAddReference(hkReferencedObject* p)
{
    if (((p->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&p->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(hkReferencedObject* p)
{
    if (((p->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&p->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            p->vf3();
        }
    }
}

// src: PC_PDB_2019 0x1418a3d80
void hkArray_hkbEventProperty_hkContainerHeapAllocator_pushBack(hkArrayBase* arr, const hkbEventProperty& e)
{
    int capacity = arr->m_capacityAndFlags & 0x3fffffff;
    if (arr->m_size == capacity)
    {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, arr, 16);
    }
    hkbEventProperty* dst = arr->m_data + (int64_t)arr->m_size;
    if (dst != 0)
    {
        int id = e.m_id;
        dst->m_payload.m_pntr = 0;
        dst->m_id = id;
        hkReferencedObject* payload = e.m_payload.m_pntr;
        if (payload != 0)
        {
            HkAddReference(payload);
        }
        if (dst->m_payload.m_pntr != 0)
        {
            HkRemoveReference(dst->m_payload.m_pntr);
        }
        dst->m_payload.m_pntr = payload;
    }
    arr->m_size++;
}
}   // namespace ns_hkArray_hkbEventProperty_hkContainerHeapAllocator_pushBack

// @f4 0x1418a3f90
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_removeAtAndCopy {
// src: PC_PDB_2019 0x1418a3f90

#define HK_FORCE_INLINE __forceinline

typedef unsigned long long hkUint64;

namespace hkMemUtil {
    // Copies nbytes forward in 8-byte units (source and destination may overlap when dst < src).
    HK_FORCE_INLINE void memCpy8(void* dst, const void* src, int nbytes) {
        hkUint64* d = static_cast<hkUint64*>(dst);
        const hkUint64* s = static_cast<const hkUint64*>(src);
        for (int i = 0, j = 0; i < nbytes; i += sizeof(hkUint64), ++j) {
            d[j] = s[j];
        }
    }
}

class hkbStateMachine {
public:
    struct ActiveTransitionInfo {
        ~ActiveTransitionInfo();

        void* m_transitionEffect;
        void* m_transitionEffectInternalStateInfo;
        void* m_transitionInfoReference;
        void* m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
    };
};

template <class T>
class hkArrayBase {
public:
    void removeAtAndCopy(int index);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys the element at index and shifts the following elements down one place, keeping their order.
template <>
void hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::removeAtAndCopy(int index) {
    (m_data + index)->~ActiveTransitionInfo();
    m_size--;
    hkMemUtil::memCpy8(m_data + index, m_data + index + 1, (m_size - index) * sizeof(hkbStateMachine::ActiveTransitionInfo));
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_removeAtAndCopy
#pragma pop_macro("HK_FORCE_INLINE")
