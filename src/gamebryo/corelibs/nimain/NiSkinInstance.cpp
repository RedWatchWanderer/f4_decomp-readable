// Functions of gamebryo/corelibs/nimain/NiSkinInstance in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include <stdlib.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "NiTransform.h"
#include <xmmintrin.h>
#include "BSFixedString.h"

// @f4 0x141bcdab0
namespace ns_NiSkinInstance_CreateClone {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
unsigned char NiSkinInstance_NeedClone();
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 NiSkinInstance_ctor(unsigned __int64);
void NiSkinInstance_CopyMembers(unsigned __int64, unsigned __int64, unsigned __int64);
void NiSkinInstance_PostCopy(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 NiSkinInstance_CreateClone(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	unsigned char r0 = NiSkinInstance_NeedClone();
	if (!(unsigned char)r0)
	{
	return auiArg0;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x98, 0x10, true);
	unsigned __int64 v0;
	if (r2)
	{
	unsigned __int64 r3 = NiSkinInstance_ctor(r2);
	v0 = r3;
	}
	else
	{
	v0 = 0;
	}
	NiSkinInstance_CopyMembers(auiArg0, v0, auiArg1);
	NiSkinInstance_PostCopy(auiArg0, v0, auiArg1);
	return v0;
}
}   // namespace ns_NiSkinInstance_CreateClone

// @f4 0x141bcdb60
namespace ns_NiSkinInstance_CopyMembers {
class NiCloningProcess;
class NiObject;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiSkinInstance;
struct NiSkinData;
struct NiSkinPartition;

class NiObject
{
public:
    // src: PC_PDB_2019 0x141b949a0
    void CopyMembers(NiObject*, NiCloningProcess&);

    uint8_t unknown000[0x10];
};

class NiSkinInstance : public NiObject
{
public:
    void CopyMembers(NiSkinInstance*, NiCloningProcess&);

    NiPointer<NiSkinData> m_spSkinData;
    NiPointer<NiSkinPartition> m_spSkinPartition;
};

struct NiSkinData : NiRefObject
{
};

struct NiSkinPartition : NiRefObject
{
};

// src: PC_PDB_2019 0x141bcdb60 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiSkinInstance::CopyMembers(NiSkinInstance* dest, NiCloningProcess& cloning)
{
    NiObject::CopyMembers(dest, cloning);
    dest->m_spSkinData = this->m_spSkinData;
    dest->m_spSkinPartition = this->m_spSkinPartition;
}
}   // namespace ns_NiSkinInstance_CopyMembers

// @f4 0x141bcdbf0
namespace ns_NiSkinInstance_LoadBinary {
void NiObject_LoadBinary(void*, void*);
void NiStream_ReadLinkID(void*);
void NiStream_ReadMultipleLinkIDs(void*);

void NiSkinInstance_LoadBinary(void* apArg1, void* apArg2)
{
    NiObject_LoadBinary(apArg1, apArg2);
    NiStream_ReadLinkID(apArg2);
    NiStream_ReadLinkID(apArg2);
    NiStream_ReadLinkID(apArg2);
    NiStream_ReadMultipleLinkIDs(apArg2);
}
}   // namespace ns_NiSkinInstance_LoadBinary

// @f4 0x141bcdc30
namespace ns_NiSkinInstance_LinkObject {
// src: PC_PDB_2019 0x141bcdc30 (declaration types; members are read and written at byte offsets)

uint32_t NiStream_GetNumberOfLinkIDs(uint8_t*);
uint8_t* NiMalloc_uint64(uint64_t);
uint8_t* NiStream_GetObjectFromLinkID(uint8_t*);
void NiObject_LinkObject();

void NiSkinInstance_LinkObject(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint8_t* v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint8_t* r0;
    uint64_t t1;
    int32_t r2;
    uint8_t* r3;
    uint64_t t4;
    int32_t r5;
    uint8_t* r6;
    uint32_t r7;
    uint8_t* r8;
    uint8_t* r9;
    uint64_t t10;
    uint32_t t11;
    uint8_t* r12;
    NiObject_LinkObject();
    r0 = NiStream_GetObjectFromLinkID(a1);
    t1 = *(uint64_t*)(self + 0x10);
    if ((t1 != (uint64_t)r0)) {
        if (((uint64_t)r0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r0 + 0x8));
            v0 = r0;
        } else {
            v0 = 0;
        }
        *(uint64_t*)(self + 0x10) = (uint64_t)v0;
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    r3 = NiStream_GetObjectFromLinkID(a1);
    t4 = *(uint64_t*)(self + 0x18);
    if ((t4 != (uint64_t)r3)) {
        if (((uint64_t)r3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r3 + 0x8));
            v1 = r3;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(self + 0x18) = (uint64_t)v1;
        if ((t4 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
            }
        }
    }
    r6 = NiStream_GetObjectFromLinkID(a1);
    *(uint64_t*)(self + 0x20) = (uint64_t)r6;
    r7 = NiStream_GetNumberOfLinkIDs(a1);
    r8 = NiMalloc_uint64(((uint64_t)r7 * (uint64_t)8));
    *(uint64_t*)(self + 0x28) = (uint64_t)r8;
    if ((r7 != 0)) {
        v2 = 0;
        v3 = (uint64_t)r7;
        do {
            r9 = NiStream_GetObjectFromLinkID(a1);
            *(uint64_t*)(((uint8_t*)(uint8_t*)(v2 + (uint64_t)8) + *(uint64_t*)(self + 0x28)) - 0x8) = (uint64_t)r9;
            v2 = (v2 + (uint64_t)8);
            v3 = (v3 - (uint64_t)1);
        } while ((v3 != (uint64_t)0));
        v4 = v3;
        v5 = v2;
        v6 = r9;
    } else {
        v4 = 0;
        v5 = 0;
        v6 = r8;
    }
    t10 = *(uint64_t*)(self + 0x10);
    t11 = *(uint32_t*)((uint8_t*)(uint8_t*)t10 + 0x58);
    r12 = NiMalloc_uint64(((uint64_t)t11 * (uint64_t)8));
    *(uint64_t*)(self + 0x30) = (uint64_t)r12;
    if ((t11 != 0)) {
        v7 = 0;
        v8 = (uint64_t)t11;
        do {
            if ((*(uint64_t*)(((uint8_t*)(uint8_t*)v7 + *(uint64_t*)(self + 0x28))) != (uint64_t)0)) {
                v9 = (*(uint64_t*)(((uint8_t*)(uint8_t*)v7 + *(uint64_t*)(self + 0x28))) + (uint64_t)0x70);
            } else {
                v9 = (uint64_t)0;
            }
            *(uint64_t*)(((uint8_t*)(uint8_t*)(v7 + (uint64_t)8) + *(uint64_t*)(self + 0x30)) - 0x8) = v9;
            v7 = (v7 + (uint64_t)8);
            v8 = (v8 - (uint64_t)1);
        } while ((v8 != (uint64_t)0));
        return;
    } else {
        return;
    }
}
}   // namespace ns_NiSkinInstance_LinkObject

// @f4 0x141bcdd60
namespace ns_NiSkinInstance_RegisterStreamables {
// Registers a skin instance and then its skin data, partition, skeleton root and every bone with the stream.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool NiObject_RegisterStreamables(NiStream& stream);   // NiObject::RegisterStreamables, the base class's own

