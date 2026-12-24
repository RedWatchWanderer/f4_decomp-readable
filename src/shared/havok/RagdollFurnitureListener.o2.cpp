// Functions of shared/havok/RagdollFurnitureListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "Setting.h"
#include "havok_base.h"
#include "NiRefObject.h"

// @f4 0x14063b030
namespace ns_lambda_cf1d6310_operator_call {
struct Local10;
struct Result0;
struct Object;
struct Result1;

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

struct Object
{
	unsigned char u0;
};

struct Result1
{
	char pad00[0x40];
	unsigned int u40;
};

Result0* bhkNPCollisionObject_GetBodyId(unsigned __int64, void*);
Result1* bhkNPCollisionObject_AccessBody(unsigned __int64);

unsigned int lambda_cf1d6310_operator_call(Object* apThis, unsigned __int64 auiArg1)
{
	Local10 kLocal10;
	if (auiArg1)
	{
	Result0* r0 = bhkNPCollisionObject_GetBodyId(auiArg1, &kLocal10);
	if (r0->u0 != 0x7fffffff)
	{
	Result1* r1 = bhkNPCollisionObject_AccessBody(auiArg1);
	if (r1)
	{
	if (apThis->u0)
	{
	r1->u40 = r1->u40 | 0x20000;
	return 0;
	}
	r1->u40 = r1->u40 & 0xfffdffff;
	}
	}
	}
	return 0;
}
}   // namespace ns_lambda_cf1d6310_operator_call

// @f4 0x14063b0a0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cf1d6310 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_cf1d6310_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_cf1d6310(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_cf1d6310_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_cf1d6310(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cf1d6310
