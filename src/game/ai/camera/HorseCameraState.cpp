// Functions of game/ai/camera/HorseCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141247560
namespace ns_HorseCameraState_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool HorseCameraState_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_HorseCameraState_lambda_3917b636_operator_call

// @f4 0x1412475b0
namespace ns_HorseCameraState_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HorseCameraState_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_HorseCameraState_lambda_4b841932_operator_call

// @f4 0x141247620
namespace ns_HorseCameraState_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int HorseCameraState_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_HorseCameraState_lambda_b4f61d57_operator_call

// @f4 0x141247680
namespace ns_HorseCameraState_lambda_8070c6ed_operator_call {
// HorseCameraState_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t HorseCameraState_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::HorseCameraState_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace ns_HorseCameraState_lambda_8070c6ed_operator_call

// @f4 0x1412476c0
namespace ns_HorseCameraState_ctor {
struct TESCamera;

// The default camera-state value.  src: reasoned name
extern "C" int BSUntypedPointerHandle_21_5_hNull;

// The third-person camera state base.  src: RTTI
class ThirdPersonState
{
public:
    ThirdPersonState(TESCamera* aCamera, unsigned int a3);
    virtual void Slot00();

    char m_pad08[0x130];  // 0x08
};

// The horse camera state.  src: RTTI (??_7HorseCameraState@@6B@)
class HorseCameraState : public ThirdPersonState
{
public:
    HorseCameraState(TESCamera* aCamera, unsigned int a3);
    virtual void Slot00();