    unsigned char unknown008[0x8];
};

class NiAVObject : public NiObject
{
};

// src: RTTI (NiSkinData); the bone count at +0x58.
class NiSkinData : public NiObject
{
public:
    unsigned char unknown010[0x48];
    uint32_t boneCount;
};

// src: RTTI (NiSkinInstance); a private stand-in until include/ has the type.
class NiSkinInstance : public NiObject
{
public:
    bool NiSkinInstance_RegisterStreamables(NiStream& stream);

    NiSkinData* skinData;
    NiObject* skinPartition;
    NiAVObject* skeletonRoot;
    NiAVObject** bones;
};

bool NiSkinInstance::NiSkinInstance_RegisterStreamables(NiStream& stream)
{
    if (!NiObject::NiObject_RegisterStreamables(stream))
        return false;
    skinData->RegisterStreamables(stream);
    if (skinPartition)
        skinPartition->RegisterStreamables(stream);
    skeletonRoot->RegisterStreamables(stream);
    const uint32_t count = skinData->boneCount;
    for (uint32_t i = 0; i < count; ++i)
        bones[i]->RegisterStreamables(stream);
    return true;
}
}   // namespace ns_NiSkinInstance_RegisterStreamables

// @f4 0x141bcde10
namespace ns_NiSkinInstance_SaveBinary {
// Writes a skin instance: its base class's data, links to its skin data, partition and skeleton root, the bone
// count, then a link for each bone.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    void NiObject_SaveBinary(NiStream& stream);   // NiObject::SaveBinary, the base class's own

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

class NiAVObject : public NiObject
{
};

// src: RTTI (NiSkinData); the bone count at +0x58.
class NiSkinData : public NiObject
{
public:
    unsigned char unknown010[0x48];
    uint32_t boneCount;
};

// src: RTTI (NiSkinInstance); a private stand-in until include/ has the type.
class NiSkinInstance : public NiObject
{
public:
    void NiSkinInstance_SaveBinary(NiStream& stream);

    NiSkinData* skinData;
    NiObject* skinPartition;
    NiAVObject* skeletonRoot;
    NiAVObject** bones;
};

void NiSkinInstance::NiSkinInstance_SaveBinary(NiStream& stream)
{
    NiObject::NiObject_SaveBinary(stream);
    stream.SaveLinkID(skinData);
    stream.SaveLinkID(skinPartition);
    stream.SaveLinkID(skeletonRoot);
    uint32_t count = skinData->boneCount;
    stream.ostr->Write(&count, sizeof(count));
    for (uint32_t i = 0; i < count; ++i)
        stream.SaveLinkID(bones[i]);
}
}   // namespace ns_NiSkinInstance_SaveBinary

// @f4 0x141bcdec0
namespace ns_NiSkinInstance_IsEqual {
// Compares a skin instance with another: equal when their base objects, their skin data and their skin partitions
// (both absent, or equal) are equal.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool NiObject_IsEqual(NiObject* object);   // NiObject::IsEqual, the base class's own

    unsigned char unknown008[0x8];
};

// src: RTTI (NiSkinInstance); a private stand-in until include/ has the type.
class NiSkinInstance : public NiObject
{
public:
    bool NiSkinInstance_IsEqual(NiObject* object);

    NiObject* skinData;
    NiObject* skinPartition;
};

bool NiSkinInstance::NiSkinInstance_IsEqual(NiObject* object)
{
    if (!NiObject::NiObject_IsEqual(object))
        return false;
    NiSkinInstance* other = static_cast<NiSkinInstance*>(object);
    if (!skinData->IsEqual(other->skinData))
        return false;
    if (skinPartition && !skinPartition->IsEqual(other->skinPartition))
        return false;
    if (!skinPartition && other->skinPartition)
        return false;
    return true;
}
}   // namespace ns_NiSkinInstance_IsEqual

// @f4 0x141bcdfd0
namespace ns_NiSkinInstance_ctor_NiCloningProcess {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

class NiCloningProcess;

extern const void* BSTScatterTableKernel_deadbeef_uint_BSFixedString;
extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;
extern const void* const NiSkinInstance_vftable[];

void NiObject_ctor(void* object);
void BSFixedString_ctor_2(BSFixedString* self, const BSFixedString& other);

class NiSkinInstance
{
public:
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6C;
    uint32_t unk70;
    uint32_t unk74;
    const void* unk78;
    void* unk80;
    void* unk88;
    BSFixedString name;

    NiSkinInstance* NiSkinInstance_ctor_NiCloningProcess(NiSkinInstance* source, NiCloningProcess& process);
    void NiSkinInstance_CopyMembers(NiSkinInstance* clone, NiCloningProcess& process);
    void NiSkinInstance_PostCopy(NiSkinInstance* clone, NiCloningProcess& process);
};

// Builds a clone of source in this memory: base construction, default fields, then the clone copy steps.
NiSkinInstance* NiSkinInstance::NiSkinInstance_ctor_NiCloningProcess(NiSkinInstance* source, NiCloningProcess& process)
{
    NiObject_ctor(this);
    const void* const** vtableSlot = &vtable;
    *vtableSlot = NiSkinInstance_vftable;
    unk10 = 0;
    unk18 = 0;
    unk20 = 0;
    unk28 = 0;
    unk30 = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    unk50 = 0;
    unk58 = 0;
    uint32_t* indexSlot = &unk38;
    *indexSlot = 0xFFFFFFFF;
    unk6C = 0;
    unk70 = 0;
    unk74 = 0;
    unk78 = &BSTScatterTableKernel_deadbeef_uint_BSFixedString;
    unk88 = 0;
    BSFixedString_ctor_2(&name, BSGeometrySegmentFlagData_SegmentBoneDisabledC);
    source->NiSkinInstance_CopyMembers(this, process);
    source->NiSkinInstance_PostCopy(this, process);
    return this;
}
}   // namespace ns_NiSkinInstance_ctor_NiCloningProcess

// @f4 0x141bce1e0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_NiSkinInstance_UpdateModelBound {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

