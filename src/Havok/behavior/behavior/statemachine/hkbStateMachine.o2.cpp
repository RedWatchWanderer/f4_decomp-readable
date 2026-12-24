// Functions of Havok/behavior/behavior/statemachine/hkbStateMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>

// @f4 0x14189c060
namespace ns_hkbStateMachine_isThereNextClosestStateId {
// src: PC_PDB_2019 0x14189c060
// Minimal stand-ins for the state machine and its state records.
struct hkbStateMachineStateInfo {
    char reserved[0x68];
    int m_stateId;
};

class hkbStateMachine {
public:
    char reserved0[0xb4];
    int m_transitionToNextLowerStateEventId;
    char reserved1[8];
    int m_currentStateId;
    bool m_wrapAroundStateId;
    char reserved2[0xb];
    hkbStateMachineStateInfo** m_states;
    int m_numStates;

private:
    bool isThereNextClosestStateId(int stateId, int eventId, int& nextClosestStateId);
};

bool hkbStateMachine::isThereNextClosestStateId(int stateId, int eventId, int& nextClosestStateId)
{
    int minStateId = m_states[0]->m_stateId;
    int maxStateId = minStateId;
    nextClosestStateId = m_currentStateId;

    const bool goToHigher = (m_transitionToNextLowerStateEventId != eventId);

    for (int i = 0; i < m_numStates; ++i)
    {
        const int candidateId = m_states[i]->m_stateId;
        if (candidateId < minStateId) minStateId = candidateId;
        if (candidateId > maxStateId) maxStateId = candidateId;

        if (goToHigher)
        {
            if (candidateId < m_currentStateId &&
                (m_currentStateId == nextClosestStateId || candidateId > nextClosestStateId))
            {
                nextClosestStateId = candidateId;
            }
        }
        else
        {
            if (candidateId > m_currentStateId &&
                (m_currentStateId == nextClosestStateId || candidateId < nextClosestStateId))
            {
                nextClosestStateId = candidateId;
            }
        }
    }

    if (m_currentStateId == nextClosestStateId)
    {
        nextClosestStateId = goToHigher ? maxStateId : minStateId;
    }

    if (m_wrapAroundStateId)
        return true;

    if (!goToHigher)
    {
        if (nextClosestStateId > m_currentStateId)
            return true;
    }
    else if (nextClosestStateId < m_currentStateId)
    {
        return true;
    }
    return false;
}
}   // namespace ns_hkbStateMachine_isThereNextClosestStateId

// @f4 0x14189c170
namespace ns_hkbStateMachine_canTransition {
template <class K>
struct hkMapOperations {};

template <class K, class V, class Ops = hkMapOperations<K> >
class hkMapBase {
public:
    V getWithDefault(K key, V defaultValue) const;

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    const T& operator[](int index) const {
        return m_data[index];
    }
};

template <class K, class V>
class hkPointerMap {
public:
    V getWithDefault(K key, V defaultValue) const {
        return reinterpret_cast<V>(m_map.getWithDefault(static_cast<uint64_t>(key), reinterpret_cast<uint64_t>(defaultValue)));
    }

    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> > m_map;
};

class hkbStateMachine;

struct hkbBehaviorGraphGlobalTransitionData {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38, f40, f48;
    hkPointerMap<uint16_t, hkbStateMachine*> m_stateMachineIdToTemplateMap;
};

class hkbBehaviorGraph {
public:
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98, fA0, fA8, fB0, fB8;
    uint64_t fC0, fC8, fD0, fD8, fE0;
    hkbBehaviorGraphGlobalTransitionData* m_globalTransitionData;
};

class hkbStateMachine {
public:
    struct TransitionInfoReference {
        int16_t m_fromStateIndex;
        int16_t m_transitionIndex;
        int16_t m_stateMachineId;
    };

    struct TransitionInfo {
        uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
        uint16_t m_eventId;
        int16_t m_flags;
        uint32_t m_pad44;
    };

    struct TransitionInfoArray {
        uint64_t f00;
        uint64_t f08;
        hkArray<TransitionInfo> m_transitions;
    };

    struct StateInfo {
        uint64_t f00, f08, f10, f18, f20, f28, f30, f38, f40, f48;
        TransitionInfoArray* m_transitions;
    };

    struct ActiveTransitionInfo {
        uint64_t f00;
        uint64_t f08;
        TransitionInfoReference m_transitionInfoReference;
        uint16_t m_pad16;
        uint64_t f18;
        uint64_t f20;
    };

