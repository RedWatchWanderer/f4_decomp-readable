// Functions of game/magic/ReferenceEffectControllers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>
#include <float.h>
#include "TESForm.h"

// @f4 0x140c7ce20
namespace ns_ReferenceEffectControllers_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* ReferenceEffectControllers_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_ReferenceEffectControllers_lambda_3763db3e_ctor

// @f4 0x140c7ce40
namespace ns_ReferenceEffectControllers_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool ReferenceEffectControllers_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::ReferenceEffectControllers_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_ReferenceEffectControllers_lambda_3763db3e_operator_call

// @f4 0x140c7ce80
namespace ns_ReferenceEffectControllers_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ReferenceEffectControllers_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_ReferenceEffectControllers_lambda_3917b636_ctor

// @f4 0x140c7ce90
namespace ns_ReferenceEffectControllers_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ReferenceEffectControllers_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ReferenceEffectControllers_lambda_3917b636_operator_call

// @f4 0x140c7cee0
namespace ns_ReferenceEffectControllers_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ReferenceEffectControllers_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ReferenceEffectControllers_lambda_4b841932_operator_call

// @f4 0x140c7cf30
namespace ns_ReferenceEffectController_dtor {
// src: RTTI
class ReferenceEffectController
{
public:
    ReferenceEffectController() {}
    virtual ~ReferenceEffectController();