    volatile unsigned int m_138;    // 0x138
    volatile unsigned int m_13c;    // 0x13c
    volatile unsigned char m_b140;  // 0x140
};

// Initialises the horse camera state.
// src: reasoned name
HorseCameraState::HorseCameraState(TESCamera* aCamera, unsigned int a3)
    : ThirdPersonState(aCamera, a3)
{
    m_138 = BSUntypedPointerHandle_21_5_hNull;
    m_13c = 0;
    m_b140 = 0;
}
}   // namespace ns_HorseCameraState_ctor

// @f4 0x141247710
namespace ns_HorseCameraState_Begin {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HorseHandleRefObject {
public:
    virtual ~HorseHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HorseReference {
    uint8_t unk00[0x20];
    HorseHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct HorseReferencePointer {
    HorseReference* object;

};

// src: modding community (the reference's handle reference released)
inline void ReleaseHorse(HorseReference* horse) throw()
{
    if (horse) {
        HorseHandleRefObject* ref = &horse->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t& handle, HorseReferencePointer& reference) throw();  // looks the handle up (modding community: LookupREFRByHandle)

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class CameraTargetHandleRefObject {
public:
    virtual ~CameraTargetHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: vtable slot 199 gives a float; its BSHandleRefObject base at +0x20)
class CameraTargetReference {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual float v199();

    uint8_t unk08[0x18];
    CameraTargetHandleRefObject handleRef;  // 20
};

// src: RTTI (.?AVHorseCameraState@@, a ThirdPersonState); fields from this function
struct HorseCameraStateUpdateView {
    uint8_t unk000[0x138];
    uint32_t horseHandle;   // 138
    float unk13C;           // 13C (the horse's slot-199 value, 0 without a horse)
};

void ThirdPersonState_Begin(HorseCameraStateUpdateView* state) throw();  // ThirdPersonState's update

// src: RTTI (slot 9 of HorseCameraState's vtable); the function's name is not known. Runs the base update, then keeps
// the horse's slot-199 value (0 without a horse) at +0x13C.
void HorseCameraState_Begin(HorseCameraStateUpdateView* state)
{
    ThirdPersonState_Begin(state);
    HorseReferencePointer pointer;
    pointer.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(state->horseHandle, pointer);
    HorseReference* horse = pointer.object;
    state->unk13C = horse ? reinterpret_cast<CameraTargetReference*>(horse)->v199() : 0.0f;
    ReleaseHorse(horse);
}
}   // namespace ns_HorseCameraState_Begin

// @f4 0x141247790
namespace ns_HorseCameraState_End {
// An object with a byte flag at +0x140.  src: reasoned name
struct Object {
    char unknown000[0x140];
    uint8_t flag;

    void HorseCameraState_End();
};

void ThirdPersonState_End(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::HorseCameraState_End()
{
    ThirdPersonState_End(this);
    flag = 0;
}
}   // namespace ns_HorseCameraState_End

// @f4 0x1412477c0
namespace ns_HorseCameraState_GetFreeRotationMode {
// The horse camera rotates freely when the third-person state's free rotation is on or the player controls hold the
// toggle-POV state.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESCamera.h and PlayerControls.h.
class PlayerControls;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;   // PlayerControls::singleton (src: CommonLibF4 PlayerControls.h, id 544871)

struct PlayerControlsData
{
    unsigned char unknown00[0x46];
    bool togglePOV;
};

class PlayerControls
{
public:
    static PlayerControls* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_PlayerControls; }   // src: CommonLibF4 PlayerControls.h

    unsigned char unknown000[0x44];
    PlayerControlsData data;
};

// src: RTTI (ThirdPersonState)
class ThirdPersonState
{
public:
    virtual ~ThirdPersonState();

    unsigned char unknown008[0x120];
    bool freeRotationEnabled;
};

// src: RTTI (HorseCameraState)
class HorseCameraState : public ThirdPersonState
{
public:
    bool GetFreeRotationMode() const;   // GetFreeRotationMode (src: CommonLibF4 TESCamera.h, slot 0x12)
};

bool HorseCameraState::GetFreeRotationMode() const
{
    return freeRotationEnabled || PlayerControls::GetSingleton()->data.togglePOV;
}
}   // namespace ns_HorseCameraState_GetFreeRotationMode

// @f4 0x1412477f0
namespace ns_HorseCameraState_SetFreeRotationMode {
class HorseCameraState;

void HorseCameraState_SetFreeRotationMode(HorseCameraState*)
{
}
}   // namespace ns_HorseCameraState_SetFreeRotationMode

// @f4 0x141247990
namespace ns_HorseCameraState_LoadGame {
class HorseCameraStateLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(HorseCameraStateLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);  // reads raw bytes
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(HorseCameraStateLoadBuffer* buffer, uint32_t* handle);                                 // reads a reference handle

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HorseHandleRefObject {
public:
    virtual ~HorseHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HorseReference {
    uint8_t unk00[0x20];
    HorseHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct HorseReferencePointer {
    HorseReference* object;

};

// src: modding community (the reference's handle reference released)
inline void ReleaseHorse(HorseReference* horse) throw()
{
    if (horse) {
        HorseHandleRefObject* ref = &horse->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}

class PlayerCamera;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;  // the player camera (modding community: PlayerCamera singleton)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t& handle, HorseReferencePointer& reference) throw();  // looks the handle up (modding community: LookupREFRByHandle)
void PlayerCamera_SetCameraTarget(PlayerCamera* camera, HorseReference* horse) throw();             // sets the camera's horse

// src: RTTI (.?AVHorseCameraState@@, a ThirdPersonState); fields from this function
struct HorseCameraStateLoadView {
    uint8_t unk000[0x138];
    uint32_t horseHandle;   // 138
    uint32_t unk13C;        // 13C
    uint8_t unk140;         // 140
};

void ThirdPersonState_LoadGame(HorseCameraStateLoadView* state, HorseCameraStateLoadBuffer* buffer);  // ThirdPersonState's load

// src: RTTI (slot 15 of HorseCameraState's vtable); the function's name is not known. Loads the base state, the byte
// at +0x140, the horse's handle at +0x138 and the field at +0x13C, then hands the horse (when the handle resolves)
// to the player camera.
void HorseCameraState_LoadGame(HorseCameraStateLoadView* state, HorseCameraStateLoadBuffer* buffer)
{
    ThirdPersonState_LoadGame(state, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &state->unk140, 1, 1);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(buffer, &state->horseHandle);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &state->unk13C, 4, 4);
    HorseReferencePointer pointer;
    pointer.object = 0;
    bool found = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(state->horseHandle, pointer);
    HorseReference* horse = pointer.object;
    if (found) {
        PlayerCamera_SetCameraTarget(BSTSingletonSDMBase_pinstanceS_PlayerCamera, horse);
    }
    ReleaseHorse(horse);
}
}   // namespace ns_HorseCameraState_LoadGame

// @f4 0x141247a60
namespace ns_HorseCameraState_Revert {
// Stand-in for the horse camera state; only the fields this function touches are named.
// src: modding community (CommonLibF4) - BSUntypedPointerHandle: a 32-bit handle assigned from its raw value
struct BSUntypedPointerHandle {
    uint32_t value;
    BSUntypedPointerHandle& operator=(uint32_t handle) { value = handle; return *this; }
};

struct HorseCameraState {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
    uint64_t field_70;
    uint64_t field_78;
    uint64_t field_80;
    uint64_t field_88;
    uint64_t field_90;
    uint64_t field_98;
    uint64_t field_a0;
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
    uint64_t field_c0;
    uint64_t field_c8;
    uint64_t field_d0;
    uint64_t field_d8;
    uint64_t field_e0;
    uint64_t field_e8;
    uint64_t field_f0;
    uint64_t field_f8;
    uint64_t field_100;
    uint64_t field_108;
    uint64_t field_110;
    uint64_t field_118;
    uint64_t field_120;
    uint64_t field_128;
    uint64_t field_130;
    BSUntypedPointerHandle target;
    uint32_t field_13c;
    uint8_t field_140;
};

// src: modding community (F4SE) - g_invalidRefHandle
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void ThirdPersonState_Revert(HorseCameraState* state);

// Resets the horse camera state: runs the base reset, then clears the flag byte and stores the invalid handle
// with a zeroed companion field.
void HorseCameraState_Revert(HorseCameraState* state) {
    ThirdPersonState_Revert(state);
    state->field_140 = 0;
    state->target = BSUntypedPointerHandle_21_5_hNull;
    state->field_13c = 0;
}
}   // namespace ns_HorseCameraState_Revert

// @f4 0x141247aa0
namespace ns_HorseCameraState_ProcessWeaponDrawnChange {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


// src: PC_PDB_2019 (TESRace: the horse camera offset at 0x1f4; field name assumed)
class TESRace
{
public:
    char cRaceData[0x1f4];
    NiPoint3 kHorseCameraOffset;   // 0x1f4
};

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20, the race at 0x418)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cActorData[0x418 - 0x30];
    TESRace* pRace;                       // 0x418
};

extern SettingT<INISettingCollection> fOverShoulderHorsePosX_G;
extern SettingT<INISettingCollection> fOverShoulderHorsePosZ_G;   // fOverShoulderHorsePosZ (the map does not name it)
extern SettingT<INISettingCollection> fOverShoulderHorseAddY_G;
extern SettingT<GameSettingCollection> fOverShoulderRangedMountedPosX_G;
extern SettingT<GameSettingCollection> fOverShoulderRangedMountedPosZ_G;
extern SettingT<GameSettingCollection> fOverShoulderRangedMountedAddY_G;

// src: PC_PDB_2019 (ThirdPersonState: the camera position offsets at 0x60 and 0x6c; field names assumed)
class ThirdPersonState
{
public:
    virtual ~ThirdPersonState();
    virtual void ProcessWeaponDrawnChange(bool abDrawn);

    char cStateData[0x60 - 8];
    NiPoint3 kPosOffsetActual;          // 0x60
    NiPoint3 kPosOffsetExpected;        // 0x6c
    char cStateData2[0x138 - 0x78];
};

// src: PC_PDB_2019 (HorseCameraState, 328 bytes: hMount at 0x138)
class HorseCameraState : public ThirdPersonState
{
public:
    void Init();
    virtual void ProcessWeaponDrawnChange(bool abDrawn);

    BSPointerHandle<Actor> hMount;      // 0x138
    float fLastHorseHeading;            // 0x13c
    bool bAtMaxHorseAngle;              // 0x140
};

// Moves the camera over the shoulder for a drawn weapon, else back to the mount race's (or the default) offset.
// src: PC_PDB_2019 0x141247aa0
void HorseCameraState::ProcessWeaponDrawnChange(bool abDrawn)
{
    if (abDrawn)
    {
        const float fY = fOverShoulderRangedMountedAddY_G.uValue.f;
        const float fZ = fOverShoulderRangedMountedPosZ_G.uValue.f;
        kPosOffsetActual.x = fOverShoulderRangedMountedPosX_G.uValue.f;
        kPosOffsetActual.y = fY;
        kPosOffsetActual.z = fZ;
        return;
    }
    NiPointer<Actor> spmount;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMount, spmount);
    if (spmount && spmount->pRace)
        kPosOffsetActual = spmount->pRace->kHorseCameraOffset;
    else
    {
        const float fY = fOverShoulderHorseAddY_G.uValue.f;
        const float fZ = fOverShoulderHorsePosZ_G.uValue.f;
        kPosOffsetActual.x = fOverShoulderHorsePosX_G.uValue.f;
        kPosOffsetActual.y = fY;
        kPosOffsetActual.z = fZ;
    }
}
}   // namespace ns_HorseCameraState_ProcessWeaponDrawnChange

// @f4 0x141247b80
namespace ns_HorseCameraState_SetMount {
// src: reasoned - copy int from arg2 into 0x138
void HorseCameraState_SetMount(void* self, void* other)
{
    *(int*)((char*)self + 0x138) = *(int*)other;
}
}   // namespace ns_HorseCameraState_SetMount

// @f4 0x141247b90
namespace ns_HorseCameraState_Init {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


// src: PC_PDB_2019 (TESRace: the horse camera offset at 0x1f4; field name assumed)
class TESRace
{
public:
    char cRaceData[0x1f4];
    NiPoint3 kHorseCameraOffset;   // 0x1f4
};

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20, the race at 0x418)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cActorData[0x418 - 0x30];
    TESRace* pRace;                       // 0x418
};

extern SettingT<INISettingCollection> fOverShoulderHorsePosX_G;
extern SettingT<INISettingCollection> fOverShoulderHorsePosZ_G;   // fOverShoulderHorsePosZ (the map does not name it)
extern SettingT<INISettingCollection> fOverShoulderHorseAddY_G;

// src: PC_PDB_2019 (ThirdPersonState: the camera position offsets at 0x60 and 0x6c; field names assumed)
class ThirdPersonState
{
public:
    char cStateData[0x60];
    NiPoint3 kPosOffsetActual;          // 0x60
    NiPoint3 kPosOffsetExpected;        // 0x6c
    char cStateData2[0x138 - 0x78];
};

// src: PC_PDB_2019 (HorseCameraState, 328 bytes: hMount at 0x138)
class HorseCameraState : public ThirdPersonState
{
public:
    void Init();

