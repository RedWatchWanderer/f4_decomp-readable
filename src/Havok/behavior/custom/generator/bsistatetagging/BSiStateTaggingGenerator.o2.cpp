// Functions of Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <cstring>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14171d020
namespace ns_hkbGeneratorSyncInfo_operator_assign {
struct Object;

struct Object
{
	char pad00[0x8e];
	unsigned char u8e;
};

unsigned __int64 hkString_memCpy(Object*, unsigned __int64, unsigned int);

void hkbGeneratorSyncInfo_operator_assign(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = hkString_memCpy(apThis, auiArg1, 0xa8);
	unsigned __int64 v0 = r0;
	apThis->u8e = 0;
}
}   // namespace ns_hkbGeneratorSyncInfo_operator_assign

// @f4 0x14171d060
namespace ns_BSiStateTaggingGenerator_scalar_deleting_dtor {
void hkbGenerator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSiStateTaggingGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSiStateTaggingGenerator(void* object, uint32_t flags) {
    hkbGenerator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSiStateTaggingGenerator_scalar_deleting_dtor

// @f4 0x14171d0c0
namespace ns_BSiStateTaggingStateListener_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSiStateTaggingStateListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSiStateTaggingStateListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSiStateTaggingStateListener_scalar_deleting_dtor

// @f4 0x14171d120
namespace ns_hkbGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbGenerator_dtor(void* self);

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
    hkbGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x88 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbGenerator_scalar_deleting_dtor

// @f4 0x14171d180
namespace ns_hkbNode_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbNode_scalar_deleting_dtor

// @f4 0x14171d1e0
namespace ns_hkbNodeInfo_scalar_deleting_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct WorkDispatcher {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadLocalData {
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
    WorkDispatcher* dispatcher;
};

struct BufferObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* data;
    uint32_t field30;
    int32_t count;
};

BufferObject* hkbNodeInfo_scalar_deleting_dtor(BufferObject* buffer, uint32_t flags)
{
    int32_t count = buffer->count;
    buffer->field30 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 24;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        ThreadLocalData* tls = (ThreadLocalData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->dispatcher->unk10(buffer, 0x40);
    }

    return buffer;
}
}   // namespace ns_hkbNodeInfo_scalar_deleting_dtor

// @f4 0x14171d270
namespace ns_hkbStateListener_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbStateListener_scalar_deleting_dtor

// @f4 0x14171d2d0
namespace ns_IiStateTaggingListenerSingleton_OnStateListenerEnter {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkbContext;
class hkbStateMachine;

class IiStateTaggingListenerSingleton
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008(const hkbContext& context, const hkbStateMachine& machine, int state, int priority) = 0;
    virtual void unknown010(const hkbContext& context, const hkbStateMachine& machine, int state, int priority) = 0;
};

extern IiStateTaggingListenerSingleton* IiStateTaggingListenerSingleton_pInstance;

void IiStateTaggingListenerSingleton_OnStateListenerEnter(const hkbContext& arContext, const hkbStateMachine& arStateMachine, int aiState, int aiPriority)
{
    IiStateTaggingListenerSingleton* instance = IiStateTaggingListenerSingleton_pInstance;
    if (instance != nullptr)
    {
        instance->unknown008(arContext, arStateMachine, aiState, aiPriority);
    }
}
}   // namespace ns_IiStateTaggingListenerSingleton_OnStateListenerEnter

// @f4 0x14171d300
namespace ns_IiStateTaggingListenerSingleton_OnStateListenerExit {
struct Service
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010(void* object, void* data, uint32_t first, uint32_t second) = 0;
};

extern Service* IiStateTaggingListenerSingleton_pInstance;

void IiStateTaggingListenerSingleton_OnStateListenerExit(void* object, void* data, uint32_t first, uint32_t second)
{
    Service* service = IiStateTaggingListenerSingleton_pInstance;
    if (service != NULL)
    {
        service->unknown010(object, data, first, second);
    }
}
}   // namespace ns_IiStateTaggingListenerSingleton_OnStateListenerExit

// @f4 0x14171d330
namespace ns_hkArrayBase_hkbNodeChildInfo_reserve {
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

HashSlot* hkArrayBase_hkbNodeChildInfo_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbNodeChildInfo_reserve

// @f4 0x14171d410
namespace ns_hkbGenerator_accessSyncInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkbGeneratorSyncInfo
{
public:
    hkbGeneratorSyncInfo() throw();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
    }

    char pad00[0xa8];
};

class hkbGenerator
{
public:
    hkbGeneratorSyncInfo& accessSyncInfo();

    char pad00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
};

// src: PC_PDB_2019 0x14171d410
hkbGeneratorSyncInfo& hkbGenerator::accessSyncInfo()
{
    if (!m_syncInfo)
        m_syncInfo = new hkbGeneratorSyncInfo();
    return *m_syncInfo;
}
}   // namespace ns_hkbGenerator_accessSyncInfo