    struct DelayedTransitionInfo {
        TransitionInfoReference m_delayedTransition;
        uint16_t m_pad06;
        uint64_t f08;
        uint64_t f10;
    };

    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98, fA0, fA8, fB0, fB8;
    uint64_t fC0, fC8;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    void* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<uint8_t> m_transitionFlags;
    hkArray<uint8_t> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;

private:
    bool canTransition(const hkbBehaviorGraph& rootBehavior) const;
};

// src: PC_PDB_2019 0x14189c170
bool hkbStateMachine::canTransition(const hkbBehaviorGraph& rootBehavior) const {
    const ActiveTransitionInfo* active =
        (m_activeTransitions.m_size > 0) ? &m_activeTransitions[m_activeTransitions.m_size - 1] : 0;
    bool canTrans = (active == 0) ||
        ((((active->m_transitionInfoReference.m_fromStateIndex == -1)
            ? &((active->m_transitionInfoReference.m_stateMachineId == -1)
                ? this
                : rootBehavior.m_globalTransitionData->m_stateMachineIdToTemplateMap.getWithDefault(
                      static_cast<uint16_t>(active->m_transitionInfoReference.m_stateMachineId), 0))
                   ->m_wildcardTransitions->m_transitions[active->m_transitionInfoReference.m_transitionIndex]
            : &m_states[active->m_transitionInfoReference.m_fromStateIndex]
                   ->m_transitions->m_transitions[active->m_transitionInfoReference.m_transitionIndex])->m_flags & 4) == 0);

    for (int i = 0; i < m_delayedTransitions.m_size; ++i) {
        const TransitionInfoReference& ref = m_delayedTransitions[i].m_delayedTransition;
        const TransitionInfo* info;
        if (ref.m_fromStateIndex == -1) {
            const hkbStateMachine* sm = (ref.m_stateMachineId == -1)
                ? this
                : rootBehavior.m_globalTransitionData->m_stateMachineIdToTemplateMap.getWithDefault(
                      static_cast<uint16_t>(ref.m_stateMachineId), 0);
            info = &sm->m_wildcardTransitions->m_transitions[ref.m_transitionIndex];
        } else {
            info = &m_states[ref.m_fromStateIndex]->m_transitions->m_transitions[ref.m_transitionIndex];
        }
        canTrans &= ((info->m_flags & 8) == 0);
    }

    return canTrans;
}
}   // namespace ns_hkbStateMachine_canTransition

// @f4 0x1418a2000
namespace ns_hkRefPtr_hkbStateMachine_EventPropertyArray_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418a2000)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbStateMachine_EventPropertyArray_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbStateMachine_EventPropertyArray_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbStateMachine_EventPropertyArray_operator_assign

// @f4 0x1418a20a0
namespace ns_hkRefPtr_hkbStateMachine_TransitionInfoArray_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418a20a0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbStateMachine_TransitionInfoArray_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbStateMachine_TransitionInfoArray_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbStateMachine_TransitionInfoArray_operator_assign

// @f4 0x1418a2140
namespace ns_hkRefPtr_hkbCustomIdSelector_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418a2140)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbCustomIdSelector_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbCustomIdSelector_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbCustomIdSelector_operator_assign

// @f4 0x1418a22c0
namespace ns_hkbStateMachine_EventPropertyArray_scalar_deleting_dtor {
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

extern void hkbStateMachine_EventPropertyArray_dtor(hkReferencedObject* self);

void* hkbStateMachine_EventPropertyArray_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbStateMachine_EventPropertyArray_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkbStateMachine_EventPropertyArray_scalar_deleting_dtor

// @f4 0x1418a2320
namespace ns_hkbStateMachine_StateInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbStateMachine_StateInfo_dtor(void* self);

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
    hkbStateMachine_StateInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x78 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbStateMachine_StateInfo_scalar_deleting_dtor

// @f4 0x1418a2380
namespace ns_hkbStateMachine_TransitionInfoArray_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbStateMachine_TransitionInfoArray_dtor(void* self);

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
    hkbStateMachine_TransitionInfoArray_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbStateMachine_TransitionInfoArray_scalar_deleting_dtor

// @f4 0x1418a23e0
namespace ns_hkbBindable_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBindable_dtor(void* self);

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
    hkbBindable_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBindable_scalar_deleting_dtor

// @f4 0x1418a2440
namespace ns_hkbEventProperty_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkbEventPayload : public hkReferencedObject
{
};

// src: Havok (hkbEventBase / hkbEventProperty)
class hkbEventBase
{
public:
    int m_id;                              // 00
    hkRefPtr<hkbEventPayload> m_payload;   // 08
};

// src: PC_PDB_2019 (hkbEventProperty)
class hkbEventProperty : public hkbEventBase
{
public:
    static void operator delete(void* p, size_t numBytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes);
    }