    void ReferenceEffectController_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void ReferenceEffectController::ReferenceEffectController_dtor()
{
    this->ReferenceEffectController::ReferenceEffectController();
}
}   // namespace ns_ReferenceEffectController_dtor

// @f4 0x140c7cf50
namespace ns_ReferenceEffectController_HandleEvent {
class ReferenceEffectController;

// src: RTTI (slot 1 of ReferenceEffectController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_HandleEvent(ReferenceEffectController* object)
{
}
}   // namespace ns_ReferenceEffectController_HandleEvent

// @f4 0x140c7cf60
namespace ns_ReferenceEffectController_GetElapsedTime {
// Returns a zero value.
float ReferenceEffectController_GetElapsedTime()
{
    return 0.0f;
}
}   // namespace ns_ReferenceEffectController_GetElapsedTime

// @f4 0x140c7cf70
namespace ns_ReferenceEffectController_GetScale {
extern float real_3f800000;

float ReferenceEffectController_GetScale()
{
    return real_3f800000;
}
}   // namespace ns_ReferenceEffectController_GetScale

// @f4 0x140c7cf80
namespace ns_ReferenceEffectController_SwitchAttachedRoot {
class ReferenceEffectController;

// src: RTTI (slot 4 of ReferenceEffectController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_SwitchAttachedRoot(ReferenceEffectController* object)
{
}
}   // namespace ns_ReferenceEffectController_SwitchAttachedRoot

// @f4 0x140c7cf90
namespace ns_ReferenceEffectController_GetSourcePosition {
extern char NiPoint3_ZERO;

class BGSProcedureRangeExecState
{
public:
    const void* ReferenceEffectController_GetSourcePosition() const;
};

const void* BGSProcedureRangeExecState::ReferenceEffectController_GetSourcePosition() const
{
    return &NiPoint3_ZERO;
}
}   // namespace ns_ReferenceEffectController_GetSourcePosition

// @f4 0x140c7cfa0
namespace ns_ReferenceEffectController_GetUseSourcePosition {
class ReferenceEffectController;

bool ReferenceEffectController_GetUseSourcePosition(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetUseSourcePosition

// @f4 0x140c7cfb0
namespace ns_ReferenceEffectController_GetNoInitialFlare {
class ReferenceEffectController;

bool ReferenceEffectController_GetNoInitialFlare(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetNoInitialFlare

// @f4 0x140c7cfc0
namespace ns_ReferenceEffectController_GetEffectPersists {
class ReferenceEffectController;

bool ReferenceEffectController_GetEffectPersists(const ReferenceEffectController*)
{
    return true;
}
}   // namespace ns_ReferenceEffectController_GetEffectPersists

// @f4 0x140c7cfd0
namespace ns_ReferenceEffectController_GetGoryVisuals {
class ReferenceEffectController;

bool ReferenceEffectController_GetGoryVisuals(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetGoryVisuals

// @f4 0x140c7cfe0
namespace ns_ReferenceEffectController_RemoveHitEffect {
class ReferenceEffectController;

// src: RTTI (slot 10 of ReferenceEffectController's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_RemoveHitEffect(ReferenceEffectController* object)
{
}
}   // namespace ns_ReferenceEffectController_RemoveHitEffect

// @f4 0x140c7cff0
namespace ns_ReferenceEffectController_GetAttachRoot {
class Reference
{
public:
    virtual void Unknown000();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0A0();
    virtual void Unknown0A8();
    virtual void Unknown0B0();
    virtual void Unknown0B8();
    virtual void Unknown0C0();
    virtual void Unknown0C8();
    virtual void Unknown0D0();
    virtual void Unknown0D8();
    virtual void Unknown0E0();
    virtual void Unknown0E8();
    virtual void Unknown0F0();
    virtual void Unknown0F8();
    virtual void Unknown100();
    virtual void Unknown108();
    virtual void Unknown110();
    virtual void Unknown118();
    virtual void Unknown120();
    virtual void Unknown128();
    virtual void Unknown130();
    virtual void Unknown138();
    virtual void Unknown140();
    virtual void Unknown148();
    virtual void Unknown150();
    virtual void Unknown158();
    virtual void Unknown160();
    virtual void Unknown168();
    virtual void Unknown170();
    virtual void Unknown178();
    virtual void Unknown180();
    virtual void Unknown188();
    virtual void Unknown190();
    virtual void Unknown198();
    virtual void Unknown1A0();
    virtual void Unknown1A8();
    virtual void Unknown1B0();
    virtual void Unknown1B8();
    virtual void Unknown1C0();
    virtual void Unknown1C8();
    virtual void Unknown1D0();
    virtual void Unknown1D8();
    virtual void Unknown1E0();
    virtual void Unknown1E8();
    virtual void Unknown1F0();
    virtual void Unknown1F8();
    virtual void Unknown200();
    virtual void Unknown208();
    virtual void Unknown210();
    virtual void Unknown218();
    virtual void Unknown220();
    virtual void Unknown228();
    virtual void Unknown230();
    virtual void Unknown238();
    virtual void Unknown240();
    virtual void Unknown248();
    virtual void Unknown250();
    virtual void Unknown258();
    virtual void Unknown260();
    virtual void Unknown268();
    virtual void Unknown270();
    virtual void Unknown278();
    virtual void Unknown280();
    virtual void Unknown288();
    virtual void Unknown290();
    virtual void Unknown298();
    virtual void Unknown2A0();
    virtual void Unknown2A8();
    virtual void Unknown2B0();
    virtual void Unknown2B8();
    virtual void Unknown2C0();
    virtual void Unknown2C8();
    virtual void Unknown2D0();
    virtual void Unknown2D8();
    virtual void Unknown2E0();
    virtual void Unknown2E8();
    virtual void Unknown2F0();
    virtual void Unknown2F8();
    virtual void Unknown300();
    virtual void Unknown308();
    virtual void Unknown310();
    virtual void Unknown318();
    virtual void Unknown320();
    virtual void Unknown328();
    virtual void Unknown330();
    virtual void Unknown338();
    virtual void Unknown340();
    virtual void Unknown348();
    virtual void Unknown350();
    virtual void Unknown358();
    virtual void Unknown360();
    virtual void Unknown368();
    virtual void Unknown370();
    virtual void Unknown378();
    virtual void Unknown380();
    virtual void Unknown388();
    virtual void Unknown390();
    virtual void Unknown398();
    virtual void Unknown3A0();
    virtual void Unknown3A8();
    virtual void Unknown3B0();
    virtual void Unknown3B8();
    virtual void Unknown3C0();
    virtual void Unknown3C8();
    virtual void Unknown3D0();
    virtual void Unknown3D8();
    virtual void Unknown3E0();
    virtual void Unknown3E8();
    virtual void Unknown3F0();
    virtual void Unknown3F8();
    virtual void Unknown400();
    virtual void Unknown408();
    virtual void Unknown410();
    virtual void Unknown418();
    virtual void Unknown420();
    virtual void Unknown428();
    virtual void Unknown430();
    virtual void Unknown438();
    virtual void Unknown440();
    virtual void Unknown448();
    virtual void Unknown450();
    virtual void Unknown458();
    virtual void* Slot460();   // 0x460
};

// src: RTTI (ReferenceEffectController, virtual slot 15)
class ReferenceEffectController
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual Reference* GetTargetReference();   // 0x58

    void* GetAttachRoot();
};

// Forwards to the target reference's slot-140 virtual, or returns null without a target.
void* ReferenceEffectController::GetAttachRoot()
{
    Reference* target = GetTargetReference();
    return target ? target->Slot460() : 0;
}
}   // namespace ns_ReferenceEffectController_GetAttachRoot

// @f4 0x140c7d020
namespace ns_ReferenceEffectController_GetParticleAttachExtent {
// Returns a zero value.
float ReferenceEffectController_GetParticleAttachExtent()
{
    return 0.0f;
}
}   // namespace ns_ReferenceEffectController_GetParticleAttachExtent

// @f4 0x140c7d030
namespace ns_ReferenceEffectController_GetUseParticleAttachExtent {
class ReferenceEffectController;

bool ReferenceEffectController_GetUseParticleAttachExtent(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetUseParticleAttachExtent

// @f4 0x140c7d040
namespace ns_ReferenceEffectController_GetDoParticles {
class ReferenceEffectController;

bool ReferenceEffectController_GetDoParticles(const ReferenceEffectController*)
{
    return true;
}
}   // namespace ns_ReferenceEffectController_GetDoParticles

// @f4 0x140c7d050
namespace ns_ReferenceEffectController_GetParticlesUseLocalSpace {
class ReferenceEffectController;

bool ReferenceEffectController_GetParticlesUseLocalSpace(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetParticlesUseLocalSpace

// @f4 0x140c7d060
namespace ns_ReferenceEffectController_GetUseRootWorldRotate {
class ReferenceEffectController;

bool ReferenceEffectController_GetUseRootWorldRotate(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetUseRootWorldRotate

// @f4 0x140c7d070
namespace ns_ReferenceEffectController_GetIsRootActor {
// Whether the controller's target reference (its virtual at +0x58) is an actor (ACHR).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x12];
    uint8_t formType;   // 1A (ENUM_FORM_ID: 0x41 is kACHR)
};

class Actor;

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    Actor* AsActor();
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// The reference as an actor (ACHR), or null.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : NULL;
}

// src: RTTI (ReferenceEffectController); virtual slots by their vtable offset
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual TESObjectREFR* unknown058();

    bool GetIsRootActor();
};

bool ReferenceEffectController::GetIsRootActor()
{
    TESObjectREFR* reference = unknown058();
    if (reference && reference->AsActor())
        return true;
    return false;
}
}   // namespace ns_ReferenceEffectController_GetIsRootActor

// @f4 0x140c7d0b0
namespace ns_ReferenceEffectController_GetClearWhenCellIsUnloaded {
class ReferenceEffectController;

bool ReferenceEffectController_GetClearWhenCellIsUnloaded(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetClearWhenCellIsUnloaded

// @f4 0x140c7d0c0
namespace ns_ReferenceEffectController_EffectShouldFaceTarget {
class ReferenceEffectController;

bool ReferenceEffectController_EffectShouldFaceTarget(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_EffectShouldFaceTarget

// @f4 0x140c7d0d0
namespace ns_ReferenceEffectController_GetFacingTarget {
class ReferenceEffectController;

int ReferenceEffectController_GetFacingTarget(const ReferenceEffectController*)
{
    return 0;
}
}   // namespace ns_ReferenceEffectController_GetFacingTarget

// @f4 0x140c7d0e0
namespace ns_ReferenceEffectController_GetShaderUseParentCell {
class ReferenceEffectController;

bool ReferenceEffectController_GetShaderUseParentCell(const ReferenceEffectController*)
{
    return true;
}
}   // namespace ns_ReferenceEffectController_GetShaderUseParentCell

// @f4 0x140c7d0f0
namespace ns_ReferenceEffectController_EffectAttachesToCamera {
class ReferenceEffectController;

bool ReferenceEffectController_EffectAttachesToCamera(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_EffectAttachesToCamera

// @f4 0x140c7d100
namespace ns_ReferenceEffectController_EffectRotatesWithCamera {
class ReferenceEffectController;

bool ReferenceEffectController_EffectRotatesWithCamera(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_EffectRotatesWithCamera

// @f4 0x140c7d110
namespace ns_ReferenceEffectController_GetAllowTargetRoot {
class ReferenceEffectController;

bool ReferenceEffectController_GetAllowTargetRoot(const ReferenceEffectController*)
{
    return true;
}
}   // namespace ns_ReferenceEffectController_GetAllowTargetRoot

// @f4 0x140c7d120
namespace ns_ReferenceEffectController_IsReadyForAttach {
class ReferenceEffectController;

bool ReferenceEffectController_IsReadyForAttach(const ReferenceEffectController*)
{
    return true;
}
}   // namespace ns_ReferenceEffectController_IsReadyForAttach

// @f4 0x140c7d130
namespace ns_ReferenceEffectController_SetWindPoint {
class ReferenceEffectController;

// src: RTTI (slot 30 of ReferenceEffectController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_SetWindPoint(ReferenceEffectController* object)
{
}
}   // namespace ns_ReferenceEffectController_SetWindPoint

// @f4 0x140c7d140
namespace ns_ReferenceEffectController_GetWindPoint {
extern char NiPoint3_ZERO;

class BGSProcedureRangeExecState
{
public:
    const void* ReferenceEffectController_GetWindPoint() const;
};

const void* BGSProcedureRangeExecState::ReferenceEffectController_GetWindPoint() const
{
    return &NiPoint3_ZERO;
}
}   // namespace ns_ReferenceEffectController_GetWindPoint

// @f4 0x140c7d150
namespace ns_ReferenceEffectController_GetAllowNo3D {
class ReferenceEffectController;

bool ReferenceEffectController_GetAllowNo3D(const ReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ReferenceEffectController_GetAllowNo3D

// @f4 0x140c7d160
namespace ns_ReferenceEffectController_SaveGame {
class ReferenceEffectController;

// src: RTTI (slot 33 of ReferenceEffectController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_SaveGame(ReferenceEffectController* object)
{
}
}   // namespace ns_ReferenceEffectController_SaveGame

// @f4 0x140c7d170
namespace ns_ReferenceEffectController_LoadGame {
class ReferenceEffectController;

// src: RTTI (slot 34 of ReferenceEffectController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_LoadGame(ReferenceEffectController* object)
{
}
}   // namespace ns_ReferenceEffectController_LoadGame

// @f4 0x140c7d180
namespace ns_OwnedController_GetTargetReference {
class CameraTargetHandle {
public:
    virtual void Reserved();
    virtual void Destroy();
    long referenceCount;
};

struct CameraTarget {
    char base[0x20];
    CameraTargetHandle handle;
};

struct CameraEffectController {
    char base[0x20];
    unsigned int ownerHandle;
};

extern void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(unsigned int* handle, CameraTarget** target);

CameraTarget* OwnedController_GetTargetReference(CameraEffectController* controller)
{
    CameraTarget* target = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&controller->ownerHandle, &target);

    if (target) {
        CameraTargetHandle* handle = &target->handle;
        if (((_InterlockedExchangeAdd(&handle->referenceCount, -1) - 1) & 0x3ff) == 0)
            handle->Destroy();
    }

    return target;
}
}   // namespace ns_OwnedController_GetTargetReference

// @f4 0x140c7d1d0
namespace ns_OwnedController_GetHitEffectArt {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* OwnedController_GetHitEffectArt(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_OwnedController_GetHitEffectArt

// @f4 0x140c7d1e0
namespace ns_OwnedController_GetHitEffectShader {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* OwnedController_GetHitEffectShader(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_OwnedController_GetHitEffectShader

// @f4 0x140c7d1f0
namespace ns_OwnedController_EffectShouldFaceTarget {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool OwnedController_EffectShouldFaceTarget(char* arg0)
{
    uint32_t value1 = BSUntypedPointerHandle_21_5_hNull;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x24));
    bool value3 = value2 != value1;
    return value3;
}
}   // namespace ns_OwnedController_EffectShouldFaceTarget

// @f4 0x140c7d210
namespace ns_OwnedController_GetFacingTarget {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, void** out);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

extern "C" void* OwnedController_GetFacingTarget(void* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(reinterpret_cast<uint8_t*>(self) + 0x24, &result);
    if (result != nullptr) {
        RefCounted* obj = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3FF) {
        } else {
            void** vt = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(RefCounted*)>(vt[1])(obj);
        }
        result = *reinterpret_cast<void**>(&result);
    }
    return result;
}
}   // namespace ns_OwnedController_GetFacingTarget

// @f4 0x140c7d260
namespace ns_OwnedController_GetManagerHandlesSaveLoad {
class OwnedController;

bool OwnedController_GetManagerHandlesSaveLoad(const OwnedController*)
{
    return true;
}
}   // namespace ns_OwnedController_GetManagerHandlesSaveLoad

// @f4 0x140c7d270
namespace ns_OwnedController_GetAttachRoot {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* OwnedController_GetAttachRoot(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 == 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* result3 = (*reinterpret_cast<char* (***)(char*)>(arg0))[11](arg0);
        if (result3 != 0) {
            char* value4 = *reinterpret_cast<char**>(result3);
            return (*reinterpret_cast<char* (***)(char*)>(result3))[140](result3);
        }
        return result3;
    }
    return value1;
}
}   // namespace ns_OwnedController_GetAttachRoot

// @f4 0x140c7d3a0
namespace ns_OwnedController_LoadGame {
// src: RTTI
class TESEffectShader : public TESForm
{
public:
    virtual ~TESEffectShader();
};

// src: RTTI
class BGSArtObject : public TESForm
{
public:
    virtual ~BGSArtObject();
};

struct Reader;

void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(Reader* reader, void* value);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct EffectData
{
    uint8_t          unk00[8];
    TESEffectShader* effectShader;
    BGSArtObject*    artObject;
    uint32_t         unk18;
    uint32_t         unk1c;
    uint32_t         unk20;
    uint32_t         unk24;
};

void OwnedController_LoadGame(EffectData* data, Reader* reader)
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(reader, &data->unk20);

    data->effectShader = dynamic_cast<TESEffectShader*>(ReadForm(reader));
    data->artObject = dynamic_cast<BGSArtObject*>(ReadForm(reader));

    return BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(reader, &data->unk24);
}
}   // namespace ns_OwnedController_LoadGame

// @f4 0x140c7d550
namespace ns_OwnedController_SetTargetReference {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* result);

void OwnedController_SetTargetReference(Object* object, const Source* source)
{
    uint32_t field;
    if (source && (source->unknown028 & 0x3ff) == 0)
        field = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&field);
    object->unknown020 = field;
}
}   // namespace ns_OwnedController_SetTargetReference

// @f4 0x140c7d5a0
namespace ns_OwnedCameraEffectController_ctor {
struct BGSArtObject;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct RefCountedObject {
    void* vtable;
    volatile long refCount;
    uint8_t pad10[0x18];
    uint8_t pad28[4];
    uint32_t flags;
};

extern RefCountedObject* Main_spWeatherRoot;
extern RefCountedObject* pPlayer_2;

struct BSPointerHandle {
    uint32_t handle;
};

extern "C" BSPointerHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(BSPointerHandle* result, void* object);

extern void* OwnedController_vftable;
extern void* OwnedCameraEffectController_vftable;

class OwnedController {
public:
    void* vtable;
    uint64_t unk08;
    BGSArtObject* art;
    RefCountedObject* refObject;
    uint64_t handles;
    uint8_t unk28;
};

class OwnedCameraEffectController : public OwnedController {
public:
    OwnedCameraEffectController(BGSArtObject* apArt, bool abInheritRotation);

    bool bInheritRotation;
};

extern "C" void OwnedController_UpdateAttachRootOverride(OwnedController* controller);

// src: PC_PDB_2019 0x140c7d5a0
OwnedCameraEffectController::OwnedCameraEffectController(BGSArtObject* apArt, bool abInheritRotation)
{
    OwnedController* base = this;
    RefCountedObject* ref = Main_spWeatherRoot;
    RefCountedObject* attachRoot = pPlayer_2;
    uint8_t inherit = abInheritRotation;

    base->vtable = &OwnedController_vftable;
    base->art = apArt;
    (&base->unk08)[0] = 0;
    base->refObject = ref;
    if (ref)
        _InterlockedIncrement(&ref->refCount);
    base->handles = 0;

    BSPointerHandle created;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&created, 0);
    *(uint32_t*)((uint8_t*)base + 0x24) = created.handle;

    uint32_t value;
    if (attachRoot && !(attachRoot->flags & 0x3ff))
        value = BSUntypedPointerHandle_21_5_hNull;
    else {
        BSPointerHandle attachHandle;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&attachHandle, attachRoot);
        value = attachHandle.handle;
    }

    *(uint32_t*)((uint8_t*)base + 0x20) = value;
    OwnedController_UpdateAttachRootOverride(base);
    base->vtable = &OwnedCameraEffectController_vftable;
    *(uint8_t*)((uint8_t*)base + 0x28) = inherit;
}
}   // namespace ns_OwnedCameraEffectController_ctor

// @f4 0x140c7d660
namespace ns_OwnedCameraEffectController_EffectAttachesToCamera {
class OwnedCameraEffectController;

bool OwnedCameraEffectController_EffectAttachesToCamera(const OwnedCameraEffectController*)
{
    return true;
}
}   // namespace ns_OwnedCameraEffectController_EffectAttachesToCamera

// @f4 0x140c7d670
namespace ns_OwnedCameraEffectController_EffectRotatesWithCamera {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int OwnedCameraEffectController_EffectRotatesWithCamera(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_OwnedCameraEffectController_EffectRotatesWithCamera

// @f4 0x140c7d680
namespace ns_OwnedCameraEffectController_GetClearWhenCellIsUnloaded {
class OwnedCameraEffectController;

bool OwnedCameraEffectController_GetClearWhenCellIsUnloaded(const OwnedCameraEffectController*)
{
    return true;
}
}   // namespace ns_OwnedCameraEffectController_GetClearWhenCellIsUnloaded

// @f4 0x140c7d690
namespace ns_OwnedCameraEffectController_SaveGame {
struct CameraEffectSaveBuffer {
    char base[8];
    unsigned char* data;
    unsigned int capacity;
    unsigned int used;
};

struct OwnedCameraEffect {
    char base[0x28];
    unsigned char state;
};

extern void BGSSaveGameBuffer_ExpandBuffer(CameraEffectSaveBuffer*, unsigned int);
extern void OwnedController_SaveGame(OwnedCameraEffect*, CameraEffectSaveBuffer*);

void OwnedCameraEffectController_SaveGame(OwnedCameraEffect* effect, CameraEffectSaveBuffer* buffer)
{
    const unsigned char state = effect->state;
    const unsigned int next = buffer->used + 1;
    if (next > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, next);

    buffer->data[buffer->used] = state;
    buffer->used = next;
    OwnedController_SaveGame(effect, buffer);
}
}   // namespace ns_OwnedCameraEffectController_SaveGame

// @f4 0x140c7d700
namespace ns_OwnedCameraEffectController_LoadGame {
void BGSLoadGameBuffer_LoadDataEndian(char*, char*, uint32_t, uint32_t);
void OwnedController_LoadGame(char*, char*);
extern char* Main_spWeatherRoot;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void OwnedCameraEffectController_LoadGame(char* arg0, char* arg1)
{
    BGSLoadGameBuffer_LoadDataEndian(arg1, (arg0 + 0x28), 1, 1);
    OwnedController_LoadGame(arg0, arg1);
    char* value3 = Main_spWeatherRoot;
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value4 != value3) {
        if (value3 != 0) {
            long value5 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
        *reinterpret_cast<char**>((arg0 + 0x18)) = value3;
        if (value4 != 0) {
            long value6 = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
            if (value6 == 0) {
                char* value7 = *reinterpret_cast<char**>(value4);
                (*reinterpret_cast<void (***)(char*)>(value4))[1](value4);
            }
        }
    }
}
}   // namespace ns_OwnedCameraEffectController_LoadGame

// @f4 0x140c7d770
namespace ns_ActiveEffectReferenceEffectController_dtor {
// src: RTTI
class ReferenceEffectController
{
public:
    ReferenceEffectController() {}
    virtual ~ReferenceEffectController();

    void ActiveEffectReferenceEffectController_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void ReferenceEffectController::ActiveEffectReferenceEffectController_dtor()
{
    this->ReferenceEffectController::ReferenceEffectController();
}
}   // namespace ns_ActiveEffectReferenceEffectController_dtor

// @f4 0x140c7d790
namespace ns_ActiveEffectReferenceEffectController_SetTarget {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object with flag bits at +0x28.  src: reasoned name
struct Target {
    char unknown000[0x28];
    uint32_t flags;
};

extern Handle BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(Handle* handle, Target* target);

// An object holding a handle at +0x1c.  src: reasoned name
struct HandleHolder {
    char unknown000[0x1c];
    Handle handle;

    void ActiveEffectReferenceEffectController_SetTarget(Target* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void HandleHolder::ActiveEffectReferenceEffectController_SetTarget(Target* target)
{
    HandleHolder* self = this;
    if (target && !(target->flags & 0x3ff)) {
        self->handle = BSUntypedPointerHandle_21_5_hNull;
    } else {
        Handle made;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&made, target);
        self->handle = made;
    }
}
}   // namespace ns_ActiveEffectReferenceEffectController_SetTarget

// @f4 0x140c7d7e0
namespace ns_ActiveEffectReferenceEffectController_HandleEvent {
// ActiveEffectReferenceEffectController_HandleEvent: calls virtual function 16 of the object held at +0x08.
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
    virtual void Unk10();  // 80
};

struct Object {
    uint64_t unk00;  // 00
    Inner* inner;  // 08

    void ActiveEffectReferenceEffectController_HandleEvent();
};

void Object::ActiveEffectReferenceEffectController_HandleEvent()
{
    inner->Unk10();
}
}   // namespace ns_ActiveEffectReferenceEffectController_HandleEvent

// @f4 0x140c7d800
namespace ns_ActiveEffectReferenceEffectController_GetElapsedTime {
struct Inner
{
    uint8_t unk00[0x78];
    float value; // 0x78
};

struct Object
{
    float ActiveEffectReferenceEffectController_GetElapsedTime() const;

    uint8_t unk00[0x8];
    Inner* inner; // 0x08
};

// Returns the inner object's value.
float Object::ActiveEffectReferenceEffectController_GetElapsedTime() const
{
    return inner->value;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetElapsedTime

// @f4 0x140c7d810
namespace ns_ActiveEffectReferenceEffectController_GetScale {
uint64_t ActiveEffect_QEffectSetting(uint64_t);
uint64_t EffectSetting_IsHitEffectArtScaleOverridden(uint64_t);

extern float real_3f800000;

float ActiveEffectReferenceEffectController_GetScale(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x84);
    if (!((static_cast<uint8_t>((value2 >> 12)) & 1) == 0)) {
        const uint64_t callResult1 = ActiveEffect_QEffectSetting(value1);
        const uint64_t callResult2 = EffectSetting_IsHitEffectArtScaleOverridden(callResult1);
        if (!(static_cast<uint8_t>(callResult2) != 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t callResult3 = ActiveEffect_QEffectSetting(value5);
            const float value7 = *reinterpret_cast<const float*>(callResult3 + 0x128);
            return value7;
        }
        const float value5 = real_3f800000;
        return value5;
    }
    const float value3 = real_3f800000;
    return value3;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetScale

// @f4 0x140c7d870
namespace ns_ActiveEffectReferenceEffectController_SwitchAttachedRoot {
// ActiveEffectReferenceEffectController_SwitchAttachedRoot: calls virtual function 17 of the object held at +0x08.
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
    virtual void Unk11();  // 88
};

struct Object {
    uint64_t unk00;  // 00
    Inner* inner;  // 08

    void ActiveEffectReferenceEffectController_SwitchAttachedRoot();
};

void Object::ActiveEffectReferenceEffectController_SwitchAttachedRoot()
{
    inner->Unk11();
}
}   // namespace ns_ActiveEffectReferenceEffectController_SwitchAttachedRoot

// @f4 0x140c7d890
namespace ns_ActiveEffectReferenceEffectController_GetSourcePosition {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ActiveEffectReferenceEffectController_GetSourcePosition(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x40));
    return (value2 + 0xA0);
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetSourcePosition

// @f4 0x140c7d8b0
namespace ns_ActiveEffectReferenceEffectController_GetUseSourcePosition {
class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;           // 0x1A
};

class Actor
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual uint32_t GetState();       // 0x348
};

class ActiveEffect
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual TESForm* GetBaseObject();   // 0x20

    bool ActiveEffect_IsCaster(TESForm* form);

    char pad08[0x40 - 0x8];
    void* data;                 // 0x40
    Actor* target;    // 0x48
};

// src: RTTI (class name)
class ActiveEffectReferenceEffectController
{
public:
    bool GetUseSourcePosition();

    void* vtable;                       // 0x00
    ActiveEffect* effect;     // 0x08
};

// Virtual slot 6: the effect is active for its (form type 0x41) base object, its target is in state 2 and it has data.
bool ActiveEffectReferenceEffectController::GetUseSourcePosition()
{
    TESForm* form = effect->GetBaseObject();
    TESForm* typed = 0;
    if (form && form->formType == 0x41)
        typed = form;
    if (effect->ActiveEffect_IsCaster(typed) && effect->target->GetState() == 2 && effect->data)
        return true;
    return false;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetUseSourcePosition

// @f4 0x140c7d920
namespace ns_ActiveEffectReferenceEffectController_GetNoInitialFlare {
// Bit 4 of the owning active effect's flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect); the flags field is named in our own words, with a bit test of our own
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (ReferenceEffectController)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

// src: RTTI (ActiveEffectReferenceEffectController); the owner field is named in our own words
class ActiveEffectReferenceEffectController : public ReferenceEffectController
{
public:
    bool GetNoInitialFlare();

    ActiveEffect* effect;   // 008
};

bool ActiveEffectReferenceEffectController::GetNoInitialFlare()
{
    return effect->IsFlagSet(4);
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetNoInitialFlare

// @f4 0x140c7d940
namespace ns_ActiveEffectReferenceEffectController_GetEffectPersists {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* ActiveEffect_QEffectSetting(unsigned __int64);

unsigned int ActiveEffectReferenceEffectController_GetEffectPersists(Object* apThis)
{
	Result0* r0 = ActiveEffect_QEffectSetting(apThis->u8);
	return (r0->u70 >> 0xc) & 1;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetEffectPersists

// @f4 0x140c7d970
namespace ns_ActiveEffectReferenceEffectController_GetGoryVisuals {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* ActiveEffect_QEffectSetting(unsigned __int64);

unsigned int ActiveEffectReferenceEffectController_GetGoryVisuals(Object* apThis)
{
	Result0* r0 = ActiveEffect_QEffectSetting(apThis->u8);
	return (r0->u70 >> 0xe) & 1;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetGoryVisuals

// @f4 0x140c7d9a0
namespace ns_ActiveEffectReferenceEffectController_RemoveHitEffect {
void BSSimpleList_ReferenceEffect_Remove(char*, uint64_t*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActiveEffectReferenceEffectController_RemoveHitEffect(char* arg0, uint64_t arg1)
{
    uint64_t out1;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1 = arg1;
    char* value2 = *reinterpret_cast<char**>((value1 + 0x68));
    if (value2 != 0) {
        BSSimpleList_ReferenceEffect_Remove(value2, &out1, 0, 0);
    }
}
}   // namespace ns_ActiveEffectReferenceEffectController_RemoveHitEffect

// @f4 0x140c7d9e0
namespace ns_ActiveEffectReferenceEffectController_GetTargetReference {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, void** out);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

extern "C" void* ActiveEffectReferenceEffectController_GetTargetReference(void* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(static_cast<uint8_t*>(self) + 0x1c, &result);
    if (result != nullptr) {
        RefCounted* obj = reinterpret_cast<RefCounted*>(static_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3ff) {
        } else {
            void** vt = static_cast<void**>(obj->vtable);
            typedef void (*Fn)(void*);
            Fn fn = reinterpret_cast<Fn>(vt[1]);
            fn(obj);
        }
    }
    return result;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetTargetReference

// @f4 0x140c7da30
namespace ns_ActiveEffectReferenceEffectController_GetHitEffectArt {
// The hit effect art: none when flag bit 2 is set, otherwise the base effect's art, chosen with flag bit 12.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSArtObject)
class BGSArtObject;

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    BGSArtObject* GetHitEffectArt(bool option) const;   // the effect's art for a reference
};

// A bit of a flag word.
inline bool IsBitSet(uint32_t flags, uint32_t bit)
{
    return static_cast<bool>((flags >> bit) & 1);
}

// src: RTTI (ActiveEffect); the flags field is named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* ActiveEffect_QEffectSetting() const;   // the effect's base object

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (ReferenceEffectController)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

// src: RTTI (ActiveEffectReferenceEffectController); the owner field is named in our own words
class ActiveEffectReferenceEffectController : public ReferenceEffectController
{
public:
    BGSArtObject* GetHitEffectArt();

    ActiveEffect* effect;   // 008
};

BGSArtObject* ActiveEffectReferenceEffectController::GetHitEffectArt()
{
    ActiveEffect* owner = effect;
    uint32_t flags = owner->flags;
    if (!IsBitSet(flags, 2))
        return owner->ActiveEffect_QEffectSetting()->GetHitEffectArt(IsBitSet(flags, 12));
    return NULL;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetHitEffectArt

// @f4 0x140c7da80
namespace ns_ActiveEffectReferenceEffectController_GetHitEffectShader {
// The hit effect shader: none when flag bit 1 is set, otherwise the base effect's shader, chosen with flag bit 12.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESEffectShader)
class TESEffectShader;

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    TESEffectShader* GetEffectShader(bool option) const;   // the effect's shader for a reference
};

// A bit of a flag word.
inline bool IsBitSet(uint32_t flags, uint32_t bit)
{
    return static_cast<bool>((flags >> bit) & 1);
}

// src: RTTI (ActiveEffect); the flags field is named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* ActiveEffect_QEffectSetting() const;   // the effect's base object

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (ReferenceEffectController)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

// src: RTTI (ActiveEffectReferenceEffectController); the owner field is named in our own words
class ActiveEffectReferenceEffectController : public ReferenceEffectController
{
public:
    TESEffectShader* GetHitEffectShader();

    ActiveEffect* effect;   // 008
};

TESEffectShader* ActiveEffectReferenceEffectController::GetHitEffectShader()
{
    ActiveEffect* owner = effect;
    uint32_t flags = owner->flags;
    if (!IsBitSet(flags, 1))
        return owner->ActiveEffect_QEffectSetting()->GetEffectShader(IsBitSet(flags, 12));
    return NULL;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetHitEffectShader

// @f4 0x140c7dad0
namespace ns_ActiveEffectReferenceEffectController_GetManagerHandlesSaveLoad {
class ActiveEffectReferenceEffectController;

bool ActiveEffectReferenceEffectController_GetManagerHandlesSaveLoad(const ActiveEffectReferenceEffectController*)
{
    return false;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetManagerHandlesSaveLoad

// @f4 0x140c7dae0
namespace ns_ActiveEffectReferenceEffectController_EffectShouldFaceTarget {
struct ActiveEffectReferenceEffectController;
struct Entry;
struct Node;

struct ActiveEffectReferenceEffectController
{
    bool EffectShouldFaceTarget();

    uint8_t unknown000[0x8];
    void* unknown008;
};

struct Entry
{
    uint8_t unknown000[0x138];
    Node* unknown138;
};

struct Node
{
    uint8_t unknown000[0x30];
    uint8_t unknown030;
};

Entry* ActiveEffect_QEffectSetting(void*);  // ActiveEffect::QEffectSetting (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, class names)
bool ActiveEffectReferenceEffectController::EffectShouldFaceTarget()
{
    Entry* entry;

    if (this->unknown008 != NULL)
    {
        entry = ActiveEffect_QEffectSetting(this->unknown008);
        if (entry != NULL)
        {
            entry = ActiveEffect_QEffectSetting(this->unknown008);
            if (entry->unknown138 != 0)
            {
                entry = ActiveEffect_QEffectSetting(this->unknown008);
                if ((entry->unknown138->unknown030 & 1) != 0)
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_ActiveEffectReferenceEffectController_EffectShouldFaceTarget

// @f4 0x140c7db40
namespace ns_ActiveEffectReferenceEffectController_GetFacingTarget {
class ActiveEffectReferenceEffectController;

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class EffectHandleRefObject {
public:
    virtual ~EffectHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct EffectTargetReference {
    uint8_t unk00[0x20];
    EffectHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct EffectTargetPointer {
    EffectTargetReference* object;

    // src: modding community (the reference's handle reference released without clearing the pointer)
    void Release()
    {
        if (object) {
            EffectHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct EffectRefHandle {
    uint32_t value;

    EffectRefHandle(uint32_t handle) : value(handle) {}
    EffectRefHandle(const EffectRefHandle& other) : value(other.value) {}
};

// src: reasoned layout from this function: the active effect, its target's handle at +0x38
struct ControllerActiveEffectView {
    uint8_t unk00[0x38];
    uint32_t targetHandle;  // 38
};

// src: RTTI (.?AVActiveEffectReferenceEffectController@@); fields from this function
struct ActiveEffectControllerView {
    void* vtable;
    ControllerActiveEffectView* effect;  // 08
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the null reference handle
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const EffectRefHandle& handle, EffectTargetPointer& reference) throw();  // looks the handle up (modding community: LookupREFRByHandle)

// src: RTTI (slot 24 of ActiveEffectReferenceEffectController's vtable); the function's name is not known. Returns
// the reference the effect is on, looked up from the effect's target handle (the null handle without an effect).
EffectTargetReference* ActiveEffectReferenceEffectController_GetFacingTarget(ActiveEffectControllerView* controller)
{
    EffectRefHandle handle = controller->effect ? EffectRefHandle(controller->effect->targetHandle) : EffectRefHandle(BSUntypedPointerHandle_21_5_hNull);
    EffectTargetPointer reference;
    reference.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, reference);
    reference.Release();
    return reference.object;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetFacingTarget

// @f4 0x140c7dbc0
namespace ns_ActiveEffectReferenceEffectController_SetWindPoint {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void ActiveEffectReferenceEffectController_SetWindPoint(TargetStruct* dest, SourceStruct* src)
{
    dest->unk10 = src->unk00;
    dest->unk14 = src->unk04;
    dest->unk18 = src->unk08;
}
}   // namespace ns_ActiveEffectReferenceEffectController_SetWindPoint

// @f4 0x140c7dbe0
namespace ns_ActiveEffectReferenceEffectController_GetWindPoint {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* ActiveEffectReferenceEffectController_GetWindPoint(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetWindPoint

// @f4 0x140c7dbf0
namespace ns_ActiveEffectReferenceEffectController_GetAllowNo3D {
class NiAVObject;
class TESObjectREFR
{
public:
    virtual void vfn000() {} virtual void vfn001() {} virtual void vfn002() {} virtual void vfn003() {}
    virtual void vfn004() {} virtual void vfn005() {} virtual void vfn006() {} virtual void vfn007() {}
    virtual void vfn008() {} virtual void vfn009() {} virtual void vfn010() {} virtual void vfn011() {}
    virtual void vfn012() {} virtual void vfn013() {} virtual void vfn014() {} virtual void vfn015() {}
    virtual void vfn016() {} virtual void vfn017() {} virtual void vfn018() {} virtual void vfn019() {}
    virtual void vfn020() {} virtual void vfn021() {} virtual void vfn022() {} virtual void vfn023() {}
    virtual void vfn024() {} virtual void vfn025() {} virtual void vfn026() {} virtual void vfn027() {}
    virtual void vfn028() {} virtual void vfn029() {} virtual void vfn030() {} virtual void vfn031() {}
    virtual void vfn032() {} virtual void vfn033() {} virtual void vfn034() {} virtual void vfn035() {}
    virtual void vfn036() {} virtual void vfn037() {} virtual void vfn038() {} virtual void vfn039() {}
    virtual void vfn040() {} virtual void vfn041() {} virtual void vfn042() {} virtual void vfn043() {}
    virtual void vfn044() {} virtual void vfn045() {} virtual void vfn046() {} virtual void vfn047() {}
    virtual void vfn048() {} virtual void vfn049() {} virtual void vfn050() {} virtual void vfn051() {}
    virtual void vfn052() {} virtual void vfn053() {} virtual void vfn054() {} virtual void vfn055() {}
    virtual void vfn056() {} virtual void vfn057() {} virtual void vfn058() {} virtual void vfn059() {}
    virtual void vfn060() {} virtual void vfn061() {} virtual void vfn062() {} virtual void vfn063() {}
    virtual void vfn064() {} virtual void vfn065() {} virtual void vfn066() {} virtual void vfn067() {}
    virtual void vfn068() {} virtual void vfn069() {} virtual void vfn070() {} virtual void vfn071() {}
    virtual void vfn072() {} virtual void vfn073() {} virtual void vfn074() {} virtual void vfn075() {}
    virtual void vfn076() {} virtual void vfn077() {} virtual void vfn078() {} virtual void vfn079() {}
    virtual void vfn080() {} virtual void vfn081() {} virtual void vfn082() {} virtual void vfn083() {}
    virtual void vfn084() {} virtual void vfn085() {} virtual void vfn086() {} virtual void vfn087() {}
    virtual void vfn088() {} virtual void vfn089() {} virtual void vfn090() {} virtual void vfn091() {}
    virtual void vfn092() {} virtual void vfn093() {} virtual void vfn094() {} virtual void vfn095() {}
    virtual void vfn096() {} virtual void vfn097() {} virtual void vfn098() {} virtual void vfn099() {}
    virtual void vfn100() {} virtual void vfn101() {} virtual void vfn102() {} virtual void vfn103() {}
    virtual void vfn104() {} virtual void vfn105() {} virtual void vfn106() {} virtual void vfn107() {}
    virtual void vfn108() {} virtual void vfn109() {} virtual void vfn110() {} virtual void vfn111() {}
    virtual void vfn112() {} virtual void vfn113() {} virtual void vfn114() {} virtual void vfn115() {}
    virtual void vfn116() {} virtual void vfn117() {} virtual void vfn118() {} virtual void vfn119() {}
    virtual void vfn120() {} virtual void vfn121() {} virtual void vfn122() {} virtual void vfn123() {}
    virtual void vfn124() {} virtual void vfn125() {} virtual void vfn126() {} virtual void vfn127() {}
    virtual void vfn128() {} virtual void vfn129() {} virtual void vfn130() {} virtual void vfn131() {}
    virtual void vfn132() {} virtual void vfn133() {} virtual void vfn134() {} virtual void vfn135() {}
    virtual void vfn136() {} virtual void vfn137() {} virtual void vfn138() {} virtual void vfn139() {}
    virtual NiAVObject* Get3D() const;
};

class MagicTarget
{
public:
    struct AddTargetData;
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& data);
    virtual TESObjectREFR* GetTargetStatsObject();
};

class ActiveEffect
{
public:
    MagicTarget* GetTarget() const { return target; }

private:
    char pad[0x58];
    MagicTarget* target;
};

class ActiveEffectReferenceEffectController
{
public:
    virtual bool GetAllowNo3D() const;

private:
    ActiveEffect* effect;
};

// src: PC_PDB_2019 0x140c7dbf0
bool ActiveEffectReferenceEffectController::GetAllowNo3D() const
{
    if (effect && effect->GetTarget())
    {
        TESObjectREFR* target = effect->GetTarget()->GetTargetStatsObject();
        if (!target)
            return false;
        if (target->Get3D())
            return true;
    }
    return false;
}
}   // namespace ns_ActiveEffectReferenceEffectController_GetAllowNo3D

// @f4 0x140c7dcb0
namespace ns_ActiveEffectReferenceEffectController_LoadGame {
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* arg, uint32_t* handle);

// src: RTTI (ActiveEffectReferenceEffectController, virtual function slot 34)
struct ActiveEffectReferenceEffectController {
    virtual void LoadGame(void* arg);

    uint8_t pad08[0x14];
    uint32_t targetHandle;
};

// Passes the argument and this controller's reference handle on to the shared handler.
void ActiveEffectReferenceEffectController::LoadGame(void* arg)
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(arg, &targetHandle);
}
}   // namespace ns_ActiveEffectReferenceEffectController_LoadGame

// @f4 0x140c7dcd0
namespace ns_WeaponEnchantmentController_ctor {
struct Inner
{
    char pad00[0x20];
    void* field20;          // 0x20
    void* field28;          // 0x28
};

struct Object
{
    char pad00[0xb0];
    void* fieldB0;          // 0xb0
    char padb8[0x130 - 0xb8];
    void* field130;         // 0x130
    char pad138[8];
    Inner* inner; // 0x140
};

class Actor
{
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
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v6a();
    virtual void v6b();
    virtual void v6c();
    virtual void v6d();
    virtual void v6e();
    virtual void v6f();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v7a();
    virtual void v7b();
    virtual void v7c();
    virtual void v7d();
    virtual void v7e();
    virtual void v7f();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v8a();
    virtual void v8b();
    virtual void v8c();
    virtual void v8d();
    virtual bool IsPlayer();    // 0x470
};

Object* MagicItem_GetAVEffect(void* handle) throw();

extern Actor* TESObjectREFR_pPlayerRefr;

class WeaponEnchantmentController
{
public:
    WeaponEnchantmentController(void* owner, Actor* actor, void* handle);
    virtual ~WeaponEnchantmentController();

    void* owner;            // 0x08
    Actor* actor; // 0x10
    void* value18;          // 0x18
    void* value20;          // 0x20
    void* value28;          // 0x28
    void* value30;          // 0x30
    bool flag38;            // 0x38
};

WeaponEnchantmentController::WeaponEnchantmentController(void* ownerArg, Actor* actorArg, void* handle)
    : owner(ownerArg), actor(actorArg), value28(0), value30(0)
{
    Object* object = MagicItem_GetAVEffect(handle);
    value18 = object ? (object->inner ? object->inner->field28 : object->fieldB0) : 0;
    value20 = object ? (object->inner ? object->inner->field20 : object->field130) : 0;
    flag38 = actorArg && actorArg == TESObjectREFR_pPlayerRefr && actorArg->IsPlayer();
}
}   // namespace ns_WeaponEnchantmentController_ctor

// @f4 0x140c7ddc0
namespace ns_WeaponEnchantmentController_GetTargetReference {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* WeaponEnchantmentController_GetTargetReference(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_WeaponEnchantmentController_GetTargetReference

// @f4 0x140c7ddd0
namespace ns_WeaponEnchantmentController_GetHitEffectArt {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* WeaponEnchantmentController_GetHitEffectArt(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_WeaponEnchantmentController_GetHitEffectArt

// @f4 0x140c7dde0
namespace ns_WeaponEnchantmentController_GetHitEffectShader {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* WeaponEnchantmentController_GetHitEffectShader(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_WeaponEnchantmentController_GetHitEffectShader

// @f4 0x140c7ddf0
namespace ns_WeaponEnchantmentController_GetManagerHandlesSaveLoad {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetManagerHandlesSaveLoad(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace ns_WeaponEnchantmentController_GetManagerHandlesSaveLoad

// @f4 0x140c7de00
namespace ns_WeaponEnchantmentController_GetAttachRoot {
// src: PC_PDB_2019 0x140c7de00
// WeaponEnchantmentController::GetAttachRoot -- virtual function slot 15.

class TESObjectWEAP;
class BGSEquipSlot;
class NiAVObject;

namespace MagicSystem { enum CastingSource { kCastingSource_Default = 0 }; }

class BGSEquipIndex { public: unsigned int value; };

class RefObj {
public:
    void** vptr;
    volatile long refCount;
};

template <class T> class BGSObjectInstanceT {
public:
    T*       ptr;      // +0x00
    RefObj*  refObj;   // +0x08
    ~BGSObjectInstanceT()
    {
        RefObj* r = refObj;
        if (r && _InterlockedDecrement(&r->refCount) == 0)
            ((void (*)(RefObj*, unsigned int))r->vptr[0])(r, 1);
    }
    operator T*() const { return ptr; }
};

class TESObjectREFR {
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* slot) const;
};

class Actor : public TESObjectREFR {
public:
    const BGSEquipSlot* GetMagicEquipSlot(MagicSystem::CastingSource src) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex idx) const;
};

extern "C" { extern void* const TESObjectREFR_pPlayerRefr; }

class WeaponEnchantmentController {
public:
    virtual NiAVObject* GetAttachRoot() const;
private:
    void SetAttachRoot();
    void*         pCaster;        // +0x08
    Actor*        pTarget;        // +0x10
    void*         pShader;        // +0x18
    void*         pArt;           // +0x20
    NiAVObject*   pAttachRoot;    // +0x28
    void*         pLastWeapon;    // +0x30
    bool          bFirstPerson;   // +0x38
};

NiAVObject* WeaponEnchantmentController::GetAttachRoot() const
{
    void** casterVt = *(void***)pCaster;
    int source = ((int (*)(void*))casterVt[0xb0 / 8])(pCaster);

    Actor* target = pTarget;
    const BGSEquipSlot* slot = target->GetMagicEquipSlot((MagicSystem::CastingSource)source);
    TESObjectWEAP* weapon = target->GetCurrentWeapon(target->GetEquipIndex(slot));

    if (!weapon || weapon != pLastWeapon)
        ((WeaponEnchantmentController*)this)->pAttachRoot = 0;

    bool firstPerson = (pTarget == TESObjectREFR_pPlayerRefr) && !((bool (*)(void*))(*(void***)pTarget)[0x470 / 8])(pTarget);

    if (!pAttachRoot || firstPerson != bFirstPerson)
        ((WeaponEnchantmentController*)this)->SetAttachRoot();

    return pAttachRoot;
}
}   // namespace ns_WeaponEnchantmentController_GetAttachRoot

// @f4 0x140c7e000
namespace ns_WeaponEnchantmentController_GetUseParticleAttachExtent {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetUseParticleAttachExtent(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace ns_WeaponEnchantmentController_GetUseParticleAttachExtent

// @f4 0x140c7e010
namespace ns_WeaponEnchantmentController_GetDoParticles {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetDoParticles(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace ns_WeaponEnchantmentController_GetDoParticles

// @f4 0x140c7e020
namespace ns_WeaponEnchantmentController_GetParticlesUseLocalSpace {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetParticlesUseLocalSpace(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace ns_WeaponEnchantmentController_GetParticlesUseLocalSpace

// @f4 0x140c7e030
namespace ns_WeaponEnchantmentController_GetUseRootWorldRotate {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetUseRootWorldRotate(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace ns_WeaponEnchantmentController_GetUseRootWorldRotate

// @f4 0x140c7e040
namespace ns_WeaponEnchantmentController_GetIsRootActor {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetIsRootActor(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace ns_WeaponEnchantmentController_GetIsRootActor

// @f4 0x140c7e050
namespace ns_WeaponEnchantmentController_GetShaderUseParentCell {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetShaderUseParentCell(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace ns_WeaponEnchantmentController_GetShaderUseParentCell

// @f4 0x140c7e060
namespace ns_WeaponEnchantmentController_GetAllowTargetRoot {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetAllowTargetRoot(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace ns_WeaponEnchantmentController_GetAllowTargetRoot

// @f4 0x140c7e070
namespace ns_WeaponEnchantmentController_IsReadyForAttach {
struct Object;
class Type1_28;
struct Result0;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

class Type1_28
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual Result0* V4();
};

struct Result0
{
	char pad00[0x134];
	unsigned short u134;
};

unsigned char WeaponEnchantmentController_IsReadyForAttach(Object* apThis)
{
	Type1_28* v0 = apThis->p28;
	if (v0)
	{
	Result0* r0 = v0->V4();
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u134)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_WeaponEnchantmentController_IsReadyForAttach

// @f4 0x140c7e0b0
namespace ns_WeaponEnchantmentController_SetAttachRoot {
typedef uint64_t code_t(...);

extern void* TESObjectREFR_pPlayerRefr;
extern int BGSEquipIndex_DEFAULT;
extern "C" uint64_t TESObjectREFR_GetEquipIndex(uint64_t, uint64_t, uint64_t);
extern "C" uint64_t Actor_GetCurrentWeapon(uint64_t, uint64_t, uint32_t);
extern "C" uint64_t Actor_GetMagicEquipSlot(uint64_t, uint64_t);
extern "C" uint64_t AIProcess_GetWeaponBone(uint64_t, uint64_t, uint64_t, int);
extern "C" uint64_t AIProcess_GetTorchBone(uint64_t, uint64_t);
extern "C" uint64_t BSShaderUtil_FindBloodDecalGeometry(uint64_t);

void WeaponEnchantmentController_SetAttachRoot(int64_t a1)
{
  uint32_t u4;
  uint64_t u9;
  uint64_t u6;
  uint64_t u8;
  uint64_t *pu7;
  int64_t *pl8;
  int64_t l2;
  int64_t l10;
  int64_t *pl11;
  int iFirstPerson;
  uint64_t *sp;
  uint8_t h8 [8];
  struct { uint8_t m0[8]; uint64_t * m8; } s18;

  u4 = (uint32_t)((**(code_t **)(**(int64_t **)(a1 + 8) + 0xb0))(*(int64_t **)(a1 + 8)));
  u9 = *(uint64_t *)(a1 + 0x10);
  u6 = Actor_GetMagicEquipSlot(u9,u4);
  pu7 = (uint64_t *)TESObjectREFR_GetEquipIndex(u9,(uint64_t)(h8),u6);
  pl8 = (int64_t *)Actor_GetCurrentWeapon(u9,(uint64_t)(s18.m0),*(uint32_t *)pu7);
  iFirstPerson = 1;
  l2 = *pl8;
  sp = s18.m8;
  if (sp != (uint64_t *)0x0) {
    if (_InterlockedDecrement((long *)(sp + 1)) == 0) {
      (**(code_t **)*sp)(sp,iFirstPerson);
    }
  }
  if (l2 == 0) {
    return;
  }
  pl8 = *(int64_t **)(a1 + 0x10);
  l10 = pl8[0x60];
  if ((pl8 != (int64_t *)TESObjectREFR_pPlayerRefr) || ((char)((**(code_t **)(*pl8 + 0x470))(pl8)) != '\0')) {
    iFirstPerson = 0;
  }
  *(uint8_t *)(a1 + 0x38) = (uint8_t)iFirstPerson;
  if ((*(char *)(l2 + 0x2cf) == '\a') || ((int)((**(code_t **)(**(int64_t **)(a1 + 8) + 0xb0))(*(int64_t **)(a1 + 8))) == 0)) {
    u8 = (**(code_t **)(**(int64_t **)(a1 + 0x10) + 0x508))(*(int64_t **)(a1 + 0x10),*(uint8_t *)(a1 + 0x38));
    pl8 = (int64_t *)AIProcess_GetTorchBone(l10,u8);
  }
  else {
    u8 = (**(code_t **)(**(int64_t **)(a1 + 0x10) + 0x508))(*(int64_t **)(a1 + 0x10),*(uint8_t *)(a1 + 0x38));
    pl8 = (int64_t *)AIProcess_GetWeaponBone(l10,*(uint64_t *)(a1 + 0x10),u8,BGSEquipIndex_DEFAULT);
  }
  if (pl8 == (int64_t *)0x0) {
    return;
  }
  l10 = (**(code_t **)(*pl8 + 0x20))(pl8);
  if (l10 == 0) {
    return;
  }
  if (*(short *)(l10 + 0x134) == 0) {
    return;
  }
  if ((*(uint8_t *)(*(int64_t *)(a1 + 0x18) + 0xeb) & 1) != 0) {
    pl11 = (int64_t *)BSShaderUtil_FindBloodDecalGeometry((uint64_t)(pl8));
    if (pl11 != (int64_t *)0x0) {
      pl8 = pl11;
    }
  }
  else {
    pl8 = (int64_t *)(*(int64_t *)(*(int64_t *)(l10 + 0x128)));
  }
  ((int64_t **)a1)[5] = pl8;
  ((int64_t **)a1)[6] = (int64_t *)(l2);
  return;
}
}   // namespace ns_WeaponEnchantmentController_SetAttachRoot

// @f4 0x140c7e220
namespace ns_SkyEffectController_dtor {
// The destructor of ReferenceEffectController: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
};

ReferenceEffectController::~ReferenceEffectController()
{
}
}   // namespace ns_SkyEffectController_dtor

// @f4 0x140c7e240
namespace ns_SkyEffectController_GetTargetReference {
// A global singleton pointer.
extern void* pPlayer_2;

// Returns the singleton stored at pPlayer_2.
void* SkyEffectController_GetTargetReference()
{
    return pPlayer_2;
}
}   // namespace ns_SkyEffectController_GetTargetReference

// @f4 0x140c7e250
namespace ns_SkyEffectController_GetHitEffectArt {
void Sky_GetCurrentEffectArt();

void SkyEffectController_GetHitEffectArt(void)
{
    Sky_GetCurrentEffectArt();
    return;
}
}   // namespace ns_SkyEffectController_GetHitEffectArt

// @f4 0x140c7e260
namespace ns_SkyEffectController_GetHitEffectShader {
class SkyEffectController;

int SkyEffectController_GetHitEffectShader(const SkyEffectController*)
{
    return 0;
}
}   // namespace ns_SkyEffectController_GetHitEffectShader

// @f4 0x140c7e270
namespace ns_SkyEffectController_GetManagerHandlesSaveLoad {
class SkyEffectController;

bool SkyEffectController_GetManagerHandlesSaveLoad(const SkyEffectController*)
{
    return false;
}
}   // namespace ns_SkyEffectController_GetManagerHandlesSaveLoad

// @f4 0x140c7e280
namespace ns_SkyEffectController_EffectAttachesToCamera {
class SkyEffectController;

bool SkyEffectController_EffectAttachesToCamera(const SkyEffectController*)
{
    return true;
}
}   // namespace ns_SkyEffectController_EffectAttachesToCamera

// @f4 0x140c7e290
namespace ns_SkyEffectController_EffectRotatesWithCamera {
void Sky_ReferenceEffectRotatesWithCamera();

void SkyEffectController_EffectRotatesWithCamera(void)
{
    Sky_ReferenceEffectRotatesWithCamera();
    return;
}
}   // namespace ns_SkyEffectController_EffectRotatesWithCamera

// @f4 0x140c7e2a0
namespace ns_SkyEffectController_RemoveHitEffect {
extern void Sky_RemoveReferenceEffect(void* value);

void SkyEffectController_RemoveHitEffect(void*, void* value)
{
    Sky_RemoveReferenceEffect(value);
}
}   // namespace ns_SkyEffectController_RemoveHitEffect

// @f4 0x140c7e2b0
namespace ns_SkyEffectController_GetAttachRoot {
extern void* Main_spWeatherRoot;

void* SkyEffectController_GetAttachRoot()
{
    return Main_spWeatherRoot;
}
}   // namespace ns_SkyEffectController_GetAttachRoot

// @f4 0x140c7e2c0
namespace ns_ReferenceEffectControllers_lambda_4378a6d9_ctor {
void* ReferenceEffectControllers_lambda_4378a6d9_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_ReferenceEffectControllers_lambda_4378a6d9_ctor

// @f4 0x140c7e2d0
namespace ns_ReferenceEffectControllers_lambda_4378a6d9_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ReferenceEffectControllers_lambda_4378a6d9_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_ReferenceEffectControllers_lambda_4378a6d9_operator_call

// @f4 0x140c7e300
namespace ns_ReferenceEffectControllers_lambda_c95dfff9_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ReferenceEffectControllers_lambda_c95dfff9_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_ReferenceEffectControllers_lambda_c95dfff9_operator_call

// @f4 0x140c7e3b0
namespace ns_ReferenceEffectControllers_lambda_1f6f58d3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ReferenceEffectControllers_lambda_1f6f58d3_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ReferenceEffectControllers_lambda_1f6f58d3_operator_call

// @f4 0x140c7e430
namespace ns_ReferenceEffectControllers_lambda_97fe5ed8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ReferenceEffectControllers_lambda_97fe5ed8_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ReferenceEffectControllers_lambda_97fe5ed8_operator_call

// @f4 0x140c7e4b0
namespace ns_ReferenceEffectControllers_lambda_185ae8eb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ReferenceEffectControllers_lambda_185ae8eb_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ReferenceEffectControllers_lambda_185ae8eb_operator_call

// @f4 0x140c7e540
namespace ns_ReferenceEffectControllers_lambda_ce1d5d8c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ReferenceEffectControllers_lambda_ce1d5d8c_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ReferenceEffectControllers_lambda_ce1d5d8c_operator_call

// @f4 0x140c7e590
namespace ns_ReferenceEffectControllers_lambda_ce1d5d8c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ReferenceEffectControllers_lambda_ce1d5d8c_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ReferenceEffectControllers_lambda_ce1d5d8c_helper_func_cdecl

// @f4 0x140c7e610
namespace ns_ReferenceEffectControllers_lambda_8960c764_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ReferenceEffectControllers_lambda_8960c764_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ReferenceEffectControllers_lambda_8960c764_operator_call

// @f4 0x140c7e630
namespace ns_ReferenceEffectControllers_lambda_8960c764_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ReferenceEffectControllers_lambda_8960c764_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_ReferenceEffectControllers_lambda_8960c764_helper_func_cdecl

// @f4 0x140c7e680
namespace ns_ReferenceEffectControllers_lambda_6c8ebaaf_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ReferenceEffectControllers_lambda_6c8ebaaf_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_ReferenceEffectControllers_lambda_6c8ebaaf_operator_call

// @f4 0x140c7e6d0
namespace ns_ReferenceEffectControllers_lambda_6c8ebaaf_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ReferenceEffectControllers_lambda_6c8ebaaf_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ReferenceEffectControllers_lambda_6c8ebaaf_helper_func_cdecl

// @f4 0x140c7e750
namespace ns_ReferenceEffectControllers_lambda_292abc07_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ReferenceEffectControllers_lambda_292abc07_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_ReferenceEffectControllers_lambda_292abc07_operator_call

// @f4 0x140c7e790
namespace ns_ReferenceEffectControllers_lambda_90a6dff4_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ReferenceEffectControllers_lambda_90a6dff4_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_ReferenceEffectControllers_lambda_90a6dff4_operator_call

// @f4 0x140c7e7d0
namespace ns_ReferenceEffectControllers_lambda_5c2f1f68_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t ReferenceEffectControllers_lambda_5c2f1f68_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_ReferenceEffectControllers_lambda_5c2f1f68_operator_call

// @f4 0x140c7e800
namespace ns_BGSLoadGameBuffer_LoadFormID_TESEffectShader {
// src: RTTI
class TESEffectShader : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESEffectShader; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESEffectShader(Reader* reader, TESEffectShader** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESEffectShader*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESEffectShader

// @f4 0x140c7e860
namespace ns_WeaponEnchantmentController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVReferenceEffectController@@)
class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController() {}
};

// src: RTTI (.?AVWeaponEnchantmentController@@)
class WeaponEnchantmentController : public ReferenceEffectController {
public:
    virtual ~WeaponEnchantmentController() {}
};

// src: RTTI (slot 0 of WeaponEnchantmentController's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponEnchantmentController* object, unsigned int flags)
{
    object->WeaponEnchantmentController::~WeaponEnchantmentController();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_WeaponEnchantmentController_scalar_deleting_dtor

// @f4 0x140c7e8f0
namespace ns_BSSimpleList_ReferenceEffect_Remove {
struct ListNode {
    void* item;
    ListNode* next;
};

void BSSimpleList_ReferenceEffect_dtor(ListNode* node);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void BSSimpleList_ReferenceEffect_Remove(ListNode* list, void** itemPointer, NodeCallback callback, void* context)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (callback) {
                callback(second, context);
                return;
            }
            BSSimpleList_ReferenceEffect_dtor(second);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (callback) {
            callback(node, context);
            return;
        }
        BSSimpleList_ReferenceEffect_dtor(node);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
}
}   // namespace ns_BSSimpleList_ReferenceEffect_Remove

// @f4 0x140c7ea20
namespace ns_ActiveEffect_RemoveHitEffect {
struct Object;

struct Object
{
	char pad00[0x68];
	unsigned __int64 u68;
};

void BSSimpleList_ReferenceEffect_Remove(unsigned __int64, void*, unsigned int, unsigned int);

void ActiveEffect_RemoveHitEffect(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u68;
	if (v0)
	{
	BSSimpleList_ReferenceEffect_Remove(v0, &auiArg1, 0, 0);
	}
}
}   // namespace ns_ActiveEffect_RemoveHitEffect

// @f4 0x142a97ee0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers

// @f4 0x142a97f10
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ReferenceEffectControllers {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ReferenceEffectControllers()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ReferenceEffectControllers

// @f4 0x142a97f20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers

// @f4 0x142a97f30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffectControllers {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffectControllers();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffectControllers()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffectControllers);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffectControllers

// @f4 0x142a97f40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers

// @f4 0x142a97f50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers

// @f4 0x142a97f60
namespace ns_init_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers();

void init_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers

// @f4 0x142a97f70
namespace ns_init_DEG_15_ReferenceEffectControllers {
extern float DEG_1_ReferenceEffectControllers;
extern float real_41700000;
extern float DEG_15_ReferenceEffectControllers;

void init_DEG_15_ReferenceEffectControllers()
{
	DEG_15_ReferenceEffectControllers = real_41700000 * DEG_1_ReferenceEffectControllers;
}
}   // namespace ns_init_DEG_15_ReferenceEffectControllers

// @f4 0x142a97f90
namespace ns_init_DEG_1_ReferenceEffectControllers {
extern float DEG_TO_RAD_ReferenceEffectControllers;
extern float DEG_1_ReferenceEffectControllers;

void init_DEG_1_ReferenceEffectControllers()
{
    DEG_1_ReferenceEffectControllers = DEG_TO_RAD_ReferenceEffectControllers;
}
}   // namespace ns_init_DEG_1_ReferenceEffectControllers

// @f4 0x142a97fb0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ReferenceEffectControllers {
extern unsigned char EmptyIdentifierSC_ReferenceEffectControllers[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ReferenceEffectControllers()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ReferenceEffectControllers, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ReferenceEffectControllers

// @f4 0x142a97fc0
namespace ns_init_bhkConvert_fBS2HkScaleSC_ReferenceEffectControllers {
extern float fHk2BSScaleSC_ReferenceEffectControllers;
extern float fBS2HkScaleSC_ReferenceEffectControllers;

float init_bhkConvert_fBS2HkScaleSC_ReferenceEffectControllers()
{
    fBS2HkScaleSC_ReferenceEffectControllers = 1.0f / fHk2BSScaleSC_ReferenceEffectControllers;
    return 1.0f / fHk2BSScaleSC_ReferenceEffectControllers;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ReferenceEffectControllers

// @f4 0x142a97fe0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ReferenceEffectControllers {
extern float DEG_15_ReferenceEffectControllers;
extern float fMaxAngleToConsiderForwardC_ReferenceEffectControllers;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ReferenceEffectControllers()
{
    fMaxAngleToConsiderForwardC_ReferenceEffectControllers = DEG_15_ReferenceEffectControllers;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ReferenceEffectControllers

// @f4 0x142a98000
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReferenceEffectControllers {
extern float DEG_15_ReferenceEffectControllers;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReferenceEffectControllers;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReferenceEffectControllers()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReferenceEffectControllers = DEG_15_ReferenceEffectControllers;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReferenceEffectControllers

// @f4 0x142a98020
namespace ns_init_Movement_Constants_fSmallAngleS_ReferenceEffectControllers {
extern float DEG_1_ReferenceEffectControllers;
extern float fSmallAngleS_ReferenceEffectControllers;

void init_Movement_Constants_fSmallAngleS_ReferenceEffectControllers()
{
    fSmallAngleS_ReferenceEffectControllers = DEG_1_ReferenceEffectControllers;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ReferenceEffectControllers

// @f4 0x142a98040
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ReferenceEffectControllers {
extern float DEG_1_ReferenceEffectControllers;
extern float fSmallAngleSpeedS_ReferenceEffectControllers;

void init_Movement_Constants_fSmallAngleSpeedS_ReferenceEffectControllers()
{
    fSmallAngleSpeedS_ReferenceEffectControllers = DEG_1_ReferenceEffectControllers;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ReferenceEffectControllers

// @f4 0x142a98060
namespace ns_init_bhkConvert_vBS2HkScaleSC_ReferenceEffectControllers {
extern float fBS2HkScaleSC_ReferenceEffectControllers;
extern float vBS2HkScaleSC_ReferenceEffectControllers;
extern float vBS2HkScaleSC_m128_f32_1_ReferenceEffectControllers;
extern float vBS2HkScaleSC_m128_f32_2_ReferenceEffectControllers;

void init_bhkConvert_vBS2HkScaleSC_ReferenceEffectControllers()
{
	vBS2HkScaleSC_ReferenceEffectControllers = fBS2HkScaleSC_ReferenceEffectControllers;
	vBS2HkScaleSC_m128_f32_1_ReferenceEffectControllers = fBS2HkScaleSC_ReferenceEffectControllers;
	vBS2HkScaleSC_m128_f32_2_ReferenceEffectControllers = fBS2HkScaleSC_ReferenceEffectControllers;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ReferenceEffectControllers

// @f4 0x142a98090
namespace ns_init_bhkConvert_vHk2BSScaleSC_ReferenceEffectControllers {
extern float fHk2BSScaleSC_ReferenceEffectControllers;
extern float vHk2BSScaleSC_ReferenceEffectControllers;
extern float vHk2BSScaleSC_m128_f32_1_ReferenceEffectControllers;
extern float vHk2BSScaleSC_m128_f32_2_ReferenceEffectControllers;

void init_bhkConvert_vHk2BSScaleSC_ReferenceEffectControllers()
{
	vHk2BSScaleSC_ReferenceEffectControllers = fHk2BSScaleSC_ReferenceEffectControllers;
	vHk2BSScaleSC_m128_f32_1_ReferenceEffectControllers = fHk2BSScaleSC_ReferenceEffectControllers;
	vHk2BSScaleSC_m128_f32_2_ReferenceEffectControllers = fHk2BSScaleSC_ReferenceEffectControllers;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ReferenceEffectControllers

// @f4 0x142bd5dd0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffectControllers

// @f4 0x142bd5e30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffectControllers

// @f4 0x142bd5e40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffectControllers {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffectControllers()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffectControllers

// @f4 0x142bd5e50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ReferenceEffectControllers

// @f4 0x142bd5e60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffectControllers

// @f4 0x142bd5e70
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_ReferenceEffectControllers;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_ReferenceEffectControllers); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffectControllers
