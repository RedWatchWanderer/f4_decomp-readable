// Functions of game/interface/companionapp/PipboyCompanionService in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x1409fe070
namespace ns_lambda_502408bc_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_502408bc_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_502408bc_operator_call

// @f4 0x1409fe100
namespace ns_lambda_c90f005a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_c90f005a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_c90f005a_operator_call

// @f4 0x1409fe120
namespace ns_lambda_c90f005a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_c90f005a_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, object);
    return true;
}
}   // namespace ns_lambda_c90f005a_helper_func_cdecl

// @f4 0x1409fe170
namespace ns_lambda_a3556f6c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a3556f6c_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_a3556f6c_operator_call

// @f4 0x1409fe1c0
namespace ns_lambda_a3556f6c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a3556f6c_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_a3556f6c_helper_func_cdecl

// @f4 0x1409fe410
namespace ns_BSCompanionService_PipboyCompanionService_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* a_handle);

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern int32_t MemoryManager_Instance_uiinitFence;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// VS2012 basic_string layout using the game heap.
struct HeapString
{
	~HeapString()
	{
		if (reserved >= 16) {
			char* block = data.ptr;
			MemoryManager::GetSingleton().Deallocate(block, false);
		}
		reserved = 15;
		size = 0;
		data.buffer[0] = 0;
	}

	union
	{
		char  buffer[16];
		char* ptr;
	} data;             // 00
	uint64_t size;      // 10
	uint64_t reserved;  // 18
};

// Owned Win32 handle.
struct ScopedHandle
{
	~ScopedHandle() { CloseHandle(handle); }

	void* handle;
};

// Synchronisation object released by address.
struct ServiceSignal
{
	~ServiceSignal() { BSThread_dtor(); }
	void BSThread_dtor() throw();
};

struct SignalA : ServiceSignal
{
	uint8_t storage[0x68];
};

struct SignalB : ServiceSignal
{
	uint8_t storage[0x60];
};

namespace OnCompanionDisconnected
{
	struct Event;
}

template <class Event>
class BSTEventSink  // src: RTTI
{
public:
	virtual ~BSTEventSink() {}
};

class PipboyCompanionService;
extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_122;  // the running service

// Clears the running-service pointer when the service goes away.
template <class T>
struct CompanionServiceSingleton
{
	~CompanionServiceSingleton() { BSTSingletonSDMBase_pinstanceS_122 = 0; }
};

template <class T>
class BSCompanionService :
	public CompanionServiceSingleton<T>,
	public BSTEventSink<OnCompanionDisconnected::Event>  // src: RTTI
{
public:
	virtual ~BSCompanionService();

	uint64_t     unk08;      // 008
	uint64_t     unk10;      // 010
	uint64_t     unk18;      // 018
	HeapString   address;    // 020
	uint64_t     unk40;      // 040
	SignalA      signal48;   // 048
	SignalB      signalB0;   // 0B0
	ScopedHandle handle110;  // 110
	ScopedHandle handle118;  // 118
	SignalB      signal120;  // 120
	ScopedHandle handle180;  // 180
	ScopedHandle handle188;  // 188
};

// src: RTTI (BSCompanionService<PipboyCompanionService>) - destructor
template <>
BSCompanionService<PipboyCompanionService>::~BSCompanionService()
{
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_dtor

// @f4 0x1409fe560
namespace ns_Json_FastWriter_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern const void* Json_FastWriter_vftable[];

struct FastWriter;
void Json_Writer_dtor(FastWriter* writer);

struct ScrapString
{
    union
    {
        char buffer[16];
        char* pointer;
    } text;
    size_t size;
    size_t capacity;

    void Tidy()
    {
        if (capacity >= 16)
        {
            char* memory = text.pointer;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(memory, false);
        }
        capacity = 15;
        size = 0;
        text.buffer[0] = 0;
    }
};

struct FastWriter
{
    const void* const* vtable;
    ScrapString document;

    void Json_FastWriter_dtor();
};

void FastWriter::Json_FastWriter_dtor()
{
    vtable = Json_FastWriter_vftable;
    document.Tidy();
    Json_Writer_dtor(this);
}
}   // namespace ns_Json_FastWriter_dtor

