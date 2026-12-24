// Functions of gamebryo/corelibs/nimain/NiBackToFrontAccumulator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141bda710
namespace ns_NiBackToFrontAccumulator_CreateClone {
class NiCloningProcess;

struct SavedContext
{
    uint32_t value;
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* NiBackToFrontAccumulator_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// src: RTTI
class NiBackToFrontAccumulator
{
public:
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    void* unk20;
    uint32_t unk28;
    uint64_t unk30;
    void* unk38;
    void* unk40;
    uint32_t unk48;

    void NiAccumulator_ctor();
    void NiAccumulator_CopyMembers(NiBackToFrontAccumulator* clone, NiCloningProcess& process);
    NiBackToFrontAccumulator* Construct()
    {
        NiAccumulator_ctor();
        vtable = NiBackToFrontAccumulator_vftable;
        unk28 = 0;
        unk18 = 0;
        unk20 = 0;
        unk30 = 0;
        unk38 = 0;
        unk40 = 0;
        unk48 = 0;
        return this;
    }

    NiBackToFrontAccumulator* CreateClone(NiCloningProcess& process);
};

// src: RTTI (NiBackToFrontAccumulator vtable slot 26, the NiObject clone factory)
NiBackToFrontAccumulator* NiBackToFrontAccumulator::CreateClone(NiCloningProcess& process)
{
    SavedContext saved = { etMemContextS_2 };
    etMemContextS_2 = 0x3B;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
    NiBackToFrontAccumulator* clone = memory ? static_cast<NiBackToFrontAccumulator*>(memory)->Construct() : 0;
    NiAccumulator_CopyMembers(clone, process);
    etMemContextS_2 = saved.value;
    return clone;
}
}   // namespace ns_NiBackToFrontAccumulator_CreateClone

// @f4 0x141bda800
namespace ns_NiBackToFrontAccumulator_CopyMembers {
void NiAccumulator_CopyMembers();

void NiBackToFrontAccumulator_CopyMembers(void)
{
    NiAccumulator_CopyMembers();
    return;
}
}   // namespace ns_NiBackToFrontAccumulator_CopyMembers

// @f4 0x141bda810
namespace ns_NiBackToFrontAccumulator_LoadBinary {
void NiAccumulator_LoadBinary();

void NiBackToFrontAccumulator_LoadBinary(void)
{
    NiAccumulator_LoadBinary();
    return;
}
}   // namespace ns_NiBackToFrontAccumulator_LoadBinary

// @f4 0x141bda820
namespace ns_NiBackToFrontAccumulator_LinkObject {
void NiAccumulator_LinkObject();

void NiBackToFrontAccumulator_LinkObject(void)
{
    NiAccumulator_LinkObject();
    return;
}
}   // namespace ns_NiBackToFrontAccumulator_LinkObject

// @f4 0x141bda830
namespace ns_NiBackToFrontAccumulator_RegisterStreamables {
void NiAccumulator_RegisterStreamables();

void NiBackToFrontAccumulator_RegisterStreamables(void)
{
    NiAccumulator_RegisterStreamables();
    return;
}
}   // namespace ns_NiBackToFrontAccumulator_RegisterStreamables

// @f4 0x141bda840
namespace ns_NiBackToFrontAccumulator_SaveBinary {
void NiAccumulator_SaveBinary();

void NiBackToFrontAccumulator_SaveBinary(void)
{
    NiAccumulator_SaveBinary();
    return;
}
}   // namespace ns_NiBackToFrontAccumulator_SaveBinary

// @f4 0x141bda850
namespace ns_NiBackToFrontAccumulator_IsEqual {
unsigned char NiAccumulator_IsEqual();

bool NiBackToFrontAccumulator_IsEqual()
{
    unsigned char result = NiAccumulator_IsEqual();
    return result != 0;
}
}   // namespace ns_NiBackToFrontAccumulator_IsEqual

// @f4 0x141bda870
namespace ns_NiBackToFrontAccumulator_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class NiAccumulator : public NiObject
{
public:
    NiAccumulator() throw();
    void* m_pkCamera;   // 0x10
};

class BSGeometry;

struct NiTPointerList_NiBackToFrontAccumulator_CreateObject
{
    NiTPointerList_NiBackToFrontAccumulator_CreateObject() throw() { m_uiCount = 0; m_pkFirst = 0; m_pkLast = 0; }
    void* m_pkFirst;
    void* m_pkLast;
    uint32_t m_uiCount;
};

class NiBackToFrontAccumulator : public NiAccumulator
{
public:
    NiBackToFrontAccumulator() throw()
        : m_iNumItems(0), m_iMaxItems(0),
          m_ppkItems(0), m_pfDepths(0), m_iCurrItem(0) {}
    virtual void Slot0();

