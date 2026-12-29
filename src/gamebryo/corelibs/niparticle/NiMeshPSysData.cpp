// Functions of gamebryo/corelibs/niparticle/NiMeshPSysData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <stddef.h>
#include <new>
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/NiBinaryStream.h"

// @f4 0x141c66140
namespace ns_NiMeshPSysData_CreateClone {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired) throw();

protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence) throw();

public:
    // src: PC_PDB_2019 (the singleton lives in a static buffer built on first use)
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    static char MemoryManager_Instance_cbuffer[];       // cbuffer
    static uint32_t MemoryManager_Instance_uiinitFence;     // uiinitFence
};

class NiCloningProcess;

// src: PC_PDB_2019 (NiPSysData, 0xb0 bytes)
class __declspec(align(16)) NiPSysData
{
public:
    virtual ~NiPSysData();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* p);

protected:
    NiPSysData() throw();

    char m_baseData[0xa8];   // 08 (NiObject, NiGeometryData and particle fields this function does not touch)
};

class NiNode;
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
template <class T> class NiTObjectArray;

// src: PC_PDB_2019 (NiTArray: a growable array; m_usESize counts the used slots)
template <class T>
class __declspec(novtable) NiTArray
{
public:
    NiTArray(uint16_t maxSize, uint16_t growBy) :
        m_usMaxSize(maxSize), m_usSize(0), m_usESize(0), m_usGrowBy(growBy)
    {
        m_pBase = 0;
    }
    virtual ~NiTArray();

    T* m_pBase;            // 08
    uint16_t m_usMaxSize;  // 10
    uint16_t m_usSize;     // 12
    uint16_t m_usESize;    // 14
    uint16_t m_usGrowBy;   // 16
};

// src: PC_PDB_2019 (NiTPrimitiveArray: a growable array of plain values)
template <class T>
class NiTPrimitiveArray : public NiTArray<T>
{
public:
    NiTPrimitiveArray(uint16_t maxSize = 0, uint16_t growBy = 1) : NiTArray<T>(maxSize, growBy) {}
    virtual ~NiTPrimitiveArray();
};

// src: PC_PDB_2019 (NiMeshPSysData, Gamebryo/CoreLibs/NiParticle/NiMeshPSysData.h)
class NiMeshPSysData : public NiPSysData
{
public:
    NiMeshPSysData() : m_bFillPoolsOnLoad(false), m_uiDefaultPoolSize(0) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiMeshPSysData* pkDest, NiCloningProcess& kCloning) throw();

    NiPointer<NiNode> m_spParticleMeshes;                                       // B0
    bool m_bFillPoolsOnLoad;                                                    // B8
    uint32_t m_uiDefaultPoolSize;                                               // BC
    NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject> >*> m_kPools;        // C0
};

// src: PC_PDB_2019 0x141c66140
NiObject* NiMeshPSysData::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContextScope scope(0x3e);
    NiMeshPSysData* pkObject = new NiMeshPSysData;
    CopyMembers(pkObject, kCloning);
    return reinterpret_cast<NiObject*>(pkObject);
}
}   // namespace ns_NiMeshPSysData_CreateClone

// @f4 0x141c66250
namespace ns_NiMeshPSysData_CopyMembers {
uint64_t NiPSysData_CopyMembers();
class DispatchInterface_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_5a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t NiMeshPSysData_CopyMembers(uint64_t self, uint64_t pkDest, uint64_t kCloning)
{
    NiPSysData_CopyMembers();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self + 0xb0);
    const uint64_t callResult421 = reinterpret_cast<DispatchInterface_2a*>(value291)->Invoke(kCloning);
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(pkDest + 0xb0);
    if (!(value481 == callResult421)) {
        if (!(callResult421 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult421)->value);
        }
        *reinterpret_cast<uint64_t*>(pkDest + 0xb0) = callResult421;
        if (!(value481 == 0)) {
            const uint32_t atomicValue811 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value481)->value));
            if (!(atomicValue811 != 0)) {
                const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value481);
                reinterpret_cast<DispatchInterface_5a*>(value481)->Invoke();
            }
        }
    }
    const uint8_t value931 = *reinterpret_cast<const uint8_t*>(self + 0xb8);
    *reinterpret_cast<uint8_t*>(pkDest + 0xb8) = static_cast<uint8_t>(static_cast<uint32_t>(value931));
    return static_cast<uint32_t>(value931);
}
}   // namespace ns_NiMeshPSysData_CopyMembers

// @f4 0x141c662d0
namespace ns_NiMeshPSysData_LoadBinary {
class NiMeshPSysData;
class NiStream;


extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);

class NiMemObject {
public:
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
};

template <class T>
class NiTArray : public NiMemObject {
public:
    NiTArray(uint32_t initialMaxSize = 0, uint32_t initialGrowBy = 1) {
        maxSize = static_cast<uint16_t>(initialMaxSize);
        size = 0;
        effectiveSize = 0;
        growBy = static_cast<uint16_t>(initialGrowBy);
        base = nullptr;
    }

    virtual ~NiTArray();

    void SetAt(uint32_t index, const T& element) {
        if (index >= size) {
            size = static_cast<uint16_t>(index + 1);
            if (element != 0) {
                effectiveSize++;
            }
        } else {
            if (element != 0) {
                if (base[index] == 0) {
                    effectiveSize++;
                }
            } else {
                if (base[index] != 0) {
                    effectiveSize--;
                }
            }
        }
        base[index] = element;
    }

    T* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T> {
public:
    NiTObjectArray(uint32_t initialMaxSize = 0, uint32_t initialGrowBy = 1)
        : NiTArray<T>(initialMaxSize, initialGrowBy) {}

    virtual ~NiTObjectArray();
};


class NiStream {
public:
    uint8_t pad000[0x200];
    uint32_t fileVersion;
    uint8_t pad204[0x194];
    NiBinaryStream* inputStream;
};

template <class T>
inline void NiStreamLoadBinary(NiStream& stream, T& value) {
    stream.inputStream->Read(&value, static_cast<uint32_t>(sizeof(T)));
}

extern "C" void NiPSysData_LoadBinary(NiMeshPSysData* data, NiStream& stream);
extern "C" void NiMeshPSysData_SetNumGenerations(NiMeshPSysData* data, uint32_t numGenerations);
extern "C" void NiStream_ReadLinkID(NiStream& stream);
extern "C" void NiTArray_SetSize_NiTObjectArray(void* pools, uint32_t size);
extern "C" void NiTArray_SetSize_NiAVObject_NiTNewInterface(NiTObjectArray<NiPointer<NiAVObject>>* pool, uint32_t size);

class NiMeshPSysData {
public:
    virtual void LoadBinary(NiStream& stream);

    uint8_t pad08[0x0a];
    uint16_t maxNumParticles;
    uint8_t pad14[0xa4];
    bool fillPoolsOnLoad;
    uint8_t padB9[3];
    uint32_t defaultPoolSize;
    NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*> pools;
};

// src: RTTI, modding community
void NiMeshPSysData::LoadBinary(NiStream& stream) {
    NiPSysData_LoadBinary(this, stream);

    if (stream.fileVersion <= 0x0A010000u) {
        defaultPoolSize = maxNumParticles;
        NiMeshPSysData_SetNumGenerations(this, 1);
    } else {
        NiStreamLoadBinary(stream, defaultPoolSize);

        uint8_t fillPools;
        NiStreamLoadBinary(stream, fillPools);
        fillPoolsOnLoad = (fillPools != 0);

        uint32_t numGenerations;
        NiStreamLoadBinary(stream, numGenerations);
        NiTArray_SetSize_NiTObjectArray(&pools, numGenerations);

        for (uint32_t i = 0; i < numGenerations; ++i) {
            uint32_t poolSize;
            NiStreamLoadBinary(stream, poolSize);
            if (poolSize > 0) {
                NiTObjectArray<NiPointer<NiAVObject>>* pool =
                    new NiTObjectArray<NiPointer<NiAVObject>>();
                NiTArray_SetSize_NiAVObject_NiTNewInterface(pool, poolSize);
                pools.SetAt(i, pool);
            }
        }
    }

    NiStream_ReadLinkID(stream);
}
}   // namespace ns_NiMeshPSysData_LoadBinary

