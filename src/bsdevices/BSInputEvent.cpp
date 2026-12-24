// Functions of bsdevices/BSInputEvent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <type_traits>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141b2cfe0
namespace ns_ButtonEvent_ctor_ButtonEvent {
struct Object;
struct Arg1;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	char pad14[0x10];
	unsigned int u24;
	Member28_Object k28;
	unsigned int u30;
	unsigned char u34;
	char pad35[0x3];
	unsigned int u38;
	unsigned int u3c;
};

struct Member28_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x18];
	unsigned int u24;
	Member28_Arg1 k28;
	unsigned int u30;
	unsigned char u34;
	char pad35[0x3];
	unsigned int u38;
	unsigned int u3c;
};

extern void* ButtonEvent_vftable[];
void IDEvent_ctor();
void BSFixedString_operator_assign_BSFixedString(void*, void*);

Object* ButtonEvent_ctor_ButtonEvent(Object* apThis, Arg1* apArg1)
{
	IDEvent_ctor();
	apThis->u10 = 0;
	apThis->pVtable = ButtonEvent_vftable;
	apThis->u8 = apArg1->u8;
	apThis->u24 = apArg1->u24;
	apThis->u30 = apArg1->u30;
	apThis->u38 = apArg1->u38;
	apThis->u3c = apArg1->u3c;
	BSFixedString_operator_assign_BSFixedString(&apThis->k28, &apArg1->k28);
	apThis->u34 = (unsigned char)apArg1->u34;
	return apThis;
}
}   // namespace ns_ButtonEvent_ctor_ButtonEvent

// @f4 0x141b2d050
namespace ns_ButtonEvent_Init {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    uint8_t pad10[0x14];
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    int m30; // +0x30
    unsigned char m34; // +0x34
    uint8_t pad35[0x3];
    float m38; // +0x38
    float m3c; // +0x3c
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char string_2[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*, int, int);
void* BSFixedString_operator_assign_BSFixedString(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void ButtonEvent_Init(Object* apArg1, int apArg2, int apArg3, int apArg4, float apArg5, float apArg6)
{
    apArg1->m8 = apArg2;
    apArg1->m24 = 0;
    apArg1->mc = apArg3;
    apArg1->m30 = apArg4;
    apArg1->m38 = apArg5;
    apArg1->m3c = apArg6;
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, string_2, apArg3, apArg4);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign_BSFixedString(&apArg1->m28, BSFixedString_QEmptyString_empty);
    apArg1->m34 = 0;
}
}   // namespace ns_ButtonEvent_Init

// @f4 0x141b2d0e0
namespace ns_MouseMoveEvent_Init {
struct FixedString
{
    const char* entry;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char string_2[];
void atexit_BSFixedString_QEmptyString_empty_address();
int atexit_atonexit(void (*cleanup)());
void BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_BSFixedString(FixedString* destination, const FixedString* source);

inline const FixedString* EmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    return &BSFixedString_QEmptyString_empty;
}

struct NamedRequest
{
    void* owner;
    uint32_t state;
    uint32_t requestId;
    std::aligned_storage<0x14, 4>::type requestState;
    uint32_t progress;
    FixedString name;
    uint32_t nameFlags;
    bool complete;
    uint32_t firstValue;
    uint32_t secondValue;

    void MouseMoveEvent_Init(uint32_t id, uint32_t first, uint32_t second);
};

void NamedRequest::MouseMoveEvent_Init(uint32_t id, uint32_t first, uint32_t second)
{
    state = 1;
    requestId = id;
    progress = 0;
    firstValue = first;
    secondValue = second;
    BSFixedString_operator_assign_BSFixedString(&name, EmptyString());
    complete = false;
}
}   // namespace ns_MouseMoveEvent_Init

