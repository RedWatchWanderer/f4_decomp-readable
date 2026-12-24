// Functions of bsmenu/UIMessage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x142050220
namespace ns_UIMessage_ctor_BSFixedString_UI_MESSAGE_TYPE {
extern "C" void* UIMessage_vftable;
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct UIMessage {
    void* vtable;
    void* unk08;
    uint32_t unk10;
};

extern "C" UIMessage* UIMessage_ctor_BSFixedString_UI_MESSAGE_TYPE(UIMessage* self, const void* other, uint32_t value)
{
    self->vtable = &UIMessage_vftable;
    BSFixedString_ctor_BSFixedString(&self->unk08, other);
    self->unk10 = value;
    return self;
}
}   // namespace ns_UIMessage_ctor_BSFixedString_UI_MESSAGE_TYPE

// @f4 0x142050260
namespace ns_UIMessage_dtor {
extern void* UIMessage_vftable[]; // ??_7UIMessage@@6B@

// src: Bethesda's BSFixedString (destructor is an import)
class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

// src: RTTI
class UIMessage
{
public:
    void UIMessage_dtor(); // destructor

    void**        vtable; // 0x00
    BSFixedString menu;   // 0x08
};

void UIMessage::UIMessage_dtor()
{
    vtable = UIMessage_vftable;
    menu.~BSFixedString();
}
}   // namespace ns_UIMessage_dtor

// @f4 0x142050280
namespace ns_UIMessage_SetMenuAndType {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned int u10;
};

unsigned __int64 BSFixedString_operator_assign_BSFixedString(void*);

void UIMessage_SetMenuAndType(Object* apThis, void*, unsigned int auiArg2)
{
	unsigned __int64 r0 = BSFixedString_operator_assign_BSFixedString(&apThis->k8);
	unsigned __int64 v0 = r0;
	apThis->u10 = (unsigned int)auiArg2;
}
}   // namespace ns_UIMessage_SetMenuAndType

// @f4 0x1420502b0
namespace ns_UIMessage_ctor_void {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
	unsigned int u10;
};
extern void* UIMessage_vftable[];
void BSFixedString_ctor_void(void* apThis);

Object* UIMessage_ctor_void(Object* apThis)
{
	apThis->pVtable = UIMessage_vftable;
	BSFixedString_ctor_void(&apThis->k8);
	apThis->u10 = 0xd;
	return apThis;
}
}   // namespace ns_UIMessage_ctor_void

// @f4 0x1420502e0
namespace ns_UIMessage_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t UIMessage_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* UIMessage_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = UIMessage_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 8);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_UIMessage_scalar_deleting_dtor

// @f4 0x142050350
namespace ns_UIMessage_QData_UIMessage {
class UIMessage;

int UIMessage_QData_UIMessage(const UIMessage*)
{
    return 0;
}
}   // namespace ns_UIMessage_QData_UIMessage

// @f4 0x142050360
namespace ns_UIMessage_QData_UIMessage_2 {
class UIMessage;

int UIMessage_QData_UIMessage_2(const UIMessage*)
{
    return 0;
}
}   // namespace ns_UIMessage_QData_UIMessage_2