namespace DirectX {
struct __declspec(align(16)) XMVECTORI32 {
  union {
    int i[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
extern const XMVECTORI32 g_XMMaskW;
} // namespace DirectX

struct PackedRotation {
  __m128 row[3];
  __m128 rotate(__m128 v) const {
    PackedRotation weighted;
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    __m128 sum = _mm_add_ps(weighted.row[1], weighted.row[0]);
    return _mm_add_ps(sum, weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
};

static __forceinline AffineMatrix LoadTransform(const NiTransform &src) {
  AffineMatrix value;
  value.rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
  value.rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
  value.rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
  value.origin = _mm_load_ps(&src.m_Translate.x);
  return value;
}

static __forceinline void StoreTransform(NiTransform &dest, const AffineMatrix &src) {
  _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
  _mm_store_ps(&dest.m_Translate.x, src.origin);
}

static __forceinline void TransformCenter(const NiTransform &transform, const NiPoint3 &pt,
                                          NiPoint3 &dest) {
  __declspec(align(16)) NiPoint3A rotatedPoint;
  rotatedPoint.x = pt.x * transform.m_Rotate.m_pEntry[0].v.x +
                   pt.y * transform.m_Rotate.m_pEntry[1].v.x +
                   pt.z * transform.m_Rotate.m_pEntry[2].v.x;
  rotatedPoint.y = pt.x * transform.m_Rotate.m_pEntry[0].v.y +
                   pt.y * transform.m_Rotate.m_pEntry[1].v.y +
                   pt.z * transform.m_Rotate.m_pEntry[2].v.y;
  rotatedPoint.z = pt.x * transform.m_Rotate.m_pEntry[0].v.z +
                   pt.y * transform.m_Rotate.m_pEntry[1].v.z +
                   pt.z * transform.m_Rotate.m_pEntry[2].v.z;
  NiPoint3A scaled(_mm_mul_ps(_mm_load_ps(&rotatedPoint.x), _mm_set1_ps(transform.m_fScale)));
  dest.x = scaled.x;
  dest.y = scaled.y;
  dest.z = scaled.z;
  dest += transform.m_Translate;
}

static __forceinline __m128 SplatY(__m128 row) { return _mm_shuffle_ps(row, row, 0x55); }

static __forceinline __m128 SplatZ(__m128 row) { return _mm_shuffle_ps(row, row, 0xaa); }

class NiBound {
public:
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusBits;
  };
  void Update(const NiBound &bound, const NiTransform &xform);
  void Merge(const NiBound *pBound);
  NiBound() {
    m_kCenter = NiPoint3::ZERO;
    m_iRadiusBits = 0;
  }
};

class NiSkinData {
public:
  struct BoneData {
    NiTransform m_kSkinToBone;
    NiBound m_kBound;
    void *m_pkBoneVertData;
    unsigned short m_usVerts;
  };
  char objectState[0x10];
  NiTransform m_kRootParentToSkin;
  BoneData *m_pkBoneData;
  unsigned int m_uiBones;
};

class NiAVObject {
public:
  char sceneState[0x70];
  NiTransform m_kWorld;
};

class NiSkinPartition;

class NiSkinInstance {
public:
  void UpdateModelBound(NiBound &kBound);

  char objectState[0x10];
  // Both skin pointers expose the stored object without acquiring a reference.
  NiSkinData *m_spSkinData;
  NiSkinPartition *m_spSkinPartition;
  NiAVObject *m_pkRootParent;
  NiAVObject **m_ppkBones;
  const NiTransform **m_ppkBoneWorldTransforms;
};

// src: PC_PDB_2019 0x141bce1e0
void NiSkinInstance::UpdateModelBound(NiBound &kBound) {
  const NiTransform *pkBoneWorld = m_ppkBoneWorldTransforms[0];
  NiSkinData::BoneData *pkBoneData = m_spSkinData->m_pkBoneData;
  if (pkBoneWorld)
    kBound.Update(pkBoneData[0].m_kBound, *pkBoneWorld);
  unsigned int uiBones = m_spSkinData->m_uiBones;
  for (unsigned int i = 1; i < uiBones; ++i) {
    NiBound kBoneBound;
    const NiTransform *pkWorld = m_ppkBoneWorldTransforms[i];
    if (pkWorld) {
      TransformCenter(*pkWorld, pkBoneData[i].m_kBound.m_kCenter, kBoneBound.m_kCenter);
      kBoneBound.m_fRadius = pkBoneData[i].m_kBound.m_fRadius * pkWorld->m_fScale;
      kBound.Merge(&kBoneBound);
    }
  }

  NiTransform kWorldToRootParent;
  kWorldToRootParent.m_fScale = 1.0f;
  m_pkRootParent->m_kWorld.InvertNonUniform(kWorldToRootParent);

  // Compose the rotation in pairs of rows. The last row packs translation and scale.
  const NiTransform &right = kWorldToRootParent;
  const AffineMatrix left = LoadTransform(m_spSkinData->m_kRootParentToSkin);
  AffineMatrix product;
  const PackedRotation &basis = left.rotation;
  const __m128 rowX = _mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt);
  const __m128 rowY = _mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt);
  const __m128 rowYY = _mm_mul_ps(_mm_shuffle_ps(rowY, rowY, 0x55), basis.row[1]);
  product.rotation.row[0] = basis.rotate(rowX);
  const __m128 rowYX = _mm_mul_ps(_mm_shuffle_ps(rowY, rowY, 0), basis.row[0]);
  const __m128 rowYZ = _mm_mul_ps(_mm_shuffle_ps(rowY, rowY, 0xaa), basis.row[2]);
  product.rotation.row[1] = _mm_add_ps(_mm_add_ps(rowYY, rowYX), rowYZ);
  const __m128 rowZ = _mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt);
  const __m128 offset = _mm_load_ps(&right.m_Translate.x);
  const __m128 offsetY = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0x55), basis.row[1]);
  product.rotation.row[2] = basis.rotate(rowZ);
  const __m128 offsetX = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0), basis.row[0]);
  const __m128 offsetZ = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0xaa), basis.row[2]);
  const __m128 rotated = _mm_add_ps(_mm_add_ps(offsetY, offsetX), offsetZ);
  __m128 factor = _mm_shuffle_ps(left.origin, left.origin, 0xff);
  __m128 translation = _mm_and_ps(left.origin, DirectX::g_XMMask3);
  __m128 w = _mm_and_ps(offset, DirectX::g_XMMaskW);
  __m128 xyz = _mm_and_ps(rotated, DirectX::g_XMMask3);
  __m128 composed = _mm_or_ps(w, xyz);
  product.origin = _mm_add_ps(_mm_mul_ps(composed, factor), translation);

  NiTransform kXform;
  kXform.m_fScale = 1.0f; // A newly constructed transform starts at unit scale.
  StoreTransform(kXform, product);

  // Rotate the center by the matrix columns before applying the uniform scale.
  __declspec(align(16)) NiPoint3A rotatedPoint;
  const __m128 px = _mm_load_ss(&kBound.m_kCenter.x);
  const __m128 py = _mm_load_ss(&kBound.m_kCenter.y);
  const __m128 pz = _mm_load_ss(&kBound.m_kCenter.z);
  const NiPoint4 *rows = kXform.m_Rotate.m_pEntry;
  const __m128 xFromX = _mm_mul_ss(px, _mm_load_ps(rows[0].m_pt));
  const __m128 xFromY = _mm_mul_ss(py, _mm_load_ps(rows[1].m_pt));
  const __m128 xFromZ = _mm_mul_ss(_mm_load_ps(rows[2].m_pt), pz);
  const __m128 sumX = _mm_add_ss(_mm_add_ss(xFromY, xFromX), xFromZ);
  _mm_store_ss(&rotatedPoint.x, sumX);
  const __m128 yFromX = _mm_mul_ss(px, SplatY(_mm_load_ps(rows[0].m_pt)));
  const __m128 yFromY = _mm_mul_ss(SplatY(_mm_load_ps(rows[1].m_pt)), py);
  const __m128 yFromZ = _mm_mul_ss(SplatY(_mm_load_ps(rows[2].m_pt)), pz);
  const __m128 sumY = _mm_add_ss(_mm_add_ss(yFromX, yFromY), yFromZ);
  _mm_store_ss(&rotatedPoint.y, sumY);
  const __m128 zFromX = _mm_mul_ss(px, SplatZ(_mm_load_ps(rows[0].m_pt)));
  const __m128 zFromY = _mm_mul_ss(SplatZ(_mm_load_ps(rows[1].m_pt)), py);
  const __m128 zFromZ = _mm_mul_ss(SplatZ(_mm_load_ps(rows[2].m_pt)), pz);
  const __m128 sumZ = _mm_add_ss(_mm_add_ss(zFromX, zFromY), zFromZ);
  _mm_store_ss(&rotatedPoint.z, sumZ);

  const __m128 scaled = _mm_mul_ps(_mm_load_ps(&rotatedPoint.x), _mm_set1_ps(kXform.m_fScale));
  const NiPoint3A center(scaled);
  _mm_store_ss(&kBound.m_kCenter.x, scaled);
  kBound.m_kCenter.y = center.y;
  kBound.m_kCenter.z = center.z;
  kBound.m_kCenter += kXform.m_Translate;
  kBound.m_fRadius *= kXform.m_fScale;
}
}   // namespace ns_NiSkinInstance_UpdateModelBound
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141bce5f0
namespace ns_NiSkinInstance_GetBoneToRootParentTransform {
class NiTransform;

class NiAVObject
{
public:
    void* vtable;
    unsigned char unk08[0x20];
    NiAVObject* parent;
};

struct NiSkinInstance
{
    void* vtable;
    unsigned char unk08[0x18];
    NiAVObject* skeleton;
    NiAVObject** bones;