// @f4 0x141b2d160
namespace ns_CursorMoveEvent_Init {
extern const unsigned char string_2[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned BSFixedString_QEmptyString_local_static_guard;

extern void BSFixedString_ctor_char(void* aString, const void* aSource);
extern void BSFixedString_operator_assign_BSFixedString(void* aThis, const void* aOther);
extern void atexit_atonexit(void (*aFunc)());
extern void atexit_BSFixedString_QEmptyString_empty();

// CursorMoveEvent // src: PDB 1.10.155
struct CursorMoveEvent {
    void* vtable;
    int eDevice;
    int iDeviceID;
    char reserved0[0x14];
    int eHandled;
    char strUserEvent[0xc];
    bool bDisabled;
    char reserved1[3];
    int iCursorPosX;
    int iCursorPosY;
};

// CursorMoveEvent::Init // src: PDB 1.10.155
void CursorMoveEvent_Init(CursorMoveEvent* event, int aDeviceID, int aiPosX, int aiPosY)
{
    event->eDevice = 1;
    event->iDeviceID = aDeviceID;
    event->eHandled = 0;
    event->iCursorPosX = aiPosX;
    event->iCursorPosY = aiPosY;

    unsigned guard = BSFixedString_QEmptyString_local_static_guard;
    CursorMoveEvent* self = event;
    if ((guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign_BSFixedString(&self->strUserEvent, BSFixedString_QEmptyString_empty);
    self->bDisabled = false;
}
}   // namespace ns_CursorMoveEvent_Init

// @f4 0x141b2d1e0
namespace ns_ThumbstickEvent_Init {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char string_2[];

void BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_BSFixedString(FixedString* string, const FixedString* other);
int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();

// The empty name, built on first use and released at exit.
inline const FixedString* EmptyName()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    return &BSFixedString_QEmptyString_empty;
}

struct TimedEvent
{
    uint64_t unknown00;
    uint32_t type;      // 0x08
    uint32_t id;        // 0x0c
    uint8_t unknown10[0x14];
    uint32_t counter;   // 0x24
    FixedString name;   // 0x28
    uint32_t target;    // 0x30
    bool handled;       // 0x34
    float start;        // 0x38
    float duration;     // 0x3c
    uint32_t flags;     // 0x40
    uint32_t priority;  // 0x44

    void ThumbstickEvent_Init(uint32_t eventID, uint32_t eventTarget, float eventStart, float eventDuration,
                       uint32_t eventFlags, uint32_t eventPriority);
};

// Sets the event up as a type 2 event with the given timing and an empty name.
void TimedEvent::ThumbstickEvent_Init(uint32_t eventID, uint32_t eventTarget, float eventStart, float eventDuration,
                               uint32_t eventFlags, uint32_t eventPriority)
{
    type = 2;
    id = eventID;
    counter = 0;
    target = eventTarget;
    start = eventStart;
    duration = eventDuration;
    flags = eventFlags;
    priority = eventPriority;
    BSFixedString_operator_assign_BSFixedString(&name, EmptyName());
    handled = false;
}
}   // namespace ns_ThumbstickEvent_Init

// @f4 0x141b2d2b0
namespace ns_KinectEvent_Init {
void BSFixedString_operator_assign_BSFixedString(void* target, void* source);

struct Event {
    char unk00[0x24];
    unsigned int value;  // 24
    char first[0xc];     // 28
    bool handled;        // 34
    char unk35[3];
    char second[8];      // 38
};

// src: reasoned; resets the event value, copies both names (BSFixedString_operator_assign_BSFixedString) and clears the handled flag. Name unknown.
void KinectEvent_Init(Event* event, void* first, void* second)
{
    event->value = 0;
    BSFixedString_operator_assign_BSFixedString(event->first, first);
    BSFixedString_operator_assign_BSFixedString(event->second, second);
    event->handled = false;
}
}   // namespace ns_KinectEvent_Init

// @f4 0x141b2d3a0
namespace ns_BSInputEventQueue_RestartTimeCount {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct ScopedReadLock
{
    ScopedReadLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedReadLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockRead(held);
    }

    void* held;
};

struct OwnerState
{
    char pad000[0xed8];
    void* lock;
    char pad_ee0[0xef0 - 0xed8 - sizeof(void*)];
    uint32_t value;
};

struct OutputState
{
    uint64_t unk00;
    uint32_t unk08;
};

void BSInputEventQueue_RestartTimeCount(OwnerState* self, OutputState* output)
{
    ScopedReadLock lock((void*)&self->lock);

    output->unk08 = self->value;
}
}   // namespace ns_BSInputEventQueue_RestartTimeCount

// @f4 0x141b2d3f0
namespace ns_BSInputEventQueue_AddButtonEvent {
struct Cmd { void ButtonEvent_Init(unsigned int, unsigned int, unsigned int, float, float); };
struct Queue {
    void* vt; char pool[8];
    Cmd* BSInputEventQueue_GetCachedEvent_ButtonEvent(unsigned int, void*, unsigned char);
    void BSInputEventQueue_PushOntoInputQueue(Cmd*);
    void BSInputEventQueue_AddButtonEvent(unsigned int a, unsigned int b, unsigned int c, float d, float e);
};
void Queue::BSInputEventQueue_AddButtonEvent(unsigned int a, unsigned int b, unsigned int c, float d, float e) {
    Cmd* cmd = BSInputEventQueue_GetCachedEvent_ButtonEvent(0, pool, 0x1e);
    if (cmd) {
        cmd->ButtonEvent_Init(a, b, c, d, e);
        BSInputEventQueue_PushOntoInputQueue(cmd);
    }
}
}   // namespace ns_BSInputEventQueue_AddButtonEvent

// @f4 0x141b2d490
namespace ns_BSInputEventQueue_AddCharEvent {
extern "C" void* BSInputEventQueue_GetCachedEvent_CharacterEvent(void* self, uint32_t a, void* b, uint8_t c);
extern "C" void BSInputEventQueue_PushOntoInputQueue(void* self, void* node);

struct Cls {
    uint8_t unk00[0x788];
    uint8_t unk788;
};

struct Node {
    uint8_t unk00[8];
    uint32_t f08;
    uint8_t unk0c[0x18];
    uint32_t f24;
    uint32_t f28;
};

extern "C" void BSInputEventQueue_AddCharEvent(Cls* self, uint32_t value)
{
    Node* node = static_cast<Node*>(BSInputEventQueue_GetCachedEvent_CharacterEvent(self, 3, &self->unk788, 0xF));
    if (node != nullptr) {
        node->f28 = value;
        node->f08 = 0;
        node->f24 = 0;
        BSInputEventQueue_PushOntoInputQueue(self, node);
    }
}
}   // namespace ns_BSInputEventQueue_AddCharEvent

// @f4 0x141b2d4e0
namespace ns_BSInputEventQueue_AddMouseMoveEvent {
extern "C" void* BSInputEventQueue_GetCachedEvent_MouseMoveEvent(void* self, uint32_t a2, void* a3, uint8_t a4);
extern "C" void MouseMoveEvent_Init(void* self, uint32_t a2, uint32_t a3, uint32_t a4);
extern "C" void BSInputEventQueue_PushOntoInputQueue(void* self, void* a2);

extern "C" void BSInputEventQueue_AddMouseMoveEvent(void* self, uint32_t a2, uint32_t a3, uint32_t a4)
{
    void* result = BSInputEventQueue_GetCachedEvent_MouseMoveEvent(self, 1, (uint8_t*)self + 0xa58, 3);
    if (result != nullptr) {
        MouseMoveEvent_Init(result, a2, a3, a4);
        BSInputEventQueue_PushOntoInputQueue(self, result);
    }
}
}   // namespace ns_BSInputEventQueue_AddMouseMoveEvent

// @f4 0x141b2d560
namespace ns_BSInputEventQueue_AddCursorMoveEvent {
struct BSInputEventQueue_AddCursorMoveEvent_Entry
{
    void CursorMoveEvent_Init(int32_t a, int32_t b, int32_t c); // sets the entry's values
};

// Reasoned: takes a type-2 entry from the pool at 0xb18, fills it in and queues it.
struct BSInputEventQueue_AddCursorMoveEvent_Queue
{
    BSInputEventQueue_AddCursorMoveEvent_Entry* BSInputEventQueue_GetCachedEvent_CursorMoveEvent(int32_t type, void* pool, uint8_t flags);
    void                 BSInputEventQueue_PushOntoInputQueue(BSInputEventQueue_AddCursorMoveEvent_Entry* entry);
    void                 BSInputEventQueue_AddCursorMoveEvent(int32_t a, int32_t b, int32_t c);