    hkbEventProperty* ScalarDeletingDestructor(unsigned int flags);
};

// src: PC_PDB_2019 0x1418a2440 (scalar deleting destructor)
hkbEventProperty* hkbEventProperty::ScalarDeletingDestructor(unsigned int flags)
{
    this->hkbEventProperty::~hkbEventProperty();
    if (flags & 1)
        operator delete(this, sizeof(hkbEventProperty));
    return this;
}
}   // namespace ns_hkbEventProperty_scalar_deleting_dtor

// @f4 0x1418a24d0
namespace ns_hkbStateMachine_scalar_deleting_dtor {
// Destructor and deletion of one state machine: it is released and its
// block returned to the thread's scrap memory.

// Windows thread-local storage, and the slot the engine's thread state lives in.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;

// Memory router the engine allocates and frees through.
class hkMemoryRouter
{
public:
    virtual ~hkMemoryRouter();
    virtual void* Allocate(int numBytes);
    virtual void Deallocate(void* p, int numBytes);
};

// Header every reference-counted Havok object carries.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    short m_referenceCount;            // 0x08
    unsigned short m_memSizeAndFlags;  // 0x0a
};

class hkbStateMachine : public hkReferencedObject
{
public:
    virtual ~hkbStateMachine();

    // Block size the allocator reserves for one state machine.
    static const unsigned int kBlockSize = 328;
};

// src: PC_PDB_2019 0x1418a24d0
void* hkbStateMachine_scalar_deleting_dtor(hkbStateMachine* pThis, unsigned int flags)
{
    pThis->hkbStateMachine::~hkbStateMachine();

    if (flags & 1)
    {
        unsigned int size = hkbStateMachine::kBlockSize;
        if (pThis->m_memSizeAndFlags != 0xffff)
            size = pThis->m_memSizeAndFlags;

        void* pThreadState = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryRouter* pRouter = *(hkMemoryRouter**)((char*)pThreadState + 0x58);
        pRouter->Deallocate(pThis, size);
    }
    return pThis;
}
}   // namespace ns_hkbStateMachine_scalar_deleting_dtor

// @f4 0x1418a2580
namespace ns_hkArrayBase_hkbStateMachine_StateInfo_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkbStateMachine_StateInfo_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkbStateMachine_StateInfo_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_StateInfo_clearAndDeallocate

// @f4 0x1418a25e0
namespace ns_hkArrayBase_hkbBindable_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkbBindable_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkbBindable_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkbBindable_clearAndDeallocate

// @f4 0x1418a2640
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

struct Element { char data[0x28]; };

void hkbStateMachine_ActiveTransitionInfo_dtor(Element* e);

struct hkArray {
    Element* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_hkbStateMachine_ActiveTransitionInfo_clearAndDeallocate(hkMemoryAllocator* allocator);
};

void hkArray::hkArrayBase_hkbStateMachine_ActiveTransitionInfo_clearAndDeallocate(hkMemoryAllocator* allocator) {
    Element* base = data;
    for (int i = size - 1; i >= 0; --i)
        hkbStateMachine_ActiveTransitionInfo_dtor(&base[i]);
    size = 0;
    if (capacityAndFlags >= 0)
        allocator->BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element));
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_clearAndDeallocate

// @f4 0x1418a26d0
namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 24-byte array element; its fields are not used here.
struct hkArrayElement {
    void* first;
    void* second;
    void* third;
};

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::_clearAndDeallocate for a 24-byte element)
void hkArray_ClearAndDeallocate(hkArray<hkArrayElement>* array, hkMemoryAllocator& alloc)
{
    array->_clearAndDeallocate(alloc);
}
}   // namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_clearAndDeallocate