    BSPointerHandle<Actor> hMount;      // 0x138
    float fLastHorseHeading;            // 0x13c
    bool bAtMaxHorseAngle;              // 0x140
};

// Starts the camera at the mount race's camera offset, or at the default offset from the settings.
// src: PC_PDB_2019 0x141247b90
void HorseCameraState::Init()
{
    NiPointer<Actor> spmount;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMount, spmount);
    if (spmount && spmount->pRace)
        kPosOffsetExpected = spmount->pRace->kHorseCameraOffset;
    else
    {
        const float fY = fOverShoulderHorseAddY_G.uValue.f;
        const float fZ = fOverShoulderHorsePosZ_G.uValue.f;
        kPosOffsetExpected.x = fOverShoulderHorsePosX_G.uValue.f;
        kPosOffsetExpected.y = fY;
        kPosOffsetExpected.z = fZ;
    }
    kPosOffsetActual = kPosOffsetExpected;
}
}   // namespace ns_HorseCameraState_Init

// @f4 0x141248090
namespace ns_HorseCameraState_lambda_8109cdb9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool HorseCameraState_lambda_8109cdb9_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_HorseCameraState_lambda_8109cdb9_operator_call

// @f4 0x141248110
namespace ns_HorseCameraState_lambda_00b64369_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool HorseCameraState_lambda_00b64369_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_HorseCameraState_lambda_00b64369_operator_call