    NiAVObject* GetLowestCommonAncestor(NiAVObject* first, NiAVObject* second) const;
    void GetBoneToRPHelper(NiAVObject* bone, NiAVObject* ancestor, NiTransform& result) const;

    // src: PDB 1.10.155
    void GetBoneToRootParentTransform(NiTransform& result, unsigned int index) const;
};

void NiSkinInstance::GetBoneToRootParentTransform(NiTransform& result, unsigned int index) const
{
    NiAVObject* bone = bones[index];
    NiAVObject* ancestor;

    if (!skeleton)
        ancestor = 0;
    else
    {
        ancestor = bone;
        while (ancestor)
        {
            if (ancestor == skeleton)
                goto done;
            ancestor = ancestor->parent;
        }
        ancestor = GetLowestCommonAncestor(bone, skeleton->parent);
    }

done:
    GetBoneToRPHelper(bone, ancestor, result);
}
}   // namespace ns_NiSkinInstance_GetBoneToRootParentTransform

// @f4 0x141bce670
namespace ns_NiSkinInstance_GetBoneToRPHelper {
struct Matrix44 {
    uint32_t f0;
    float f1, f2, f3;
    uint32_t f4;
    float f5, f6, f7;
    uint32_t f8;
    float f9, f10, f11;
    uint32_t f12, f13, f14, f15;
};

struct BoneNode {
    uint64_t unused00, unused08, unused10, unused18, unused20;
    BoneNode* parent;
    Matrix44 localTransform;
};

void NiTransform_MakeIdentity(Matrix44* out);
Matrix44* NiTransform_operator_mul_BGSInteractionUtils(Matrix44* accumulated, Matrix44* result, Matrix44* local);

void NiSkinInstance_GetBoneToRPHelper(void* owner, BoneNode* node, BoneNode* end, Matrix44* out)
{
    if (node == end)
        NiTransform_MakeIdentity(out);
    else
    {
        NiSkinInstance_GetBoneToRPHelper(owner, node->parent, end, out);
        Matrix44 result;
        Matrix44* r = NiTransform_operator_mul_BGSInteractionUtils(out, &result, &node->localTransform);
        for (int i = 0; i < 3; ++i) {
            uint32_t* src = (uint32_t*)((char*)r + i*16);
            uint32_t* dst = (uint32_t*)((char*)out + i*16);
            uint32_t a = src[0]; float d = *(float*)&src[3], c = *(float*)&src[2], b = *(float*)&src[1];
            dst[0] = a; *(float*)&dst[1] = b; *(float*)&dst[2] = c; *(float*)&dst[3] = d;
        }
        out->f12 = r->f12; out->f13 = r->f13; out->f14 = r->f14; out->f15 = r->f15;
    }
}
}   // namespace ns_NiSkinInstance_GetBoneToRPHelper

// @f4 0x141bce750
namespace ns_NiSkinInstance_GetLowestCommonAncestor {
struct Node
{
    uint8_t unknown000[0x28];
    Node* next;
};

Node* NiSkinInstance_GetLowestCommonAncestor(Node* object, Node* first, Node* second)
{
    while (second != 0) {
        Node* current = first;
        if (first != 0) {
            do {
                if (current == second)
                    return current;
                current = current->next;
            } while (current != 0);
        }
        second = second->next;
    }
    return 0;
}
}   // namespace ns_NiSkinInstance_GetLowestCommonAncestor

// @f4 0x141bce780
namespace ns_NiSkinInstance_PostLinkObject {
class NiSkinInstance;

void NiSkinInstance_PostLinkObject(NiSkinInstance*)
{
}
}   // namespace ns_NiSkinInstance_PostLinkObject

// @f4 0x141bce790
namespace ns_NiSkinInstance_NeedClone {
// src: PC_PDB_2019 0x141bce790 (function name and its parameter)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched
// ranges are gaps named by their offset)

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiControllerManager;
class NiObjectGroup;
class NiStream;

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39
// (overload groups in descending slot order), static members, the size, 0x10)
class NiObject : public NiRefObject
{
protected:
    NiObject(const NiObject&);
    NiObject();
public:
    NiObject& operator=(const NiObject&);

    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject* pObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (class NiAVObject, base)
class NiAVObject : public NiObject
{
};

// src: PDB 1.10.155 (class template NiPointer over NiSkinData: the member and operator->)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>&);
    NiPointer(T0* apObject);
    NiPointer();
    ~NiPointer();
    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr);
    T0* operator->() const { return m_pObject; }

    T0* m_pObject;
};

class NiSkinPartition;
class NiTransform;

// src: PDB 1.10.155 (class BSGeometrySegmentFlagData: the constructors, the copy assignment, the static
// members, the size, 0x38, gaps named by their offset)
class BSGeometrySegmentFlagData
{
public:
    BSGeometrySegmentFlagData(const BSGeometrySegmentFlagData& arOther);
    BSGeometrySegmentFlagData();
    BSGeometrySegmentFlagData& operator=(const BSGeometrySegmentFlagData& arOther);

    static const BSFixedString SegmentBoneDefaultC;
    static const BSFixedString SegmentBoneDisabledC;

    unsigned char unknown000[0x30];
    BSFixedString BaseBoneName;
};

// src: PDB 1.10.155 (class NiSkinData: base, the members at their offsets, the size, 0x60, and GetBoneCount)
class NiSkinData : public NiObject
{
public:
    class BoneData;

    unsigned int GetBoneCount() const { return m_uiBones; }

    unsigned char unknown010[0x40];
    BoneData* m_pkBoneData;
    unsigned int m_uiBones;
};

// src: PDB 1.10.155 (class NiSkinInstance: base, the constructors, the destructor, the static member, the
// members at their offsets, the size, 0x98)
class NiSkinInstance : public NiObject
{
public:
    NiSkinInstance();
    NiSkinInstance(NiSkinInstance& arInstance, NiCloningProcess& kCloning);
    NiSkinInstance(NiSkinData*, NiAVObject*, NiAVObject**);

    virtual ~NiSkinInstance();

protected:
    bool NeedClone(NiCloningProcess& kCloning) const;

public:
    static const NiRTTI ms_RTTI;

    NiPointer<NiSkinData> m_spSkinData;
    NiPointer<NiSkinPartition> m_spSkinPartition;
    NiAVObject* m_pkRootParent;
    NiAVObject** m_ppkBones;
    const NiTransform** m_ppkBoneWorldTransforms;
    unsigned int m_uiFrameID;
    unsigned int m_uiNumMatrices;
    unsigned int m_uiNumRegisters;
    unsigned int m_uiAllocatedSize;
    void* m_pvBoneMatrices;
    void* m_pvPrevBoneMatrices;
    void* m_pvSkinToWorldWorldToSkinMatrix;
    BSGeometrySegmentFlagData visdata;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiHash;
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, HashToIndex, HashToEntry, GetAt and
// the members at their offsets)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pEntry = 0;
        if (apTable)
        {
            const EntryType* pCurr = HashToEntry(apTable, aHashValue);
            if (pCurr && pCurr->pNext)
            {
                do
                {
                    if (pCurr->QKey() == aKey)
                    {
                        pEntry = pCurr;
                        break;
                    }
                    pCurr = pCurr->pNext;
                } while (pCurr && pCurr != pTerminator);
            }
        }
        return pEntry;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and QContainsKeyImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    bool QContainsKeyImpl(const KeyType& aKey) const
    {
        const unsigned int uiHash = this->Hash(aKey);
        return this->GetAt(pTable, uiHash, aKey) != 0;
    }

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and QContainsKey)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

    bool QContainsKey(const KeyType& aKey) const { return this->QContainsKeyImpl(aKey); }
};

// src: PDB 1.10.155 (class template BSTHashMap: the base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class NiObjectNET and its enumerators)
class NiObjectNET
{
public:
    enum CopyType
    {
        COPY_NONE = 0,
        COPY_EXACT = 1,
        COPY_UNIQUE = 2
    };
};

// src: PDB 1.10.155 (class NiCloningProcess: its nested table type, the members at their offsets, the size, 0x78)
class NiCloningProcess
{
public:
    // src: PDB 1.10.155 (struct template NiCloningProcess::TableType: the base, the size, 0x28)
    template <class TLookup, class TStored>
    struct TableType : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>
    {
    };

    BSTHashMap<NiObject*, NiObject*, TableType> m_kCloneMap;
    BSTHashMap<NiObject*, bool, TableType> m_kProcessMap;
    NiObjectNET::CopyType m_eCopyType;
    char m_cAppendChar;
    NiPoint3 Scale;
};

// src: PC_PDB_2019 0x141bce790
bool NiSkinInstance::NeedClone(NiCloningProcess& kCloning) const
{
    if (kCloning.m_kCloneMap.QContainsKey(m_pkRootParent))
        return true;
    const unsigned int uiBoneCount = m_spSkinData->GetBoneCount();  // Q14: the bone count read once, kept for the bytes (the PDB lists no such local; GetBoneCount in the loop condition makes the target DIFFER)
    for (unsigned int uiBone = 0; uiBone < uiBoneCount; ++uiBone)
    {
        if (kCloning.m_kCloneMap.QContainsKey(m_ppkBones[uiBone]))
            return true;
    }
    return false;
}
}   // namespace ns_NiSkinInstance_NeedClone

// @f4 0x141bce8b0
namespace ns_NiSkinInstance_PostCopy {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& ruiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

void* NiMalloc(unsigned __int64 uiSize);

class NiAVObject;
class NiCloningProcess;

class NiTransform
{
public:
    float m_fRotate[12];
    float m_fTranslate[3];
    float m_fScale;
};

class NiObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiAVObject : public NiObject
{
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    NiTransform m_kWorld;  // +0x70
};

class NiSkinData : public NiObject
{
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    unsigned int m_uiBones;  // +0x58
};

class NiSkinPartition;

// Clone map of NiCloningProcess: entries {key, value, next} of 0x18 bytes, ended by a sentinel.
class NiCloneMap
{
public:
    struct Entry
    {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool GetAt(NiObject* pkKey, NiObject*& rpkValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)pkKey, 0);
        Entry* pkFound = 0;
        if (m_pkEntries)
        {
            Entry* pkEntry = &m_pkEntries[uiHash & (m_uiCapacity - 1)];
            if (pkEntry && pkEntry->next)
            {
                do
                {
                    if (pkEntry->key == pkKey)
                    {
                        pkFound = pkEntry;
                        break;
                    }
                    pkEntry = pkEntry->next;
                } while (pkEntry && pkEntry != m_pkSentinel);
            }
        }
        bool bFound = pkFound != 0;
        if (bFound)
            rpkValue = pkFound->value;
        return bFound;
    }

