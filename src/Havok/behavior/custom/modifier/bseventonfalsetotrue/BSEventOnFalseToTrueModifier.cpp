// Functions of Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/hkbVariableBindingSet.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbEventPayload.h"

// @f4 0x141f67380  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.cpp:38
namespace ns_BSEventOnFalseToTrueModifier_ctor {
class hkbBindable;

// src: RTTI for hkbNode. The suffix identifies its out-of-line constructor.
class hkbNode_ctor_hkbNodeType_ {
protected:
    enum NodeType {
        kEventOnFalseToTrue = 0x6e
    };

    enum NodeFlag {
        kHasInternalState = 2
    };

    explicit hkbNode_ctor_hkbNodeType_(NodeType nodeType);
    virtual ~hkbNode_ctor_hkbNodeType_();

    uint32_t referenceCount;
    hkbVariableBindingSet* variableBindingSet;
    hkbBindable** cachedBindables;
    int32_t cachedBindableCount;
    int32_t cachedBindableCapacity;
    bool bindablesCached;
    uint64_t nodeFlags;
    uint64_t userData;
    const char* name;
    uint16_t nodeId;
    int8_t cloneState;
};

// src: RTTI
class hkbModifier : public hkbNode_ctor_hkbNodeType_ {
protected:
    explicit hkbModifier(NodeType nodeType) : hkbNode_ctor_hkbNodeType_(nodeType), enabled(true)
    {
    }

    bool enabled;
};

// src: reasoned name for an event identifier and its optional payload.
struct hkbEventProperty {
    hkbEventProperty()
    {
        payload = nullptr;
        id = -1;
    }

    int32_t id;
    hkbEventPayload* payload;
};

// src: RTTI
class BSEventOnFalseToTrueModifier : public hkbModifier {
public:
    BSEventOnFalseToTrueModifier();

private:
    struct EventBinding {
        EventBinding() : enabled(false), variableToTest(false)
        {
        }

        bool enabled;
        bool variableToTest;
        hkbEventProperty event;
    };

    EventBinding firstEvent;
    EventBinding secondEvent;
    EventBinding thirdEvent;
    bool m_bSlot1ActivatedLastFrame;
    bool m_bSlot2ActivatedLastFrame;
    bool m_bSlot3ActivatedLastFrame;
};

BSEventOnFalseToTrueModifier::BSEventOnFalseToTrueModifier() : hkbModifier(kEventOnFalseToTrue)
{
    nodeFlags |= kHasInternalState;
    m_bSlot1ActivatedLastFrame = false;
    m_bSlot2ActivatedLastFrame = false;
    m_bSlot3ActivatedLastFrame = false;
}
}   // namespace ns_BSEventOnFalseToTrueModifier_ctor

// @f4 0x141f67400  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.cpp:52
namespace ns_BSEventOnFalseToTrueModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (BSEventOnFalseToTrueModifier : hkbModifier : hkbNode) and Havok's serialization shape: the
// hkFinishLoadedObjectFlag constructor. Rebuilds the node part (hkbNode_ctor_hkFinishLoadedObjectFlag), sets bit 1 of the node flags
// (+0x30), clears the runtime state (+0xa0..+0xa2), and when the object is being finished, sets the node type 0x6e.


class hkbNode;
void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t m_userData;   // 30
    char unk38[0x43 - 0x38];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool m_enable;   // 50
};

// src: RTTI (BSEventOnFalseToTrueModifier)
class BSEventOnFalseToTrueModifier : public hkbModifier
{
public:
    BSEventOnFalseToTrueModifier(hkFinishLoadedObjectFlag flag);
    virtual ~BSEventOnFalseToTrueModifier();

    char unk58[0xa0 - 0x58];
    bool m_bSlot1ActivatedLastFrame;       // a0
    bool m_bSlot2ActivatedLastFrame;       // a1
    bool m_bSlot3ActivatedLastFrame;            // a2
};

BSEventOnFalseToTrueModifier::BSEventOnFalseToTrueModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), m_bSlot1ActivatedLastFrame(false), m_bSlot2ActivatedLastFrame(false), m_bSlot3ActivatedLastFrame(false)
{
    m_userData |= 2;
    if (flag.m_finishing)
        m_type = 0x6e;
}
}   // namespace ns_BSEventOnFalseToTrueModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f67450  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.cpp:86
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m_character;
    int8_t pad8[0x8];
    Object3* m_behavior;
    uint8_t pad18[0x8u];
    void* __restrict m_eventQueue;
};

