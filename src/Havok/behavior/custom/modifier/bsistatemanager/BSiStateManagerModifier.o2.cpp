// Functions of Havok/behavior/custom/modifier/bsistatemanager/BSiStateManagerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f67cf0
namespace ns_BSIStateManagerModifier_ctor_void {
// src: RTTI (BSIStateManagerModifier : hkbModifier, BSIStateManagerModifier::BSIStateManagerStateListener) and
// Havok's class shape. Constructor: the node part for node type 0x72, modifier enabled, state 0, an empty state
// array, the embedded state listener pointing back at this modifier, and bits 0-1 of the node flags at +0x30 set.

class hkbNode;
void hkbNode_ctor_hkbNodeType(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor_hkbNodeType(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(int nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// The state-manager interface part (no virtual functions of its own in this layout).
struct BSIStateManagerData
{
    BSIStateManagerData() : stateID(0) {}

    int32_t stateID;   // 00
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray141f67cf0
{
    hkArray141f67cf0() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkReferencedObject)
class __declspec(novtable) hkReferencedObject141f67cf0
{
public:
    hkReferencedObject141f67cf0() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject141f67cf0();

    uint32_t m_memSizeAndRefCount;   // 08
};

class BSIStateManagerModifier;

// src: RTTI (BSIStateManagerModifier)
class BSIStateManagerModifier : public hkbModifier, public BSIStateManagerData
{
public:
    // src: RTTI (BSIStateManagerModifier::BSIStateManagerStateListener)
    class BSIStateManagerStateListener : public hkReferencedObject141f67cf0
    {
    public:
        BSIStateManagerStateListener() {}
        virtual ~BSIStateManagerStateListener();

        BSIStateManagerModifier* modifier;   // 10
    };

    BSIStateManagerModifier();
    virtual ~BSIStateManagerModifier();

    hkArray141f67cf0<void*> states;              // 60
    BSIStateManagerStateListener listener;       // 70
};

BSIStateManagerModifier::BSIStateManagerModifier() : hkbModifier(0x72)
{
    flags |= 3;
    listener.modifier = this;
}
}   // namespace ns_BSIStateManagerModifier_ctor_void

// @f4 0x141f67d60
namespace ns_BSIStateManagerModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (BSIStateManagerModifier, BSIStateManagerModifier::BSIStateManagerStateListener) and Havok's
// serialization shape: the hkFinishLoadedObjectFlag constructor. Rebuilds the node part (hkbNode_ctor_hkFinishLoadedObjectFlag), the
// embedded state listener pointing back at this modifier, sets bits 0-1 of the node flags (+0x30), and when the
// object is being finished, the node type 0x72 (+0x43).

// src: Havok (hkFinishLoadedObjectFlag)
struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

class hkbNode;
void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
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

// The state-manager interface part (no virtual functions of its own in this layout).
struct BSIStateManagerData
{
    BSIStateManagerData(hkFinishLoadedObjectFlag flag) {}

    int32_t stateID;   // 00
};

// src: Havok (hkArray<T>; the finish constructor leaves it as loaded)
template <class T>
struct hkArray141f67d60
{
    hkArray141f67d60(hkFinishLoadedObjectFlag flag) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkReferencedObject)
class __declspec(novtable) hkReferencedObject141f67d60
{
public:
    hkReferencedObject141f67d60() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject141f67d60();

    uint32_t m_memSizeAndRefCount;   // 08
};

class BSIStateManagerModifier;

// src: RTTI (BSIStateManagerModifier)
class BSIStateManagerModifier : public hkbModifier, public BSIStateManagerData
{
public:
    // src: RTTI (BSIStateManagerModifier::BSIStateManagerStateListener)
    class BSIStateManagerStateListener : public hkReferencedObject141f67d60
    {
    public:
        BSIStateManagerStateListener() : modifier(0) {}
        virtual ~BSIStateManagerStateListener();

        BSIStateManagerModifier* modifier;   // 10
    };

    BSIStateManagerModifier(hkFinishLoadedObjectFlag flag);
    virtual ~BSIStateManagerModifier();

    hkArray141f67d60<void*> states;              // 60
    BSIStateManagerStateListener listener;       // 70
};

BSIStateManagerModifier::BSIStateManagerModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), BSIStateManagerData(flag), states(flag)
{
    flags |= 3;
    listener.modifier = this;
    if (flag.m_finishing)
        m_type = 0x72;
}
}   // namespace ns_BSIStateManagerModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f67e30
namespace ns_BSIStateManagerModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSIStateManagerModifier_ctor_BSIStateManagerModifier(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x88);
    return mem ? BSIStateManagerModifier_ctor_BSIStateManagerModifier(mem, arg) : 0;
}
}   // namespace ns_BSIStateManagerModifier_cloneNode

// @f4 0x141f67fe0
namespace ns_BSIStateManagerModifier_BSIStateManagerStateListener_clone {
void* BSIStateManagerModifier_BSIStateManagerStateListener_clone(void* value)
{
    return value;
}
}   // namespace ns_BSIStateManagerModifier_BSIStateManagerStateListener_clone

// @f4 0x141f67ff0
namespace ns_BSIStateManagerModifier_BSIStateManagerStateListener_onEnterImplementation {
extern "C" void* hkbBehaviorGraph_getNodeClone(void* a, void* b);
extern "C" void BSIStateManagerModifier_OnStateEntry(void* self, void* a, void* b);

struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
};

struct Cls_b {
    void* ptr00;
    void* ptr08;
};

extern "C" void BSIStateManagerModifier_BSIStateManagerStateListener_onEnterImplementation(Cls* self, Cls_b* b, void* d)
{
    void* rcx = b->ptr08;
    if (rcx == nullptr) {
        rcx = *reinterpret_cast<void**>(static_cast<uint8_t*>(b->ptr00) + 0x80);
    }
    void* rdx = self->ptr10;
    if (rdx != nullptr && rcx != nullptr) {
        void* rax = hkbBehaviorGraph_getNodeClone(rcx, rdx);
        if (rax != nullptr && *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(rax) + 0x42) == 2) {
            BSIStateManagerModifier_OnStateEntry(rax, b, d);
        }
    }
}
}   // namespace ns_BSIStateManagerModifier_BSIStateManagerStateListener_onEnterImplementation
