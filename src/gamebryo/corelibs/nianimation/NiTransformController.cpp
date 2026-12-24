// Functions of gamebryo/corelibs/nianimation/NiTransformController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c26170
namespace ns_NiTransformController_CreateClone {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiTransformController_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiSingleInterpController_ctor(void* mem);
void NiSingleInterpController_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c26170_Tls {
    uint32_t prev;
    _141c26170_Tls(uint32_t v) : prev(etMemContextS_2) {
        etMemContextS_2 = v;
    }
    ~_141c26170_Tls() {
        etMemContextS_2 = prev;
    }
};

struct _141c26170_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty(void* self, void* arg) {
    _141c26170_Tls guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    _141c26170_Obj* obj = (_141c26170_Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (obj) {
        NiSingleInterpController_ctor(obj);
        obj->vtbl = NiTransformController_vftable;
    } else {
        obj = 0;
    }
    NiSingleInterpController_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace ns_NiTransformController_CreateClone

// @f4 0x141c26250
namespace ns_NiTransformController_LoadBinary {
void NiSingleInterpController_LoadBinary();

void NiTransformController_LoadBinary(void)
{
    NiSingleInterpController_LoadBinary();
    return;
}
}   // namespace ns_NiTransformController_LoadBinary

// @f4 0x141c26260
namespace ns_NiTransformController_LinkObject {
void NiSingleInterpController_LinkObject();

void NiTransformController_LinkObject(void)
{
    NiSingleInterpController_LinkObject();
    return;
}
}   // namespace ns_NiTransformController_LinkObject

// @f4 0x141c26270
namespace ns_NiTransformController_RegisterStreamables {
void NiSingleInterpController_RegisterStreamables();

void NiTransformController_RegisterStreamables(void)
{
    NiSingleInterpController_RegisterStreamables();
    return;
}
}   // namespace ns_NiTransformController_RegisterStreamables

// @f4 0x141c26280
namespace ns_NiTransformController_SaveBinary {
void NiSingleInterpController_SaveBinary();

void NiTransformController_SaveBinary(void)
{
    NiSingleInterpController_SaveBinary();
    return;
}
}   // namespace ns_NiTransformController_SaveBinary

// @f4 0x141c26290
namespace ns_NiTransformController_IsEqual {
unsigned char NiSingleInterpController_IsEqual();

bool NiTransformController_IsEqual()
{
    unsigned char result = NiSingleInterpController_IsEqual();
    return result != 0;
}
}   // namespace ns_NiTransformController_IsEqual

// @f4 0x141c262b0
namespace ns_NiTransformController_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* NiTransformController_vftable[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiSingleInterpController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS_2;

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS_2;
        etMemContextS_2 = v;
    }
    ~AutoTag() {
        etMemContextS_2 = prev;
    }
};

struct CreatedObj {
    void* vtbl;
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and initializes a NiTransformController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiTransformController()
{
    AutoTag guard(0x74);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x50, 0, false);
    if (obj) {
        NiSingleInterpController_ctor(obj);
        obj->vtbl = NiTransformController_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_NiTransformController_CreateObject

// @f4 0x141c26360
namespace ns_NiTransformController_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiTransformController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiTransformController_ctor();
};
// Base class constructor.
void NiSingleInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiTransformController_ctor()
{
    NiSingleInterpController_ctor(this);
    vftable = NiTransformController_vftable;
    return this;
}
}   // namespace ns_NiTransformController_ctor

// @f4 0x141c26510
namespace ns_NiTransformController_IsTransformController {
class NiTransformController;

bool NiTransformController_IsTransformController(const NiTransformController*)
{
    return true;
}
}   // namespace ns_NiTransformController_IsTransformController

// @f4 0x141c26650
namespace ns_NiTransformController_SynchronizePoseInterpolator {
// src: PC_PDB_2019 (NiRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;          // 00
    const NiRTTI* m_pkBaseRTTI;    // 08
};

// NiTransformInterpolator::ms_RTTI
extern const NiRTTI NiTransformInterpolator_ms_RTTI;

// src: Gamebryo (NiObject, the first virtual functions)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* pkTmp = GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI())
        {
            if (pkTmp == pkRTTI)
                return true;
        }
        return false;
    }

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return 0;
        return pkObject->IsKindOf(pkRTTI) ? (NiObject*)pkObject : 0;
    }

    unsigned int m_uiRefCount;  // 08 (NiRefObject)
};