struct Object2
{
    uint8_t pad0[0xb8];
    void* mb8;
};

struct Object3
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual int32_t vf4(unsigned int);
    uint8_t pad8[0xe8];
    void* mf0;
};

struct Object4
{
    char pad0[0x58];
    unsigned char m_bEnableEvent1;
    bool m_bVariableToTest1;
    uint8_t pad5a[0x6u];
    int m_EventToSend1_m_id;
    uint8_t pad64[0x4];
    void* m68;
    unsigned char m_bEnableEvent2;
    unsigned char m_bVariableToTest2;
    bool pad72[0x6];
    int32_t m_EventToSend2_m_id;
    bool pad7c[0x4];
    void* __restrict m_EventToSend2_m_payload;
    unsigned char m_bEnableEvent3;
    unsigned char m_bVariableToTest3;
    uint8_t pad8a[0x6];
    int m_EventToSend3_m_id;
    uint8_t pad94[0x4];
    void* m_EventToSend3_m_payload;
    bool m_bSlot1ActivatedLastFrame;
    bool m_bSlot2ActivatedLastFrame;
    bool m_bSlot3ActivatedLastFrame;
};

struct StackObj20
{
    int m_id;
    bool pad4[0x4];
    void* m_payload;
    void* __restrict m_sender;
};

void* hkQueue_hkbEvent_enqueue(void*, void*);

void BSEventOnFalseToTrueModifier_update(Object4* apArg1, Object* __restrict arContext)
{
    StackObj20 tmp;
    void* value = arContext->m_eventQueue;
    if (arContext->m_eventQueue == 0)
    {
        value = arContext->m_character->mb8;
    }
    Object3* value2 = arContext->m_behavior;
    if (arContext->m_behavior != 0)
    {
        value2 = (Object3*)arContext->m_behavior->mf0;
    }
    if (0 != value)
    {
        if (((!apArg1->m_bSlot1ActivatedLastFrame && apArg1->m_bEnableEvent1) && apArg1->m_bVariableToTest1 != 0) && apArg1->m_EventToSend1_m_id != -1)
        {
            void* value3 = apArg1->m68;
            tmp.m_id = apArg1->m_EventToSend1_m_id;
            tmp.m_sender = apArg1;
            tmp.m_payload = value3;
            if (0 != value2)
            {
                auto t1 = apArg1->m_EventToSend1_m_id;
                int result = value2->vf4((t1));
                tmp.m_id = result;
            }
            hkQueue_hkbEvent_enqueue(value, &tmp);
        }
        if (((0 == apArg1->m_bSlot2ActivatedLastFrame && apArg1->m_bEnableEvent2 != 0) && apArg1->m_bVariableToTest2 != 0) && apArg1->m_EventToSend2_m_id != -1)
        {
            tmp.m_id = apArg1->m_EventToSend2_m_id;
            tmp.m_sender = apArg1;
            tmp.m_payload = (apArg1->m_EventToSend2_m_payload);
            if (value2 != 0)
            {
                tmp.m_id = (value2->vf4(((&apArg1->m_EventToSend2_m_id)[0])));
            }
            hkQueue_hkbEvent_enqueue(value, &tmp);
        }
        if (((apArg1->m_bSlot3ActivatedLastFrame == 0 && 0 != apArg1->m_bEnableEvent3) && apArg1->m_bVariableToTest3) && apArg1->m_EventToSend3_m_id != -1)
        {
            int eventToSend3Id = apArg1->m_EventToSend3_m_id;
            tmp.m_id = (&apArg1->m_EventToSend3_m_id)[0];
            tmp.m_sender = apArg1;
            tmp.m_payload = (apArg1->m_EventToSend3_m_payload);
            if (value2 != 0)
            {
                tmp.m_id = (value2->vf4(eventToSend3Id));
            }
            hkQueue_hkbEvent_enqueue(value, &tmp);
        }
    }
    apArg1->m_bSlot1ActivatedLastFrame = ((apArg1->m_bEnableEvent1) != 0 && apArg1->m_bVariableToTest1 != 0);
    apArg1->m_bSlot2ActivatedLastFrame = ((apArg1->m_bEnableEvent2) && apArg1->m_bVariableToTest2);
    apArg1->m_bSlot3ActivatedLastFrame = (!(apArg1->m_bEnableEvent3 != 0 && apArg1->m_bVariableToTest3 != 0) ? 0 : 1);
}

// @f4 0x141f67610  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.cpp:109
namespace ns_BSEventOnFalseToTrueModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSEventOnFalseToTrueModifier_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xa8);
    return mem ? BSEventOnFalseToTrueModifier_ctor(mem, arg) : 0;
}
}   // namespace ns_BSEventOnFalseToTrueModifier_cloneNode

// @f4 0x141f67660  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.cpp:117
struct hkStringPtr;
void hkStringPtr_operator_assign_char(hkStringPtr* report, const char* message);
int hkStringPtr_getLength(hkStringPtr* report);

// src: RTTI (class name)
class BSEventOnFalseToTrueModifier
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual bool isValid(void* unused, hkStringPtr* arErrorString);

    char pad08[0x60 - 0x8];
    int m_EventToSend1_m_id;             // 0x60
    char pad64[0x78 - 0x64];
    int m_EventToSend2_m_id;             // 0x78
    char pad7c[0x90 - 0x7c];
    int m_EventToSend3_m_id;             // 0x90
};

bool BSEventOnFalseToTrueModifier::isValid(void* unused, hkStringPtr* arErrorString)
{
    if (m_EventToSend1_m_id == -1 && m_EventToSend2_m_id == -1 && m_EventToSend3_m_id == -1)
        hkStringPtr_operator_assign_char(arErrorString, "At least one event has to be valid.");
    return hkStringPtr_getLength(arErrorString) == 0;
}

// @f4 0x141f678f0
namespace ns_BSEventOnFalseToTrueModifier_dtor {
// BSEventOnFalseToTrueModifier_dtor: releases the three 16-bit-counted resources (deleting each with its last
// reference), clears them and runs the base teardown.

struct hkReferencedObject
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();

    long m_memSizeAndRefCount;
};

inline void ReleaseRef16(hkReferencedObject* a_resource)
{
    if (a_resource && reinterpret_cast<unsigned short*>(&a_resource->m_memSizeAndRefCount)[1] != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = a_resource->m_memSizeAndRefCount;
            newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
        } while (_InterlockedCompareExchange(&a_resource->m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        if (static_cast<unsigned short>(newValue) == 0) {
            a_resource->deleteThisReferencedObject();
        }
    }
}

struct Ref16Ptr
{
    void Reset()
    {
        ReleaseRef16(ptr);
        ptr = 0;
    }

    hkReferencedObject* ptr;
};

struct BSEventOnFalseToTrueModifier
{
    void BSEventOnFalseToTrueModifier_dtor();
    void hkbNode_dtor();

    unsigned char pad00[0x68];
    Ref16Ptr m_EventToSend1_m_payload;
    unsigned char pad70[0x10];
    Ref16Ptr m_EventToSend2_m_payload;
    unsigned char pad88[0x10];
    Ref16Ptr m_EventToSend3_m_payload;
};

void BSEventOnFalseToTrueModifier::BSEventOnFalseToTrueModifier_dtor()
{
    m_EventToSend3_m_payload.Reset();
    m_EventToSend2_m_payload.Reset();
    m_EventToSend1_m_payload.Reset();
    hkbNode_dtor();
}
}   // namespace ns_BSEventOnFalseToTrueModifier_dtor

// @f4 0x141f679f0  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.h:33
namespace ns_BSEventOnFalseToTrueModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSEventOnFalseToTrueModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSEventOnFalseToTrueModifier_operator_new

// @f4 0x141f67a20  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.h:33
namespace ns_BSEventOnFalseToTrueModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSEventOnFalseToTrueModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSEventOnFalseToTrueModifier_operator_delete

// @f4 0x141f67a70
namespace ns_BSEventOnFalseToTrueModifier_scalar_deleting_dtor {
void BSEventOnFalseToTrueModifier_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSEventOnFalseToTrueModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSEventOnFalseToTrueModifier(void* object, uint32_t flags) {
    BSEventOnFalseToTrueModifier_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 168 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSEventOnFalseToTrueModifier_scalar_deleting_dtor
