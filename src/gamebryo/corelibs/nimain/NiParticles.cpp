// Functions of gamebryo/corelibs/nimain/NiParticles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bb7060
namespace ns_NiParticles_IsParticlesGeom {
class NiParticles;

NiParticles* NiParticles_IsParticlesGeom(NiParticles* self)
{
    return self;
}
}   // namespace ns_NiParticles_IsParticlesGeom

// @f4 0x141bb7070
namespace ns_NiParticles_ShouldSort {
struct NiParticles_ShouldSort_Data
{
    uint8_t  unk00[0x28];
    union
    {
        uint16_t flags; // 0x28
        struct
        {
            uint8_t enabled : 1;
            uint8_t unkBits : 7;
        };
    };
};

// Reasoned: whether the data (0x130) is enabled (bit 0) and has any of the mode bits 0x1e0.
struct NiParticles_ShouldSort_Object
{
    bool NiParticles_ShouldSort() const;

    uint8_t             unk00[0x130];
    NiParticles_ShouldSort_Data* data; // 0x130
};

bool NiParticles_ShouldSort_Object::NiParticles_ShouldSort() const
{
    return data && data->enabled && (data->flags & 0x1e0);
}
}   // namespace ns_NiParticles_ShouldSort

// @f4 0x141bb70a0
namespace ns_NiParticles_UpdateGlobalEmissionScale {
extern long NiParticles_uiParticlesUpdatedThisFrameS;
extern float NiParticles_fGlobalEmissionScaleS;

// src: reasoned name from the atomic reset and squared count ratio.
void UpdateSquaredCountRatio(uint32_t count)
{
    const uint32_t accumulatedCount = static_cast<uint32_t>(_InterlockedExchange(&NiParticles_uiParticlesUpdatedThisFrameS, 0));
    if (accumulatedCount > count) {
        const float ratio = static_cast<float>(count) / static_cast<float>(accumulatedCount);
        NiParticles_fGlobalEmissionScaleS = ratio * ratio;
    } else {
        NiParticles_fGlobalEmissionScaleS = 1.0f;
    }
}
}   // namespace ns_NiParticles_UpdateGlobalEmissionScale

// @f4 0x141bb70f0
namespace ns_NiParticles_RecordParticleUpdate {
// Adds the given count to the shared total at NiParticles_uiParticlesUpdatedThisFrameS atomically, retrying while another thread changes it in
// between; a count of zero changes nothing.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


extern long NiParticles_uiParticlesUpdatedThisFrameS;

void NiParticles_RecordParticleUpdate(int32_t count)
{
    if (count)
    {
        long previous;
        do
        {
            previous = NiParticles_uiParticlesUpdatedThisFrameS;
        } while (_InterlockedCompareExchange(&NiParticles_uiParticlesUpdatedThisFrameS, previous + count, previous) != previous);
    }
}
}   // namespace ns_NiParticles_RecordParticleUpdate

// @f4 0x141bb7200
namespace ns_NiParticles_ctor_void {
struct ParticleData;
struct ParticleBuffer;

struct ParticleGeometryState
{
    uint8_t kind;
    ParticleData* particles;
    ParticleBuffer* buffer;
};

struct ParticleGeometry
{
    const void* dispatch;

    uint64_t& SceneFlags()
    {
        const size_t sceneFlagsOffset = 0x108;
        return *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + sceneFlagsOffset);
    }

    ParticleGeometryState& State()
    {
        const size_t stateOffset = 0x158;
        return *reinterpret_cast<ParticleGeometryState*>(reinterpret_cast<char*>(this) + stateOffset);
    }

    ParticleGeometry* NiParticles_ctor_void();
};

extern const void* const NiParticles_vftable[];
void BSGeometry_ctor_void(ParticleGeometry* geometry);
void BSGeometry_SetVertexDesc(ParticleGeometry* geometry, uint64_t vertexDescription);

ParticleGeometry* ParticleGeometry::NiParticles_ctor_void()
{
    const uint64_t particleSceneFlag = uint64_t(1) << 34;
    const uint64_t particleVertexDescription = 0x0840200002000031ull;
    const uint8_t particleGeometryType = 1;

    BSGeometry_ctor_void(this);
    dispatch = NiParticles_vftable;
    State().particles = 0;
    State().buffer = 0;
    SceneFlags() |= particleSceneFlag;
    State().kind = particleGeometryType;
    BSGeometry_SetVertexDesc(this, particleVertexDescription);
    return this;
}
}   // namespace ns_NiParticles_ctor_void

