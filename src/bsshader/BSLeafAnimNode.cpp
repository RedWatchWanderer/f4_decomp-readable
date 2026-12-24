// Functions of bsshader/BSLeafAnimNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>

// @f4 0x1427d38b0
namespace ns_BSLeafAnimNode_CreateClone {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiCloningProcess;

// src: RTTI (.?AVBSLeafAnimNode@@); the fields this function copies
struct BSLeafAnimNodeCloneView {
    uint8_t unk00[8];
};

void* BSLeafAnimNode_ctor_void(void* memory);   // the constructor; returns the object
void BSFadeNode_CopyMembers(BSLeafAnimNodeCloneView* object, BSLeafAnimNodeCloneView* clone, NiCloningProcess& process);  // copies the members

// src: RTTI (slot 26 of BSLeafAnimNode's vtable) and Gamebryo (CreateClone): a new BSLeafAnimNode on the engine heap (0x1e0 bytes, 16-byte aligned) with the base members copied.
BSLeafAnimNodeCloneView* CreateClone(BSLeafAnimNodeCloneView* object, NiCloningProcess& process)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1e0, 0x10, true);
    BSLeafAnimNodeCloneView* clone = memory ? static_cast<BSLeafAnimNodeCloneView*>(BSLeafAnimNode_ctor_void(memory)) : 0;
    BSFadeNode_CopyMembers(object, clone, process);
    return clone;
}
}   // namespace ns_BSLeafAnimNode_CreateClone

// @f4 0x1427d3940
namespace ns_BSLeafAnimNode_CopyMembers {
void BSFadeNode_CopyMembers();

void BSLeafAnimNode_CopyMembers(void)
{
    BSFadeNode_CopyMembers();
    return;
}
}   // namespace ns_BSLeafAnimNode_CopyMembers

// @f4 0x1427d3950
namespace ns_BSLeafAnimNode_LoadBinary {
void NiNode_LoadBinary();

void BSLeafAnimNode_LoadBinary(void)
{
    NiNode_LoadBinary();
    return;
}
}   // namespace ns_BSLeafAnimNode_LoadBinary

// @f4 0x1427d3960
namespace ns_BSLeafAnimNode_LinkObject {
void NiNode_LinkObject();

void BSLeafAnimNode_LinkObject(void)
{
    NiNode_LinkObject();
    return;
}
}   // namespace ns_BSLeafAnimNode_LinkObject

// @f4 0x1427d3970
namespace ns_BSLeafAnimNode_RegisterStreamables {
unsigned char NiNode_RegisterStreamables();

bool BSLeafAnimNode_RegisterStreamables()
{
    unsigned char result = NiNode_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_BSLeafAnimNode_RegisterStreamables

// @f4 0x1427d3990
namespace ns_BSLeafAnimNode_SaveBinary {
void NiNode_SaveBinary();

void BSLeafAnimNode_SaveBinary(void)
{
    NiNode_SaveBinary();
    return;
}
}   // namespace ns_BSLeafAnimNode_SaveBinary

// @f4 0x1427d39a0
namespace ns_BSLeafAnimNode_IsEqual {
void NiNode_IsEqual();

void BSLeafAnimNode_IsEqual(void)
{
    NiNode_IsEqual();
    return;
}
}   // namespace ns_BSLeafAnimNode_IsEqual

// @f4 0x1427d39b0
namespace ns_BSLeafAnimNode_CreateObject {
struct MemoryManager;
class BSLeafAnimNode;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSLeafAnimNode* BSLeafAnimNode_ctor_void(BSLeafAnimNode* node);

BSLeafAnimNode* BSLeafAnimNode_CreateObject()
{
    const size_t nodeSize = 0x1e0;
    const uint32_t nodeAlignment = 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSLeafAnimNode* node = static_cast<BSLeafAnimNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, nodeSize, nodeAlignment, true));
    if (node)
        node = BSLeafAnimNode_ctor_void(node);
    return node;
}
}   // namespace ns_BSLeafAnimNode_CreateObject

