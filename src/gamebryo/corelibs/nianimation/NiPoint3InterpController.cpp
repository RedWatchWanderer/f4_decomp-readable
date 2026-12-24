// Functions of gamebryo/corelibs/nianimation/NiPoint3InterpController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c56140
namespace ns_NiPoint3InterpController_CopyMembers {
void NiSingleInterpController_CopyMembers();

void NiPoint3InterpController_CopyMembers(void)
{
    NiSingleInterpController_CopyMembers();
    return;
}
}   // namespace ns_NiPoint3InterpController_CopyMembers

// @f4 0x141c56150
namespace ns_NiPoint3InterpController_LoadBinary {
void NiSingleInterpController_LoadBinary();

void NiPoint3InterpController_LoadBinary(void)
{
    NiSingleInterpController_LoadBinary();
    return;
}
}   // namespace ns_NiPoint3InterpController_LoadBinary

// @f4 0x141c56160
namespace ns_NiPoint3InterpController_LinkObject {
void NiSingleInterpController_LinkObject();

void NiPoint3InterpController_LinkObject(void)
{
    NiSingleInterpController_LinkObject();
    return;
}
}   // namespace ns_NiPoint3InterpController_LinkObject

// @f4 0x141c56170
namespace ns_NiPoint3InterpController_RegisterStreamables {
void NiSingleInterpController_RegisterStreamables();

void NiPoint3InterpController_RegisterStreamables(void)
{
    NiSingleInterpController_RegisterStreamables();
    return;
}
}   // namespace ns_NiPoint3InterpController_RegisterStreamables

// @f4 0x141c56180
namespace ns_NiPoint3InterpController_SaveBinary {
void NiSingleInterpController_SaveBinary();

void NiPoint3InterpController_SaveBinary(void)
{
    NiSingleInterpController_SaveBinary();
    return;
}
}   // namespace ns_NiPoint3InterpController_SaveBinary

// @f4 0x141c56190
namespace ns_NiPoint3InterpController_IsEqual {
void NiSingleInterpController_IsEqual();

void NiPoint3InterpController_IsEqual(void)
{
    NiSingleInterpController_IsEqual();
    return;
}
}   // namespace ns_NiPoint3InterpController_IsEqual

// @f4 0x141c561a0
namespace ns_NiPoint3InterpController_CreatePoseInterpolator {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct NiPoint3 {
    __forceinline NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    __forceinline NiPoint3() {}

    float x;
    float y;
    float z;
};

class PositionedObject {
public:
    PositionedObject* NiPoint3Interpolator_ctor_NiPoint3(NiPoint3 position);
};

__forceinline PositionedObject* NewPositionedObject(const NiPoint3& position) {
    void* memory = GetMemoryManager()->Allocate(0x38, 0, false);
    return memory ? static_cast<PositionedObject*>(memory)->NiPoint3Interpolator_ctor_NiPoint3(position) : 0;
}

class Source {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual NiPoint3 GetPosition() const;

    PositionedObject* NiPoint3InterpController_CreatePoseInterpolator() const;
};

// Creates an object at this source's position.
PositionedObject* Source::NiPoint3InterpController_CreatePoseInterpolator() const {
    NiPoint3 position = GetPosition();
    return NewPositionedObject(position);
}
}   // namespace ns_NiPoint3InterpController_CreatePoseInterpolator

// @f4 0x141c56230
namespace ns_NiPoint3InterpController_SynchronizePoseInterpolator {
// src: PC_PDB_2019 0x141c56230 (function name)
// src: PDB 1.10.155 (class, method, parameter and local names, layouts, virtual slots)

// src: PDB 1.10.155 (members, GetBaseRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (virtual slots 0 to 2, IsKindOf and DynamicCast with their parameters); an object is of a kind
// when its class or one of its bases has that RTTI
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
        {
            if (rtti == pkRTTI)
            {
                return true;
            }
        }
        return false;
    }

    NiObject* DynamicCast(const NiRTTI* pkRTTI) const
    {
        return IsKindOf(pkRTTI) ? const_cast<NiObject*>(this) : 0;
    }

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
        {
            return 0;
        }
        return pkObject->DynamicCast(pkRTTI);
    }
};

// src: PDB 1.10.155 (base)
class NiInterpolator : public NiObject
{
};