// @f4 0x141bb72b0
namespace ns_NiPointer_NiParticlesData_operator_assign {
// Smart pointer assignment from a raw pointer: takes a reference to the new object and releases the old one.

class NiRefObject  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void DeleteThis();

	long refCount;  // 08
};

struct NiRefPointer
{
	NiRefPointer& NiPointer_NiParticlesData_operator_assign(NiRefObject* a_object);

	NiRefObject* object;  // 00
};

NiRefPointer& NiRefPointer::NiPointer_NiParticlesData_operator_assign(NiRefObject* a_object)
{
	NiRefObject* old = object;
	if (old != a_object) {
		if (a_object)
			_InterlockedIncrement(&a_object->refCount);
		object = a_object;
		if (old && _InterlockedDecrement(&old->refCount) == 0)
			old->DeleteThis();
	}
	return *this;
}
}   // namespace ns_NiPointer_NiParticlesData_operator_assign

// @f4 0x141bb7310
namespace ns_NiParticles_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct RenderGeometry;
struct RenderDevice
{
    typedef void (*GeometryOperation)(RenderDevice*, RenderGeometry*);
    const GeometryOperation* dispatch;

    void ReleaseParticleGeometry(RenderGeometry* geometry)
    {
        dispatch[17](this, geometry);
    }
};

struct ParticleBuffer
{
    virtual ~ParticleBuffer();
    virtual void DeleteThis();
    volatile long references;

    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
            DeleteThis();
    }
};

struct NiParticles
{
    const void* dispatch;
    uint8_t shapeData[0x140];
    RenderGeometry* geometry;
    uint64_t geometryDescriptor;
    void* particleData;
    ParticleBuffer* buffer;
};

extern const char NiParticles_vftable;
extern RenderDevice* IRendererResourceManager_pInstance;

void BSGeometry_SetRendererData(NiParticles*, RenderGeometry*);
void BSGeometry_dtor(NiParticles*);

NiParticles* NiParticles_scalar_deleting_dtor(NiParticles* particles, uint32_t deletionFlags)
{
    RenderGeometry* geometry = particles->geometry;
    particles->dispatch = &NiParticles_vftable;
    if (geometry)
    {
        IRendererResourceManager_pInstance->ReleaseParticleGeometry(geometry);
        BSGeometry_SetRendererData(particles, 0);
    }

    if (particles->buffer)
        particles->buffer->Release();

    BSGeometry_dtor(particles);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, particles, true);
    }
    return particles;
}
}   // namespace ns_NiParticles_scalar_deleting_dtor

// @f4 0x141bb73d0
namespace ns_NiParticles_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiParticles_ms_RTTI;

class NiParticles {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticles::GetRTTI() const
{
    return &NiParticles_ms_RTTI;
}
}   // namespace ns_NiParticles_GetRTTI

// @f4 0x141bb73e0
namespace ns_NiAVObject_QFlags {
struct Obj {
    char m_pad_0x0[0x108];
    void* m_value;
};

void* NiAVObject_QFlags(Obj* self) { return self->m_value; }
}   // namespace ns_NiAVObject_QFlags

// @f4 0x141bb73f0
namespace ns_NiPointer_NiParticlesData_Release {
// NiPointer_NiParticlesData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141bb73f0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141bb73f0 {
    uint64_t unk00;  // 00

    void NiPointer_NiParticlesData_Release(Inner_141bb73f0* a_object);
};

void Object_141bb73f0::NiPointer_NiParticlesData_Release(Inner_141bb73f0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiParticlesData_Release

// @f4 0x141bb7410
namespace ns_NiAVObject_SetFlags {
struct Obj {
    char m_pad_0x0[0x108];
    void* m_value;
};

void NiAVObject_SetFlags(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_NiAVObject_SetFlags

// @f4 0x141bb7420
namespace ns_BSGeometry_SetNeedsCustomRender {
uint64_t BSGeometry_SetNeedsCustomRender(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x108) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x108) | 0x400000000ULL);
        return 0x400000000ULL;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x108) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x108) & 0xfffffffbffffffffULL);
    return 0xfffffffbffffffffULL;
}
}   // namespace ns_BSGeometry_SetNeedsCustomRender

// @f4 0x142aef330
namespace ns_init_NiParticles_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiParticles_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticles type by name.  src: STRING "NiParticles"
void init_NiParticles_ms_RTTI()
{
    NiRTTI_ctor(&NiParticles_ms_RTTI, "NiParticles", &BSGeometry_ms_RTTI);
}
}   // namespace ns_init_NiParticles_ms_RTTI
