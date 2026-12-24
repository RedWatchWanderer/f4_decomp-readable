// Functions of crt/src/locale0 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1429367e4
namespace ns_std_Fac_node_ctor {
class StubPair {
public:
    StubPair* std_Fac_node_ctor(void* apFirst, void* apSecond);
    void* pFirst;
    void* pSecond;
};

StubPair* StubPair::std_Fac_node_ctor(void* apFirst, void* apSecond)
{
    pFirst = apFirst;
    pSecond = apSecond;
    return this;
}
}   // namespace ns_std_Fac_node_ctor

// @f4 0x1429367f0
namespace ns_std_Fac_node_dtor {
struct Tag {};

struct Resource
{
    virtual void Release(int flags);
    virtual void Reserved1();
    virtual Resource* GetOwned();
};

struct Holder
{
    uint8_t pad0[0x8];
    Resource* inner;
};

void std_Fac_node_dtor(Holder* apHolder, Tag)
{
    Resource* owned = apHolder->inner->GetOwned();
    if (owned != nullptr)
    {
        owned->Release(1);
    }
}
}   // namespace ns_std_Fac_node_dtor

// @f4 0x142936864
namespace ns_std_Fac_node_scalar_deleting_dtor {
class Object {
public:
    virtual ~Object();
};
class Owner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual Object* Detach();  // slot 2
};
struct Node {
    void* next;               // 00
    Owner* owner;   // 08
};
void operator_delete_BGSAIWorldLocation(void* memory);

// Destroys the node: its owner gives up its object (slot 2), which is deleted; frees the node when flags bit 0 is set.
Node* std_Fac_node_scalar_deleting_dtor(Node* node, uint32_t flags)
{
    Object* object = node->owner->Detach();
    if (object) {
        delete object;
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(node);
    }
    return node;
}
}   // namespace ns_std_Fac_node_scalar_deleting_dtor

// @f4 0x1429368ac
namespace ns_std_Facet_Register {
struct Node {
    Node* next;  // 00
    void* value;           // 08
};
extern Node* Fac_head;
void* operator_new(size_t size);

// Pushes value onto the list at 0x1467347a8 (the head becomes null when the allocation fails).
void std_Facet_Register(void* value)
{
    Node* node = static_cast<Node*>(operator_new(0x10));
    if (node) {
        node->next = Fac_head;
        node->value = value;
    }
    Fac_head = node;
}
}   // namespace ns_std_Facet_Register

// @f4 0x142b511bc
namespace ns_init_std_Fac_tidy_reg {
void atexit_std_Fac_tidy_reg();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Fac_tidy_reg()
{
    atexit_atonexit(atexit_std_Fac_tidy_reg);
}
}   // namespace ns_init_std_Fac_tidy_reg
