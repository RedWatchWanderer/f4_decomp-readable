// Functions of gamebryo/corelibs/nimain/BSGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141bb0890
namespace ns_BSGeometry_CopyMembers {
// src: PC_PDB_2019 0x141bb0890 (declaration types; members are read and written at byte offsets)

uint8_t* NiObject_CreateSharedClone(uint8_t*, uint8_t*);
void NiAVObject_CopyMembers(uint8_t*, uint8_t*, uint8_t*);

void BSGeometry_CopyMembers(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    int32_t r3;
    uint64_t t4;
    uint64_t t5;
    uint8_t* r6;
    float t7;
    NiAVObject_CopyMembers(self, a1, a2);
    *(uint64_t*)(a1 + 0x150) = *(uint64_t*)(self + 0x150);
    t0 = *(uint64_t*)(self + 0x138);
    if ((t0 != (uint64_t)0)) {
        r1 = NiObject_CreateSharedClone((uint8_t*)t0, a2);
        t2 = *(uint64_t*)(a1 + 0x138);
        if ((t2 != (uint64_t)r1)) {
            if (((uint64_t)r1 != (uint64_t)0)) {
                _InterlockedIncrement((long*)(r1 + 0x8));
                v0 = r1;
            } else {
                v0 = 0;
            }
            *(uint64_t*)(a1 + 0x138) = (uint64_t)v0;
            if ((t2 != (uint64_t)0)) {
                r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
                if ((r3 == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
                }
            }
        }
    }
    t4 = *(uint64_t*)(self + 0x130);
    if ((t4 != (uint64_t)0)) {
        t5 = *(uint64_t*)(a1);
        r6 = NiObject_CreateSharedClone((uint8_t*)t4, a2);
        ((void (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x150))(a1, r6);
    }
    t7 = *(float*)(self + 0x12c);
    *(uint32_t*)(a1 + 0x120) = *(uint32_t*)(self + 0x120);
    *(uint32_t*)(a1 + 0x124) = *(uint32_t*)(self + 0x124);
    *(uint32_t*)(a1 + 0x128) = *(uint32_t*)(self + 0x128);
    ((float*)(a1 + 0x12c))[0] = t7;
}
}   // namespace ns_BSGeometry_CopyMembers

// @f4 0x141bb0980
namespace ns_BSGeometry_LoadBinary {
uint64_t NiAVObject_LoadBinary();
uint64_t NiBound_LoadBinary(uint64_t, uint64_t);
uint64_t NiStream_ReadLinkID(uint64_t);
class DispatchInterface141bb0980_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSGeometry_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiAVObject_LoadBinary();
    NiBound_LoadBinary(arg1 + 0x120, arg2);
    NiStream_ReadLinkID(arg2);
    NiStream_ReadLinkID(arg2);
    NiStream_ReadLinkID(arg2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141bb0980_56*>(value6)->Invoke(arg1 + 0x150, 8);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult6);
    return callResult6;
}
}   // namespace ns_BSGeometry_LoadBinary

// @f4 0x141bb09f0
namespace ns_BSGeometry_LinkObject {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSGeometry;

class NiObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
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
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void AttachTo(BSGeometry* apGeometry);
    volatile long m_uiRefCount;     // 0x08
};

namespace BSSkin { class Instance : public NiObject {}; }

class NiStream
{
public:
    NiObject* GetObjectFromLinkID();
    virtual void Slot0();
    unsigned int uiStreamVersion;   // 0x08
};

class NiAVObject
{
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
    virtual void LinkObject(NiStream& kStream);
    char pad08[0x138 - 0x08];
};

class BSGeometry : public NiAVObject
{
public:
    NiObject* spProperty;           // 0x138
    void SetSkinInstance(BSSkin::Instance* apInstance);
    virtual void LinkObject(NiStream& kStream);
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void SetProperty(NiObject* apProperty);
};

// src: PC_PDB_2019 0x141bb09f0
void BSGeometry::LinkObject(NiStream& kStream)
{
    NiAVObject::LinkObject(kStream);
    NiObject* skin = kStream.GetObjectFromLinkID();
    if (kStream.uiStreamVersion >= 0x70)
        SetSkinInstance(static_cast<BSSkin::Instance*>(skin));
    NiObject* spNew = kStream.GetObjectFromLinkID();
    if (spNew)
    {
        spNew->AttachTo(this);
        NiObject* old = spProperty;
        if (old != spNew)
        {
            _InterlockedIncrement(&spNew->m_uiRefCount);
            spProperty = spNew;
            if (old && AtomicDecrement(&old->m_uiRefCount) == 0)
                old->DeleteThis();
        }
    }
    SetProperty(kStream.GetObjectFromLinkID());
}
}   // namespace ns_BSGeometry_LinkObject

// @f4 0x141bb0aa0
namespace ns_BSGeometry_RegisterStreamables {
// Registers the geometry with the stream: its base class's objects, then its skin instance, shader property and
// effect state when present.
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

    unsigned char unknown008[0x8];
};

class NiAVObject : public NiObject
{
public:
    bool NiAVObject_RegisterStreamables(NiStream& stream);   // NiAVObject::RegisterStreamables, the base class's own
};

// src: RTTI (BSGeometry); fields after F4SE BSGeometry.h.
class BSGeometry : public NiAVObject
{
public:
    bool BSGeometry_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x120];
    NiObject* effectState;
    NiObject* shaderProperty;
    NiObject* skinInstance;
};

bool BSGeometry::BSGeometry_RegisterStreamables(NiStream& stream)
{
    if (!NiAVObject::NiAVObject_RegisterStreamables(stream))
        return false;
    if (skinInstance)
        skinInstance->RegisterStreamables(stream);
    if (shaderProperty)
        shaderProperty->RegisterStreamables(stream);
    if (effectState)
        effectState->RegisterStreamables(stream);
    return true;
}
}   // namespace ns_BSGeometry_RegisterStreamables

// @f4 0x141bb0b20
namespace ns_BSGeometry_SaveBinary {
uint64_t NiAVObject_SaveBinary();
uint64_t NiBound_SaveBinary(uint64_t, uint64_t);
class DispatchInterface141bb0b20_31 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141bb0b20_41 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141bb0b20_51 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141bb0b20_6e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSGeometry_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiAVObject_SaveBinary();
    NiBound_SaveBinary(arg1 + 0x120, arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x140);
    reinterpret_cast<DispatchInterface141bb0b20_31*>(arg2)->Invoke(value4);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x138);
    reinterpret_cast<DispatchInterface141bb0b20_41*>(arg2)->Invoke(value7);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x130);
    reinterpret_cast<DispatchInterface141bb0b20_51*>(arg2)->Invoke(value10);
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141bb0b20_6e*>(value12)->Invoke(arg1 + 0x150, 8);
    *reinterpret_cast<uint64_t*>(value12 + 0x8) = (*reinterpret_cast<const uint64_t*>(value12 + 0x8) + callResult6);
    return callResult6;
}
}   // namespace ns_BSGeometry_SaveBinary

// @f4 0x141bb0bb0
namespace ns_BSGeometry_IsEqual {
class BSGeometry;

bool BSGeometry_IsEqual(const BSGeometry*)
{
    return false;
}
}   // namespace ns_BSGeometry_IsEqual

// @f4 0x141bb0bc0
namespace ns_BSGeometry_ctor_void {
// src: PC_PDB_2019 0x141bb0bc0

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
	volatile long m_uiRefCount;  // 08
};

class NiAVObject
{
public:
	virtual void vf000();
	unsigned long long unk8;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unka0;
	unsigned long long unka8;
	unsigned long long unkb0;
	unsigned long long unkb8;
	unsigned long long unkc0;
	unsigned long long unkc8;
	unsigned long long unkd0;
	unsigned long long unkd8;
	unsigned long long unke0;
	unsigned long long unke8;
	unsigned long long unkf0;
	unsigned long long unkf8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;

protected:
	NiAVObject();
};

struct NiBound
{
	float center0;
	float center1;
	float center2;
	float radius;
};

template <class T> class NiPointer
{
public:
	T* m_pObject;
};

class BSGeometry : public NiAVObject
{
public:
	BSGeometry();

	NiBound kModelBound;  // 120
	NiPointer<NiRefObject> spProperties[2];  // 130
	NiPointer<NiRefObject> spSkinInstance;  // 140
	void* pRendererData;  // 148
	unsigned long long uiVertexDesc;  // 150
	unsigned char ucType;  // 158
	bool bRegistered;  // 159
};

BSGeometry::BSGeometry()
{
	kModelBound.center0 = NiPoint3_ZERO_2;
	kModelBound.center1 = NiPoint3_ZERO_y;
	kModelBound.center2 = NiPoint3_ZERO_z;
	float& radius = kModelBound.radius;
	radius = 0;
	spProperties[0].m_pObject = 0;
	NiRefObject*& second = spProperties[1].m_pObject;
	second = 0;
	spSkinInstance.m_pObject = 0;
	pRendererData = 0;
	uiVertexDesc = 0;
	ucType = 0;
	bRegistered = false;
	NiRefObject* p1 = spProperties[1].m_pObject;
	if (p1) {
		spProperties[1].m_pObject = 0;
		p1->DecRefCount();
	}
	NiRefObject* p0 = spProperties[0].m_pObject;
	if (p0) {
		spProperties[0].m_pObject = 0;
		p0->DecRefCount();
	}
}
}   // namespace ns_BSGeometry_ctor_void

// @f4 0x141bb0d20
namespace ns_BSGeometry_SetSelectiveUpdateFlags {
// Stand-in for BSGeometry.
struct Geometry141bb0d20 {
    char pad000[0x108];
    uint64_t flags;      // 108
    char pad110[0x30];
    void* skinInstance;  // 140

    void BSGeometry_SetSelectiveUpdateFlags(bool* first, bool* second, bool* third);
};
// NiAVObject's implementation of this slot.
void NiAVObject_SetSelectiveUpdateFlags(Geometry141bb0d20* object, bool* first, bool* second, bool* third);

// src: RTTI - BSGeometry, virtual function slot 47: the base behaviour, then for skinned geometry set flag bits
// 4 and 2, *first = true and *third = false.
void Geometry141bb0d20::BSGeometry_SetSelectiveUpdateFlags(bool* first, bool* second, bool* third)
{
    NiAVObject_SetSelectiveUpdateFlags(this, first, second, third);
    if (skinInstance != NULL)
    {
        flags |= 4;
        *first = true;
        flags |= 2;
        *third = false;
    }
}
}   // namespace ns_BSGeometry_SetSelectiveUpdateFlags

// @f4 0x141bb0d80
namespace ns_BSGeometry_UpdateDownwardPass {
struct ParticleTraversal {
    char base[0x10];
    uint32_t flags;
    uint32_t count;
};

struct ParticleProperty {
    char base[0x30];
    uint64_t flags;
};

class ParticleObject {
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
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Traverse(ParticleTraversal* traversal);

    char base[0x130];
    ParticleProperty* property;
};

extern void NiAVObject_UpdateDownwardPass(ParticleObject*, ParticleTraversal*);

void BSGeometry_UpdateDownwardPass(ParticleObject* object, ParticleTraversal* traversal)
{
    ++traversal->count;
    NiAVObject_UpdateDownwardPass(object, traversal);

    if (traversal->flags & 1)
        object->Traverse(traversal);

    ParticleProperty* property = object->property;
    if (property && (property->flags & (UINT64_C(1) << 62)) > 0)
        traversal->flags |= 0x200000;
}
}   // namespace ns_BSGeometry_UpdateDownwardPass

// @f4 0x141bb0df0
namespace ns_BSGeometry_UpdateSelectedDownwardPass {
// src: PC_PDB_2019 0x141bb0df0
// Partial layouts; virtual declarations preserve the inherited slot order.
class NiCamera;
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
class NiObjectGroup;
class NiControllerManager;
class PerformOpFunc;
class NiAlphaProperty;
class BSFixedString;
class NiCullingProcess;

class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(T mask) const { return (Flags & mask) != 0; }
    T Flags;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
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
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};

class NiObjectNET : public NiObject {
    unsigned char nameControllersAndExtraData[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    unsigned char parentThroughCollisionObject[0xe0];
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    unsigned char userDataThroughLODLevels[0x10];
};

class NiProperty : public NiObjectNET {};
class NiShadeProperty : public NiProperty {};
class BSShaderProperty : public NiShadeProperty {
public:
    enum EShaderPropertyFlag { BSSP_FLAG_EFFECT_LIGHTING = 62 };
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
};

class BSGeometry : public NiAVObject {
public:
    virtual void UpdateSelectedDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);
    virtual void UpdatePropertyControllers(NiUpdateData& UpdateData);
    unsigned char modelBound[0x10];
    NiPointer<NiProperty> spProperties[2];
};

void BSGeometry::UpdateSelectedDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags)
{
    ++UpdateData.RenderObjects;
    NiAVObject::UpdateSelectedDownwardPass(UpdateData, uFlags);
    if (m_uFlags.GetBit(8))
        UpdatePropertyControllers(UpdateData);

    BSShaderProperty* shader = static_cast<BSShaderProperty*>(spProperties[1].m_pObject);
    if (shader && (shader->ulFlags & (uint64_t(1) << BSShaderProperty::BSSP_FLAG_EFFECT_LIGHTING)) > 0)
        UpdateData.Flags |= 0x200000;
}
}   // namespace ns_BSGeometry_UpdateSelectedDownwardPass

// @f4 0x141bb0e60
namespace ns_BSGeometry_UpdateRigidDownwardPass {
// src: PC_PDB_2019 0x141bb0e60
// Partial layouts; virtual declarations preserve the inherited slot order.
class NiCamera;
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
class NiObjectGroup;
class NiControllerManager;
class PerformOpFunc;
class NiAlphaProperty;
class BSFixedString;
class NiCullingProcess;

class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(T mask) const { return (Flags & mask) != 0; }
    T Flags;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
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
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};

class NiObjectNET : public NiObject {
    uint64_t field10,field18,field20;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70; uint64_t field78; uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fielda0; uint64_t fielda8; uint64_t fieldb0; uint64_t fieldb8; uint64_t fieldc0; uint64_t fieldc8; uint64_t fieldd0; uint64_t fieldd8; uint64_t fielde0; uint64_t fielde8; uint64_t fieldf0; uint64_t fieldf8; uint64_t field100;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t field110,field118;
};

class NiProperty : public NiObjectNET {};
class NiShadeProperty : public NiProperty {};
class BSShaderProperty : public NiShadeProperty {
public:
    enum EShaderPropertyFlag { BSSP_FLAG_EFFECT_LIGHTING = 62 };
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
};

class BSGeometry : public NiAVObject {
public:
    virtual void UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);
    virtual void UpdatePropertyControllers(NiUpdateData& UpdateData);
    struct Bound {float x,y,z,radius;} modelBound;
    NiPointer<NiProperty> spProperties[2];
};

void BSGeometry::UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags)
{
    ++UpdateData.RenderObjects;
    NiAVObject::UpdateSelectedDownwardPass(UpdateData, uFlags);
    if (m_uFlags.GetBit(8))
        UpdatePropertyControllers(UpdateData);

    BSShaderProperty* shader = static_cast<BSShaderProperty*>(spProperties[1].m_pObject);
    if (shader && (shader->ulFlags & (uint64_t(1) << BSShaderProperty::BSSP_FLAG_EFFECT_LIGHTING)) > 0)
        UpdateData.Flags |= 0x200000;
}
}   // namespace ns_BSGeometry_UpdateRigidDownwardPass

// @f4 0x141bb0ed0
namespace ns_BSGeometry_UpdatePropertyControllers {
struct Object;
class Type1_138;
class Type2_130;

struct Object
{
	char pad00[0x108];
	unsigned __int64 u108;
	char pad110[0x20];
	Type2_130* p130;
	Type1_138* p138;
};

class Type1_138
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	char pad08[0x10];
	unsigned __int64 u18;
};

class Type2_130
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41(unsigned __int64);
	char pad08[0x10];
	unsigned __int64 u18;
};

void BSGeometry_UpdatePropertyControllers(Object* apThis, unsigned __int64 auiArg1)
{
	if (((unsigned char)(apThis->u108 >> 0x2e) & 1))
	{
	Type1_138* v0 = apThis->p138;
	if (v0)
	{
	if (v0->u18)
	{
	v0->V41();
	}
	}
	Type2_130* v1 = apThis->p130;
	if (v1)
	{
	if (v1->u18)
	{
	v1->V41(auiArg1);
	}
	}
	}
}
}   // namespace ns_BSGeometry_UpdatePropertyControllers
