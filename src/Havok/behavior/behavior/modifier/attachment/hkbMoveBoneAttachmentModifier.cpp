// Functions of Havok/behavior/behavior/modifier/attachment/hkbMoveBoneAttachmentModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "enums/hkbNodeType.h"

// @f4 0x141ef1190  Havok/behavior/behavior/modifier/attachment/hkbMoveBoneAttachmentModifier.cpp:17
namespace ns_hkbMoveBoneAttachmentModifier_ctor {
struct hkbMoveBoneAttachmentModifier;

struct hkbMoveBoneAttachmentModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m_enable; // +0x50
    uint8_t pad51[0x7];
    unsigned int m_activateEventId; // +0x58
    uint8_t pad5c[0x4];
    uint8_t m_attachment; // +0x60
    uint8_t pad61[0x7];
    void* m_localFrame; // +0x68
};

extern unsigned char hkbMoveBoneAttachmentModifier_vftable[];
void hkStringPtr_ctor(void*);
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbMoveBoneAttachmentModifier_ctor(hkbMoveBoneAttachmentModifier* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, HKB_NODE_TYPE_MOVE_BONE_ATTACHMENT_MODIFIER);
    apArg1->m_enable = 1;
    (&apArg1->m0)[0] = hkbMoveBoneAttachmentModifier_vftable;
    (&apArg1->m_activateEventId)[0] = 0xffffffff;
    hkStringPtr_ctor(&apArg1->m_attachment);
    hkStringPtr_ctor(&apArg1->m_localFrame);
    return apArg1;
}
}   // namespace ns_hkbMoveBoneAttachmentModifier_ctor

// @f4 0x141ef11e0  Havok/behavior/behavior/modifier/attachment/hkbMoveBoneAttachmentModifier.cpp:25
namespace ns_hkbMoveBoneAttachmentModifier_ctor_2 {
struct hkbMoveBoneAttachmentModifier;
struct Object2;

struct hkbMoveBoneAttachmentModifier
{
    uint8_t pad0[0x50];
    unsigned char m_enable_m_bool; // +0x50
    uint8_t pad51[0x7];
    int m_activateEventId; // +0x58
    uint8_t pad5c[0x4];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    void* m_localFrame; // +0x68
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m_enable; // +0x50
    uint8_t pad51[0x7];
    int m_activateEventId; // +0x58
    uint8_t pad5c[0x4];
    unsigned char m_attachment; // +0x60
    uint8_t pad61[0x7];
    void* m_localFrame; // +0x68
};

extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbMoveBoneAttachmentModifier_vftable[];
void hkStringPtr_ctor_2(void*, void*);
void hkbNode_ctor(void*, void*);

void* hkbMoveBoneAttachmentModifier_ctor_2(Object2* apArg1, hkbMoveBoneAttachmentModifier* other)
{
    hkbNode_ctor(apArg1, other);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m_enable = other->m_enable_m_bool;
    apArg1->m0 = hkbMoveBoneAttachmentModifier_vftable;
    apArg1->m_activateEventId = other->m_activateEventId;
    hkStringPtr_ctor_2(&apArg1->m_attachment, &other->m60);
    hkStringPtr_ctor_2(&apArg1->m_localFrame, &other->m_localFrame);
    return apArg1;
}
}   // namespace ns_hkbMoveBoneAttachmentModifier_ctor_2

// @f4 0x141ef1250  Havok/behavior/behavior/modifier/attachment/hkbMoveBoneAttachmentModifier.cpp:41
namespace ns_hkbMoveBoneAttachmentModifier_cloneNode {
struct hkMemoryRouter
{
    char pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbMoveBoneAttachmentModifier_ctor_2(uint64_t, uint64_t);

void hkbMoveBoneAttachmentModifier_cloneNode(uint64_t self)
{
  int64_t value1 = (int64_t)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  value1 = (uint64_t)(reinterpret_cast<hkMemoryRouter*>(value1)->m_heap)->blockAlloc(0x70);
  if (value1 == 0) {
    return;
  }
  hkbMoveBoneAttachmentModifier_ctor_2((uint64_t)(value1), self);
}
}   // namespace ns_hkbMoveBoneAttachmentModifier_cloneNode

// @f4 0x141ef1490  Havok/behavior/behavior/modifier/attachment/hkbMoveBoneAttachmentModifier.cpp:95
struct ActivateEvent
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    int32_t m_activateEventId;
    uint32_t unk5c;
    uint64_t m_attachment;
    uint64_t m_localFrame;
};

int hkString_strLen(uint64_t handle);
void hkStringPtr_operator_assign_char(void* errorSink, const char* message);