// @f4 0x14171d470
namespace ns_hkbNode_activate {
struct hkbContext;
struct hkbEvent { void* m_payload; int m_id; void* m_sender; };
class hkReferencedObject;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void deactivate(const hkbContext& context);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
    virtual void getInternalState(hkReferencedObject& internalState) const;
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
};

// src: PC_PDB_2019 0x14171d470
void hkbNode::deactivate(const hkbContext& context)
{
}
}   // namespace ns_hkbNode_activate

// @f4 0x14171d480
namespace ns_hkbNode_deactivate {
class hkbContext;

class hkbNode
{
public:
    virtual void deactivate(hkbContext const& context);
};

// src: PC_PDB_2019 0x14171d480
void hkbNode::deactivate(hkbContext const& context)
{
}
}   // namespace ns_hkbNode_deactivate

// @f4 0x14171d490
namespace ns_hkbNode_discardNodeInfo {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    int m30; // +0x30
    int m34; // +0x34
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void hkbNode_discardNodeInfo(Object* apArg1)
{
    if (apArg1->m48 != 0)
    {
        Object2* value = apArg1->m48;
        int value2 = apArg1->m48->m34;
        apArg1->m48->m30 = 0;
        if (value2 >= 0)
        {
            ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(value->m28, ((value2 & 0x3fffffff) + (value2 & 0x3fffffff) * 2) * 8);
        }
        value->m28 = 0;
        value->m34 = 0x80000000;
        Object4* result2 = (Object4*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(value, 0x40);
        apArg1->m48 = 0;
        return;
    }
    apArg1->m48 = 0;
}
}   // namespace ns_hkbNode_discardNodeInfo

// @f4 0x14171d530
namespace ns_hkbNode_getActiveEvents {
struct hkbContext;
struct hkbEvent { void* m_payload; int m_id; void* m_sender; };
class hkReferencedObject;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void deactivate(const hkbContext& context);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
    virtual void getInternalState(hkReferencedObject& internalState) const;
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
};

// src: PC_PDB_2019 0x14171d530
void hkbNode::getChildren(int flags, ChildrenInfo& childrenInfo)
{
}
}   // namespace ns_hkbNode_getActiveEvents

// @f4 0x14171d540
namespace ns_hkbNode_getActiveVariablesSpecial {
struct hkbContext;
struct hkbEvent { void* m_payload; int m_id; void* m_sender; };
class hkReferencedObject;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void deactivate(const hkbContext& context);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
    virtual void getInternalState(hkReferencedObject& internalState) const;
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
};

// src: PC_PDB_2019 0x14171d540
void hkbNode::getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const
{
}
}   // namespace ns_hkbNode_getActiveVariablesSpecial

// @f4 0x14171d550
namespace ns_hkbNode_getChildren {
class hkbBehaviorGraph;
class hkReferencedObject;

class hkbNode
{
public:
    virtual void getInternalStateUser(hkbBehaviorGraph const& rootBehavior, hkReferencedObject& internalState) const;
};

// src: PC_PDB_2019 0x14171d550
void hkbNode::getInternalStateUser(hkbBehaviorGraph const& rootBehavior, hkReferencedObject& internalState) const
{
}
}   // namespace ns_hkbNode_getChildren

// @f4 0x14171d560
namespace ns_hkbNode_getInternalState {
struct hkbContext;
struct hkbEvent { void* m_payload; int m_id; void* m_sender; };
class hkReferencedObject;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void deactivate(const hkbContext& context);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
    virtual void getInternalState(hkReferencedObject& internalState) const;
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
};

// src: PC_PDB_2019 0x14171d560
void hkbNode::getInternalState(hkReferencedObject& internalState) const
{
}
}   // namespace ns_hkbNode_getInternalState

// @f4 0x14171d570
namespace ns_hkbNode_getInternalStateUser {
struct hkbContext;
struct hkbEvent { void* m_payload; int m_id; void* m_sender; };
class hkReferencedObject;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void deactivate(const hkbContext& context);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
    virtual void getInternalState(hkReferencedObject& internalState) const;
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
};

// src: PC_PDB_2019 0x14171d570
void hkbNode::handleEvent(const hkbContext& context, hkbEvent e)
{
}
}   // namespace ns_hkbNode_getInternalStateUser

// @f4 0x14171d580
namespace ns_hkbNode_getMaxNumChildren {
struct Obj
{
    int hkbNode_getMaxNumChildren();
};

int Obj::hkbNode_getMaxNumChildren()
{
    return 2;
}
}   // namespace ns_hkbNode_getMaxNumChildren

// @f4 0x14171d590
namespace ns_hkbNode_handleEvent {
class hkbContext;
class hkbStateMachine;

class hkbStateListener
{
public:
    virtual void onEnterImplementation(hkbContext const& context, hkbStateMachine& sm);
};

// src: PC_PDB_2019 0x14171d590
void hkbStateListener::onEnterImplementation(hkbContext const& context, hkbStateMachine& sm)
{
}
}   // namespace ns_hkbNode_handleEvent

// @f4 0x14171d5a0
namespace ns_hkbNode_hasNodeInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};