    uint64_t unk0;
    uint32_t unk8;
    unsigned int m_uiCapacity;  // +0x0c
    uint64_t unk10;
    Entry* m_pkSentinel;  // +0x18
    uint64_t unk20;
    Entry* m_pkEntries;  // +0x28
};

class NiCloningProcess
{
public:
    NiCloneMap m_kCloneMap;
};

class NiSkinInstance : public NiObject
{
public:
    void PostCopy(NiSkinInstance* pkSkinInstance, NiCloningProcess& kCloning);

    NiPointer<NiSkinData> m_spSkinData;            // +0x10
    NiPointer<NiSkinPartition> m_spSkinPartition;  // +0x18
    NiAVObject* m_pkRootParent;                    // +0x20
    NiAVObject** m_ppkBones;                       // +0x28
    const NiTransform** m_ppkBoneWorldTransforms;  // +0x30
};

// src: PC_PDB_2019 0x141bce8b0
void NiSkinInstance::PostCopy(NiSkinInstance* pkSkinInstance, NiCloningProcess& kCloning)
{
    NiObject* pkClone;
    if (kCloning.m_kCloneMap.GetAt(m_pkRootParent, pkClone))
        pkSkinInstance->m_pkRootParent = (NiAVObject*)pkClone;
    else
        pkSkinInstance->m_pkRootParent = m_pkRootParent;

    unsigned int uiBones = m_spSkinData.m_pObject->m_uiBones;
    pkSkinInstance->m_ppkBones = (NiAVObject**)NiMalloc(sizeof(NiAVObject*) * uiBones);
    for (unsigned int i = 0; i < uiBones; i++)
    {
        NiAVObject* pkBone;
        if (kCloning.m_kCloneMap.GetAt(m_ppkBones[i], pkClone))
            pkBone = (NiAVObject*)pkClone;
        else
            pkBone = m_ppkBones[i];
        pkSkinInstance->m_ppkBones[i] = pkBone;
    }

    uiBones = pkSkinInstance->m_spSkinData.m_pObject->m_uiBones;
    pkSkinInstance->m_ppkBoneWorldTransforms = (const NiTransform**)NiMalloc(sizeof(NiTransform*) * uiBones);
    for (unsigned int i = 0; i < uiBones; i++)
    {
        NiAVObject* pkBone = pkSkinInstance->m_ppkBones[i];
        pkSkinInstance->m_ppkBoneWorldTransforms[i] = pkBone ? &pkBone->m_kWorld : 0;
    }
}
}   // namespace ns_NiSkinInstance_PostCopy

// @f4 0x141bcea60
namespace ns_NiSkinInstance_BuildBoneWorldTranformArray {
void* NiMalloc_uint64(uint64_t size);

struct Part_NiSkinInstance_BuildBoneWorldTranformArray {
    uint64_t unk00;
};

struct Head_NiSkinInstance_BuildBoneWorldTranformArray {
    uint8_t unk00[0x70];
};

struct Node_NiSkinInstance_BuildBoneWorldTranformArray : Head_NiSkinInstance_BuildBoneWorldTranformArray, Part_NiSkinInstance_BuildBoneWorldTranformArray {
};

struct Source_NiSkinInstance_BuildBoneWorldTranformArray {
    uint8_t unk00[0x58];
    uint32_t count;  // +0x58
};

struct Owner_NiSkinInstance_BuildBoneWorldTranformArray {
    uint8_t unk00[0x10];
    Source_NiSkinInstance_BuildBoneWorldTranformArray* source;  // +0x10
    uint8_t unk18[0x10];
    Node_NiSkinInstance_BuildBoneWorldTranformArray** nodes;    // +0x28
    Part_NiSkinInstance_BuildBoneWorldTranformArray** parts;    // +0x30
};

void NiSkinInstance_BuildBoneWorldTranformArray(Owner_NiSkinInstance_BuildBoneWorldTranformArray* owner)
{
    uint32_t count = owner->source->count;
    owner->parts = (Part_NiSkinInstance_BuildBoneWorldTranformArray**)NiMalloc_uint64((uint64_t)count * 8);
    for (uint32_t i = 0; i < count; ++i) {
        owner->parts[i] = owner->nodes[i];
    }
}
}   // namespace ns_NiSkinInstance_BuildBoneWorldTranformArray

// @f4 0x141bceb20
namespace ns_BSVisit_TraverseScenegraphAVObjects_FindFlattenedBoneReferenceFromWorldPointer {
class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int DecRefCount() throw()
    {
        unsigned int uiCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!uiCount)
            DeleteThis();
        return uiCount;
    }
    unsigned int m_uiRefCount;
};

class NiRTTI;
extern const NiRTTI BSFlattenedBoneTree_ms_RTTI;

class NiNode;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const throw();
    virtual NiNode* IsNode() const throw();
    virtual NiNode* IsNodeMutable() throw();
};

class NiTransform {
public:
    char m_pad[0x30];
};

class NiAVObject : public NiObject {
public:
    char m_pad[0x70 - 0x10];
    NiTransform m_kWorld;
    char m_pad2[0x120 - 0xa0];
};

template <class T> class NiPointer {
public:
    NiPointer(T* apObject) throw() : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    __forceinline NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

template <class T> class NiTObjectArray {
public:
    virtual ~NiTObjectArray() throw();
    unsigned short GetSize() const throw() { return m_usSize; }
    T& GetAt(unsigned int uiIndex) throw() { return m_pBase[uiIndex]; }
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    char m_pad3[0x140 - 0x138];
};

class BSFlattenedBoneTree : public NiNode {
public:
    struct BoneEntry {
        char m_pad[0x40];
        NiTransform m_kWorld;
        char m_pad2[0xa0 - 0x70];
    };
    int m_iNumBones;
    char m_pad3[4];
    BoneEntry* m_pBones;
};

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1, kSkipChildren = 2 };

}

struct FoundBone {
    NiPointer<NiAVObject> spObject;
    int iIndex;
};

namespace {
struct FindFlattenedBoneReferenceFromWorldPointer {
    const NiTransform* pWorld;
    NiAVObject* pSkip;
    FoundBone* pResult;

