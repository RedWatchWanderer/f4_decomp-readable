// Functions of bsmain/BSBlastNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x141cc0340
namespace ns_BSBlastNode_CreateClone {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, uint8_t flag);
extern "C" void BSRangeNode_ctor_void(void* self);
extern "C" void BSRangeNode_CopyMembers(void* self, void* node, void* arg);
extern "C" void* BSBlastNode_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void* BSBlastNode_CreateClone(void* self, void* arg)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* node = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x150, 0x10, 1);
    if (node != nullptr) {
        BSRangeNode_ctor_void(node);
        *reinterpret_cast<void**>(node) = &BSBlastNode_vftable;
    } else {
        node = nullptr;
    }
    BSRangeNode_CopyMembers(self, node, arg);
    return node;
}
}   // namespace ns_BSBlastNode_CreateClone

// @f4 0x141cc03e0
namespace ns_BSBlastNode_LoadBinary {
void BSRangeNode_LoadBinary();

void BSBlastNode_LoadBinary(void)
{
    BSRangeNode_LoadBinary();
    return;
}
}   // namespace ns_BSBlastNode_LoadBinary

// @f4 0x141cc03f0
namespace ns_BSBlastNode_LinkObject {
void BSRangeNode_LinkObject();

void BSBlastNode_LinkObject(void)
{
    BSRangeNode_LinkObject();
    return;
}
}   // namespace ns_BSBlastNode_LinkObject

// @f4 0x141cc0400
namespace ns_BSBlastNode_RegisterStreamables {
class NiStream;

// Blast scene node.  src: RTTI (owner class)
struct BSBlastNode
{
    bool RegisterStreamables(NiStream& stream);
};

bool BSRangeNode_RegisterStreamables(BSBlastNode* node, NiStream& stream);

// Registers the node with the stream; it has no extra objects of its own.
bool BSBlastNode::RegisterStreamables(NiStream& stream)
{
    if (!BSRangeNode_RegisterStreamables(this, stream))
        return false;
    return true;
}
}   // namespace ns_BSBlastNode_RegisterStreamables

// @f4 0x141cc0420
namespace ns_BSBlastNode_SaveBinary {
void BSRangeNode_SaveBinary();

void BSBlastNode_SaveBinary(void)
{
    BSRangeNode_SaveBinary();
    return;
}
}   // namespace ns_BSBlastNode_SaveBinary

// @f4 0x141cc0430
namespace ns_BSBlastNode_IsEqual {
void BSRangeNode_IsEqual();

void BSBlastNode_IsEqual(void)
{
    BSRangeNode_IsEqual();
    return;
}
}   // namespace ns_BSBlastNode_IsEqual

// @f4 0x141cc0440
namespace ns_BSBlastNode_CreateObject {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSBlastNode_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSRangeNode_ctor_void(Result1*);

Result1* BSBlastNode_CreateObject()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x150, 0x10, true));
	if (r1)
	{
	BSRangeNode_ctor_void(r1);
	r1->pVtable = BSBlastNode_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSBlastNode_CreateObject

// @f4 0x141cc04b0
namespace ns_CreateNS_BSBlastNode_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSBlastNode_CreateObject();

void CreateNS_BSBlastNode_Create(void)
{
    BSBlastNode_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSBlastNode_Create

// @f4 0x141cc04c0
namespace ns_BSBlastNode_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSBlastNode_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSBlastNode_ctor();
};
// Base class constructor.
void BSRangeNode_ctor_void(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSBlastNode_ctor()
{
    BSRangeNode_ctor_void(this);
    vftable = BSBlastNode_vftable;
    return this;
}
}   // namespace ns_BSBlastNode_ctor

// @f4 0x141cc0500
namespace ns_BSBlastNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSNiNode_dtor(void*, int);

void* BSBlastNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSNiNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSBlastNode_scalar_deleting_dtor

// @f4 0x141cc0560
namespace ns_BSBlastNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSBlastNode_ms_RTTI;

class BSBlastNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBlastNode::GetRTTI() const
{
    return &BSBlastNode_ms_RTTI;
}
}   // namespace ns_BSBlastNode_GetRTTI

// @f4 0x142af4880
namespace ns_init_BSBlastNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBlastNode_ms_RTTI;
extern TypeInfo BSRangeNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBlastNode type by name.  src: STRING "BSBlastNode"
void init_BSBlastNode_ms_RTTI()
{
    NiRTTI_ctor(&BSBlastNode_ms_RTTI, "BSBlastNode", &BSRangeNode_ms_RTTI);
}
}   // namespace ns_init_BSBlastNode_ms_RTTI