    static NiObject* CreateObject();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    NiTPointerList_NiBackToFrontAccumulator_CreateObject m_kItems;   // 0x18
    int m_iNumItems;            // 0x30
    int m_iMaxItems;            // 0x34
    BSGeometry** m_ppkItems;    // 0x38
    float* m_pfDepths;          // 0x40
    int m_iCurrItem;            // 0x48
};

// src: PC_PDB_2019 0x141bda870
NiObject* NiBackToFrontAccumulator::CreateObject()
{
    ScopedMemoryContext context(0x3b);
    return new NiBackToFrontAccumulator;
}
}   // namespace ns_NiBackToFrontAccumulator_CreateObject

// @f4 0x141bda940
namespace ns_NiBackToFrontAccumulator_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};
extern void* NiBackToFrontAccumulator_vftable[];
void NiAccumulator_ctor(Object* apThis);

Object* NiBackToFrontAccumulator_ctor(Object* apThis)
{
	NiAccumulator_ctor(apThis);
	apThis->pVtable = NiBackToFrontAccumulator_vftable;
	apThis->u28 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace ns_NiBackToFrontAccumulator_ctor

// @f4 0x141bdaa60
namespace ns_NiBackToFrontAccumulator_RegisterObjectArray {
class NiAVObject;

// src: modding community (Gamebryo NiTListItem: next, previous, element)
struct NiTListItem {
    NiTListItem* next;      // 00
    NiTListItem* previous;  // 08
    NiAVObject* element;    // 10
};

// src: modding community (Gamebryo NiTPointerAllocator: hands out list nodes and counts them)
struct NiTPointerAllocator {
    uint32_t count;  // 00
};

NiTListItem* BSPointerAllocator_Allocate(NiTPointerAllocator* allocator);  // NiTPointerAllocator::Allocate

// src: modding community (Gamebryo NiVisibleArray: the objects and their count)
struct NiVisibleArray {
    NiAVObject** objects;  // 00
    uint32_t count;        // 08
};

// src: RTTI (.?AVNiBackToFrontAccumulator@@); fields from this function, names from the modding community (Gamebryo)
class NiBackToFrontAccumulator {
public:
    virtual ~NiBackToFrontAccumulator();

    void* unk08;
    void* unk10;
    NiTListItem* head;                // 18
    NiTListItem* tail;                // 20
    NiTPointerAllocator allocator;    // 28
};

// src: modding community (NiAccumulator::RegisterObjectArray, slot 42, overridden by NiBackToFrontAccumulator) and
// RTTI. Appends every visible object to the accumulator's list, to be sorted back to front later.
void RegisterObjectArray(NiBackToFrontAccumulator* accumulator, NiVisibleArray& array)
{
    uint32_t count = array.count;
    for (uint32_t i = 0; i < count; ++i) {
        NiAVObject* object = array.objects[i];
        NiTListItem* item = BSPointerAllocator_Allocate(&accumulator->allocator);
        item->element = object;
        item->next = 0;
        item->previous = accumulator->tail;
        if (accumulator->tail) {
            accumulator->tail->next = item;
        } else {
            accumulator->head = item;
        }
        ++accumulator->allocator.count;
        accumulator->tail = item;
    }
}
}   // namespace ns_NiBackToFrontAccumulator_RegisterObjectArray

// @f4 0x141bdab10
namespace ns_NiBackToFrontAccumulator_FinishAccumulating {
class NiAlphaAccumulator;

void NiBackToFrontAccumulator_FinishAccumulating(NiAlphaAccumulator*)
{
}
}   // namespace ns_NiBackToFrontAccumulator_FinishAccumulating

// @f4 0x141bdad10
namespace ns_NiTPointerList_BSGeometry_dtor {
struct ListNode
{
    ListNode* next;
    ListNode* previous;
    void* value;
};

struct ListAllocator
{
    uint32_t count;

    void BSPointerAllocator_Deallocate(ListNode* node);
};

struct ObjectList
{
    ListNode* head;
    ListNode* tail;
    ListAllocator allocator;

    void NiTPointerList_BSGeometry_dtor();
};

void ObjectList::NiTPointerList_BSGeometry_dtor()
{
    ListNode* cursor = head;
    while (cursor)
    {
        ListNode* node = cursor;
        cursor = cursor->next;
        node->value = 0;
        allocator.BSPointerAllocator_Deallocate(node);
    }
    allocator.count = 0;
    head = 0;
    tail = 0;
}
}   // namespace ns_NiTPointerList_BSGeometry_dtor

// @f4 0x141bdad70
namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSGeometry_dtor {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode
{
    ListNode* next;
    void* data;
    ListNode* link;
};

struct NodeAllocator;

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

struct NodeList
{
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

void NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSGeometry_dtor(NodeList* list)
{
    ListNode* node = list->head;
    while (node)
    {
        ListNode* cur = node;
        node = node->next;
        cur->link = 0;
        BSPointerAllocator_Deallocate(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSGeometry_dtor

// @f4 0x141bdadd0
namespace ns_NiBackToFrontAccumulator_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiBackToFrontAccumulator;

void NiBackToFrontAccumulator_dtor(NiBackToFrontAccumulator* object);  // NiBackToFrontAccumulator's destructor

// src: RTTI (slot 0 of NiBackToFrontAccumulator's vtable, .?AVNiBackToFrontAccumulator@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiBackToFrontAccumulator* object, unsigned int flags)
{
    NiBackToFrontAccumulator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiBackToFrontAccumulator_scalar_deleting_dtor

// @f4 0x141bdae60
namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSGeometry_AddTail {
struct QueueNode {
    QueueNode* next;
    QueueNode* previous;
    void* value;
};

extern "C" QueueNode* BSPointerAllocator_Allocate(uint32_t* count);

struct NodeQueue {
    QueueNode* head;
    QueueNode* tail;
    uint32_t count;

    void NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSGeometry_AddTail(void* const& value);
};

void NodeQueue::NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSGeometry_AddTail(void* const& value)
{
    QueueNode* node = BSPointerAllocator_Allocate(&count);
    node->value = value;
    node->next = 0;
    node->previous = tail;
    if (tail)
        tail->next = node;
    else
        head = node;
    ++count;
    tail = node;
}
}   // namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSGeometry_AddTail

// @f4 0x141bdaf00
namespace ns_NiBackToFrontAccumulator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBackToFrontAccumulator_ms_RTTI;

class NiBackToFrontAccumulator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBackToFrontAccumulator::GetRTTI() const
{
    return &NiBackToFrontAccumulator_ms_RTTI;
}
}   // namespace ns_NiBackToFrontAccumulator_GetRTTI

// @f4 0x141bdaf10
namespace ns_NiTListBase_NiTPointerAllocator_unsigned_int64_BSGeometry_GetSize {
struct Object
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t NiTListBase_NiTPointerAllocator_unsigned_int64_BSGeometry_GetSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_NiTListBase_NiTPointerAllocator_unsigned_int64_BSGeometry_GetSize

// @f4 0x141bdaf20
namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSGeometry_NewItem {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSGeometry_NewItem(Object* apArg1)
{
    BSPointerAllocator_Allocate(&apArg1->m10);
}
}   // namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSGeometry_NewItem

// @f4 0x141bdaf30
namespace ns_NiTPointerListBase_RemoveAll_NiBackToFrontAccumulator {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode
{
    ListNode* next;
    void* data;
    ListNode* link;
};

struct NodeAllocator;

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

struct NodeList
{
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

void NiTPointerListBase_RemoveAll_NiBackToFrontAccumulator(NodeList* list)
{
    ListNode* node = list->head;
    while (node)
    {
        ListNode* cur = node;
        node = node->next;
        cur->link = 0;
        BSPointerAllocator_Deallocate(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace ns_NiTPointerListBase_RemoveAll_NiBackToFrontAccumulator

// @f4 0x141bdaf90
namespace ns_NiTPointerListBase_RemoveHead_NiBackToFrontAccumulator {
struct ListNode
{
    ListNode* next;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct Object
{
    ListNode* first;
    uint64_t unknown008;
    uint32_t unknown010;
};

void BSPointerAllocator_Deallocate(uint32_t* value, ListNode* node);

uint64_t NiTPointerListBase_RemoveHead_NiBackToFrontAccumulator(Object* object)
{
    ListNode* node = object->first;
    ListNode* nextNode = node->next;
    object->first = nextNode;
    if (nextNode != NULL)
        nextNode->unknown008 = 0;
    else
        object->unknown008 = 0;
    uint64_t result = node->unknown010;
    node->unknown010 = 0;
    BSPointerAllocator_Deallocate(&object->unknown010, node);
    --object->unknown010;
    return result;
}
}   // namespace ns_NiTPointerListBase_RemoveHead_NiBackToFrontAccumulator

// @f4 0x142af03d0
namespace ns_init_NiBackToFrontAccumulator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBackToFrontAccumulator_ms_RTTI;
extern TypeInfo NiAccumulator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBackToFrontAccumulator type by name.  src: STRING "NiBackToFrontAccumulator"
void init_NiBackToFrontAccumulator_ms_RTTI()
{
    NiRTTI_ctor(&NiBackToFrontAccumulator_ms_RTTI, "NiBackToFrontAccumulator", &NiAccumulator_ms_RTTI);
}
}   // namespace ns_init_NiBackToFrontAccumulator_ms_RTTI
