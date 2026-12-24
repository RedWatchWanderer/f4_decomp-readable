// Functions of shared/tesforms/gameplay/BGSMessage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <new>
#include "BSTArray.h"
#include <Windows.h>
#include <windows.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x1404b6000
namespace ns_MESSAGEBOX_BUTTON_ctor {
// MESSAGEBOX_BUTTON_ctor: runs BGSLocalizedString_ctor_void on itself and TESCondition_ctor on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part {
    uint64_t unk00;  // 00

    void TESCondition_ctor();
};

struct Object {
    uint64_t unk00;  // 00
    Part part;  // 08

    void BGSLocalizedString_ctor_void();
    Object* MESSAGEBOX_BUTTON_ctor();
};

Object* Object::MESSAGEBOX_BUTTON_ctor()
{
    BGSLocalizedString_ctor_void();
    part.TESCondition_ctor();
    return this;
}
}   // namespace ns_MESSAGEBOX_BUTTON_ctor

// @f4 0x1404b6020
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_MESSAGEBOX_BUTTON_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_MESSAGEBOX_BUTTON_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_dtor

// @f4 0x1404b60c0
namespace ns_ConcreteFormFactory_BGSMessage_108_dtor {
class TESForm;
class BGSMessage;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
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
ConcreteFormFactory<BGSMessage, 108>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(108);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSMessage_108_dtor

// @f4 0x1404b6120
namespace ns_MESSAGEBOX_BUTTON_dtor {
struct FixedString {
    const char* data;
};
// BSFixedString destructor.
void BSFixedStringCS_dtor(FixedString* string);
// Destructor of the member at +8.
void TESCondition_dtor(void* member);

// A named entry: the name, then its data.
struct NamedEntry {
    FixedString name;  // 00
    char data[8];               // 08

    void MESSAGEBOX_BUTTON_dtor();
};

// Destructor: destroy the data, then the name.
void NamedEntry::MESSAGEBOX_BUTTON_dtor()
{
    TESCondition_dtor(data);
    BSFixedStringCS_dtor(&name);
}
}   // namespace ns_MESSAGEBOX_BUTTON_dtor

// @f4 0x1404b6140
namespace ns_TESForm_DefaultFormIDResolver_BGSMenuIcon_operator_call {
// src: RTTI
class BGSMenuIcon : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMenuIcon.
BGSMenuIcon* TESForm_DefaultFormIDResolver_BGSMenuIcon_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSMenuIcon*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSMenuIcon_operator_call

// @f4 0x1404b6190
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_scalar_deleting_dtor {
typedef struct BSSimpleList_MESSAGEBOX_BUTTON BSSimpleList_MESSAGEBOX_BUTTON;

void BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(BSSimpleList_MESSAGEBOX_BUTTON *thisPtr, int64_t arg2, int64_t arg3);
void MemoryManager_UpdateInitState(unsigned char *initFlag, unsigned int *fence);
void MemoryManager_Deallocate(unsigned char *cbuffer, void *ptr, int64_t isVirtual);

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

BSSimpleList_MESSAGEBOX_BUTTON * BSSimpleList_MESSAGEBOX_BUTTON_scalar_deleting_dtor(BSSimpleList_MESSAGEBOX_BUTTON *thisPtr, int shouldDeallocate)
{
	BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(thisPtr, 0, 0);
	if (shouldDeallocate & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
		{
			MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		}
		MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, 0);
	}
	return thisPtr;
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_scalar_deleting_dtor

// @f4 0x1404b61f0
namespace ns_ConcreteFormFactory_BGSMessage_108_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSMessage (form type 0x6c).
struct BGSMessageFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSMessage_108_vftable; // ConcreteFormFactory<BGSMessage, 108> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSMessageFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMessage,108> (scalar deleting destructor)
BGSMessageFormFactory* BGSMessageFormFactory_DeletingDestructor(BGSMessageFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSMessage_108_vftable;
    IFormFactory_UnregisterFormFactory(0x6c);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_BGSMessage_108_scalar_deleting_dtor

// @f4 0x1404b6260
namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSMessage_108_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMessage; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMessage(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSMessage_108_vftable;
    IFormFactory_UnregisterFormFactory(108);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_scalar_deleting_dtor

// @f4 0x1404b62d0
namespace ns_BGSMessage_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSMessage_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMessage_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSMessage_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSMessage_scalar_deleting_dtor

// @f4 0x1404b6330
namespace ns_MESSAGEBOX_BUTTON_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void TESCondition_dtor(void*, int);
void BSFixedStringCS_dtor(void*);

void* MESSAGEBOX_BUTTON_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TESCondition_dtor((char*)apArg1 + 8, apArg2);
    BSFixedStringCS_dtor(apArg1);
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
}   // namespace ns_MESSAGEBOX_BUTTON_scalar_deleting_dtor

// @f4 0x1404b63a0
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_AddHead {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_MESSAGEBOX_BUTTON_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_AddHead

// @f4 0x1404b6440
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_MESSAGEBOX_BUTTON_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_MESSAGEBOX_BUTTON_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_AddTail

// @f4 0x1404b6510
namespace ns_ConcreteFormFactory_BGSMessage_108_Create {
class MemoryManager;
class BGSMessage;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMessage* BGSMessage_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMessage, static_cast<ENUM_FORM_ID>(108)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSMessage* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSMessage* ConcreteFormFactory<BGSMessage, static_cast<ENUM_FORM_ID>(108)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x80;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSMessage_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSMessage_108_Create

// @f4 0x1404b6570
namespace ns_ConcreteFormFactory_BGSMessage_108_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMessage factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMessageFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x6c);
}
}   // namespace ns_ConcreteFormFactory_BGSMessage_108_GetFormID

// @f4 0x1404b6580
namespace ns_ConcreteFormFactory_BGSMessage_108_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSMessage_108_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSMessage_108_GetFormName

// @f4 0x1404b6590
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_GetItem {
// Returns the object itself.
void* BSSimpleList_MESSAGEBOX_BUTTON_GetItem(void* self) { return self; }
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_GetItem

// @f4 0x1404b65a0
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_MESSAGEBOX_BUTTON_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_GetNext

// @f4 0x1404b65b0
namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMessage factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMessageFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectCategory

// @f4 0x1404b65c0
namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectName

// @f4 0x1404b65d0
namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectType {
class BGSMessage;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSMessage, 108, 62, 4> {
public:
    virtual unsigned GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSMessage, 108, 62, 4>::GetObjectType() const
{
    return 62;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_GetObjectType

// @f4 0x1404b65e0
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_IsEmpty {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" bool BSSimpleList_MESSAGEBOX_BUTTON_IsEmpty(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_IsEmpty

// @f4 0x1404b6600
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_QByteLengthWithNull {
class DynamicMemoryManagementPol {
};

template <class T, int N, class Alloc>
class BSStringT {
public:
    size_t QByteLengthWithNull() const;
private:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PC_PDB_2019 0x1404b6600
size_t BSStringT<char, -1, DynamicMemoryManagementPol>::QByteLengthWithNull() const
{
    unsigned int len;
    if (sLen == 0xffff) {
        size_t n = (size_t)-1;
        do { ++n; } while (pString[n] != 0);
        len = (unsigned int)n;
    } else {
        len = sLen;
    }
    return (size_t)len + 1;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_QByteLengthWithNull

// @f4 0x1404b6630
namespace ns_BGSMessage_QOwnerQuest {
struct UnkObject {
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
    void* unk50;
};

void* BGSMessage_QOwnerQuest(UnkObject* self) {
    return self->unk50;
}
}   // namespace ns_BGSMessage_QOwnerQuest

// @f4 0x1404b6640
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_Remove {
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

void BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_MESSAGEBOX_BUTTON_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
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
                BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(second, 0);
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
            BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_Remove

// @f4 0x1404b6770
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll {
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

void BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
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
                    BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll

// @f4 0x1404b6840
namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_RemoveHead {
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

void BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_MESSAGEBOX_BUTTON_RemoveHead(ItemList* list, NodeCallback callback, void* context)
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
            BSSimpleList_MESSAGEBOX_BUTTON_RemoveAll(node, 0, 0);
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
}   // namespace ns_BSSimpleList_MESSAGEBOX_BUTTON_RemoveHead