    uint8_t unk000[0xb18];
    uint8_t pool[8]; // 0xb18
};

void BSInputEventQueue_AddCursorMoveEvent_Queue::BSInputEventQueue_AddCursorMoveEvent(int32_t a, int32_t b, int32_t c)
{
    BSInputEventQueue_AddCursorMoveEvent_Entry* entry = BSInputEventQueue_GetCachedEvent_CursorMoveEvent(2, pool, 3);
    if (entry)
    {
        entry->CursorMoveEvent_Init(a, b, c);
        BSInputEventQueue_PushOntoInputQueue(entry);
    }
}
}   // namespace ns_BSInputEventQueue_AddCursorMoveEvent

// @f4 0x141b2d5e0
namespace ns_BSInputEventQueue_AddThumbstickEvent {
struct Owner {
    uint8_t unk00[0xbd8];
    uint8_t unkBD8[8];
};

struct Item;

Item* BSInputEventQueue_GetCachedEvent_ThumbstickEvent(Owner* owner, int type, void* container, uint8_t flags);
void ThumbstickEvent_Init(Item* item, int a, int b, float x, float y, int c, int d);
void BSInputEventQueue_PushOntoInputQueue(Owner* owner, Item* item);

void BSInputEventQueue_AddThumbstickEvent(Owner* owner, int a, int b, float x, float y, int c, int d)
{
    Item* item = BSInputEventQueue_GetCachedEvent_ThumbstickEvent(owner, 4, owner->unkBD8, 6);
    if (item)
    {
        ThumbstickEvent_Init(item, a, b, x, y, c, d);
        BSInputEventQueue_PushOntoInputQueue(owner, item);
    }
}
}   // namespace ns_BSInputEventQueue_AddThumbstickEvent

// @f4 0x141b2d690
namespace ns_BSInputEventQueue_AddConnectEvent {
// src: RTTI (DeviceConnectEvent); fields from the queue code that fills and links them
class DeviceConnectEvent {
public:
    const void* const* vtable;
    uint32_t device;
    int32_t deviceID;
    uint32_t eventType;
    DeviceConnectEvent* next;
    uint32_t timeCode;
    uint32_t handled;
    bool connected;
};

struct DeviceConnectEventPool {
    DeviceConnectEvent first;
};

struct BSInputEventQueue {
    DeviceConnectEvent* GetCachedEvent(uint32_t eventType, DeviceConnectEventPool* pool, uint8_t poolSize);
    void BSInputEventQueue_PushOntoInputQueue(DeviceConnectEvent* event);
    void AddConnectEvent(uint32_t device, int32_t deviceID, bool connected);

    DeviceConnectEventPool* GetConnectEvents()
    {
        return reinterpret_cast<DeviceConnectEventPool*>(reinterpret_cast<uint8_t*>(this) + 0xd88);
    }
};

// Takes a free device-connect event (type 5) from the three-entry pool, fills it and queues it.
void BSInputEventQueue::AddConnectEvent(uint32_t device, int32_t deviceID, bool connected)  // src: reasoned name
{
    DeviceConnectEvent* event = GetCachedEvent(5, GetConnectEvents(), 3);
    if (event) {
        event->device = device;
        event->deviceID = deviceID;
        event->connected = connected;
        event->handled = 0;
        BSInputEventQueue_PushOntoInputQueue(event);
    }
}
}   // namespace ns_BSInputEventQueue_AddConnectEvent

// @f4 0x141b2d700
namespace ns_BSInputEventQueue_AddKinectEvent {
struct Object;
struct Result0;

struct Membere18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xe18];
	Membere18_Object ke18;
};

struct Member28_Result0
{
	char data[0xc];
};

struct Member38_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x24];
	unsigned int u24;
	Member28_Result0 k28;
	unsigned char u34;
	char pad35[0x3];
	Member38_Result0 k38;
};

Result0* BSInputEventQueue_GetCachedEvent_KinectEvent(Object*, unsigned int, void*, unsigned char);
void BSFixedString_operator_assign_BSFixedString(void*, unsigned __int64);
void BSInputEventQueue_PushOntoInputQueue(Object*, Result0*);

void BSInputEventQueue_AddKinectEvent(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = BSInputEventQueue_GetCachedEvent_KinectEvent(apThis, 6, &apThis->ke18, 3);
	if (r0)
	{
	r0->u24 = 0;
	BSFixedString_operator_assign_BSFixedString(&r0->k28, auiArg1);
	BSFixedString_operator_assign_BSFixedString(&r0->k38, auiArg2);
	r0->u34 = 0;
	BSInputEventQueue_PushOntoInputQueue(apThis, r0);
	}
}
}   // namespace ns_BSInputEventQueue_AddKinectEvent

// @f4 0x141b2d790
namespace ns_BSInputEventQueue_GetQueueHead {
struct ListNode {
    uint8_t pad0[0x18];
    void* pNext;
    uint32_t uiCount;
};

void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);

struct ReadGuard {
    void* pLock;

    ReadGuard(void* lock) : pLock(lock) { BSReadWriteLock_LockForRead(pLock); }
    ~ReadGuard() { if (pLock) BSReadWriteLock_UnlockRead(pLock); }
};

struct Queue {
    char pad0[0xed8];
    char lock;
    ListNode* pHead;
    ListNode* pTail;
    uint32_t uiCount;

    void* BSInputEventQueue_GetQueueHead(uint32_t& arTimeCount);
};

static inline bool ShouldAdvance(ListNode* cur, uint32_t* time) {
    return cur != 0 && cur->uiCount < *time;
}

void* Queue::BSInputEventQueue_GetQueueHead(uint32_t& arTimeCount) {
    ReadGuard guard(&lock);

    ListNode* cur = pHead;
    while (ShouldAdvance(cur, &arTimeCount))
        cur = (ListNode*)cur->pNext;

    arTimeCount = uiCount;

    return cur;
}
}   // namespace ns_BSInputEventQueue_GetQueueHead

// @f4 0x141b2d810
namespace ns_BSInputEventQueue_PushOntoInputQueue {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Node {
    uint8_t unk00[0x0c];
    uint32_t type0c;
    uint8_t unk10[8];
    Node* next18;
    uint32_t id20;
};

struct Obj {
    uint8_t unk00[0xed8];
    BSReadWriteLock lock;
    Node* head;
    Node* tail;
    uint32_t nextId;
};

extern "C" {
extern uint8_t bUseDebugGamepad_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_84;
void ControlMap_MapToUserEvent(void* p, Node* node);
}

void BSInputEventQueue_PushOntoInputQueue(Obj* self, Node* node) {
    AutoWriteLock guard(&self->lock);
    if (!self->head) {
        self->head = node;
    }
    if (self->tail) {
        self->tail->next18 = node;
    }
    self->tail = node;
    node->id20 = self->nextId++;
    node->next18 = 0;
    if (!bUseDebugGamepad_uValue_str || node->type0c != 1) {
        ControlMap_MapToUserEvent(BSTSingletonSDMBase_pinstanceS_84, node);
    }
}
}   // namespace ns_BSInputEventQueue_PushOntoInputQueue

// @f4 0x141b2d8b0
namespace ns_BSInputEventQueue_GetCachedEvent_ButtonEvent {
struct BSReadWriteLock {
    uint8_t data[8];
};

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
}

struct AutoWriteLock {
    BSReadWriteLock* lock;
    AutoWriteLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent* next;
    int32_t state;
    uint8_t pad24[0x1c];
};

struct BSInputEventQueue {
    uint8_t pad00[0xed8];
    BSReadWriteLock rwLock;
    InputEvent* head;
    InputEvent* tail;

    InputEvent* GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2d8b0
InputEvent* BSInputEventQueue::GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count) {
    InputEvent* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock guard(&rwLock);
        InputEvent* cur = head;
        InputEvent* found = 0;
        InputEvent* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_ButtonEvent

// @f4 0x141b2d9b0
namespace ns_BSInputEventQueue_GetCachedEvent_CharacterEvent {
struct BSReadWriteLock {
    uint8_t data[8];
};

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
}

struct AutoWriteLock {
    BSReadWriteLock* lock;
    AutoWriteLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent* next;
    int32_t state;
    uint8_t pad24[0xc];
};

struct BSInputEventQueue {
    uint8_t pad00[0xed8];
    BSReadWriteLock rwLock;
    InputEvent* head;
    InputEvent* tail;

    InputEvent* GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2d9b0
InputEvent* BSInputEventQueue::GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count) {
    InputEvent* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock guard(&rwLock);
        InputEvent* cur = head;
        InputEvent* found = 0;
        InputEvent* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_CharacterEvent

// @f4 0x141b2dac0
namespace ns_BSInputEventQueue_GetCachedEvent_CursorMoveEvent {
struct BSReadWriteLock {
    uint8_t data[8];
};

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
}

struct AutoWriteLock {
    BSReadWriteLock* lock;
    AutoWriteLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent* next;
    int32_t state;
    uint8_t pad24[0x1c];
};

struct BSInputEventQueue {
    uint8_t pad00[0xed8];
    BSReadWriteLock rwLock;
    InputEvent* head;
    InputEvent* tail;

    InputEvent* GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2dac0
InputEvent* BSInputEventQueue::GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count) {
    InputEvent* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock guard(&rwLock);
        InputEvent* cur = head;
        InputEvent* found = 0;
        InputEvent* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_CursorMoveEvent

// @f4 0x141b2dbc0
namespace ns_BSInputEventQueue_GetCachedEvent_DeviceConnectEvent {
enum INPUT_EVENT_TYPE {
    INPUT_EVENT_TYPE_BUTTON = 0
};

// src: PC_PDB_2019 (InputEvent: queued events are chained through pNext; a cached event is free while its
// timestamp is -1)
class InputEvent {
public:
    virtual ~InputEvent();
    uint8_t unk08[8];
    INPUT_EVENT_TYPE eEventType;   // 10
    InputEvent* pNext;             // 18
    int iTimeCode;                 // 20
};

// src: PC_PDB_2019 (0x30 bytes)
class DeviceConnectEvent : public InputEvent {
public:
    bool bConnected;   // 28
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock {
public:
    // src: BSReadWriteLock::LockForWrite
    void BSReadWriteLock_LockForWrite();
    // src: BSReadWriteLock::UnlockWrite
    void BSReadWriteLock_UnlockWrite();

    uint32_t uiWriterThread;
    volatile int32_t uiLock;
};

// Holds a read-write lock for writing while in scope.
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->BSReadWriteLock_UnlockWrite();
    }
    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (layout, 0xef8 bytes)
class BSInputEventQueue {
public:
    DeviceConnectEvent* GetCachedEvent(INPUT_EVENT_TYPE aeType, DeviceConnectEvent* const aArrayHeadA,
                                       unsigned char aCacheSize);

    uint8_t unk000[0xed8];
    BSReadWriteLock InputLock;   // ed8
    InputEvent* pQueueHead;      // ee0
    InputEvent* pQueueTail;      // ee8
    unsigned int uiEventTimeCounter;
};

// Returns a free event from the cache array; when all of them are in use, takes the oldest queued event of the
// same type out of the queue and reuses it.
// src: PC_PDB_2019 0x141b2dbc0
DeviceConnectEvent* BSInputEventQueue::GetCachedEvent(INPUT_EVENT_TYPE aeType,
                                                                          DeviceConnectEvent* const aArrayHeadA,
                                                                          unsigned char aCacheSize)
{
    DeviceConnectEvent* event = aArrayHeadA;
    unsigned char i = 1;
    while (event && event->iTimeCode != -1 && i < aCacheSize)
        event = &aArrayHeadA[i++];
    if (!event || event->iTimeCode != -1) {
        BSAutoWriteLock lock(&InputLock);
        InputEvent* found = 0;
        InputEvent* previous = 0;
        InputEvent* current = pQueueHead;
        while (!found && current) {
            if (current->eEventType == aeType && current->iTimeCode != -1) {
                found = current;
            } else {
                previous = current;
                current = current->pNext;
            }
        }
        if (found) {
            if (previous)
                previous->pNext = found->pNext;
            if (found == pQueueHead)
                pQueueHead = pQueueHead->pNext;
            if (found == pQueueTail)
                pQueueTail = previous;
            found->iTimeCode = -1;
            found->pNext = 0;
            event = (DeviceConnectEvent*)found;
        }
    }
    return event;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_DeviceConnectEvent

// @f4 0x141b2dcd0
namespace ns_BSInputEventQueue_GetCachedEvent_KinectEvent {
class BSReadWriteLock
{
public:
    uint32_t writerThread;
    uint32_t lockCount;

    void BSReadWriteLock_LockForWrite();
    void UnlockWrite();
};

struct WriteLockScope
{
    BSReadWriteLock* lock;
};

struct InputEvent
{
    const void* const* vtable;
    uint32_t device;
    int32_t deviceID;
    uint32_t eventType;
    uint32_t unk14;
    InputEvent* next;
    uint32_t timeCode;
    uint32_t handled;
};

struct KinectEvent : InputEvent
{
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct BSInputEventQueue
{
    uint8_t unk000[0xed8];
    BSReadWriteLock inputLock;
    InputEvent* queueHead;
    InputEvent* queueTail;

    KinectEvent* BSInputEventQueue_GetCachedEvent_KinectEvent(uint32_t eventType, KinectEvent* cache, uint8_t cacheSize);
};

KinectEvent* BSInputEventQueue::BSInputEventQueue_GetCachedEvent_KinectEvent(uint32_t eventType, KinectEvent* cache, uint8_t cacheSize)
{
    KinectEvent* result = cache;
    uint8_t index = 1;
    while (result && result->timeCode != 0xFFFFFFFF)
    {
        if (index >= cacheSize)
            break;
        result = &cache[index++];
    }
    if (result && result->timeCode == 0xFFFFFFFF)
        return result;

    WriteLockScope scope = {&inputLock};
    scope.lock->BSReadWriteLock_LockForWrite();
    InputEvent* current = queueHead;
    InputEvent* found = 0;
    InputEvent* previous = 0;
    while (!found && current)
    {
        if (current->eventType == eventType && current->timeCode != 0xFFFFFFFF)
        {
            found = current;
        }
        else
        {
            previous = current;
            current = current->next;
        }
    }
    if (found)
    {
        if (previous)
            previous->next = found->next;
        if (found == queueHead)
            queueHead = queueHead->next;
        if (found == queueTail)
            queueTail = previous;
        found->timeCode = 0xFFFFFFFF;
        found->next = 0;
        result = static_cast<KinectEvent*>(found);
    }
    if (scope.lock)
        scope.lock->UnlockWrite();
    return result;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_KinectEvent

// @f4 0x141b2ddd0
namespace ns_BSInputEventQueue_GetCachedEvent_MouseMoveEvent {
struct BSReadWriteLock {
    uint8_t data[8];
};

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
}

struct AutoWriteLock {
    BSReadWriteLock* lock;
    AutoWriteLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent* next;
    int32_t state;
    uint8_t pad24[0x1c];
};

struct BSInputEventQueue {
    uint8_t pad00[0xed8];
    BSReadWriteLock rwLock;
    InputEvent* head;
    InputEvent* tail;

    InputEvent* GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2ddd0
InputEvent* BSInputEventQueue::GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count) {
    InputEvent* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock guard(&rwLock);
        InputEvent* cur = head;
        InputEvent* found = 0;
        InputEvent* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_MouseMoveEvent

// @f4 0x141b2ded0
namespace ns_BSInputEventQueue_GetCachedEvent_ThumbstickEvent {
struct BSReadWriteLock {
    uint8_t data[8];
};

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
}

struct AutoWriteLock {
    BSReadWriteLock* lock;
    AutoWriteLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent* next;
    int32_t state;
    uint8_t pad24[0x24];
};

struct BSInputEventQueue {
    uint8_t pad00[0xed8];
    BSReadWriteLock rwLock;
    InputEvent* head;
    InputEvent* tail;

    InputEvent* GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2ded0
InputEvent* BSInputEventQueue::GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count) {
    InputEvent* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock guard(&rwLock);
        InputEvent* cur = head;
        InputEvent* found = 0;
        InputEvent* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_ThumbstickEvent

// @f4 0x142aed700
namespace ns_init_IDEvent_DisabledEventSC {
class BSFixedString;

extern BSFixedString IDEvent_DisabledEventSC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IDEvent_DisabledEventSC();
extern int atexit_atonexit(void (*cleanup)());

void init_IDEvent_DisabledEventSC()
{
    BSFixedString_ctor_char(&IDEvent_DisabledEventSC, "DISABLED");
    atexit_atonexit(atexit_IDEvent_DisabledEventSC);
}
}   // namespace ns_init_IDEvent_DisabledEventSC

// @f4 0x142aed730
namespace ns_init_IDEvent_UnmappedEventSC {
class BSFixedString;

extern BSFixedString IDEvent_UnmappedEventSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IDEvent_UnmappedEventSC();

// src: The initializer's string literal supplies the name.
void InitializeUnmappedFixedString()
{
    BSFixedString_ctor_char(&IDEvent_UnmappedEventSC, "Unmapped");
    atexit_atonexit(atexit_IDEvent_UnmappedEventSC);
}
}   // namespace ns_init_IDEvent_UnmappedEventSC

// @f4 0x142bfd9f0
namespace ns_atexit_IDEvent_DisabledEventSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IDEvent_DisabledEventSC;
void BSFixedString_dtor(void *object);

void atexit_IDEvent_DisabledEventSC() { BSFixedString_dtor(&IDEvent_DisabledEventSC); }
}   // namespace ns_atexit_IDEvent_DisabledEventSC

// @f4 0x142bfda00
namespace ns_atexit_IDEvent_UnmappedEventSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IDEvent_UnmappedEventSC;
void BSFixedString_dtor(void *object);

void atexit_IDEvent_UnmappedEventSC() { BSFixedString_dtor(&IDEvent_UnmappedEventSC); }
}   // namespace ns_atexit_IDEvent_UnmappedEventSC