// @f4 0x1409fe5e0
namespace ns_std_basic_string_operator_assign_PipboyCompanionService {
struct MemoryManager_1409f8070;

extern MemoryManager_1409f8070 MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager_1409f8070*,int32_t*);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);
void std_basic_string_char_std_char_traits_char_std_allocator_char_Assign_rv(void* destination, void* source);

struct StringData
{
    union
    {
        void* data;
        char inlineData[8];
    };
    uint64_t unk08;
    uint64_t unk10;
    uint64_t capacity;
};

StringData* std_basic_string_operator_assign_PipboyCompanionService(StringData* object, void* source)
{
    if (object != source)
    {
        if (object->capacity >= 0x10)
        {
            void* buffer = object->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((MemoryManager_1409f8070*)&MemoryManager_Instance_cbuffer, (int32_t*)&MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
        }

        object->capacity = 0xf;
        object->unk10 = 0;
        object->inlineData[0] = 0;
        std_basic_string_char_std_char_traits_char_std_allocator_char_Assign_rv(object, source);
    }

    return object;
}
}   // namespace ns_std_basic_string_operator_assign_PipboyCompanionService

// @f4 0x1409fe698
namespace ns_PipboyCompanionService_vector_deleting_dtor {
// src: RTTI PipboyCompanionService and its secondary event sink
// Model the deleting destructor slot shared by both interfaces.
class PipboyCompanionService;
struct CompanionServiceInterface
{
    virtual PipboyCompanionService* PipboyCompanionService_scalar_deleting_dtor(unsigned int flags);
    std::aligned_storage<0x190, 8>::type serviceState;
};

struct CompanionEventInterface
{
    virtual PipboyCompanionService* PipboyCompanionService_scalar_deleting_dtor(unsigned int flags);
};

// src: PC_PDB_2019 0x1409fe698
template<class Service, class Sink>
class CompanionServiceDispatch : public Service, public Sink
{
public:
    CompanionServiceDispatch() {}
    virtual PipboyCompanionService* PipboyCompanionService_scalar_deleting_dtor(unsigned int flags);
};

template CompanionServiceDispatch<CompanionServiceInterface, CompanionEventInterface>::CompanionServiceDispatch();
}   // namespace ns_PipboyCompanionService_vector_deleting_dtor

// @f4 0x1409fe6a4
namespace ns_PipboyCompanionService_vector_deleting_dtor_2 {
// src: PC_PDB_2019 0x1409fe6a4
class PipboyCompanionService;

// src: RTTI BSCompanionService, modeled at the deleting destructor ABI.
// The service state is opaque up to the secondary virtual table.
template <class T>
class BSCompanionService
{
public:
    virtual void* PipboyCompanionService_scalar_deleting_dtor(unsigned int flags) = 0;

private:
    std::aligned_storage<0x1A0 - sizeof(void*), 8>::type serviceState;
};

// src: reasoned from the event sink's deleting destructor in slot zero
struct EventSinkDeletion
{
    virtual void* PipboyCompanionService_scalar_deleting_dtor(unsigned int flags) = 0;
};

// src: RTTI PipboyCompanionService
// Both base slots dispatch to the same deleting destructor.
template <class T>
class CompanionServiceDeletion : public BSCompanionService<T>, public EventSinkDeletion
{
public:
    CompanionServiceDeletion() {}
    virtual void* PipboyCompanionService_scalar_deleting_dtor(unsigned int flags);
};

template CompanionServiceDeletion<PipboyCompanionService>::CompanionServiceDeletion();
}   // namespace ns_PipboyCompanionService_vector_deleting_dtor_2

// @f4 0x1409fe6b0
namespace ns_BSCompanionService_PipboyCompanionService_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSCompanionService_PipboyCompanionService_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSCompanionService_PipboyCompanionService_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSCompanionService_PipboyCompanionService_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_scalar_deleting_dtor

// @f4 0x1409fe710
namespace ns_BSTEventSink_LocalMapPostRendered_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_LocalMapPostRendered_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_LocalMapPostRendered_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_LocalMapPostRendered_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_LocalMapPostRendered_Event_scalar_deleting_dtor

// @f4 0x1409fe760
namespace ns_BSTEventSink_LocalMapRendered_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_LocalMapRendered_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_LocalMapRendered_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_LocalMapRendered_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_LocalMapRendered_Event_scalar_deleting_dtor

// @f4 0x1409fe7b0
namespace ns_BSTEventSink_OnCompanionDisconnected_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_OnCompanionDisconnected_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_OnCompanionDisconnected_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_OnCompanionDisconnected_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_OnCompanionDisconnected_Event_scalar_deleting_dtor