// @f4 0x1427d3a10
namespace ns_BSLeafAnimNode_ctor_void {
extern "C" void BSFadeNode_ctor_void(void* self);
extern "C" float BSRandom_FloatTwoPi();
extern "C" void* BSLeafAnimNode_vftable;
extern "C" float fDefaultLeafAmplitudeRef_uValue_str;
extern "C" float fDefaultLeafFrequency_uValue_str;

struct BSLeafAnimNode {
    void* vtable;
    uint8_t unk08[0x1b8];
    uint32_t unk1c0;
    float f1c4;
    float f1c8;
    float f1cc;
    uint32_t unk1d0;
};

extern "C" BSLeafAnimNode* BSLeafAnimNode_ctor_void(BSLeafAnimNode* self)
{
    BSFadeNode_ctor_void(self);
    self->vtable = &BSLeafAnimNode_vftable;
    self->unk1c0 = 0;
    self->f1c4 = fDefaultLeafAmplitudeRef_uValue_str;
    self->f1c8 = fDefaultLeafFrequency_uValue_str;
    self->unk1d0 = 0;
    float f = BSRandom_FloatTwoPi();
    self->f1cc = f;
    return self;
}
}   // namespace ns_BSLeafAnimNode_ctor_void

// @f4 0x1427d3a80
namespace ns_BSLeafAnimNode_ctor_NiNode {
extern "C" void BSFadeNode_ctor_NiNode(void* self);
extern "C" float BSRandom_FloatTwoPi();
extern "C" void* BSLeafAnimNode_vftable;
extern "C" float fDefaultLeafAmplitudeRef_uValue_str;
extern "C" float fDefaultLeafFrequency_uValue_str;

struct BSLeafAnimNode {
    void* vtable;
    uint8_t unk08[0x1b8];
    uint32_t unk1c0;
    float f1c4;
    float f1c8;
    float f1cc;
    uint32_t unk1d0;
};

extern "C" BSLeafAnimNode* BSLeafAnimNode_ctor_NiNode(BSLeafAnimNode* self)
{
    BSFadeNode_ctor_NiNode(self);
    self->vtable = &BSLeafAnimNode_vftable;
    self->unk1c0 = 0;
    self->f1c4 = fDefaultLeafAmplitudeRef_uValue_str;
    self->f1c8 = fDefaultLeafFrequency_uValue_str;
    self->unk1d0 = 0;
    float f = BSRandom_FloatTwoPi();
    self->f1cc = f;
    return self;
}
}   // namespace ns_BSLeafAnimNode_ctor_NiNode

// @f4 0x1427d3af0
namespace ns_BSLeafAnimNode_dtor {
struct DispatchObject { const void* dispatch; };
extern const char BSLeafAnimNode_vftable[];
void BSFadeNode_dtor(DispatchObject* self);

void BSLeafAnimNode_dtor(DispatchObject* self)
{
    self->dispatch = BSLeafAnimNode_vftable;
    BSFadeNode_dtor(self);
}
}   // namespace ns_BSLeafAnimNode_dtor

// @f4 0x1427d3b10
namespace ns_BSLeafAnimNode_OnVisible {
// src: modding community (NiPoint3, NiBound: center and radius)
struct LeafAnimPoint3 {
    float x;
    float y;
    float z;
};

struct LeafAnimBound {
    LeafAnimPoint3 center;
    float radius;
};

// src: reasoned layout from this function: the camera (world position at +0xA0, a radius at +0x194)
struct LeafAnimCamera {
    uint8_t unk000[0xa0];
    LeafAnimPoint3 worldPosition;  // A0
    uint8_t unk0AC[0x194 - 0xac];
    float radius;  // 194
};

// src: modding community (NiUpdateData-style argument: its camera at +0x18, a flag at +0x11C)
struct LeafAnimUpdateData {
    uint8_t unk000[0x18];
    LeafAnimCamera* camera;  // 18
    uint8_t unk020[0x11c - 0x20];
    bool animate;            // 11C
};

extern bool BSFadeNode_bFadeEnabled;  // leaf animation enabled
extern int BSFadeNode_iFadeCounter;   // the value the node takes after an update

// src: RTTI (.?AVBSLeafAnimNode@@, a NiNode); fields from this function
struct LeafAnimNodeView {
    uint8_t unk000[0x1b0];
    int unk1B0;  // 1B0
};

void BSFadeNode_ComputeFadeAmount(LeafAnimNodeView* node, const LeafAnimBound* bound, float* amount);  // how strongly the camera affects the node
void BSFadeNode_DetermineMeshLODLevel(LeafAnimNodeView* node, float amount);                             // applies it
void BSFadeNode_OnVisible_NiCullingProcess(LeafAnimNodeView* node, LeafAnimUpdateData* data);         // the base class's version of this slot

// src: RTTI (slot 57 of BSLeafAnimNode's vtable); the function's name is not known. When leaf animation is on and
// the update asks for it, feeds the camera's position and radius to the node's animation, then runs the base slot.
void BSLeafAnimNode_OnVisible(LeafAnimNodeView* node, LeafAnimUpdateData* data)
{
    if (BSFadeNode_bFadeEnabled && data->animate) {
        LeafAnimCamera* camera = data->camera;
        float amount = 0.0f;
        LeafAnimBound bound;
        bound.center = camera->worldPosition;
        bound.radius = camera->radius;
        BSFadeNode_ComputeFadeAmount(node, &bound, &amount);
        BSFadeNode_DetermineMeshLODLevel(node, amount);
        node->unk1B0 = BSFadeNode_iFadeCounter;
    }
    BSFadeNode_OnVisible_NiCullingProcess(node, data);
}
}   // namespace ns_BSLeafAnimNode_OnVisible