// @f4 0x1412481a0
namespace ns_HorseCameraState_lambda_a1ef0ed4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HorseCameraState_lambda_a1ef0ed4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_HorseCameraState_lambda_a1ef0ed4_operator_call

// @f4 0x1412481c0
namespace ns_HorseCameraState_lambda_a1ef0ed4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool HorseCameraState_lambda_a1ef0ed4_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_HorseCameraState_lambda_a1ef0ed4_helper_func_cdecl

// @f4 0x141248210
namespace ns_HorseCameraState_lambda_8e34e2b4_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HorseCameraState_lambda_8e34e2b4_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_HorseCameraState_lambda_8e34e2b4_operator_call

// @f4 0x141248260
namespace ns_HorseCameraState_lambda_8e34e2b4_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HorseCameraState_lambda_8e34e2b4_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_HorseCameraState_lambda_8e34e2b4_helper_func_cdecl

// @f4 0x1412482c0
namespace ns_HorseCameraState_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* ThirdPersonState_vftable;
extern "C" void* BSInputEventUser_vftable;

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct ThirdPersonState {
    void* vtable;
    uint8_t unk08[0xC0];
    void* unkC8;
    uint8_t unkD0[0x10];
    RefCounted* unkE0;
};

extern "C" void HorseCameraState_dtor(ThirdPersonState* self)
{
    self->vtable = &ThirdPersonState_vftable;
    RefCounted* ref = self->unkE0;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted*)>(ref->vtable[1])(ref);
        }
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0xC8);
    self->vtable = &BSInputEventUser_vftable;
}
}   // namespace ns_HorseCameraState_dtor

