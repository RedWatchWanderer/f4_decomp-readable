// Functions of shared/tesforms/world/TESLandTexture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSimpleList.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <float.h>

// @f4 0x1403ab460
namespace ns_TESLandTexture_QueueTexture {
struct TESLandTexture_QueueTexture_Object;
void BGSTextureSet_QueueTextureSet(TESLandTexture_QueueTexture_Object* object, void* a, void* b, bool flag);

// Reasoned: forwards to the object at 0x20 (with the flag set) when there is one.
struct TESLandTexture_QueueTexture_Owner
{
    void TESLandTexture_QueueTexture(void* a, void* b);

    uint8_t               unk00[0x20];
    TESLandTexture_QueueTexture_Object* object; // 0x20
};

void TESLandTexture_QueueTexture_Owner::TESLandTexture_QueueTexture(void* a, void* b)
{
    if (object)
        BGSTextureSet_QueueTextureSet(object, a, b, true);
}
}   // namespace ns_TESLandTexture_QueueTexture

// @f4 0x1403ab480
namespace ns_TESLandTexture_GetGrassList {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* TESLandTexture_GetGrassList(UnkObject* self) {
    return &self->unk40;
}
}   // namespace ns_TESLandTexture_GetGrassList

// @f4 0x1403ab490
namespace ns_TESLandTexture_AddGrass {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Node : public BSSimpleList<void*>
{
    explicit Node(const BSSimpleList<void*>* o) throw() { m_item = o->m_item; m_pkNext = 0; }
};

struct Owner
{
    char pad00[0x40];
    BSSimpleList<void*> list;       // 0x40

    void TESLandTexture_AddGrass(void* item);
};

void Owner::TESLandTexture_AddGrass(void* item)
{
    ScopedMemoryContext scope(0x62);
    if (item)
    {
        BSSimpleList<void*>* head = &list;
        for (BSSimpleList<void*>* it = head; it; it = it->m_pkNext)
        {
            if (it->m_item == item)
                return;
        }
        if (head->m_item)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x10, 0, false);
            BSSimpleList<void*>* node = memory ? new (memory) Node(head) : 0;
            node->m_pkNext = head->m_pkNext;
            head->m_pkNext = node;
        }
        head->m_item = item;
    }
}
}   // namespace ns_TESLandTexture_AddGrass

// @f4 0x1403ab590
namespace ns_TESLandTexture_RemoveGrass {
// Inside the thread's memory context 0x62: when a key is given, the part at +0x40 handles it (BSSimpleList_TESGrass_Remove,
// key by reference). Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Key;

struct Part
{
    void BSSimpleList_TESGrass_Remove(Key* const& key, void* second, void* third) throw();
};

struct Owner
{
    void Run(Key* key);

    char unk00[0x40];
    Part part;   // 40
};

void Owner::Run(Key* key)
{
    MemoryContextScope scope(0x62);
    if (key)
        part.BSSimpleList_TESGrass_Remove(key, 0, 0);
}
}   // namespace ns_TESLandTexture_RemoveGrass

// @f4 0x1403ab5f0
namespace ns_TESLandTexture_GetBaseImage {
typedef uint32_t code_t(...);

struct TESLandTexture
{
    uint8_t pad0[0x20];
    int64_t* pTextureSet;
};

void TESLandTexture_GetBaseImage(TESLandTexture* self, int64_t** a2)
{
    int64_t* h10 = 0;
    int64_t* tex = self->pTextureSet;
    if (tex)
    {
        (**(code_t**)(*(int64_t*)((uint8_t*)tex + 0x68) + 0x158))((uint8_t*)tex + 0x68, 0, &h10, 0);
    }
    int64_t* old = *a2;
    if (old != h10)
    {
        int64_t* pNew = h10;
        if (h10)
        {
            _InterlockedIncrement((long*)(h10 + 1));
        }
        *a2 = pNew;
        if (old)
        {
            long n = _InterlockedDecrement((long*)(old + 1));
            if (n == 0)
            {
                (**(code_t**)(*old + 8))();
            }
        }
    }
    if (h10)
    {
        int64_t* q = h10;
        long n = _InterlockedDecrement((long*)(q + 1));
        if (n == 0)
        {
            (**(code_t**)(*q + 8))(q);
        }
    }
}
}   // namespace ns_TESLandTexture_GetBaseImage

// @f4 0x1403ab690
namespace ns_TESLandTexture_GetHavokMaterialType {
struct Data
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60;
    unsigned int value;
};
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28;
    Data* data;
};

// src: reasoned - reads an optional data object's integer value, returning zero when absent.
unsigned int GetOptionalDataValue(const Record* record)
{
    if (record->data)
        return record->data->value;
    return 0;
}
}   // namespace ns_TESLandTexture_GetHavokMaterialType

// @f4 0x1403ab6b0
namespace ns_TESLandTexture_GetHavokFrictionValue {
extern float real_3f800000;
extern float real_3c23d70a;

// Reasoned: the byte level (0x28) scaled, capped at the limit.
struct TESLandTexture_GetHavokFrictionValue_Object
{
    float TESLandTexture_GetHavokFrictionValue() const;

