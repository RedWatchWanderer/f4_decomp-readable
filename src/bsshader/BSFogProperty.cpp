// Functions of bsshader/BSFogProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14289a650
namespace ns_BSFogProperty_CreateClone {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct Node { char b[0x88]; };
Node* BSFogProperty_ctor(Node* self);

struct Owner {
    Node* BSFogProperty_CreateClone(void* arg);
};

void NiFogProperty_CopyMembers(Owner* self, Node* node, void* arg);

Node* Owner::BSFogProperty_CreateClone(void* arg) {
    Node* mem = (Node*)Allocate(0x88);
    Node* node = mem ? BSFogProperty_ctor(mem) : 0;
    NiFogProperty_CopyMembers(this, node, arg);
    return node;
}
}   // namespace ns_BSFogProperty_CreateClone

// @f4 0x14289a6f0
namespace ns_BSFogProperty_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x24];
    float m2c; // +0x2c
    uint8_t pad30[0x18];
    float m48; // +0x48
    int m4c; // +0x4c
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    int m78; // +0x78
    int m7c; // +0x7c
    int m80; // +0x80
};

extern unsigned char BSFogProperty_vftable[];
void NiPlane_ctor_void(void*);
void NiFogProperty_ctor(void*);

void* BSFogProperty_ctor(Object* apArg1)
{
    NiFogProperty_ctor(apArg1);
    apArg1->m0 = BSFogProperty_vftable;
    apArg1->m50 = 0;
    NiPlane_ctor_void(&apArg1->m58);
    (&apArg1->m68)[0] = 0;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    float value = apArg1->m2c;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m4c = 0x48200000;
    apArg1->m7c = 0x3f800000;
    apArg1->m48 = (1.0f - (value * 0.83f)) * 1.6384e+05f;
    apArg1->m80 = 0x3f800000;
    return apArg1;
}
}   // namespace ns_BSFogProperty_ctor

// @f4 0x14289a7b0
namespace ns_BSFogProperty_SetDepth {
struct Object;

struct Object
{
	char pad00[0x48];
	float f48;
	unsigned int u4c;
};

void BSFogProperty_SetDepth(Object* apThis, float afArg1)
{
	apThis->u4c = 0x48200000;
	apThis->f48 = (1.0f - (afArg1 * 0.83f)) * 163840.0f;
}
}   // namespace ns_BSFogProperty_SetDepth

// @f4 0x14289a7e0
namespace ns_BSFogProperty_GetFog {
// Always false (a trivial override).
bool BSFogProperty_GetFog()
{
    return false;
}
}   // namespace ns_BSFogProperty_GetFog

// @f4 0x14289a7f0
namespace ns_BSFogProperty_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiObjectNET_dtor(void* object);

// src: RTTI (BSFogProperty, vtable slot 0 is its scalar deleting destructor)
class BSFogProperty
{
public:
	virtual ~BSFogProperty() { NiObjectNET_dtor(this); }

	void* BSFogProperty_scalar_deleting_dtor(unsigned int flags);
};

void* BSFogProperty::BSFogProperty_scalar_deleting_dtor(unsigned int flags)
{
	this->BSFogProperty::~BSFogProperty();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSFogProperty_scalar_deleting_dtor

// @f4 0x14289a850
namespace ns_BSFogProperty_GetRTTI {
class NiRTTI;
class BSFogProperty;
extern const NiRTTI BSFogProperty_ms_RTTI;

// src: RTTI identifies the receiver of BSFogProperty_GetRTTI_void. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSFogProperty_GetRTTI(const BSFogProperty*)
{
    return &BSFogProperty_ms_RTTI;
}
}   // namespace ns_BSFogProperty_GetRTTI

// @f4 0x142b4f500
namespace ns_init_BSFogProperty_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFogProperty_ms_RTTI;
extern TypeInfo NiFogProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFogProperty type by name.  src: STRING "BSFogProperty"
void init_BSFogProperty_ms_RTTI()
{
    NiRTTI_ctor(&BSFogProperty_ms_RTTI, "BSFogProperty", &NiFogProperty_ms_RTTI);
}
}   // namespace ns_init_BSFogProperty_ms_RTTI