// @f4 0x1409fe800
namespace ns_Json_FastWriter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Json_FastWriter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Json_FastWriter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Json_FastWriter_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Json_FastWriter_scalar_deleting_dtor

// @f4 0x1409fe860
namespace ns_PipboyCompanionService_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCompanionService_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PipboyCompanionService_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PipboyCompanionService_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PipboyCompanionService_scalar_deleting_dtor

// @f4 0x1409fe8c0
namespace ns_BSCompanionService_PipboyCompanionService_Accept {
// addr: 0x1409fe8c0
// src: reasoned from PC_PDB_2019 0x1409fe8c0, BSCompanionService<PipboyCompanionService>::Accept

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class Connection
{
public:
    virtual ~Connection();
    virtual void UnusedSlot1();
    virtual void Renew();
};

class Listener
{
public:
    virtual ~Listener();
    virtual Connection* AcceptConnection(bool& renewed);
};

struct SpinLock
{
    uint32_t owningThread;
    volatile long lockCount;
};

struct Backoff
{
    uint32_t n;
    Backoff() : n(0) {}
    void Wait()
    {
        if (n < 10000)
        {
            ++n;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

struct Service
{
    void* pVftable;
    uint32_t uiSingletonState;
    SpinLock lock;
    Connection* pConnection;
    char pad20[0x20];
    Listener* pListener;
    char pad48[0x60];
    bool bShouldRun;

    static void BSCompanionService_PipboyCompanionService_Accept(Service* self);
};

extern "C" bool BSCompanionService_PipboyCompanionService_ProcessConnection(Service* self, Connection* pAccepted);

void Service::BSCompanionService_PipboyCompanionService_Accept(Service* self)
{
    do
    {
        bool renewed;
        Connection* pAccepted = self->pListener->AcceptConnection(renewed);

        if (renewed && self->pConnection != 0)
        {
            SpinLock& kLock = self->lock;
            const unsigned long threadId = GetCurrentThreadId();
            if (kLock.owningThread == threadId)
            {
                _InterlockedIncrement(&kLock.lockCount);
            }
            else
            {
                Backoff kBackoff;
                while (_InterlockedCompareExchange(&kLock.lockCount, 1, 0) != 0)
                {
                    kBackoff.Wait();
                }
                kLock.owningThread = threadId;
                _mm_mfence();
            }

            if (self->pConnection != 0)
            {
                self->pConnection->Renew();
            }

            const long count = kLock.lockCount;
            const long remaining = count - 1;
            if (remaining == 0)
            {
                kLock.owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock.lockCount, 0, count);
            }
            else
            {
                _InterlockedDecrement(&kLock.lockCount);
            }
        }

        if (pAccepted != 0)
        {
            if (!BSCompanionService_PipboyCompanionService_ProcessConnection(self, pAccepted))
            {
                delete pAccepted;
            }
        }
    }
    while (self->bShouldRun);
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_Accept

// @f4 0x1409fe9e0
namespace ns_BSCompanionService_PipboyCompanionService_CloseConnections {
struct ManagedObject_1409fe9e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Container_1409fe9e0
{
    uint64_t unk00;
    uint64_t unk08;
    BSSpinLock lock;
    uint64_t unk18_ptr;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);

void BSCompanionService_PipboyCompanionService_CloseConnections(Container_1409fe9e0* container)
{
    if (container->unk18_ptr == 0)
        return;

    BSSpinLock* lock = (BSSpinLock*)((char*)container + 0xc);
    BSSpinLock_Lock(lock, 0);

    ManagedObject_1409fe9e0* object = (ManagedObject_1409fe9e0*)container->unk18_ptr;
    if (object != nullptr)
        object->unk10();

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_CloseConnections

// @f4 0x1409feae0
namespace ns_BSTSingletonSDM_InitSDM_PipboyCompanionService {
struct LazyStatic;
struct LazyResult;

LazyResult* PipboyCompanionService_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_122;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_PipboyCompanionService()
{
    if (!BSTSingletonSDMBase_pinstanceS_122) {
        BSTSingletonSDMBase_pinstanceS_122 = PipboyCompanionService_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_PipboyCompanionService

// @f4 0x1409feb10
namespace ns_BSTSingletonSDMBase_InitSDM_PipboyCompanionService {
struct LazyStatic;
struct LazyResult;

LazyResult* PipboyCompanionService_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_122;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_PipboyCompanionService()
{
    if (!BSTSingletonSDMBase_pinstanceS_122) {
        BSTSingletonSDMBase_pinstanceS_122 = PipboyCompanionService_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_PipboyCompanionService

// @f4 0x1409feb40
namespace ns_BSCompanionService_PipboyCompanionService_Initialize {
struct Object;

struct Member48_Object
{
	char data[0x60];
};

struct Memberb0_Object
{
	char data[0x70];
};

struct Member120_Object
{
	char data[0x70];
};

struct Object
{
	char pad00[0x48];
	Member48_Object k48;
	unsigned char ua8;
	char pada9[0x7];
	Memberb0_Object kb0;
	Member120_Object k120;
	unsigned char u190;
};

extern char string_561[];
extern char string_562[];
extern char string_563[];
void BSCompanionService_PipboyCompanionService_ServiceThreadFunc();
void BSCompanionThread_Start(void*, void*, Object*, void*);
void BSCompanionService_PipboyCompanionService_ReceiveThreadFunc();
void BSCompanionService_PipboyCompanionService_SendThreadFunc();

void BSCompanionService_PipboyCompanionService_Initialize(Object* apThis)
{
	apThis->ua8 = 1;
	apThis->u190 = 0;
	BSCompanionThread_Start(&apThis->k48, BSCompanionService_PipboyCompanionService_ServiceThreadFunc, apThis, string_561);
	BSCompanionThread_Start(&apThis->kb0, BSCompanionService_PipboyCompanionService_ReceiveThreadFunc, apThis, string_562);
	BSCompanionThread_Start(&apThis->k120, BSCompanionService_PipboyCompanionService_SendThreadFunc, apThis, string_563);
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_Initialize

// @f4 0x1409febd0
namespace ns_BSCompanionService_PipboyCompanionService_KillSDM {
// src: reasoned name. A singleton with a virtual destructor in vtable slot 0.
struct ShutdownSingleton {
    virtual ~ShutdownSingleton();
};

extern ShutdownSingleton* BSTSingletonSDMBase_pinstanceS_122;  // the singleton

void BSCompanionService_PipboyCompanionService_Shutdown(ShutdownSingleton* singleton);  // stops it

// src: reasoned name (one instance of a teardown). Stops the singleton, destroys it (without freeing) and forgets
// it.
void BSCompanionService_PipboyCompanionService_KillSDM()
{
    BSCompanionService_PipboyCompanionService_Shutdown(BSTSingletonSDMBase_pinstanceS_122);
    if (BSTSingletonSDMBase_pinstanceS_122) {
        BSTSingletonSDMBase_pinstanceS_122->~ShutdownSingleton();
        BSTSingletonSDMBase_pinstanceS_122 = 0;
    }
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_KillSDM

// @f4 0x1409fec10
namespace ns_BSTSingletonSDM_KillSDM_PipboyCompanionService {
// PipboyCompanionService: the singleton object (destroyed through its virtual destructor).
class PipboyCompanionService {
public:
    virtual ~PipboyCompanionService();
};

extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_122_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PipboyCompanionService,BSTSingletonSDMOpStaticBuffer>
struct PipboyCompanionServiceSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyCompanionServiceSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_122_global) {
        BSTSingletonSDMBase_pinstanceS_122_global->~PipboyCompanionService();
        BSTSingletonSDMBase_pinstanceS_122_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_PipboyCompanionService

// @f4 0x1409fec40
namespace ns_BSTSingletonSDMBase_KillSDM_PipboyCompanionService {
// PipboyCompanionService: the singleton object (destroyed through its virtual destructor).
class PipboyCompanionService {
public:
    virtual ~PipboyCompanionService();
};

extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_122_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PipboyCompanionService,BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>>>
struct PipboyCompanionServiceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyCompanionServiceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_122_global) {
        BSTSingletonSDMBase_pinstanceS_122_global->~PipboyCompanionService();
        BSTSingletonSDMBase_pinstanceS_122_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PipboyCompanionService

// @f4 0x1409fec70
namespace ns_BSCompanionService_PipboyCompanionService_OnClientStarted {
// Does nothing (an empty override or callback).
void BSCompanionService_PipboyCompanionService_OnClientStarted()
{
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_OnClientStarted

// @f4 0x1409fec80
namespace ns_BSCompanionService_PipboyCompanionService_OnConnected {
void BSCompanionAutodiscover_SetIsBusy(bool enabled);

void BSCompanionService_PipboyCompanionService_OnConnected()
{
    BSCompanionAutodiscover_SetIsBusy(true);
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_OnConnected

// @f4 0x1409fec90
namespace ns_BSCompanionService_PipboyCompanionService_OnDisconnected {
void BSCompanionAutodiscover_SetIsBusy(bool enabled);

void BSCompanionService_PipboyCompanionService_OnDisconnected()
{
    BSCompanionAutodiscover_SetIsBusy(false);
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_OnDisconnected

// @f4 0x1409fee00
namespace ns_BSCompanionService_PipboyCompanionService_ProcessEvent {
class PipboyCompanionService;

void BSCompanionConnection_End(void* object) throw();

// src: RTTI (class name)
template <class T>
class BSCompanionService
{
public:
    virtual ~BSCompanionService() {}
    virtual uint32_t ProcessEvent();
    virtual void Unknown10() = 0;
    virtual void Notify() = 0;      // 0x18

    char pad08[0x10];
    void* object;                   // 0x18
    char pad20[0x190 - 0x20];
    bool flag;                      // 0x190
};

template <class T>
uint32_t BSCompanionService<T>::ProcessEvent()
{
    BSCompanionConnection_End(object);
    flag = true;
    Notify();
    return 0;
}

template class BSCompanionService<PipboyCompanionService>;
}   // namespace ns_BSCompanionService_PipboyCompanionService_ProcessEvent

// @f4 0x1409feec0
namespace ns_BSCompanionService_PipboyCompanionService_ReceiveThreadFunc {
extern void BSCompanionConnection_ReceiveRoutine(void* workItem);
extern DWORD (*imp_WaitForSingleObject)(HANDLE handle, DWORD milliseconds);
extern BOOL (*imp_ReleaseSemaphore)(HANDLE semaphore, LONG releaseCount, LPLONG previousCount);

struct WorkerState
{
    uint8_t unk00[0x18];
    void* workItem;
    uint8_t unk20[0x88];
    uint8_t running;
    uint8_t unka9[0x67];
    void* waitHandle;
    void* semaphore;
};

int BSCompanionService_PipboyCompanionService_ReceiveThreadFunc(WorkerState* state)
{
    while (state->running != 0)
    {
        imp_WaitForSingleObject(state->waitHandle, INFINITE);
        if (state->running == 0)
            break;
        BSCompanionConnection_ReceiveRoutine(state->workItem);
        imp_ReleaseSemaphore(state->semaphore, 1, NULL);
    }
    return 0;
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_ReceiveThreadFunc

// @f4 0x1409fef30
namespace ns_BSCompanionService_PipboyCompanionService_SendThreadFunc {
extern "C" void* imp_WaitForSingleObject;
extern "C" void* imp_ReleaseSemaphore;
extern "C" void BSCompanionConnection_SendRoutine(void* self);

struct Cls {
    uint8_t unk00[0x18];
    void* unk18;
    uint8_t unk20[0x88];
    uint8_t unk_a8;
    uint8_t unk_a9[0xd7];
    void* unk180;
    void* unk188;
};

extern "C" uint32_t BSCompanionService_PipboyCompanionService_SendThreadFunc(Cls* self)
{
    if (self->unk_a8 != 0) {
        do {
            reinterpret_cast<uint32_t(__stdcall*)(void*, uint32_t)>(imp_WaitForSingleObject)(self->unk180, 0xFFFFFFFFU);
            if (self->unk_a8 == 0) {
                break;
            }
            BSCompanionConnection_SendRoutine(self->unk18);
            reinterpret_cast<int(__stdcall*)(void*, int, int)>(imp_ReleaseSemaphore)(self->unk188, 1, 0);
        } while (self->unk_a8 != 0);
    }
    return 0;
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_SendThreadFunc

// @f4 0x1409fefa0
namespace ns_BSCompanionService_PipboyCompanionService_ServiceThreadFunc {
void BSCompanionService_PipboyCompanionService_Accept();

int BSCompanionService_PipboyCompanionService_ServiceThreadFunc()
{
    BSCompanionService_PipboyCompanionService_Accept();
    return 0;
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_ServiceThreadFunc