// src: Gamebryo (NiPoint3)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    float x;
    float y;
    float z;
};

// src: Gamebryo (NiMatrix3; the game's rows are padded to four floats)
class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

// src: Gamebryo (NiQuaternion)
class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& kRot);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: Gamebryo (NiQuatTransform)
class NiQuatTransform
{
public:
    NiQuatTransform(NiPoint3 kTranslate, const NiQuaternion& kRotate, float fScale)
        : m_kTranslate(kTranslate), m_kRotate(kRotate), m_fScale(fScale) {}
    NiQuatTransform(const NiQuatTransform& kOther)
        : m_kTranslate(kOther.m_kTranslate), m_kRotate(kOther.m_kRotate), m_fScale(kOther.m_fScale) {}

    NiPoint3 m_kTranslate;      // 00
    NiQuaternion m_kRotate;     // 0c
    float m_fScale;             // 1c
};

// src: Gamebryo (NiTransform)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;         // 00
    NiPoint3 m_Translate;       // 30
    float m_fScale;             // 3c
};

// src: Gamebryo (NiObjectNET / NiAVObject, reduced to the local transform)
class NiObjectNET : public NiObject
{
};

class NiAVObject : public NiObjectNET
{
public:
    const NiMatrix3& GetRotate() const { return m_kLocal.m_Rotate; }
    const NiPoint3& GetTranslate() const { return m_kLocal.m_Translate; }
    float GetScale() const { return m_kLocal.m_fScale; }

    void* m_pkParent;           // 10
    void* m_spCollisionObject;  // 18
    void* m_pkWorldBound;       // 20
    void* m_pkExtraData;        // 28 (game layout, reduced)
    NiTransform m_kLocal;       // 30
};

// src: Gamebryo (NiInterpolator)
class NiInterpolator : public NiObject
{
public:
    float m_fLastTime;          // 10
};

// src: Gamebryo (NiTransformInterpolator)
class NiTransformInterpolator : public NiInterpolator
{
public:
    static NiTransformInterpolator* DynamicCast(const NiObject* pkObject)
    {
        return (NiTransformInterpolator*)NiObject::DynamicCast(&NiTransformInterpolator_ms_RTTI, pkObject);
    }

    void SetPoseValue(NiQuatTransform kPoseValue);
};

// src: Gamebryo (NiTimeController, the target)
class NiTimeController : public NiObject
{
public:
    unsigned short m_uFlags;    // 10
    float m_fFrequency;         // 14
    float m_fPhase;             // 18
    float m_fLoKeyTime;         // 1c
    float m_fHiKeyTime;         // 20
    float m_fStartTime;         // 24
    float m_fLastTime;          // 28
    float m_fWeightedLastTime;  // 2c
    float m_fScaledTime;        // 30
    NiObjectNET* m_pkTarget;    // 38
};

// src: PC_PDB_2019 (NiTransformController : NiSingleInterpController)
class NiTransformController : public NiTimeController
{
public:
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
};

// src: PC_PDB_2019 0x141c26650 (Gamebryo/CoreLibs/NiAnimation/NiTransformController.cpp)
// Sets the transform interpolator's pose to the target's current local transform.
void NiTransformController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex)
{
    NiTransformInterpolator* pkTransformInterp = NiTransformInterpolator::DynamicCast(pkInterp);
    NiAVObject* pkAVObject = (NiAVObject*)m_pkTarget;

    NiQuaternion kRotate;
    kRotate.FromRotation(pkAVObject->GetRotate());
    NiQuatTransform kValue(pkAVObject->GetTranslate(), kRotate, pkAVObject->GetScale());
    pkTransformInterp->SetPoseValue(kValue);
}
}   // namespace ns_NiTransformController_SynchronizePoseInterpolator

// @f4 0x141c26740
namespace ns_NiTransformController_CreateBlendInterpolator {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned int NiBlendAccumTransformInterpolator_ctor_bool_float_u_char(unsigned __int64, unsigned int, float, unsigned int);
unsigned int NiBlendTransformInterpolator_ctor_bool_float_u_char(unsigned __int64, unsigned int, float, unsigned int);

unsigned int NiTransformController_CreateBlendInterpolator(void*, void*, unsigned char auiArg2, unsigned char auiArg3, float afArg4, unsigned char auiArg5)
{
	if ((unsigned char)auiArg3)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x78, 0, false);
	if (!r1)
	{
	return 0;
	}
	return NiBlendAccumTransformInterpolator_ctor_bool_float_u_char(r1, (unsigned char)((unsigned char)auiArg2), afArg4, (unsigned char)auiArg5);

	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r4 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
	if (r4)
	{
	return NiBlendTransformInterpolator_ctor_bool_float_u_char(r4, (unsigned char)((unsigned char)auiArg2), afArg4, (unsigned char)auiArg5);

	}
	return 0;
}
}   // namespace ns_NiTransformController_CreateBlendInterpolator

// @f4 0x141c26810
namespace ns_NiTransformController_InterpTargetIsCorrectType {
// Tells whether an object can be driven by this controller: true when the object's runtime type is NiAVObject or
// derives from it, found by walking the object's NiRTTI chain up to the root.
// Skyrim SE counterpart: NiTransformController::IsValidTransformTarget (skyrim_decomp, CC0)

// Gamebryo's runtime type record (layout after CommonLibF4 NiRTTI.h).
class NiRTTI
{
public:
    const char* name;
    NiRTTI* baseRTTI;
};

// NiAVObject's NiRTTI (src: CommonLibF4 Ni_RTTI::NiAVObject, id 317000)
extern NiRTTI NiAVObject_ms_RTTI;

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();               // src: CommonLibF4 NiRefObject.h, slot 01
    virtual const NiRTTI* GetRTTI() const;   // src: CommonLibF4 NiObject.h, slot 02
};

// src: RTTI (NiTransformController); a private stand-in until include/ has the type.
class NiTransformController
{
public:
    bool InterpTargetIsCorrectType(const NiObjectNET* target) const;
};

bool NiTransformController::InterpTargetIsCorrectType(const NiObjectNET* target) const
{
    if (target)
    {
        for (const NiRTTI* rtti = target->GetRTTI(); rtti; rtti = rtti->baseRTTI)
        {
            if (rtti == &NiAVObject_ms_RTTI)
                return true;
        }
    }
    return false;
}
}   // namespace ns_NiTransformController_InterpTargetIsCorrectType

// @f4 0x141c26860
namespace ns_NiTransformController_InterpolatorIsCorrectType {
// NiTransformController_InterpolatorIsCorrectType: calls virtual function 51 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();  // 198
};

struct Object {
    uint64_t unk00;  // 00

    void NiTransformController_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiTransformController_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk33();
}
}   // namespace ns_NiTransformController_InterpolatorIsCorrectType

// @f4 0x141c26880
namespace ns_CreateNS_NiTransformController_Create {
void NiTransformController_CreateObject();

void CreateNS_NiTransformController_Create(void)
{
    NiTransformController_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiTransformController_Create

// @f4 0x141c26890
namespace ns_NiBlendAccumTransformInterpolator_AccumArrayItem_ctor {
uint64_t NiBlendAccumTransformInterpolator_AccumArrayItem_ClearValues(float, float);

extern float NiQuatTransform_INVALID_TRANSLATE;
extern float NiQuatTransform_INVALID_TRANSLATE_y;
extern float NiQuatTransform_INVALID_TRANSLATE_z;
extern uint32_t NiQuatTransform_INVALID_ROTATE;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fX;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fY;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fZ;
extern float NiQuatTransform_INVALID_SCALE;

uint64_t NiBlendAccumTransformInterpolator_AccumArrayItem_ctor(uint64_t arg1)
{
    const float value1 = NiQuatTransform_INVALID_TRANSLATE;
    *reinterpret_cast<float*>(arg1 + 0x4) = value1;
    const float value3 = NiQuatTransform_INVALID_TRANSLATE_y;
    *reinterpret_cast<float*>(arg1 + 0x8) = value3;
    const float value5 = NiQuatTransform_INVALID_TRANSLATE_z;
    *reinterpret_cast<float*>(arg1 + 0xc) = value5;
    const uint32_t value7 = NiQuatTransform_INVALID_ROTATE;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value7;
    const uint32_t value9 = NiQuatTransform_INVALID_ROTATE_m_fX;
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value9;
    const uint32_t value11 = NiQuatTransform_INVALID_ROTATE_m_fY;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value11;
    const uint32_t value13 = NiQuatTransform_INVALID_ROTATE_m_fZ;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value13;
    const float value15 = NiQuatTransform_INVALID_SCALE;
    *reinterpret_cast<float*>(arg1 + 0x20) = value15;
    const float value17 = NiQuatTransform_INVALID_TRANSLATE;
    *reinterpret_cast<float*>(arg1 + 0x24) = value17;
    const float value19 = NiQuatTransform_INVALID_TRANSLATE_y;
    *reinterpret_cast<float*>(arg1 + 0x28) = value19;
    const float value21 = NiQuatTransform_INVALID_TRANSLATE_z;
    *reinterpret_cast<float*>(arg1 + 0x2c) = value21;
    const uint32_t value23 = NiQuatTransform_INVALID_ROTATE;
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value23;
    const uint32_t value25 = NiQuatTransform_INVALID_ROTATE_m_fX;
    *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value25;
    const uint32_t value27 = NiQuatTransform_INVALID_ROTATE_m_fY;
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value27;
    const uint32_t value29 = NiQuatTransform_INVALID_ROTATE_m_fZ;
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value29;
    const float value31 = NiQuatTransform_INVALID_SCALE;
    *reinterpret_cast<float*>(arg1 + 0x40) = value31;
    NiBlendAccumTransformInterpolator_AccumArrayItem_ClearValues(value31, value21);
    return arg1;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_AccumArrayItem_ctor

// @f4 0x141c26a80
namespace ns_NiTransformController_dtor {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiTimeController_dtor(void* apThis);

void NiTransformController_dtor(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x48);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	NiTimeController_dtor(apThis);
}
}   // namespace ns_NiTransformController_dtor

// @f4 0x141c26ab0
namespace ns_NiBlendAccumTransformInterpolator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendAccumTransformInterpolator_dtor(void*, int);

void* NiBlendAccumTransformInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBlendAccumTransformInterpolator_dtor(apArg1, apArg2);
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
}   // namespace ns_NiBlendAccumTransformInterpolator_scalar_deleting_dtor

// @f4 0x141c26b10
namespace ns_NiTransformController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiInterpController;

void NiTimeController_dtor(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiTransformControllerMemberRef {
public:
    virtual ~NiTransformControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiTransformController@@); the reference it holds at +0x48
struct NiTransformControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiTransformControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of NiTransformController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTransformControllerDtorView* object, unsigned int flags)
{
    NiTransformControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    NiTimeController_dtor(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiTransformController_scalar_deleting_dtor

// @f4 0x141c26b80
namespace ns_NiBlendAccumTransformInterpolator_AccumArrayItem_ClearValues {
// src: PC_PDB_2019 0x141c26b80 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, SetX and its parameter)
class NiQuaternion
{
public:
    void SetX(float fX) { m_fX = fX; }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PDB 1.10.155 (members, the validity setters, MakeInvalid and their parameters); a part is invalid when its first
// value is -FLT_MAX
class NiQuatTransform
{
public:
    void SetTranslateValid(bool bValid)
    {
        if (!bValid)
            m_kTranslate.x = -FLT_MAX;
    }
    void SetRotateValid(bool bValid)
    {
        if (!bValid)
            m_kRotate.SetX(-FLT_MAX);
    }
    void SetScaleValid(bool bValid)
    {
        if (!bValid)
            m_fScale = -FLT_MAX;
    }
    void MakeInvalid()
    {
        SetTranslateValid(false);
        SetRotateValid(false);
        SetScaleValid(false);
    }

private:
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

// src: PDB 1.10.155 (members, assignment, X / Y / Z / W, Set and their parameters)
class NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        Set(arRhs.X(), arRhs.Y(), arRhs.Z(), arRhs.W());
        return *this;
    }

    float X() const { return v.x; }
    float Y() const { return v.y; }
    float Z() const { return v.z; }
    float W() const { return v.w; }

    void Set(float fX, float fY, float fZ, float fW)
    {
        m_pt[0] = fX;
        m_pt[1] = fY;
        m_pt[2] = fZ;
        m_pt[3] = fW;
    }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (member)
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// NiMatrix3::IDENTITY (src: PDB 1.10.155), a static member the shared map does not name
extern const NiMatrix3 NiMatrix3_IDENTITY;

// src: PDB 1.10.155 (the nested AccumArrayItem: members, ClearValues)
class NiBlendAccumTransformInterpolator
{
public:
    class AccumArrayItem
    {
    public:
        void ClearValues();

    private:
        float m_fLastTime;
        NiQuatTransform m_kLastValue;
        NiQuatTransform m_kDeltaValue;
        uint8_t unknown044[0xC];
        NiMatrix3 m_kRefFrame;
    };
};

// Forgets what was accumulated: no last time, the last and delta transforms invalid, the identity as reference frame.
void NiBlendAccumTransformInterpolator::AccumArrayItem::ClearValues()
{
    m_fLastTime = -FLT_MAX;
    m_kLastValue.MakeInvalid();
    m_kDeltaValue.MakeInvalid();
    m_kRefFrame = NiMatrix3_IDENTITY;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_AccumArrayItem_ClearValues

// @f4 0x141c26c50
namespace ns_NiBlendAccumTransformInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBlendAccumTransformInterpolator_ms_RTTI;

class NiBlendAccumTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendAccumTransformInterpolator::GetRTTI() const
{
    return &NiBlendAccumTransformInterpolator_ms_RTTI;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_GetRTTI

// @f4 0x141c26c60
namespace ns_NiTransformController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiTransformController_ms_RTTI;

class NiTransformController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTransformController::GetRTTI() const
{
    return &NiTransformController_ms_RTTI;
}
}   // namespace ns_NiTransformController_GetRTTI

// @f4 0x141c26c70
namespace ns_NiTransformInterpolator_SetPoseRotate {
extern "C" void NiTransformData_ReplaceRotAnim(void* self, void* a, int32_t b, int32_t c);

// A four-word vector stored at 0x24 and a target pointer at 0x38.  src: reasoned name
struct Target {
    uint8_t pad000[0x24];
    uint32_t x;      // 0x24
    uint32_t y;      // 0x28
    uint32_t z;      // 0x2c
    uint32_t w;      // 0x30
    uint32_t pad34;  // 0x34
    void* target;    // 0x38
};

// Copies the four words and refreshes the target when one is set.  src: reasoned name
void NiTransformInterpolator_SetPoseRotate(Target* self, const uint32_t* words)
{
    self->x = words[0];
    self->y = words[1];
    self->z = words[2];
    self->w = words[3];

    if (self->target != NULL)
        NiTransformData_ReplaceRotAnim(self->target, NULL, 0, 0);
}
}   // namespace ns_NiTransformInterpolator_SetPoseRotate

// @f4 0x141c26ca0
namespace ns_NiTransformInterpolator_SetPoseScale {
uint64_t NiTransformData_ReplaceScaleAnim(uint64_t, uint32_t, uint32_t, uint32_t);

void NiTransformInterpolator_SetPoseScale(uint64_t arg1, float arg2)
{
    *reinterpret_cast<float*>(arg1 + 0x34) = arg2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value2 == 0) {
        return;
    }
    NiTransformData_ReplaceScaleAnim(value2, 0, 0, 0);
    return;
}
}   // namespace ns_NiTransformInterpolator_SetPoseScale

// @f4 0x141c26cc0
namespace ns_NiTransformInterpolator_SetPoseTranslate {
uint64_t NiTransformData_ReplacePosAnim(uint64_t, uint32_t, uint32_t, uint32_t);

uint64_t NiTransformInterpolator_SetPoseTranslate(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value7 == 0) {
        return static_cast<uint64_t>(value5);
    }
    return NiTransformData_ReplacePosAnim(value7, 0, 0, 0);
}
}   // namespace ns_NiTransformInterpolator_SetPoseTranslate

// @f4 0x141c26db0
namespace ns_NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c26dc0
namespace ns_NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c26dd0
namespace ns_NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c26de0
namespace ns_NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c26df0
namespace ns_NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_bool

// @f4 0x142af0cc0
namespace ns_init_NiTransformController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTransformController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTransformController type by name.  src: STRING "NiTransformController"
void init_NiTransformController_ms_RTTI()
{
    NiRTTI_ctor(&NiTransformController_ms_RTTI, "NiTransformController", &NiSingleInterpController_ms_RTTI);
}
}   // namespace ns_init_NiTransformController_ms_RTTI
