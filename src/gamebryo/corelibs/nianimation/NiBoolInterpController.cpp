// Functions of gamebryo/corelibs/nianimation/NiBoolInterpController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>
#include "shared/ConstructedObject.h"

// @f4 0x141c55660
namespace ns_NiBoolInterpController_CopyMembers {
// src: PC_PDB_2019 0x141c1f7e0
class NiSingleInterpController
{
public:
    void NiSingleInterpController_CopyMembers(NiSingleInterpController* pkDest, NiCloningProcess& kCloning);
};

class NiBoolInterpController : public NiSingleInterpController
{
public:
    void NiSingleInterpController_CopyMembers(NiBoolInterpController* pkDest, NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141c55660
void NiBoolInterpController::NiSingleInterpController_CopyMembers(NiBoolInterpController* pkDest, NiCloningProcess& kCloning)
{
    NiSingleInterpController::NiSingleInterpController_CopyMembers(pkDest, kCloning);
}
}   // namespace ns_NiBoolInterpController_CopyMembers

// @f4 0x141c55670
namespace ns_NiBoolInterpController_LoadBinary {
// src: PC_PDB_2019 0x141c1f850
class NiSingleInterpController
{
public:
    virtual void NiSingleInterpController_LoadBinary(NiStream& kStream);
};

class NiBoolInterpController : public NiSingleInterpController
{
public:
    virtual void NiSingleInterpController_LoadBinary(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c55670
void NiBoolInterpController::NiSingleInterpController_LoadBinary(NiStream& kStream)
{
    NiSingleInterpController::NiSingleInterpController_LoadBinary(kStream);
}
}   // namespace ns_NiBoolInterpController_LoadBinary

// @f4 0x141c55680
namespace ns_NiBoolInterpController_LinkObject {
// src: PC_PDB_2019 0x141c1f8b0
class NiSingleInterpController
{
public:
    virtual void NiSingleInterpController_LinkObject(NiStream& kStream);
};

class NiBoolInterpController : public NiSingleInterpController
{
public:
    virtual void NiSingleInterpController_LinkObject(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c55680
void NiBoolInterpController::NiSingleInterpController_LinkObject(NiStream& kStream)
{
    NiSingleInterpController::NiSingleInterpController_LinkObject(kStream);
}
}   // namespace ns_NiBoolInterpController_LinkObject

// @f4 0x141c55690
namespace ns_NiBoolInterpController_RegisterStreamables {
// src: PC_PDB_2019 0x141c1f8c0
class NiSingleInterpController
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

class NiBoolInterpController : public NiSingleInterpController
{
public:
    virtual bool RegisterStreamables(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c55690
bool NiBoolInterpController::RegisterStreamables(NiStream& kStream)
{
    return NiSingleInterpController::RegisterStreamables(kStream);
}
}   // namespace ns_NiBoolInterpController_RegisterStreamables

// @f4 0x141c556a0
namespace ns_NiBoolInterpController_SaveBinary {
// src: PC_PDB_2019 0x141c1f910
class NiSingleInterpController
{
public:
    virtual void SaveBinary(NiStream& kStream);
};

class NiBoolInterpController : public NiSingleInterpController
{
public:
    virtual void SaveBinary(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c556a0
void NiBoolInterpController::SaveBinary(NiStream& kStream)
{
    NiSingleInterpController::SaveBinary(kStream);
}
}   // namespace ns_NiBoolInterpController_SaveBinary

// @f4 0x141c556b0
namespace ns_NiBoolInterpController_IsEqual {
// src: PC_PDB_2019 0x141c1f950
class NiSingleInterpController
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

class NiBoolInterpController : public NiSingleInterpController
{
public:
    virtual bool IsEqual(NiObject* pkObject) override;
};

// src: PC_PDB_2019 0x141c556b0
bool NiBoolInterpController::IsEqual(NiObject* pkObject)
{
    return NiSingleInterpController::IsEqual(pkObject);
}
}   // namespace ns_NiBoolInterpController_IsEqual

// @f4 0x141c55730
namespace ns_NiBoolInterpController_SynchronizePoseInterpolator {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
extern uint8_t NiBoolInterpolator_ms_RTTI[];
void NiBoolInterpolator_SetPoseValue(uint64_t, uint64_t);

void NiBoolInterpController_SynchronizePoseInterpolator(int64_t *argument1,int64_t *argument2)

{
  bool value1;
  int64_t value2;
  int64_t *value3;
  uint8_t auStackX_8 [8];

  if (argument2 == (int64_t *)0x0) {
    value3 = (int64_t *)0x0;
  }
  else {
    for (value2 = (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x10)))((uint64_t)(argument2)); value2 != 0;
        value2 = *(int64_t *)(value2 + 8)) {
      if (value2 == reinterpret_cast<uintptr_t>(NiBoolInterpolator_ms_RTTI)) {
        value1 = true;
        goto finish;
      }
    }
    value1 = false;
finish:
    value3 = (int64_t *)0x0;
    if (value1) {
      value3 = argument2;
    }
  }
  (*reinterpret_cast<const StoredCallback2*>((*argument1 + 0x200)))((uint64_t)(argument1), (uint64_t)(auStackX_8));
  NiBoolInterpolator_SetPoseValue((uint64_t)(value3),(uint64_t)(auStackX_8[0]));
  return;
}
}   // namespace ns_NiBoolInterpController_SynchronizePoseInterpolator

// @f4 0x141c557c0
namespace ns_NiBoolInterpController_CreateBlendInterpolator {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void* MemoryManager_Allocate(MemoryManager* pool, int size, int flags, int reserved);
void NiBlendBoolInterpolator_ctor_bool(void* slot, uint8_t flag, float value, uint8_t extra);

void NiBoolInterpController_CreateBlendInterpolator(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* slot = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, 0);
    if (slot != NULL)
        NiBlendBoolInterpolator_ctor_bool(slot, flag, value, extra);
}
}   // namespace ns_NiBoolInterpController_CreateBlendInterpolator

// @f4 0x141c55830
namespace ns_NiBoolInterpController_ctor {
// Base constructor of the object.
void NiSingleInterpController_ctor(ConstructedObject* object);

extern const char NiBoolInterpController_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NiBoolInterpController_ctor(ConstructedObject* object)
{
    NiSingleInterpController_ctor(object);
    object->vtable = &NiBoolInterpController_vftable;
    return object;
}
}   // namespace ns_NiBoolInterpController_ctor

// @f4 0x141c55860
namespace ns_NiBoolInterpController_InterpolatorIsCorrectType {
// NiBoolInterpController_InterpolatorIsCorrectType: calls virtual function 46 of the given object (this object is not used).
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
    virtual void Unk2E();  // 170
};

struct Object {
    uint64_t unk00;  // 00

    void NiBoolInterpController_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiBoolInterpController_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk2E();
}
}   // namespace ns_NiBoolInterpController_InterpolatorIsCorrectType

// @f4 0x141c55870
namespace ns_NiBoolInterpController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiInterpController;

void NiTimeController_dtor(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiBoolInterpControllerMemberRef {
public:
    virtual ~NiBoolInterpControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiBoolInterpController@@); the reference it holds at +0x48
struct NiBoolInterpControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiBoolInterpControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of NiBoolInterpController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiBoolInterpControllerDtorView* object, unsigned int flags)
{
    NiBoolInterpControllerMemberRef* member = object->member;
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
}   // namespace ns_NiBoolInterpController_scalar_deleting_dtor

// @f4 0x141c558e0
namespace ns_NiBoolInterpController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBoolInterpController_ms_RTTI;

class NiBoolInterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBoolInterpController::GetRTTI() const
{
    return &NiBoolInterpController_ms_RTTI;
}
}   // namespace ns_NiBoolInterpController_GetRTTI

// @f4 0x142af22f0
namespace ns_init_NiBoolInterpController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBoolInterpController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolInterpController type by name.  src: STRING "NiBoolInterpController"
void init_NiBoolInterpController_ms_RTTI()
{
    NiRTTI_ctor(&NiBoolInterpController_ms_RTTI, "NiBoolInterpController", &NiSingleInterpController_ms_RTTI);
}
}   // namespace ns_init_NiBoolInterpController_ms_RTTI