bool hkbMoveBoneAttachmentModifier_isValid(ActivateEvent* event, void* unused, void* errorSink)
{
    if (event->m_activateEventId == -1)
    {
        hkStringPtr_operator_assign_char(errorSink, "An activate event must be specified.");
        return false;
    }

    uint64_t localFrame = event->m_localFrame & ~1ull;
    if (localFrame == 0 || hkString_strLen(localFrame) < 1)
    {
        hkStringPtr_operator_assign_char(errorSink, "A local frame must be specified.");
        return false;
    }

    uint64_t attachment = event->m_attachment & ~1ull;
    if (attachment == 0 || hkString_strLen(attachment) < 1)
    {
        hkStringPtr_operator_assign_char(errorSink, "An attachment must be specified.");
        return false;
    }

    return true;
}

// @f4 0x141ef1510  Havok/behavior/behavior/modifier/attachment/hkbMoveBoneAttachmentModifier.cpp:32
namespace ns_hkbMoveBoneAttachmentModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ef1510

extern char hkbMoveBoneAttachmentModifier_vftable[];


struct hkbNode
{
    void* vtable;
    unsigned char rest[0x3b];
    unsigned char m_type;
    unsigned char tail[0x1c];
};

struct hkStringPtr
{
    void* m_stringAndFlag;
};

extern void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* node, hkFinishLoadedObjectFlag flag);
extern void hkStringPtr_ctor_hkFinishLoadedObjectFlag(hkStringPtr* string, hkFinishLoadedObjectFlag flag);

struct hkbMoveBoneAttachmentModifier
{
    hkbNode base;
    hkStringPtr m_attachment;
    hkStringPtr m_localFrame;
    unsigned char tail[0x18];

    hkbMoveBoneAttachmentModifier(hkFinishLoadedObjectFlag flag);
};

hkbMoveBoneAttachmentModifier::hkbMoveBoneAttachmentModifier(hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(&base, flag);
    base.vtable = hkbMoveBoneAttachmentModifier_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&m_attachment, flag);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&m_localFrame, flag);
    if (flag.m_finishing != 0)
        base.m_type = 0x53;
}
}   // namespace ns_hkbMoveBoneAttachmentModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef1560
namespace ns_hkbMoveBoneAttachmentModifier_dtor {
struct hkbMoveBoneAttachmentModifier;

struct hkbMoveBoneAttachmentModifier
{
    uint8_t pad0[0x60];
    unsigned char m_attachment; // +0x60
    uint8_t pad61[0x7];
    void* m_localFrame; // +0x68
};

void hkStringPtr_dtor(void*);
void hkbNode_dtor(void*);

void hkbMoveBoneAttachmentModifier_dtor(hkbMoveBoneAttachmentModifier* apArg1)
{
    hkStringPtr_dtor(&apArg1->m_localFrame);
    hkStringPtr_dtor(&apArg1->m_attachment);
    hkbNode_dtor(apArg1);
}
}   // namespace ns_hkbMoveBoneAttachmentModifier_dtor

// @f4 0x141ef1590  Havok/behavior/behavior/modifier/attachment/hkbMoveBoneAttachmentModifier.h:21
namespace ns_hkbMoveBoneAttachmentModifier_operator_new {
// Passes a value to the current thread's handler; the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void blockAlloc(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbMoveBoneAttachmentModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->blockAlloc(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbMoveBoneAttachmentModifier_operator_new

// @f4 0x141ef15c0  Havok/behavior/behavior/modifier/attachment/hkbMoveBoneAttachmentModifier.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbMoveBoneAttachmentModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->blockFree(object, (unsigned int)index);
}

// @f4 0x141ef1630
namespace ns_hkbMoveBoneAttachmentModifier_scalar_deleting_dtor {
struct hkbMoveBoneAttachmentModifier
{
    void* vtable;
    uint8_t unk08[2];
    uint16_t allocSize;
    uint8_t unk0c[0x54];
    void* m_attachment;
    uint8_t m_localFrame[0x08];
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* member);
void hkbNode_dtor(hkbMoveBoneAttachmentModifier* object);

hkbMoveBoneAttachmentModifier* hkbMoveBoneAttachmentModifier_scalar_deleting_dtor(hkbMoveBoneAttachmentModifier* object, unsigned int deleteFlags)
{
    hkStringPtr_dtor(&object->m_localFrame[0]);
    hkStringPtr_dtor(&object->m_attachment);
    hkbNode_dtor(object);
    if (deleteFlags & 1)
    {
        uint32_t size = 0x70;
        if (object->allocSize != 0xffff)
            size = object->allocSize;
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = *(void**)((char*)tls + 0x58);
        reinterpret_cast<hkMemoryAllocator*>(allocator)->blockFree(object, size);
    }
    return object;
}
}   // namespace ns_hkbMoveBoneAttachmentModifier_scalar_deleting_dtor