// NiPoint3Interpolator::ms_RTTI (src: PDB 1.10.155), a static member the shared map does not name
extern const NiRTTI NiPoint3Interpolator_ms_RTTI;

// src: PDB 1.10.155 (base, SetPoseValue and its parameter)
class NiPoint3Interpolator : public NiInterpolator
{
public:
    void SetPoseValue(NiPoint3 kPoseValue);
};

// src: PDB 1.10.155 (base, slot 64 GetTargetPoint3Value, SynchronizePoseInterpolator and its parameters); the slots this
// function does not call are named by their vtable offsets
class NiPoint3InterpController : public NiObject
{
public:
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void GetTargetPoint3Value(NiPoint3& kValue);

    void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
};

// Sets the pose of the point interpolator pkInterp to the controller's present target value.
void NiPoint3InterpController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex)
{
    NiPoint3Interpolator* point3Interpolator =
        static_cast<NiPoint3Interpolator*>(NiObject::DynamicCast(&NiPoint3Interpolator_ms_RTTI, pkInterp));

    NiPoint3 kValue;
    GetTargetPoint3Value(kValue);
    point3Interpolator->SetPoseValue(kValue);
}
}   // namespace ns_NiPoint3InterpController_SynchronizePoseInterpolator

// @f4 0x141c562e0
namespace ns_NiPoint3InterpController_CreateBlendInterpolator {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Controller
{
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    char data[0x58];
};

Controller* NiBlendPoint3Interpolator_ctor(void* memory, uint8_t flag, float value, uint8_t other);

Controller* NiPoint3InterpController_CreateBlendInterpolator(void* self, void* unused, uint8_t flag, void* unused2, float value, uint8_t other)
{
    void* memory = new Controller;
    if (memory)
        return NiBlendPoint3Interpolator_ctor(memory, flag, value, other);
    return 0;
}
}   // namespace ns_NiPoint3InterpController_CreateBlendInterpolator

// @f4 0x141c56350
namespace ns_NiPoint3InterpController_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPoint3InterpController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPoint3InterpController_ctor();
};
// Base class constructor.
void NiSingleInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPoint3InterpController_ctor()
{
    NiSingleInterpController_ctor(this);
    vftable = NiPoint3InterpController_vftable;
    return this;
}
}   // namespace ns_NiPoint3InterpController_ctor

// @f4 0x141c56380
namespace ns_NiPoint3InterpController_InterpolatorIsCorrectType {
// NiPoint3InterpController_InterpolatorIsCorrectType: calls virtual function 49 of the given object (this object is not used).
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
    virtual void Unk31();  // 188
};

struct Object {
    uint64_t unk00;  // 00

    void NiPoint3InterpController_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiPoint3InterpController_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk31();
}
}   // namespace ns_NiPoint3InterpController_InterpolatorIsCorrectType

// @f4 0x141c56390
namespace ns_NiPoint3InterpController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiInterpController;

void NiTimeController_dtor(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiPoint3InterpControllerMemberRef {
public:
    virtual ~NiPoint3InterpControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiPoint3InterpController@@); the reference it holds at +0x48
struct NiPoint3InterpControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiPoint3InterpControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of NiPoint3InterpController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiPoint3InterpControllerDtorView* object, unsigned int flags)
{
    NiPoint3InterpControllerMemberRef* member = object->member;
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
}   // namespace ns_NiPoint3InterpController_scalar_deleting_dtor

// @f4 0x141c56400
namespace ns_NiPoint3InterpController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPoint3InterpController_ms_RTTI;

class NiPoint3InterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPoint3InterpController::GetRTTI() const
{
    return &NiPoint3InterpController_ms_RTTI;
}
}   // namespace ns_NiPoint3InterpController_GetRTTI

// @f4 0x142af2330
namespace ns_init_NiPoint3InterpController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPoint3InterpController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPoint3InterpController type by name.  src: STRING "NiPoint3InterpController"
void init_NiPoint3InterpController_ms_RTTI()
{
    NiRTTI_ctor(&NiPoint3InterpController_ms_RTTI, "NiPoint3InterpController", &NiSingleInterpController_ms_RTTI);
}
}   // namespace ns_init_NiPoint3InterpController_ms_RTTI