// @f4 0x141c664e0
namespace ns_NiMeshPSysData_LinkObject {
uint64_t NiPSysData_LinkObject();
uint64_t NiStream_GetObjectFromLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiMeshPSysData_LinkObject(uint64_t self, uint64_t kStream)
{
    NiPSysData_LinkObject();
    const uint64_t callResult241 = NiStream_GetObjectFromLinkID(kStream);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self + 0xb0);
    if (value291 == callResult241) {
        return callResult241;
    } else {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(self + 0xb0) = callResult241;
        if (value291 == 0) {
            return callResult241;
        } else {
            const uint32_t atomicValue621 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (atomicValue621 != 0) {
                return callResult241;
            } else {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value291);
                const uint64_t callResult711 = reinterpret_cast<DispatchInterface_47*>(value291)->Invoke();
                return callResult711;
            }
        }
    }
}
}   // namespace ns_NiMeshPSysData_LinkObject

// @f4 0x141c66540
namespace ns_NiMeshPSysData_RegisterStreamables {
class BinaryStream;
class GeometryData {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual bool RegisterStreamables(BinaryStream* stream);
};

struct MeshParticleData {
    char base[0xb0];
    GeometryData* geometry;
};

extern bool NiPSysData_RegisterStreamables(MeshParticleData* particles, BinaryStream* stream);

bool NiMeshPSysData_RegisterStreamables(MeshParticleData* particles, BinaryStream* stream)
{
    if (!NiPSysData_RegisterStreamables(particles, stream))
        return false;

    particles->geometry->RegisterStreamables(stream);
    return true;
}
}   // namespace ns_NiMeshPSysData_RegisterStreamables

// @f4 0x141c66590
namespace ns_NiMeshPSysData_SaveBinary {
struct NiBinaryStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual size_t Write(const void* buffer, size_t byteCount);

    size_t bytesWritten;
};


struct NiStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void SaveLinkID(NiObject* object);

    uint8_t padding_8[0x398];
    NiBinaryStream* binaryStream;

    template <class T> void WriteValue(T value) {
        NiBinaryStream* sink = binaryStream;
        sink->bytesWritten += sink->Write(&value, sizeof(T));
    }

    void WriteBytes(const void* buffer, size_t byteCount) {
        NiBinaryStream* sink = binaryStream;
        sink->bytesWritten += sink->Write(buffer, byteCount);
    }
};

struct NiMeshPSysData;

void NiPSysData_SaveBinary(NiMeshPSysData* data, NiStream* stream);

struct PoolEntry {
    uint8_t padding_0[0x10];
    uint16_t maxSize;
};

struct NiMeshPSysData {
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual void Slot4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary(NiStream* stream);

    uint8_t base_8[0xa8];
    NiObject* particleMeshes;
    bool fillPoolsOnLoad;
    uint8_t padding_b9[3];
    uint32_t defaultPoolSize;
    uint8_t padding_c0[8];
    PoolEntry** pools;
    uint8_t padding_d0[2];
    uint16_t poolCount;
};

// src: RTTI (NiMeshPSysData, virtual function slot 30); the method name and field names come from the New Vegas twin
void NiMeshPSysData::SaveBinary(NiStream* stream)
{
    NiPSysData_SaveBinary(this, stream);
    stream->WriteBytes(&defaultPoolSize, 4);
    stream->WriteValue(fillPoolsOnLoad);
    stream->WriteValue<uint32_t>(poolCount);
    for (uint32_t i = 0; i < poolCount; ++i) {
        if (pools[i]) {
            stream->WriteValue<uint32_t>(pools[i]->maxSize);
        } else {
            stream->WriteValue<uint32_t>(0);
        }
    }
    stream->SaveLinkID(particleMeshes);
}
}   // namespace ns_NiMeshPSysData_SaveBinary

