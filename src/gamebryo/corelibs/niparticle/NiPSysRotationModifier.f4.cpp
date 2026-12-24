// Functions of gamebryo/corelibs/niparticle/NiPSysRotationModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141c78420
namespace ns_NiPSysRotationModifier_CreateObject {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

struct NiPSysRotationModifier {
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    void* initialAxis;
    void* randomAxis;
    float rotationSpeed;
    float rotationSpeedVariation;
    float rotationAngle;
    bool randomInitialAxis;
    bool hasInitialAxis;
};

struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* NiPSysRotationModifier_vftable;
extern float NiPoint3_UNIT_X;
extern float NiPoint3_UNIT_X_y;
extern float NiPoint3_UNIT_X_z;
extern __declspec(thread) int etMemContextS_2;

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, size_t alignment, bool aligned);
void NiPSysModifier_ctor_void(void* object);

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) {
        previous = etMemContextS_2;
        etMemContextS_2 = tag;
    }
    ~AllocationTagScope() {
        etMemContextS_2 = previous;
    }
};

// Allocates and constructs a particle-system rotation modifier under allocation tag 0x3e.
NiPSysRotationModifier* NiPSysRotationModifier_CreateObject() {
    AllocationTagScope tag(0x3e);
    if (MemoryManager_Instance_uiinitFence != 2u) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NiPSysRotationModifier* modifier;
    modifier = static_cast<NiPSysRotationModifier*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false));
    if (modifier) {
        NiPSysModifier_ctor_void(modifier);
        modifier->vtable = &NiPSysRotationModifier_vftable;
        modifier->initialAxis = 0;
        modifier->randomAxis = 0;
        modifier->rotationSpeed = NiPoint3_UNIT_X;
        (&modifier->rotationSpeedVariation)[0] = NiPoint3_UNIT_X_y;
        modifier->rotationAngle = NiPoint3_UNIT_X_z;
        (&modifier->randomInitialAxis)[0] = true;
        modifier->hasInitialAxis = false;
    }
    return modifier;
}

}   // namespace ns_NiPSysRotationModifier_CreateObject

// @f4 0x141c78500
namespace ns_NiPSysRotationModifier_ctor_char_float_float_bool_float_float_bool_NiPoint3 {
struct Object;
struct Arg8;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	float f30;
	float f34;
	float f38;
	float f3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned char u4c;
	unsigned char u4d;
};

struct Arg8
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* NiPSysRotationModifier_vftable[];
void NiPSysModifier_ctor_BSFixedString_u_int(Object*, const BSFixedString&, unsigned int);

Object* NiPSysRotationModifier_ctor(Object* apThis, const char* apArg1, float afArg2, float afArg3, unsigned char auiArg4, float afArg5, float afArg6, unsigned char auiArg7, Arg8* apArg8)
{
	NiPSysModifier_ctor_BSFixedString_u_int(apThis, BSFixedString(apArg1), 0xbb8);
	apThis->f30 = afArg2;
	apThis->pVtable = NiPSysRotationModifier_vftable;
	apThis->f34 = afArg3;
	apThis->f38 = afArg5;
	apThis->f3c = afArg6;
	apThis->u40 = apArg8->u0;
	apThis->u44 = apArg8->u4;
	apThis->u48 = apArg8->u8;
	apThis->u4c = (unsigned char)((unsigned char)auiArg7);
	apThis->u4d = (unsigned char)((unsigned char)auiArg4);
	return apThis;
}
}   // namespace ns_NiPSysRotationModifier_ctor_char_float_float_bool_float_float_bool_NiPoint3