    __forceinline BSVisit::BSVisitControl operator()(NiAVObject* apObject) throw()
    {
        BSVisit::BSVisitControl eResult = BSVisit::kContinue;
        if (apObject == pSkip) {
            eResult = BSVisit::kSkipChildren;
        } else if (pWorld == &apObject->m_kWorld) {
            {
                NiPointer<NiAVObject> spObject(apObject);
                FoundBone& rResult = *pResult;
                rResult.spObject = apObject;
                rResult.iIndex = -1;
            }
            eResult = BSVisit::kStop;
        } else if (apObject && apObject->GetRTTI() == &BSFlattenedBoneTree_ms_RTTI) {
            BSFlattenedBoneTree* pTree = static_cast<BSFlattenedBoneTree*>(apObject);
            const NiTransform* pCheck = pWorld;
            BSFlattenedBoneTree::BoneEntry* pBones = pTree->m_pBones;
            if ((const char*)pCheck >= (const char*)pBones && (const char*)pCheck < (const char*)(pBones + pTree->m_iNumBones)) {
                size_t uiIndex = ((const char*)pCheck - (const char*)pBones) / sizeof(BSFlattenedBoneTree::BoneEntry);
                int iIndex = (int)uiIndex;
                if (pCheck == &pBones[uiIndex].m_kWorld && iIndex >= 0) {
                    {
                        NiPointer<NiAVObject> spTree(pTree);
                        FoundBone& rResult = *pResult;
                        rResult.spObject = pTree;
                        rResult.iIndex = iIndex;
                    }
                    eResult = BSVisit::kStop;
                }
            }
        }
        return eResult;
    }
};
}

// BSVisit::TraverseScenegraphAVObjects<`anonymous namespace'::FindFlattenedBoneReferenceFromWorldPointer>
BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects_FindFlattenedBoneReferenceFromWorldPointer(NiAVObject* apAVObject, FindFlattenedBoneReferenceFromWorldPointer& visitor) throw()
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apAVObject) {
        eResult = visitor(apAVObject);
        if (eResult == BSVisit::kSkipChildren) {
            eResult = BSVisit::kContinue;
        } else {
            NiNode* pNode = apAVObject->IsNodeMutable();
            if (pNode) {
                unsigned int uiSize = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiSize && eResult != BSVisit::kStop; ++i)
                    eResult = BSVisit_TraverseScenegraphAVObjects_FindFlattenedBoneReferenceFromWorldPointer(pNode->m_kChildren.GetAt(i).m_pObject, visitor);
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_FindFlattenedBoneReferenceFromWorldPointer

// @f4 0x141bced20
namespace ns_NiSkinInstance_ctor {
// src: PC_PDB_2019 0x141bced20
// NiSkinInstance::NiSkinInstance (Gamebryo/CoreLibs/NiMain/NiSkinInstance.cpp): an unbound skin instance, no data,
// partition, root or bones, frame id -1, and empty segment visibility data.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();

    void* pData;
};

extern const BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;   // an empty string shared by the segment data
extern const unsigned int BSTScatterTableKernel_deadbeef_uint_BSFixedString;    // 0xdeadbeef, the end-of-chain sentinel of empty scatter tables

// src: PC_PDB_2019 (NiPointer<T>, reduced to its null construction)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (NiObject, reduced)
class NiObject
{
protected:
    NiObject();

public:
    virtual ~NiObject();

    unsigned int m_uiRefCount;   // 08
};

class NiSkinData;
class NiSkinPartition;
class NiAVObject;
class NiTransform;

// src: PC_PDB_2019 (BSTScatterTable header: the slot counts, the sentinel and the entry block)
struct SegmentFlagTable
{
    SegmentFlagTable() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(&BSTScatterTableKernel_deadbeef_uint_BSFixedString), pEntries(0) {}

    char pad00[0x0c];
    unsigned int uiCapacity;        // 0c
    unsigned int uiFree;            // 10
    unsigned int uiLastFree;        // 14
    const void* pSentinel;          // 18
    char pad20[0x28 - 0x20];
    void* pEntries;                 // 28
};

// src: PC_PDB_2019 (BSGeometrySegmentFlagData, reduced)
struct BSGeometrySegmentFlagData
{
    BSGeometrySegmentFlagData() : name(BSGeometrySegmentFlagData_SegmentBoneDisabledC) {}

    SegmentFlagTable flags;   // 00
    BSFixedString name;       // 30
};

class NiSkinInstance : public NiObject
{
public:
    NiSkinInstance();

    NiPointer<NiSkinData> m_spSkinData;                  // 10
    NiPointer<NiSkinPartition> m_spSkinPartition;        // 18
    NiAVObject* m_pkRootParent;                          // 20
    NiAVObject** m_ppkBones;                             // 28
    const NiTransform** m_ppkBoneWorldTransforms;        // 30
    unsigned int m_uiFrameID;                            // 38
    unsigned int m_uiNumMatrices;                        // 3c
    unsigned int m_uiNumRegisters;                       // 40
    unsigned int m_uiAllocatedSize;                      // 44
    void* m_pvBoneMatrices;                              // 48
    void* m_pvPrevBoneMatrices;                          // 50
    void* m_pvSkinToWorldWorldToSkinMatrix;              // 58
    BSGeometrySegmentFlagData visdata;                   // 60
};

NiSkinInstance::NiSkinInstance()
    : m_pkRootParent(0), m_ppkBones(0), m_ppkBoneWorldTransforms(0), m_uiFrameID(0xffffffff), m_uiNumMatrices(0),
      m_uiNumRegisters(0), m_uiAllocatedSize(0), m_pvBoneMatrices(0), m_pvPrevBoneMatrices(0),
      m_pvSkinToWorldWorldToSkinMatrix(0)
{
}
}   // namespace ns_NiSkinInstance_ctor

// @f4 0x141bcede0
namespace ns_NiSkinInstance_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiSkinInstance_operator_new(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 16, true);
}
}   // namespace ns_NiSkinInstance_operator_new

// @f4 0x141bcee30
namespace ns_NiSkinInstance_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void NiSkinInstance_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_NiSkinInstance_operator_delete