// @f4 0x141c666b0
namespace ns_NiMeshPSysData_IsEqual {
class ParticleGeometry {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual bool IsEqual(const ParticleGeometry* other);
};

struct MeshParticleData {
    char base[0xb0];
    ParticleGeometry* geometry;
};

extern bool NiPSysData_IsEqual(const MeshParticleData*, const MeshParticleData*);

bool NiMeshPSysData_IsEqual(const MeshParticleData* data, const MeshParticleData* other)
{
    if (!NiPSysData_IsEqual(data, other))
        return false;

    return data->geometry->IsEqual(other->geometry) != false;
}
}   // namespace ns_NiMeshPSysData_IsEqual

// @f4 0x141c66cd0
namespace ns_NiMeshPSysData_ResolveAddedParticles {
// src: RTTI (.?AVNiAVObject@@); vtable slot 45 takes one bool (reasoned)
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool value);
};

// src: reasoned layout. The node holding the particle meshes (its child array storage at +0x128, NiNode's).
struct ParticleMeshNode {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    NiAVObject** children;  // 128
};

// src: RTTI (.?AVNiMeshPSysData@@); fields from this function
class NiQuaternion;
class NiPoint3;
class NiColorA;
class NiParticleInfo;
class NiMeshPSysData {
public:
    virtual ~NiMeshPSysData();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    NiQuaternion* m_pkRotations;
    NiPoint3* pPositions;
    NiColorA* pColors;
    void* m_pfRadii;
    void* m_pfSizes;
    void* m_pfRotationAngles;
    NiPoint3* m_pkRotationAxes;
    NiColorA* m_pkSubTextureOffsets;
    void* m_pucTextureIndices;
    void* unk078;
    void* unk080;
    void* unk088;
    NiParticleInfo* m_pkParticleInfo;
    void* m_pfRotationSpeeds;
    uint16_t addedCount;        // A0
    uint16_t activeCount;       // A2
    uint32_t unkA4;
    void* unkA8;
    ParticleMeshNode* meshes;   // B0
};

void NiPSysData_ResolveAddedParticles(NiMeshPSysData* data);  // the base data's reset

// src: RTTI (slot 45 of NiMeshPSysData's vtable) and a reasoned name. Passes false to every particle mesh beyond the
// active ones, then runs the base data's reset.
void ResetMeshes(NiMeshPSysData* data)
{
    for (uint16_t i = data->activeCount; i < data->addedCount + data->activeCount; ++i) {
        NiAVObject* mesh = data->meshes->children[i];
        if (mesh) {
            mesh->SetAppCulled(false);
        }
    }
    NiPSysData_ResolveAddedParticles(data);
}
}   // namespace ns_NiMeshPSysData_ResolveAddedParticles

// @f4 0x141c66d50
uint64_t NiMeshPSysData_GetPool(uint64_t self, uint64_t auiPool)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(self + 0xd2);
    if (!(static_cast<uint32_t>(auiPool) >= static_cast<uint32_t>(value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0xc8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(auiPool)) * 8));
        return value3;
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x141c67000
namespace ns_NiMeshPSysData_ProcessClone {
// src: reasoned name (forwards an event to the graph manager held by the object).

extern "C" void NiObject_ProcessClone(void* self, void* arg);

struct GraphManager
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0a();
    virtual void Slot0b();
    virtual void Slot0c();
    virtual void Slot0d();
    virtual void Slot0e();
    virtual void Slot0f();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1a();
    virtual void Slot1b();
    virtual void Slot1c();
    virtual void Slot1d();
    virtual void Slot1e();
    virtual void Slot1f();
    virtual void SendEvent(void* arg);  // 0x100
};

struct GraphHolder
{
    uint8_t m_auPad00[0xb0];
    GraphManager* m_pManager;  // 0xb0
};

void NiMeshPSysData_ProcessClone(GraphHolder* self, void* arg)
{
    NiObject_ProcessClone(self, arg);
    self->m_pManager->SendEvent(arg);
}
}   // namespace ns_NiMeshPSysData_ProcessClone

// @f4 0x141c67040
namespace ns_NiMeshPSysData_ctor {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	volatile unsigned __int64 ub0;
	volatile unsigned char ub8;
	char padb9[0x3];
	volatile unsigned int ubc;
	void** pVtablec0;
	volatile unsigned __int64 uc8;
	volatile unsigned int ud0;
	volatile unsigned int ud4;
};
void NiPSysData_ctor(Object* apThis);
extern void* NiMeshPSysData_vftable[];
extern void* NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject_vftable[];

Object* NiMeshPSysData_ctor(Object* apThis)
{
	NiPSysData_ctor(apThis);
	apThis->pVtable = NiMeshPSysData_vftable;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	apThis->ubc = 0;
	apThis->ud0 = 0;
	apThis->pVtablec0 = NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject_vftable;
	apThis->ud4 = 0x10000;
	apThis->uc8 = 0;
	return apThis;
}
}   // namespace ns_NiMeshPSysData_ctor

// @f4 0x141c670b0
// Same code as 0x14019c020 (matched). Original name unknown.
void NiMeshPSysData_CreateObject();

void CreateNS_NiMeshPSysData_Create(void)
{
    NiMeshPSysData_CreateObject();
    return;
}