// @f4 0x1427d3bc0
namespace ns_BSLeafAnimNode_GetAdjustedAmplitude {
extern float BSLeafAnimNode_fWindNoise;
struct Object {
    char pad00[0x1c4];
    float value;  // 1C4
};

// The value at +0x1c4 scaled by the global at 0x1438c4fd0.
float BSLeafAnimNode_GetAdjustedAmplitude(Object* object)
{
    return BSLeafAnimNode_fWindNoise * object->value;
}
}   // namespace ns_BSLeafAnimNode_GetAdjustedAmplitude

// @f4 0x1427d3be0
namespace ns_CreateNS_BSLeafAnimNode_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void BSLeafAnimNode_ctor_void(void* object);

void CreateNS_BSLeafAnimNode_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* slot = MemoryManager_Instance_cbuffer.Allocate(0x1e0, 0x10, true);
    if (slot != NULL)
        BSLeafAnimNode_ctor_void(slot);
}
}   // namespace ns_CreateNS_BSLeafAnimNode_Create

// @f4 0x1427d3c30
namespace ns_BSLeafAnimNode_scalar_deleting_dtor {
extern const void* const BSLeafAnimNode_vftable[];
void BSFadeNode_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSLeafAnimNode; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSLeafAnimNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSLeafAnimNode_vftable;
    BSFadeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_BSLeafAnimNode_scalar_deleting_dtor

// @f4 0x1427d3c90
namespace ns_BSLeafAnimNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSLeafAnimNode_ms_RTTI;

class BSLeafAnimNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLeafAnimNode::GetRTTI() const
{
    return &BSLeafAnimNode_ms_RTTI;
}
}   // namespace ns_BSLeafAnimNode_GetRTTI

// @f4 0x1427d3ca0
namespace ns_BSLeafAnimNode_IsLeafAnimNode_BSLeafAnimNode {
class BSLeafAnimNode;

BSLeafAnimNode* BSLeafAnimNode_IsLeafAnimNode_BSLeafAnimNode(BSLeafAnimNode* self)
{
    return self;
}
}   // namespace ns_BSLeafAnimNode_IsLeafAnimNode_BSLeafAnimNode

// @f4 0x1427d3cb0
namespace ns_BSLeafAnimNode_IsLeafAnimNode_BSLeafAnimNode_2 {
class BSLeafAnimNode;

BSLeafAnimNode* BSLeafAnimNode_IsLeafAnimNode_BSLeafAnimNode_2(BSLeafAnimNode* self)
{
    return self;
}
}   // namespace ns_BSLeafAnimNode_IsLeafAnimNode_BSLeafAnimNode_2

// @f4 0x142b4ab80
namespace ns_init_BSLeafAnimNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLeafAnimNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLeafAnimNode type by name.  src: STRING "BSLeafAnimNode"
void init_BSLeafAnimNode_ms_RTTI()
{
    NiRTTI_ctor(&BSLeafAnimNode_ms_RTTI, "BSLeafAnimNode", &NiNode_ms_RTTI);
}
}   // namespace ns_init_BSLeafAnimNode_ms_RTTI