// @f4 0x141248310
namespace ns_HorseCameraState_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Reference-counted scene object (NiRefObject: count at 0x08, slot 1 deletes it).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    long refCount;  // 0x08
};

// Interned engine string.
struct BSFixedString
{
    const char* data;

    ~BSFixedString() { BSFixedString_dtor(this); }
    static void BSFixedString_dtor(BSFixedString* string) throw();
};

// Receives input events.
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}

    bool inputEventHandlingEnabled;  // 0x08
};

// Base camera state.
class TESCameraState : public BSInputEventUser
{
public:
    uint8_t unk10[0xc8 - 0x10];
};

// Third-person camera state.
class ThirdPersonState : public TESCameraState
{
public:
    ~ThirdPersonState() throw()
    {
        NiRefObject* object = node;
        if (object && !_InterlockedDecrement(&object->refCount))
            object->DeleteThis();
    }

    BSFixedString name;     // 0xc8
    uint8_t unkd0[0x10];
    NiRefObject* node;      // 0xe0
};

// Camera state while riding a horse.
class HorseCameraState : public ThirdPersonState
{
public:
    HorseCameraState* HorseCameraState_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: destroys the object and frees it when asked to.
HorseCameraState* HorseCameraState::HorseCameraState_scalar_deleting_dtor(uint32_t flags)
{
    this->HorseCameraState::~HorseCameraState();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_HorseCameraState_scalar_deleting_dtor

// @f4 0x142ac3e20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HorseCameraState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HorseCameraState();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HorseCameraState() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HorseCameraState);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HorseCameraState

// @f4 0x142ac3e50
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HorseCameraState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HorseCameraState()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HorseCameraState

// @f4 0x142ac3e60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HorseCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HorseCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HorseCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HorseCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HorseCameraState

// @f4 0x142ac3e70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HorseCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HorseCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HorseCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HorseCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HorseCameraState

// @f4 0x142ac3e80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HorseCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HorseCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HorseCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HorseCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HorseCameraState

// @f4 0x142ac3e90
namespace ns_init_DEG_15_HorseCameraState {
extern float DEG_1_HorseCameraState;
extern float real_41700000;
extern float DEG_15_HorseCameraState;

void init_DEG_15_HorseCameraState()
{
	DEG_15_HorseCameraState = real_41700000 * DEG_1_HorseCameraState;
}
}   // namespace ns_init_DEG_15_HorseCameraState

// @f4 0x142ac3eb0
namespace ns_init_DEG_1_HorseCameraState {
extern float DEG_TO_RAD_HorseCameraState;
extern float DEG_1_HorseCameraState;

void init_DEG_1_HorseCameraState()
{
    DEG_1_HorseCameraState = DEG_TO_RAD_HorseCameraState;
}
}   // namespace ns_init_DEG_1_HorseCameraState

// @f4 0x142ac3ed0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HorseCameraState {
extern unsigned char EmptyIdentifierSC_HorseCameraState[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HorseCameraState()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HorseCameraState, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HorseCameraState

// @f4 0x142ac3ee0
namespace ns_init_bhkConvert_fBS2HkScaleSC_HorseCameraState {
extern float fHk2BSScaleSC_HorseCameraState;
extern float fBS2HkScaleSC_HorseCameraState;

float init_bhkConvert_fBS2HkScaleSC_HorseCameraState()
{
    fBS2HkScaleSC_HorseCameraState = 1.0f / fHk2BSScaleSC_HorseCameraState;
    return 1.0f / fHk2BSScaleSC_HorseCameraState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HorseCameraState

// @f4 0x142ac3f70
namespace ns_init_fHorseMaxAngleRadsC {
extern float fHorseMaxAngleBeforeTurn_G_uValue_str;
extern float DEG_TO_RAD_HorseCameraState;
extern float fHorseMaxAngleRadsC;

// src: REASONED; Initializes the static value with the product.
void init_fHorseMaxAngleRadsC() {
    fHorseMaxAngleRadsC = DEG_TO_RAD_HorseCameraState * fHorseMaxAngleBeforeTurn_G_uValue_str;
}
}   // namespace ns_init_fHorseMaxAngleRadsC

// @f4 0x142ac4000
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HorseCameraState {
extern float DEG_15_HorseCameraState;
extern float fMaxAngleToConsiderForwardC_HorseCameraState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HorseCameraState()
{
    fMaxAngleToConsiderForwardC_HorseCameraState = DEG_15_HorseCameraState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HorseCameraState

// @f4 0x142ac42c0
namespace ns_init_Movement_Constants_fSmallAngleS_HorseCameraState {
extern float DEG_1_HorseCameraState;
extern float fSmallAngleS_HorseCameraState;

void init_Movement_Constants_fSmallAngleS_HorseCameraState()
{
    fSmallAngleS_HorseCameraState = DEG_1_HorseCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HorseCameraState

// @f4 0x142ac42e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HorseCameraState {
extern float DEG_1_HorseCameraState;
extern float fSmallAngleSpeedS_HorseCameraState;

void init_Movement_Constants_fSmallAngleSpeedS_HorseCameraState()
{
    fSmallAngleSpeedS_HorseCameraState = DEG_1_HorseCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HorseCameraState

// @f4 0x142ac4300
namespace ns_init_bhkConvert_vBS2HkScaleSC_HorseCameraState {
// Static initializer: fills the global point at vBS2HkScaleSC_HorseCameraState with the scalar at fBS2HkScaleSC_HorseCameraState in all three components.

extern float fBS2HkScaleSC_HorseCameraState;
extern NiPoint3 vBS2HkScaleSC_HorseCameraState;

void init_bhkConvert_vBS2HkScaleSC_HorseCameraState()
{
	float value = fBS2HkScaleSC_HorseCameraState;
	vBS2HkScaleSC_HorseCameraState.x = value;
	vBS2HkScaleSC_HorseCameraState.y = value;
	vBS2HkScaleSC_HorseCameraState.z = value;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HorseCameraState

// @f4 0x142ac4330
namespace ns_init_bhkConvert_vHk2BSScaleSC_HorseCameraState {
extern float fHk2BSScaleSC_HorseCameraState;
extern float vHk2BSScaleSC_HorseCameraState;
extern float vHk2BSScaleSC_m128_f32_1_HorseCameraState;
extern float vHk2BSScaleSC_m128_f32_2_HorseCameraState;

void init_bhkConvert_vHk2BSScaleSC_HorseCameraState()
{
	vHk2BSScaleSC_HorseCameraState = fHk2BSScaleSC_HorseCameraState;
	vHk2BSScaleSC_m128_f32_1_HorseCameraState = fHk2BSScaleSC_HorseCameraState;
	vHk2BSScaleSC_m128_f32_2_HorseCameraState = fHk2BSScaleSC_HorseCameraState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HorseCameraState

// @f4 0x142beefb0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HorseCameraState {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HorseCameraState()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HorseCameraState

// @f4 0x142bef010
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HorseCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HorseCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HorseCameraState

// @f4 0x142bef020
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HorseCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HorseCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HorseCameraState

// @f4 0x142bef030
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HorseCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HorseCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HorseCameraState

// @f4 0x142bef040
namespace ns_atexit_fHorseMaxAngleBeforeTurn_G {
struct INISetting
{
    const void* dispatch;
    uint64_t value;
    const char* name;
};

struct INISettingCollection;
struct INISettingCollectionDispatch
{
    void (*destroy)(INISettingCollection* collection);
    bool (*add)(INISettingCollection* collection, INISetting* setting);
    bool (*remove)(INISettingCollection* collection, INISetting* setting);
};

struct INISettingCollection
{
    const INISettingCollectionDispatch* dispatch;
};

extern INISetting fHorseMaxAngleBeforeTurn_G;
extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern const char SettingT_INISettingCollection_vftable[];

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(INISetting* setting);

void atexit_fHorseMaxAngleBeforeTurn_G()
{
    fHorseMaxAngleBeforeTurn_G.dispatch = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    INISettingCollection* collection = SettingT_INISettingCollection_pCollection;
    collection->dispatch->remove(collection, &fHorseMaxAngleBeforeTurn_G);
    return Setting_dtor(&fHorseMaxAngleBeforeTurn_G);
}
}   // namespace ns_atexit_fHorseMaxAngleBeforeTurn_G

// @f4 0x142bef140
namespace ns_atexit_fOverShoulderHorsePosZ_G {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fOverShoulderHorsePosZ_G;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fOverShoulderHorsePosZ:Camera" (the key of the setting at fOverShoulderHorsePosZ_G)
void DestroyINISetting_fOverShoulderHorsePosZ_Camera()
{
	fOverShoulderHorsePosZ_G = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fOverShoulderHorsePosZ_G));
	Setting_dtor(&fOverShoulderHorsePosZ_G);
}
}   // namespace ns_atexit_fOverShoulderHorsePosZ_G
