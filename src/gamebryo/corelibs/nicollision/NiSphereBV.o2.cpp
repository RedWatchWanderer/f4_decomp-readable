// Functions of gamebryo/corelibs/nicollision/NiSphereBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141bf1d50
namespace ns_NiSphereBV_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (NiBoundingVolume, vtable slot 0 is its scalar deleting destructor)
class NiBoundingVolume
{
public:
	virtual ~NiBoundingVolume() {}

	void* NiSphereBV_scalar_deleting_dtor(unsigned int flags);
};

void* NiBoundingVolume::NiSphereBV_scalar_deleting_dtor(unsigned int flags)
{
	this->NiBoundingVolume::~NiBoundingVolume();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiSphereBV_scalar_deleting_dtor

// @f4 0x141bf1da0
namespace ns_NiSphereBV_Create {
extern const void* const NiSphereBV_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern float NiPoint3_ZERO_2[3];

extern "C" void MemoryManager_UpdateInitState(void* manager, int* initState);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

struct NiSphere {
    float center[3];
    float radius;
};

class NiSphereBV : public NiBoundingVolume {
public:
    NiSphere m_kSphere;
    virtual NiBoundingVolume* Create() const;
};

// src: PC_PDB_2019 0x141bf1da0
NiBoundingVolume* NiSphereBV::Create() const
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NiSphereBV* sphereBV = static_cast<NiSphereBV*>(
        MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false));
    if (sphereBV) {
        *reinterpret_cast<const void* const**>(sphereBV) = NiSphereBV_vftable;
        sphereBV->m_kSphere.center[0] = NiPoint3_ZERO_2[0];
        sphereBV->m_kSphere.center[1] = NiPoint3_ZERO_2[1];
        sphereBV->m_kSphere.center[2] = NiPoint3_ZERO_2[2];
        sphereBV->m_kSphere.radius = 0.0f;
        sphereBV->m_kSphere.center[0] = NiPoint3_ZERO_2[0];
        sphereBV->m_kSphere.center[1] = NiPoint3_ZERO_2[1];
        sphereBV->m_kSphere.center[2] = NiPoint3_ZERO_2[2];
        sphereBV->m_kSphere.radius = 1.0f;
        return sphereBV;
    }
    return 0;
}
}   // namespace ns_NiSphereBV_Create

// @f4 0x141bf1e80
namespace ns_NiSphereBV_Type {
class NiSphereBV;

int NiSphereBV_Type(const NiSphereBV*)
{
    return 0;
}
}   // namespace ns_NiSphereBV_Type