bool hkbNode_hasNodeInfo(Object* apArg1)
{
    return (apArg1->m48 != 0);
}
}   // namespace ns_hkbNode_hasNodeInfo

// @f4 0x14171d5b0
namespace ns_hkbStateListener_onEnterImplementation {
struct hkbContext;
class hkbStateMachine;

class hkbStateListener
{
public:
    virtual void onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& sm);
};

// src: PC_PDB_2019 0x14171d5b0
void hkbStateListener::onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& sm)
{
}
}   // namespace ns_hkbStateListener_onEnterImplementation

// @f4 0x14171d5c0
namespace ns_hkbStateListener_onExitImplementation {
class hkbContext;
class hkbStateMachine;

class hkbStateListener
{
public:
    virtual void onExitImplementation(hkbContext const& context, hkbStateMachine& sm);
};

// src: PC_PDB_2019 0x14171d5c0
void hkbStateListener::onExitImplementation(hkbContext const& context, hkbStateMachine& sm)
{
}
}   // namespace ns_hkbStateListener_onExitImplementation

// @f4 0x14171d5d0
namespace ns_hkbStateListener_onUpdateImplementation {
class hkbContext;

class hkbNode
{
public:
    virtual void precompute(hkbContext const& context);
};

// src: PC_PDB_2019 0x14171d5d0
void hkbNode::precompute(hkbContext const& context)
{
}
}   // namespace ns_hkbStateListener_onUpdateImplementation

// @f4 0x14171d5e0
namespace ns_hkbGenerator_preUpdate {
class hkbContext;

class hkbGenerator
{
public:
    virtual void preUpdate(hkbContext const& context, float timestep);
};

// src: PC_PDB_2019 0x14171d5e0
void hkbGenerator::preUpdate(hkbContext const& context, float timestep)
{
}
}   // namespace ns_hkbGenerator_preUpdate

// @f4 0x14171d5f0
namespace ns_hkbNode_precompute {
class hkbContext;
class hkReferencedObject;
class hkbNodeInternalStateInfo;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class hkbNode
{
public:
    virtual void setInternalStateUser(hkbContext const& context,
                                      hkReferencedObject const& internalState,
                                      hkPointerMap<short, hkbNodeInternalStateInfo const*, hkContainerHeapAllocator>& nodeIdToInternalStateMap);
};

// src: PC_PDB_2019 0x14171d5f0
void hkbNode::setInternalStateUser(hkbContext const& context,
                                   hkReferencedObject const& internalState,
                                   hkPointerMap<short, hkbNodeInternalStateInfo const*, hkContainerHeapAllocator>& nodeIdToInternalStateMap)
{
}
}   // namespace ns_hkbNode_precompute

// @f4 0x14171d600
namespace ns_hkbNode_setInternalState {
class hkReferencedObject;

class hkbNode
{
public:
    virtual void setInternalState(hkReferencedObject const& internalState);
};

// src: PC_PDB_2019 0x14171d600
void hkbNode::setInternalState(hkReferencedObject const& internalState)
{
}
}   // namespace ns_hkbNode_setInternalState

// @f4 0x14171d610
namespace ns_hkbNode_setInternalStateUser {
class hkbContext;
class hkbNodeInternalStateInfo;
class hkReferencedObject;

// src: reasoned (the Havok container allocator tag)
struct hkContainerHeapAllocator {
};

// src: PC_PDB_2019 (hkPointerMap<Key,Value,Allocator>)
template <class Key, class Value, class Allocator>
class hkPointerMap {
};

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode {
public:
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& internalState,
                                      hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& nodeIdToInternalStateMap);
};

// The base node stores no user state.
// src: PC_PDB_2019 0x14171d610
void hkbNode::setInternalStateUser(const hkbContext& context, const hkReferencedObject& internalState,
                                   hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& nodeIdToInternalStateMap)
{
}
}   // namespace ns_hkbNode_setInternalStateUser

// @f4 0x14171d620
namespace ns_hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkBool
{
public:
    hkBool() : m_bool(0) {}

private:
    char m_bool;
};

class hkbNode;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() : m_node(0), m_nodeClone(0) {}

    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x14171d620
template <>
void hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkbNodeChildInfo));
    }
    int count = size - m_size;
    hkbNodeChildInfo* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkbNodeChildInfo();
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_setSize

// @f4 0x14171d6b0
namespace ns_hkbGenerator_startEcho {
class hkbContext;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode {
public:
    virtual void update(const hkbContext& context, float timestep);
};

// The base node has no update of its own.
// src: PC_PDB_2019 0x14171d6b0
void hkbNode::update(const hkbContext& context, float timestep)
{
}
}   // namespace ns_hkbGenerator_startEcho

// @f4 0x14171d6c0
namespace ns_hkbNode_update {
class hkbContext;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode {
public:
    virtual void update(const hkbContext& context, float timestep);
};

// The base node has no update of its own.
// src: PC_PDB_2019 0x14171d6c0
void hkbNode::update(const hkbContext& context, float timestep)
{
}
}   // namespace ns_hkbNode_update