// @f4 0x1418a2720
namespace ns_hkArrayBase_hkbStateMachine_TransitionInfoReference_clearAndDeallocate {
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

// src: RTTI (class key)
class hkbStateMachine {
public:
    // class key unknown (no RTTI)
    struct TransitionInfoReference {
        uint8_t data[0x6];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbStateMachine::TransitionInfoReference>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbStateMachine::TransitionInfoReference)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_TransitionInfoReference_clearAndDeallocate

// @f4 0x1418a2770
namespace ns_hkArrayBase_hkbStateMachine_TransitionInfo_clearAndDeallocate {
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

// src: RTTI (class key)
class hkbStateMachine {
public:
    // class key unknown (no RTTI)
    struct TransitionInfo {
        uint8_t data[0x48];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbStateMachine::TransitionInfo>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbStateMachine::TransitionInfo)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_TransitionInfo_clearAndDeallocate

// @f4 0x1418a27c0
namespace ns_hkArrayBase_hkbEventProperty_clearAndDeallocate {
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

// Destroys every item and frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbEventProperty>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    hkbEventProperty* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkbEventProperty();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbEventProperty)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbEventProperty_clearAndDeallocate

// @f4 0x1418a28a0
namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_expandOne {
struct PackedPoint
{
    int16_t x;
    int16_t y;
    int16_t z;

    PackedPoint() : x(-2), y(-1), z(-1) {}
};

struct PackedBounds
{
    PackedPoint minimum;
    PackedPoint maximum;
    uint32_t key;
};

struct BoundsArray
{
    PackedBounds* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

struct HavokAllocator;
void hkArrayUtil_reserveMore(HavokAllocator* allocator, BoundsArray* array, int32_t elementSize);

PackedBounds* hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_expandOne(BoundsArray* array, HavokAllocator* allocator)
{
    if (array->size == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, sizeof(PackedBounds));

    new (array->entries + array->size) PackedBounds;
    return array->entries + array->size++;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_expandOne

// @f4 0x1418a2910
namespace ns_hkArrayBase_hkbStateMachine_TransitionInfoReference_expandOne {
// src: Havok (hkArrayBase<T>::_expandOne(alloc): grows the array when full (hkArrayUtil::_reserveMore, hkArrayUtil_reserveMore),
// default-constructs the new last element and returns it.

class hkMemoryAllocator;

// src: Havok (hkArrayUtil::_reserveMore)
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct Element
{
    Element() : kind(-2), first(-1), second(-1) {}

    int16_t kind;     // 00
    int16_t first;    // 02
    int16_t second;   // 04
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1418a2910
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil_reserveMore(alloc, this, sizeof(T));
        ::new ((void*)(m_data + m_size)) T();
        return m_data[m_size++];
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template class hkArrayBase1418a2910<Element>;
}   // namespace ns_hkArrayBase_hkbStateMachine_TransitionInfoReference_expandOne

// @f4 0x1418a2980
namespace ns_hkArrayBase_hkbStateMachine_StateInfo_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkbStateMachine_StateInfo_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkbStateMachine_StateInfo_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_StateInfo_pushBack

// @f4 0x1418a29d0
namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_pushBack {
// Havok memory allocator interface as the game links it (Havok 2014.1.0-r1).
// Only the virtuals the array utility uses; the reserve path forwards the allocator.
struct hkMemoryAllocator // src: reasoned
{
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// State machine types the queue is instantiated for.
struct hkbStateMachine // src: PDB 1.10.155
{
	// Identifies a transition by state index, transition index and state machine id.
	struct TransitionInfoReference
	{
		__int16 m_fromStateIndex;
		__int16 m_transitionIndex;
		__int16 m_stateMachineId;
	};

	// A transition the state machine is about to take, queued until it fires.
	struct ProspectiveTransitionInfo
	{
		TransitionInfoReference m_transitionInfoReference;
		TransitionInfoReference m_transitionInfoReferenceForTE;
		int m_toStateId;
	};
};

// Growable array of Havok objects: data pointer, live count, capacity with flag bits on top.
template <typename T>
struct hkArrayBase // src: PDB 1.10.155
{
	T* m_data;             // +0x00
	int m_size;            // +0x08
	int m_capacityAndFlags; // +0x0C, top two bits carry flags

	void _pushBack(hkMemoryAllocator* alloc, const T* t);
};

void hkArrayUtil_reserveMore(hkMemoryAllocator* alloc, const void** arrayData, int numBytesPerElem);

// Appends a prospective transition to the array, growing it when it is full.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator* alloc, const T* t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil_reserveMore(alloc, (const void**)&m_data, sizeof(T));

	T* dst = &m_data[m_size];
	if (dst != nullptr)
		*dst = *t;
	++m_size;
}

template void hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::_pushBack(
	hkMemoryAllocator* alloc, const hkbStateMachine::ProspectiveTransitionInfo* t);
}   // namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_pushBack

// @f4 0x1418a2a40
namespace ns_hkArrayBase_hkbStateMachine_TransitionInfo_pushBack {
// Reference: saved FNV hkaabbtreequeryutils.cpp pushBack. Target record has nine qword fields, exact stride72; concrete entry type unknown.
struct Entry {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
Entry(const Entry& other):field0(other.field0),field8(other.field8),field10(other.field10),field18(other.field18),field20(other.field20),field28(other.field28),field30(other.field30),field38(other.field38),field40(other.field40){}};
struct Heap;struct Array;extern void hkArrayUtil_reserveMore(Heap*,Array*,int);
struct Array {Entry* data;int count,capacity;void hkArrayBase_hkbStateMachine_TransitionInfo_pushBack(Heap&,const Entry&);};
void Array::hkArrayBase_hkbStateMachine_TransitionInfo_pushBack(Heap& heap,const Entry& entry){if(count==(capacity&0x3fffffff))hkArrayUtil_reserveMore(&heap,this,sizeof(Entry));::new(data+count)Entry(entry);++count;}
}   // namespace ns_hkArrayBase_hkbStateMachine_TransitionInfo_pushBack

// @f4 0x1418a2ae0
namespace ns_hkArrayBase_hkbEventProperty_pushBack {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

extern "C" void hkArrayUtil_reserveMore(void*, Object*, int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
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

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkArrayBase_hkbEventProperty_pushBack(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x10);
    }
    Object3* value7 = (Object3*)((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 << 4));
    if (value7 != 0)
    {
        int value3 = apArg3->m0;
        (&value7->m8)[0] = 0;
        (&value7->m0)[0] = value3;
        void* value5 = apArg3->m8;
        if (apArg3->m8 != 0)
        {
            void* value4 = apArg3->m8;
            HkAddReference(apArg3->m8);
            value5 = value4;
        }
        if (value7->m8 != 0)
        {
            HkRemoveReference(value7->m8);
        }
        value7->m8 = value5;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_hkbEventProperty_pushBack

// @f4 0x1418a2bb0
namespace ns_hkArrayBase_hkbStateListener_reserve {
// src: modding community (Havok hkResult)
struct hkResult_1418a2bb0
{
    hkResult_1418a2bb0(int32_t value) : result(value) {}

    int32_t result; // 0 for success
};

struct Allocator;

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
struct Array
{
    hkResult_1418a2bb0 hkArrayBase_hkbStateListener_reserve(Allocator* allocator, int32_t count);

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

// Reallocates the array's storage to the capacity, keeping its items.
hkResult_1418a2bb0 hkArrayUtil_reserve(Allocator* allocator, Array* array, int32_t capacity, int32_t itemSize);

// Makes room for count 8-byte items, at least doubling the capacity when it grows.
hkResult_1418a2bb0 Array::hkArrayBase_hkbStateListener_reserve(Allocator* allocator, int32_t count)
{
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    if (capacity < count)
    {
        int32_t doubled = capacity * 2;
        return hkArrayUtil_reserve(allocator, this, count < doubled ? doubled : count, 8);
    }
    return hkResult_1418a2bb0(0);
}
}   // namespace ns_hkArrayBase_hkbStateListener_reserve

// @f4 0x1418a2c00
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_reserve {
extern "C" void hkArrayUtil_reserve(void* self, void* a, void* b, uint32_t count, uint32_t itemSize);

struct Cls {
    uint8_t unk00[0xc];
    uint32_t flags;
};

extern "C" Cls* hkArrayBase_hkbStateMachine_ActiveTransitionInfo_reserve(Cls* self, uint32_t* out, void* src, uint32_t count)
{
    uint32_t cap = self->flags & 0x3FFFFFFF;
    if (static_cast<int32_t>(cap) < static_cast<int32_t>(count)) {
        uint32_t doubled = cap + cap;
        if (static_cast<int32_t>(count) < static_cast<int32_t>(doubled)) {
            count = doubled;
        }
        hkArrayUtil_reserve(out, src, self, count, 0x28);
        return reinterpret_cast<Cls*>(out);
    }
    *out = 0;
    return reinterpret_cast<Cls*>(out);
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_reserve

// @f4 0x1418a2c50
namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkbStateMachine_DelayedTransitionInfo_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_reserve

// @f4 0x1418a2ca0
namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_reserve

// @f4 0x1418a2cf0
namespace ns_hkArrayBase_unsigned_char_reserveExactly {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_unsigned_char_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, alloc, self, numElem, 1);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_unsigned_char_reserveExactly

// @f4 0x1418a2d40
namespace ns_hkArrayBase_hkbStateMachine_StateInfo_reserveExactly {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_hkbStateMachine_StateInfo_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, alloc, self, numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_StateInfo_reserveExactly

// @f4 0x1418a2d90
namespace ns_hkArrayBase_hkbStateListener_setSize {
class hkMemoryAllocator;

struct hkResult {
    int value;
};

struct HavokPointerArray {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult* hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* allocator, HavokPointerArray* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray(HavokPointerArray* array, hkMemoryAllocator* allocator, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult result;
        hkArrayUtil_reserve(&result, allocator, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace ns_hkArrayBase_hkbStateListener_setSize

// @f4 0x1418a2df0
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
struct Triple {short a,b,c;Triple():a(-2),b(-1),c(-1){} };
struct Element_hkbStateMachine_ActiveTransitionInfo_dtor {void* unknown;void* pointer;Triple first,second;char rest[12];Element_hkbStateMachine_ActiveTransitionInfo_dtor():pointer(0){}~Element_hkbStateMachine_ActiveTransitionInfo_dtor();};
struct Array_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize;void hkArrayUtil_reserve(int*,Allocator*,Array_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize*,int,int);
struct Array_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize {Element_hkbStateMachine_ActiveTransitionInfo_dtor* data;int count,capacity;void hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize(Allocator*,int);};
void Array_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize::hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize(Allocator* allocator,int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,allocator,this,next,40);}int removed=count-n;Element_hkbStateMachine_ActiveTransitionInfo_dtor* end=data+n;while(--removed>=0)end[removed].~Element_hkbStateMachine_ActiveTransitionInfo_dtor();int added=n-count;Element_hkbStateMachine_ActiveTransitionInfo_dtor* first=data+count;for(int i=0;i<added;++i)new(first+i)Element_hkbStateMachine_ActiveTransitionInfo_dtor;count=n;}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize

// @f4 0x1418a2ee0
namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_setSize {
struct GrowResult {
    GrowResult() : failed(0) {}
    int failed;
};

struct HeapAllocator;

struct Triple6 {
    Triple6() : a(-2), b(-1), c(-1) {}
    short a;
    short b;
    short c;
};

struct Entry18 {
    Triple6 first;
    Triple6 second;
    int unk0c;
    int unk10;
    int unk14;
};

struct EntryArray18;

GrowResult hkArrayUtil_reserve(HeapAllocator* heap, EntryArray18* array, int capacity, int itemSize);

// Array of 0x18-byte entries: data, size, capacity (top two bits are flags).
struct EntryArray18 {
    void hkArrayBase_hkbStateMachine_DelayedTransitionInfo_setSize(HeapAllocator* heap, int newSize);

    Entry18* data;
    int size;
    int capacity;
};

// Grows the array to newSize, default-constructing the new entries.
void EntryArray18::hkArrayBase_hkbStateMachine_DelayedTransitionInfo_setSize(HeapAllocator* heap, int newSize)
{
    if ((capacity & 0x3fffffff) < newSize) {
        int grow = (capacity & 0x3fffffff) * 2;
        hkArrayUtil_reserve(heap, this, newSize < grow ? grow : newSize, sizeof(Entry18));
    }
    int n = newSize - size;
    Entry18* p = data + size;
    for (int i = 0; i < n; ++i) {
        new (&p[i]) Entry18;
    }
    size = newSize;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_setSize

// @f4 0x1418a2f80
namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_setSize {
struct Allocator;
struct Triple{short a,b,c;Triple(){a=-2;b=-1;c=-1;}};struct Element{Triple first,second;unsigned field0c;Element(){}};
struct Array;void hkArrayUtil_reserve(int*,Allocator*,Array*,int,int);
struct Array{Element* data;int count,capacity;void hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_setSize(Allocator&,int);};
void Array::hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_setSize(Allocator& alloc,int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,&alloc,this,next,16);}int added=n-count;Element* first=data+count;for(int i=0;i<added;++i)new(first+i)Element;count=n;}
}   // namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_setSize