    uint8_t unk00[0x28];
    uint8_t level; // 0x28
};

float TESLandTexture_GetHavokFrictionValue_Object::TESLandTexture_GetHavokFrictionValue() const
{
    float v = level * real_3c23d70a;
    if (v > real_3f800000)
        v = real_3f800000;
    return v;
}
}   // namespace ns_TESLandTexture_GetHavokFrictionValue

// @f4 0x1403ab6e0
namespace ns_TESLandTexture_GetHavokRestitutionValue {
struct Object {
    uint8_t unk00[0x29];
    uint8_t level;
};

extern const float real_3ffeb852;
extern const float real_3c23d70a;

// The level scaled by a constant, capped at the maximum.
float TESLandTexture_GetHavokRestitutionValue(Object* object)
{
    float maximum = real_3ffeb852;
    float value = object->level * real_3c23d70a;
    if (value > maximum)
        return maximum;
    return value;
}
}   // namespace ns_TESLandTexture_GetHavokRestitutionValue

// @f4 0x1403ab710
namespace ns_TESLandTexture_GetSpecularExponent {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

unsigned int TESLandTexture_GetSpecularExponent(UnkObject* self) {
    return self->unk38;
}
}   // namespace ns_TESLandTexture_GetSpecularExponent

// @f4 0x1403ab720
namespace ns_TESLandTexture_SetSpecularExponent {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    bool value;
};

// Stores the incoming value into the object's field.
void TESLandTexture_SetSpecularExponent(Owner* p, bool value) { p->value = value; }
}   // namespace ns_TESLandTexture_SetSpecularExponent

// @f4 0x1403ab730
namespace ns_lambda_34f346f2_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_34f346f2_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_34f346f2_ctor

// @f4 0x1403ab740
namespace ns_lambda_34f346f2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_34f346f2_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_34f346f2_operator_call

// @f4 0x1403ab7d0
namespace ns_lambda_f9728c43_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_f9728c43_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_f9728c43_operator_call

// @f4 0x1403ab820
namespace ns_lambda_f9728c43_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f9728c43_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_f9728c43_helper_func_cdecl

// @f4 0x1403ab8b0
namespace ns_ConcreteFormFactory_TESLandTexture_23_ctor {
class TESForm;
class TESLandTexture;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESLandTexture, 23>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(23, this);
}
}   // namespace ns_ConcreteFormFactory_TESLandTexture_23_ctor

// @f4 0x1403ab920
namespace ns_BSSimpleList_TESGrass_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESGrass_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESGrass_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESGrass_dtor

// @f4 0x1403ab9c0
namespace ns_ConcreteFormFactory_TESLandTexture_23_dtor {
class TESForm;
class TESLandTexture;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(23);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESLandTexture_23_dtor

// @f4 0x1403aba20
namespace ns_BSSimpleList_TESGrass_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESGrass_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESGrass_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESGrass_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESGrass_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESGrass_scalar_deleting_dtor

// @f4 0x1403aba80
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESLandTexture_23_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLandTexture;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESLandTexture, 23>* ConcreteFormFactory_TESLandTexture_23_scalar_deleting_dtor(ConcreteFormFactory<TESLandTexture, 23>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESLandTexture_23_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403abaf0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLandTexture;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESLandTexture, 23>* ConcreteObjectFormFactory_TESLandTexture_23_24_4_scalar_deleting_dtor(ConcreteFormFactory<TESLandTexture, 23>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403abb60
namespace ns_TESLandTexture_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
extern void* TESLandTexture_vftable[];
void TESLandTexture_ClearData(Object* apThis);
void BSSimpleList_TESGrass_dtor(void* apThis);
void TESForm_dtor(Object* apThis);

Object* TESLandTexture_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = TESLandTexture_vftable;
	TESLandTexture_ClearData(apThis);
	BSSimpleList_TESGrass_dtor(&apThis->k40);
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_TESLandTexture_scalar_deleting_dtor

// @f4 0x1403abbd0
namespace ns_BSSimpleList_TESGrass_AddHead {
struct ListEntry
{
    void* item;
    ListEntry* next;

    explicit ListEntry(void* value) : item(value), next(0) {}
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* AllocateListEntry()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ListEntry), 0, false);
}

typedef ListEntry* (*CreateEntry)(void* item, void* context);

void BSSimpleList_TESGrass_AddHead(ListEntry* head, void* const& item, CreateEntry create, void* context)
{
    void* value = item;
    if (value)
    {
        if (head->item)
        {
            ListEntry* previous;
            if (create)
                previous = create(head->item, context);
            else
                previous = new (AllocateListEntry()) ListEntry(head->item);
            previous->next = head->next;
            head->next = previous;
            value = item;
        }
        head->item = value;
    }
}
}   // namespace ns_BSSimpleList_TESGrass_AddHead

// @f4 0x1403abc70
namespace ns_BSSimpleList_TESGrass_AddTail {
struct ListItem;

struct ListNode
{
    ListItem* item;
    ListNode* next;