// @f4 0x141bcee70
namespace ns_NiPointer_NiSkinData_operator_assign_NiSkinInstance {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiSkinData_operator_assign_NiSkinInstance(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_NiSkinData_operator_assign_NiSkinInstance

// @f4 0x141bceeb0
namespace ns_NiPointer_NiSkinData_operator_assign_NiSkinInstance_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiSkinData_operator_assign_NiSkinInstance_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiSkinData_operator_assign_NiSkinInstance_2

// @f4 0x141bceef0
namespace ns_NiPointer_NiSkinPartition_operator_assign_NiSkinInstance {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiSkinPartition_operator_assign_NiSkinInstance(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_NiSkinPartition_operator_assign_NiSkinInstance

// @f4 0x141bcef30
namespace ns_NiPointer_NiSkinPartition_operator_assign_NiSkinInstance_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiSkinPartition_operator_assign_NiSkinInstance_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiSkinPartition_operator_assign_NiSkinInstance_2

// @f4 0x141bcefb0
namespace ns_FindFlattenedBoneReferenceFromWorldPointer_operator_call {
// A transform is 0xA0 bytes apart in the flattened bone array.
struct NiTransform
{
    float data[13];
};

// NiAVObject layout used by this function (src: PDB 1.10.155).
struct LocalNiAVObject
{
    virtual void Unknown00() = 0;
    virtual void DeleteThis() = 0;
    virtual void* GetRTTI() = 0;

    volatile long m_uiRefCount;                     // 0x08
    char pad0C[0x64];                               // 0x0C
    NiTransform m_kWorld;                 // 0x70
    char padA4[0x9C];                               // 0xA4
    int32_t boneCount;                              // 0x140
    char pad144[4];                                 // 0x144
    char* boneArray;                                // 0x148
};

struct BoneRef
{
    LocalNiAVObject* object;                   // 0x00
    int32_t bone;                                   // 0x08
};

struct Finder
{
    const NiTransform* worldTransform;    // 0x00
    LocalNiAVObject* fromChild;                // 0x08
    BoneRef* outBoneRef;                  // 0x10

    int32_t operator()(LocalNiAVObject* apObject);
};

extern unsigned char BSFlattenedBoneTree_ms_RTTI[];

static inline void AddRef(LocalNiAVObject* object)
{
    _InterlockedIncrement(&object->m_uiRefCount);
}

static inline void Release(LocalNiAVObject* object)
{
    uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&object->m_uiRefCount);
    if (newRefCount == 0)
        object->DeleteThis();
}

int32_t Finder::operator()(LocalNiAVObject* apObject)
{
    int32_t result = 0;

    if (apObject == fromChild)
    {
        result = 2;
    }
    else if (worldTransform == &apObject->m_kWorld)
    {
        if (apObject)
            AddRef(apObject);
        BoneRef* out = outBoneRef;
        result = -1;
        LocalNiAVObject* previous = out->object;
        if (previous != apObject)
        {
            if (apObject)
                AddRef(apObject);
            out->object = apObject;
            if (previous)
                Release(previous);
        }
        out->bone = result;
        if (apObject)
            Release(apObject);
        result = 1;
    }
    else if (apObject && apObject->GetRTTI() == BSFlattenedBoneTree_ms_RTTI)
    {
        const char* transform = (const char*)worldTransform;
        char* bones = apObject->boneArray;
        if (transform >= bones && transform < bones + (int64_t)apObject->boneCount * 160)
        {
            size_t index = (size_t)(transform - bones) / 160;
            if (transform == bones + index * 160 + 0x40 && (int32_t)index >= 0)
            {
                AddRef(apObject);
                BoneRef* out = outBoneRef;
                LocalNiAVObject* previous = out->object;
                if (previous != apObject)
                {
                    AddRef(apObject);
                    out->object = apObject;
                    if (previous)
                        Release(previous);
                }
                out->bone = (int32_t)index;
                Release(apObject);
                result = 1;
            }
        }
    }

    return result;
}
}   // namespace ns_FindFlattenedBoneReferenceFromWorldPointer_operator_call

// @f4 0x141bcf130
namespace ns_NiSkinInstance_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiSkinInstance_dtor(void*, int);

void* NiSkinInstance_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiSkinInstance_dtor(apArg1, apArg2);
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
}   // namespace ns_NiSkinInstance_scalar_deleting_dtor

// @f4 0x141bcf1d0
namespace ns_NiSkinInstance_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiSkinInstance_ms_RTTI;

class NiSkinInstance {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSkinInstance::GetRTTI() const
{
    return &NiSkinInstance_ms_RTTI;
}
}   // namespace ns_NiSkinInstance_GetRTTI

// @f4 0x141bcf1e0
namespace ns_NiSkinInstance_GetRootParent {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* NiSkinInstance_GetRootParent(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_NiSkinInstance_GetRootParent

// @f4 0x141bcf1f0
namespace ns_NiSkinData_GetRootParentToSkin {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* NiSkinData_GetRootParentToSkin(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_NiSkinData_GetRootParentToSkin

// @f4 0x141bcf200
namespace ns_NiSkinInstance_GetSkinPartition {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* NiSkinInstance_GetSkinPartition(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_NiSkinInstance_GetSkinPartition

// @f4 0x141bcf210
namespace ns_NiPointer_NiSkinData_Release {
// NiPointer_NiSkinData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiSkinData_Release(Inner* a_object);
};

void Object::NiPointer_NiSkinData_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiSkinData_Release

// @f4 0x141bcf230
namespace ns_NiPointer_NiSkinPartition_Release {
// NiPointer_NiSkinPartition_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiSkinPartition_Release(Inner* a_object);
};

void Object::NiPointer_NiSkinPartition_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiSkinPartition_Release

// @f4 0x141bcf250
namespace ns_NiBound_Update_NiSkinInstance {
// Reference: FNV nibound.inl, NiBound::Update; adapted to target in-place operation.
struct Vector {float x,y,z;Vector(){}Vector(float a,float b,float c):x(a),y(b),z(c){}Vector& operator=(__m128 packed){x=packed.m128_f32[0];y=packed.m128_f32[1];z=packed.m128_f32[2];return *this;}Vector& operator+=(const Vector& b){x=b.x+x;y=b.y+y;z=b.z+z;return *this;}};
struct __declspec(align(16)) PackedVector:Vector {PackedVector(float a,float b,float c):Vector(a,b,c){}__m128 operator*(float f)const{return _mm_mul_ps(_mm_load_ps(&x),_mm_set1_ps(f));}};
struct Matrix {Vector a;float pa;Vector b;float pb;Vector c;float pc;PackedVector operator*(const Vector& v)const{return PackedVector(a.x*v.x+b.x*v.y+c.x*v.z,a.y*v.x+b.y*v.y+c.y*v.z,a.z*v.x+b.z*v.y+c.z*v.z);}};
struct Transform {Matrix rotation;Vector translation;float scale;};
struct Bound {Vector center;float radius;void NiBound_Update_NiSkinInstance(const Transform& t);};
void Bound::NiBound_Update_NiSkinInstance(const Transform& t){center=(t.rotation*center)*t.scale;center+=t.translation;_mm_store_ss(&radius,_mm_mul_ss(_mm_load_ss(&t.scale),_mm_load_ss(&radius)));}
}   // namespace ns_NiBound_Update_NiSkinInstance

// @f4 0x142aefcb0
namespace ns_init_NiSkinInstance_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSkinInstance_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSkinInstance type by name.  src: STRING "NiSkinInstance"
void init_NiSkinInstance_ms_RTTI()
{
    NiRTTI_ctor(&NiSkinInstance_ms_RTTI, "NiSkinInstance", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiSkinInstance_ms_RTTI