// @f4 0x141c670c0
namespace ns_NiTArray_ctor_NiTObjectArray {
// NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>> (Gamebryo array of 8-byte NiTObjectArray<NiPointer<NiAVObject>>* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiTObjectArray_NiPointer_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>> (src: RTTI)
extern const void* const NiTArray_vftable_NiTObjectArray[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>>(maxSize, growBy)
NiTArray_NiTObjectArray_NiPointer_NiAVObject* ConstructNiTArray_NiTObjectArray_NiPointer_NiAVObject(NiTArray_NiTObjectArray_NiPointer_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = NiTArray_vftable_NiTObjectArray;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_ctor_NiTObjectArray

// @f4 0x141c67110
namespace ns_NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject_ctor {
// NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>>*>, a NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>> base and of NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>>*> (src: RTTI)
extern const void* const NiTArray_vftable_NiTObjectArray[];
extern const void* const NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>>*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject* ConstructNiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject(NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = NiTArray_vftable_NiTObjectArray;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject_ctor

// @f4 0x141c671b0
namespace ns_NiTArray_scalar_deleting_dtor_NiTObjectArray {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_NiTObjectArray;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_dtor_NiTObjectArray(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_NiTObjectArray;
    NiFree_NiMemoryDefines(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_NiTObjectArray

// @f4 0x141c67220
namespace ns_NiTPrimitiveArray_scalar_deleting_dtor_NiTObjectArray {
// NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>> *>::`scalar deleting destructor',
// virtual slot 0 of the array vtable // src: PDB 1.10.155 (NiMeshPSysData.obj)

extern const unsigned char NiTArray_vftable_NiTObjectArray[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// _NiFree // src: PDB 1.10.155
void NiFree_NiMemoryDefines(void* pMem);
// MemoryManager::UpdateInitState // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned int* uiinitFence);
// MemoryManager::Deallocate // src: PDB 1.10.155
void MemoryManager_Deallocate(unsigned char* cbuffer, void* pMem, int a3);

// NiTObjectArray<NiPointer<NiAVObject>>: one block of the mesh particle-system pool // src: PDB 1.10.155
class NiTObjectArray_NiPointerNiAVObject;

// NiTArray<NiTObjectArray<NiPointer<NiAVObject>> *, NiTMallocInterface<...>>: base of the primitive
// array, holding the data pointer the elements live in // src: PDB 1.10.155
struct NiTPrimitiveArray_NiAVObjectArrayPtrs {
    const unsigned char* __vftable;
    NiTObjectArray_NiPointerNiAVObject** m_pBase;
};

void* NiTPrimitiveArray_scalar_deleting_dtor_NiTObjectArray(NiTPrimitiveArray_NiAVObjectArrayPtrs* pThis, unsigned int a2)
{
    pThis->__vftable = NiTArray_vftable_NiTObjectArray;
    NiFree_NiMemoryDefines(pThis->m_pBase);
    if ((a2 & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pThis, 0);
    }
    return pThis;
}
}   // namespace ns_NiTPrimitiveArray_scalar_deleting_dtor_NiTObjectArray

// @f4 0x141c67290
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiMeshPSysData_dtor(void*, int);

void* NiMeshPSysData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiMeshPSysData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141c67380
namespace ns_NiMeshPSysData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiMeshPSysData_ms_RTTI;

class NiMeshPSysData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiMeshPSysData::GetRTTI() const
{
    return &NiMeshPSysData_ms_RTTI;
}
}   // namespace ns_NiMeshPSysData_GetRTTI

// @f4 0x141c67390
namespace ns_NiTArray_RemoveEnd_NiTObjectArray {
// The object pool.  src: reasoned name
struct ObjectPool
{
    unsigned char pad000[8];
    void** base;              // +0x08
    unsigned char pad010[2];
    unsigned short count;     // +0x12
    unsigned short highWater; // +0x14
};

// Pops the last object from the pool.
void* NiTArray_RemoveEnd_NiTObjectArray(ObjectPool* self)
{
    unsigned short n = self->count;
    if (n == 0)
        return 0;

    unsigned short m = n - 1;
    size_t index = m;
    self->count = (unsigned short)index;

    void* p = self->base[index];
    self->base[index] = 0;

    if (p)
        self->highWater += 0xffff;

    return p;
}
}   // namespace ns_NiTArray_RemoveEnd_NiTObjectArray

// @f4 0x141c673d0
namespace ns_NiTArray_SetAt_NiTObjectArray {
// Stores a pointer into a slot of a sparse pointer array, growing the used size and keeping the occupied count.

struct SlotArray
{
    void*           owner;
    void**          slots;
    unsigned short  capacity;
    unsigned short  size;
    unsigned short  occupied;
};

void NiTArray_SetAt_NiTObjectArray(SlotArray* array, unsigned int index, void** value)
{
    if (index >= array->size) {
        array->size = (unsigned short)(index + 1);
        if (*value) {
            ++array->occupied;
        }
    } else if (*value) {
        if (!array->slots[index]) {
            ++array->occupied;
        }
    } else if (array->slots[index]) {
        --array->occupied;
    }
    array->slots[index] = *value;
}
}   // namespace ns_NiTArray_SetAt_NiTObjectArray

// @f4 0x141c67440
namespace ns_NiMeshPSysData_SetFillPoolsOnLoad {
struct Obj {
    char m_pad[0xb8];
    unsigned char m_value;
};

void NiMeshPSysData_SetFillPoolsOnLoad(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_NiMeshPSysData_SetFillPoolsOnLoad

// @f4 0x141c67450
namespace ns_NiTArray_SetSize_NiTObjectArray {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_SetSize_NiTObjectArray(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(oldData);
}
}   // namespace ns_NiTArray_SetSize_NiTObjectArray

// @f4 0x142af2c70
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t NiMeshPSysData_ms_RTTI;
extern uint8_t NiPSysData_ms_RTTI;
}

// init_NiMeshPSysData_ms_RTTI: register the NiMeshPSysData type.
void init_NiMeshPSysData_ms_RTTI()
{
    NiRTTI_ctor(&NiMeshPSysData_ms_RTTI, "NiMeshPSysData", &NiPSysData_ms_RTTI);
}