    explicit ListNode(ListItem* value) : item(value), next(0) {}
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

typedef ListNode* (*CreateListNode)(ListItem* item, void* context);

void BSSimpleList_TESGrass_AddTail(ListNode* head, ListItem* const& item, CreateListNode createNode, void* context)
{
    if (item)
    {
        ListNode* tail = head;
        while (tail->next)
        {
            tail = tail->next;
        }
        if (tail->item)
        {
            if (createNode)
            {
                tail->next = createNode(item, context);
                return;
            }
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
            tail->next = storage ? new (storage) ListNode(item) : 0;
        }
        else
        {
            tail->item = item;
        }
    }
}
}   // namespace ns_BSSimpleList_TESGrass_AddTail

// @f4 0x1403abd40
namespace ns_ConcreteFormFactory_TESLandTexture_23_Create {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class TESGrass;
class BGSTextureSet;
class BGSMaterialType;

class TESForm
{
public:
    TESForm() throw();
    virtual void FormSlot0();
    void SetInitialized(bool initialized) throw();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

struct TEXTURE_HAVOK_DATA
{
    uint8_t friction;
    uint8_t restitution;
};

// BSSimpleList<TESGrass*> with the engine's inline default ctor (empty list)
struct GrassList : BSSimpleList<TESGrass*>
{
    GrassList() throw() { m_item = 0; m_pkNext = 0; }
};

// src: RTTI (class name)
class TESLandTexture : public TESForm
{
public:
    TESLandTexture() throw()
    {
        formType = 0x17;
        SetInitialized(true);
        pTextureSet = 0;
        HavokData.friction = 0x1e;
        HavokData.restitution = 0x1e;
        pMaterialType = 0;
        cSpecularExponent = 0x1e;
        iShaderTextureIndex = -1;
    }
    virtual void FormSlot0();

    BGSTextureSet* pTextureSet;                  // 0x20
    TEXTURE_HAVOK_DATA HavokData;                // 0x28
    BGSMaterialType* pMaterialType;              // 0x30
    uint8_t cSpecularExponent;                   // 0x38
    int iShaderTextureIndex;                     // 0x3c
    GrassList TextureGrassList;        // 0x40
};

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    virtual TESForm* Create();
};

// src: PC_PDB_2019 0x1403abd40
template <>
TESForm* ConcreteFormFactory<TESLandTexture, 23>::Create()
{
    return new TESLandTexture;
}
}   // namespace ns_ConcreteFormFactory_TESLandTexture_23_Create

// @f4 0x1403abde0
namespace ns_ConcreteFormFactory_TESLandTexture_23_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLandTexture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLandTextureFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x17);
}
}   // namespace ns_ConcreteFormFactory_TESLandTexture_23_GetFormID

// @f4 0x1403abdf0
namespace ns_ConcreteFormFactory_TESLandTexture_23_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESLandTexture_23_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESLandTexture_23_GetFormName

// @f4 0x1403abe00
namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLandTexture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLandTextureFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_GetObjectCategory

// @f4 0x1403abe10
namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESLandTexture_23_24_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_GetObjectName

// @f4 0x1403abe20
namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLandTexture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESLandTextureFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x18);
}
}   // namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_GetObjectType

// @f4 0x1403abe30
namespace ns_BSSimpleList_TESGrass_IsInList {
struct ListNode
{
    uint64_t value;
    ListNode* next;
};

bool BSSimpleList_TESGrass_IsInList(ListNode* node, const uint64_t& value)
{
    while (node != NULL && node->value != value)
        node = node->next;
    return node != NULL;
}
}   // namespace ns_BSSimpleList_TESGrass_IsInList

// @f4 0x1403abe50
namespace ns_BSSimpleList_TESGrass_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_TESGrass_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESGrass_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_TESGrass_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_TESGrass_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESGrass_Remove

// @f4 0x1403abf80
namespace ns_BSSimpleList_TESGrass_RemoveAll {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_TESGrass_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_TESGrass_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_TESGrass_RemoveAll

// @f4 0x1403ac050
namespace ns_BSSimpleList_TESGrass_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_TESGrass_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_TESGrass_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_TESGrass_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_TESGrass_RemoveHead

// @f4 0x1429cbeb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture

// @f4 0x1429cbec0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture_2

// @f4 0x1429cbed0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESLandTexture {
extern unsigned char EmptyIdentifierSC_TESLandTexture[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESLandTexture()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESLandTexture, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESLandTexture

// @f4 0x1429cbee0
namespace ns_init_sLandTextureFactory {
extern void* sLandTextureFactory;
extern void* ConcreteObjectFormFactory_TESLandTexture_23_24_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sLandTextureFactory();
int atexit_atonexit(void (*apFunc)());

void init_sLandTextureFactory()
{
	IFormFactory_RegisterFormFactory(0x17, &sLandTextureFactory);
	sLandTextureFactory = ConcreteObjectFormFactory_TESLandTexture_23_24_4_vftable;
	atexit_atonexit(atexit_sLandTextureFactory);
}
}   // namespace ns_init_sLandTextureFactory

// @f4 0x142b68f50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture

// @f4 0x142b68f60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESLandTexture_2
