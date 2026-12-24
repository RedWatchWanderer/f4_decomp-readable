// Functions of game/script/bindings/BGSTESObjectREFRBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1414030e0
namespace ns_lambda_d82ec403_ctor_BGSTESObjectREFRBindings {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* lambda_d82ec403_ctor_BGSTESObjectREFRBindings(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_lambda_d82ec403_ctor_BGSTESObjectREFRBindings

// @f4 0x141403110
namespace ns_lambda_d82ec403_operator_call {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern int32_t MemoryManager_Instance_uiinitFence;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

class BSReadWriteLock
{
public:
	void LockForWrite() throw();  // lock for writing
	void UnlockWrite() throw();

	uint32_t writerThread;  // 00
	uint32_t lockCount;     // 04
};

struct BSWriteLockGuard
{
	explicit BSWriteLockGuard(BSReadWriteLock* a_lock) : lock(a_lock) { lock->LockForWrite(); }
	~BSWriteLockGuard()
	{
		if (lock)
			lock->UnlockWrite();
	}

	BSReadWriteLock* lock;
};

class BSExtraData
{
public:
	void ExtraTextDisplayData_SetTextPair(void* a_owner, uint64_t a_value) throw();
};

class ExtraTextDisplayData : public BSExtraData
{
public:
	ExtraTextDisplayData* ExtraTextDisplayData_ctor_void() throw();  // constructor
};

struct BaseExtraList
{
	void AddExtra(BSExtraData* a_extra) throw();  // add
};

class ExtraDataList
{
public:
	uint64_t        unk00;  // 00
	BaseExtraList   extra;  // 08
	uint64_t        unk10;  // 10
	uint64_t        unk18;  // 18
	BSReadWriteLock lock;   // 20
};

BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* a_list) throw();

struct TextDisplaySource
{
	uint64_t unk00;  // 00
	uint64_t value;  // 08
};

// src: reasoned - finds or adds the list's text display data and applies the source to it.
void lambda_d82ec403_operator_call(TextDisplaySource* a_source, ExtraDataList* a_list)
{
	BSExtraData* data = GetTextDisplayDataExtraData(a_list);
	if (!data) {
		void* memory = MemoryManager::GetSingleton().Allocate(0x48, 0, false);
		data = memory ? static_cast<ExtraTextDisplayData*>(memory)->ExtraTextDisplayData_ctor_void() : 0;
		BSWriteLockGuard guard(&a_list->lock);
		a_list->extra.AddExtra(data);
	}
	data->ExtraTextDisplayData_SetTextPair(a_source, a_source->value);
}
}   // namespace ns_lambda_d82ec403_operator_call

// @f4 0x1414031d0
namespace ns_GameScript_mem_ObjectReference_AddToMap {
// src: PC_PDB_2019 0x1414031d0
// GameScript::`anonymous namespace'::mem_ObjectReference_AddToMap (Game/Script/Bindings/BGSTESObjectREFRBindings.cpp):
// the Papyrus ObjectReference.AddToMap native; shows the marker on the map (optionally fast-travel enabled) and
// announces newly added markers on the HUD.

// src: PC_PDB_2019 (TESForm, reduced; slot 13 is AddChange)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual bool AddChange(int aiChangeFlags);   // 13
};

// src: PC_PDB_2019 (MapMarkerData, reduced)
class MapMarkerData
{
public:
    const char* GetLocationName() const;
    bool GetVisible() const;
    void SetVisible(bool abVisible);
    bool GetTravelLoc() const;
    void SetTravelLoc(bool abTravelLoc);
    bool GetHidden() const;
    void SetHidden(bool abHidden);
};

// src: PC_PDB_2019 (BSUntypedPointerHandle / BSPointerHandle, reduced)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle();
    Handle kHandle;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    enum
    {
        CHANGE_REFR_MAP_MARKER_FLAGS = 0x80000000
    };

    MapMarkerData* GetMapMarkerData();
    BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace BSScript
{
    class IVirtualMachine;

    // src: PC_PDB_2019 (BSScript::ErrorLogger::Severity)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError,
            kFatal
        };
    };
}

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                      BSScript::ErrorLogger::Severity aeSeverity);
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

namespace TravelMarkerStateChange
{
    void NotifyOfChange(const BSPointerHandle<TESObjectREFR>& arMarker, const MapMarkerData* apData, unsigned int auiType,
                        bool abMapAdded);
}

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

// map marker "added" HUD text (game setting string)
extern const char* sMapMarkerAdded_uValue_str;

namespace GameScript
{
    namespace
    {
        void mem_ObjectReference_AddToMap(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
                                          bool arg1)
        {
            if (apSelf->GetMapMarkerData())
            {
                MapMarkerData* pData = apSelf->GetMapMarkerData();
                bool mapAdded = !pData->GetVisible() || pData->GetHidden();
                pData->SetVisible(true);
                pData->SetHidden(false);
                apSelf->AddChange(TESObjectREFR::CHANGE_REFR_MAP_MARKER_FLAGS);
                if (arg1)
                {
                    mapAdded |= !pData->GetTravelLoc();
                    apSelf->GetMapMarkerData()->SetTravelLoc(true);
                }
                if (mapAdded)
                {
                    char acBuffer[260];
                    const char* pFormat = sMapMarkerAdded_uValue_str;
                    FormatTextBuffer(acBuffer, sizeof(acBuffer), pFormat, pData->GetLocationName());
                    SendHUDMessage::ShowHUDMessage(acBuffer, 0, true, true);
                }
                TravelMarkerStateChange::NotifyOfChange(apSelf->GetHandle(), pData, 0, mapAdded);
            }
            else
            {
                LogFormError(apSelf, "is not a map marker", apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
        }
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_AddToMap

// @f4 0x1414035c0
namespace ns_GameScript_mem_ObjectReference_ApplyFanMotor {
extern "C" void BGSMotorAction_Add(void* self, void* a2, void* a3, uint8_t a4);

extern "C" void GameScript_mem_ObjectReference_ApplyFanMotor(void* self, void* a2, void* a3, void* a4, float a6, float a7, float a8, float a9, uint8_t a5)
{
    __m128 v = _mm_set_ps(a9, a8, a7, a6);
    BGSMotorAction_Add(a3, a4, &v, a5);
}
}   // namespace ns_GameScript_mem_ObjectReference_ApplyFanMotor

// @f4 0x141403610
namespace ns_GameScript_mem_ObjectReference_FanMotorOn {
namespace BSScript { class IVirtualMachine; }
class TESObjectREFR;
namespace BGSMotorAction { bool SetOn(TESObjectREFR& arRef, bool abOn); }

namespace GameScript {

// src: STRING "FanMotorOn" (native function of the script class ObjectReference)
bool mem_ObjectReference_FanMotorOn(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, bool abOn)
{
    return BGSMotorAction::SetOn(*apRef, abOn);
}

}
}   // namespace ns_GameScript_mem_ObjectReference_FanMotorOn

// @f4 0x141403630
namespace ns_GameScript_mem_ObjectReference_IsFanMotorOn {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void BGSMotorAction_IsOn(void*, void*, void*);

void GameScript_mem_ObjectReference_IsFanMotorOn(void* apArg1, void* apArg2, void* apArg3)
{
    BGSMotorAction_IsOn(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_mem_ObjectReference_IsFanMotorOn

// @f4 0x141403640
namespace ns_GameScript_mem_ObjectReference_ApplyConveyorBelt {
// The script VM.  src: PC_PDB_2019
class IVirtualMachine
{
public:
    char pad000[0x10];
};


// A 4-float vector.  src: reasoned
struct hkVector4f
{
    __m128 m_quad;
};

// The conveyor-belt add.  src: PC_PDB_2019
extern "C" int BGSConveyorBelt_Add_TESObjectREFR_BSFixedString_hkVector4f_bool_bool(TESObjectREFR* apSelf, const BSFixedString* arg1,
                             const hkVector4f* velForce, bool arg5, bool arg6);

// src: PC_PDB_2019 0x141403640
void GameScript_mem_ObjectReference_ApplyConveyorBelt(IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
                   BSFixedString const& arg1, float arg2, float arg3, float arg4,
                   bool arg5, bool arg6)
{
    hkVector4f velForce;
    velForce.m_quad = _mm_setr_ps(arg2, arg3, arg4, 0.0f);
    BGSConveyorBelt_Add_TESObjectREFR_BSFixedString_hkVector4f_bool_bool(apSelf, &arg1, &velForce, arg5, arg6);
}
}   // namespace ns_GameScript_mem_ObjectReference_ApplyConveyorBelt

// @f4 0x1414036a0
namespace ns_GameScript_mem_ObjectReference_ConveyorBeltOn {
void BGSConveyorBelt_SetOn(void*, bool);

void GameScript_mem_ObjectReference_ConveyorBeltOn(void*, void*, void* object, bool value)
{
    BGSConveyorBelt_SetOn(object, value);
}
}   // namespace ns_GameScript_mem_ObjectReference_ConveyorBeltOn

// @f4 0x1414036c0
namespace ns_GameScript_mem_ObjectReference_IsConveyorBeltOn {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void BGSConveyorBelt_IsOn(void*, void*, void*);

void GameScript_mem_ObjectReference_IsConveyorBeltOn(void* apArg1, void* apArg2, void* apArg3)
{
    BGSConveyorBelt_IsOn(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_mem_ObjectReference_IsConveyorBeltOn

// @f4 0x1414036d0
namespace ns_GameScript_mem_ObjectReference_ReverseConveyorBelt {
void BGSConveyorBelt_SetReverse(void*, bool);

void GameScript_mem_ObjectReference_ReverseConveyorBelt(void*, void*, void* object, bool value)
{
    BGSConveyorBelt_SetReverse(object, value);
}
}   // namespace ns_GameScript_mem_ObjectReference_ReverseConveyorBelt

// @f4 0x1414036f0
namespace ns_GameScript_mem_ObjectReference_SetConveyorBeltVelocity {
extern "C" void BGSConveyorBelt_SetLinVelLocalSpace(void* ctx, void* v);

void GameScript_mem_ObjectReference_SetConveyorBeltVelocity(void* a1, void* a2, void* a3,
                   float f4, float f5, float f6)
{
    __m128 v = _mm_set_ps(0.0f, f6, f5, f4);
    BGSConveyorBelt_SetLinVelLocalSpace(a3, &v);
}
}   // namespace ns_GameScript_mem_ObjectReference_SetConveyorBeltVelocity

// @f4 0x141403730
namespace ns_GameScript_PostModifyInventoryItemMod {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_71;

struct TESBoundObject;
struct BGSEquipSlot;
struct Actor;
struct TBO_InstanceData;
struct BGSObjectInstance;

extern "C" {
BGSObjectInstance* TESObjectREFR_GetInventoryItem(const Actor* container, const TESBoundObject* object);
bool BGSInventoryItem_IsEquipped_u_int(const BGSObjectInstance* item, unsigned int index);
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(BGSObjectInstance* result, const TESBoundObject* object, TBO_InstanceData* instanceData);
bool ActorEquipManager_UnequipObject(void* manager, Actor* actor, const BGSObjectInstance& object, unsigned int count,
                   const BGSEquipSlot* slot, unsigned int flags, bool a7, bool a8, bool a9, bool a10, void* a11);
bool ActorEquipManager_EquipObject(void* manager, Actor* actor, const BGSObjectInstance& object, unsigned int count,
                   unsigned int slotIndex, const BGSEquipSlot* slot, bool a7, bool a8, bool a9, bool a10, bool a11);
}

struct InstanceDataVTable {
    void (*destroy)(TBO_InstanceData* self, int flags);
};

struct TBO_InstanceData {
    InstanceDataVTable* vtable;
    long refCount;
};

struct InstanceDataRef {
    TBO_InstanceData* pPtr;
};

struct BGSObjectInstance {
    const TESBoundObject* pObject;
    InstanceDataRef spInstanceData;
};

struct ActorVTable {
    unsigned char reserved[0x390];
    void (*setEquipStateLocked)(Actor* self, const TESBoundObject* object, bool locked);
};

struct Actor {
    ActorVTable* vtable;
    unsigned char gap[0x12];
    unsigned char formType;
};

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x141403730
void PostModifyInventoryItemMod(Actor* apContainer, const TESBoundObject* apBoundObj, bool abEquipLocked)
{
    BGSObjectInstance* item = TESObjectREFR_GetInventoryItem(apContainer, apBoundObj);
    if (BGSInventoryItem_IsEquipped_u_int(item, 0u))
    {
        Actor* actor = (apContainer->formType == 0x41u) ? apContainer : nullptr;
        if (actor != nullptr)
        {
            if (abEquipLocked)
                actor->vtable->setEquipStateLocked(actor, apBoundObj, false);

            BGSObjectInstance unequipped;
            BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&unequipped, apBoundObj, nullptr);
            ActorEquipManager_UnequipObject((void*)BSTSingletonSDMBase_pinstanceS_71, actor, unequipped, 1u, nullptr, 0xFFFFFFFFu,
                          false, false, true, false, nullptr);

            TBO_InstanceData* data = unequipped.spInstanceData.pPtr;
            if (data != nullptr && _InterlockedDecrement(&data->refCount) == 0)
                data->vtable->destroy(data, 1);

            BGSObjectInstance equipped;
            BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&equipped, apBoundObj, nullptr);
            ActorEquipManager_EquipObject((void*)BSTSingletonSDMBase_pinstanceS_71, actor, equipped, 0u, 1u, nullptr,
                          true, false, true, false, false);

            data = equipped.spInstanceData.pPtr;
            if (data != nullptr && _InterlockedDecrement(&data->refCount) == 0)
                data->vtable->destroy(data, 1);

            if (abEquipLocked)
                actor->vtable->setEquipStateLocked(actor, apBoundObj, true);
        }
    }
}

} // namespace
} // namespace GameScript
}   // namespace ns_GameScript_PostModifyInventoryItemMod

// @f4 0x1414038b0
namespace ns_GameScript_ModifyInventoryItemMod_BGSTESObjectREFRBindings {
class TESBoundObject;
class TESObjectREFR;

namespace BSScript
{
class IVirtualMachine;

namespace ErrorLogger
{
enum Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};
} // namespace ErrorLogger
} // namespace BSScript

namespace BGSMod
{
namespace Attachment
{
class Mod;
} // namespace Attachment
} // namespace BGSMod

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual bool IsBoundObject() const; // 0x170
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual const char* GetFullName() const; // 0x1d0

    unsigned int GetFormID() const { return iFormID; }

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    class StackDataCompareFunctor
    {
    public:
        virtual bool UseDefaultStackIfNoMatch() const;
    };

    class CheckStackIDFunctor : public StackDataCompareFunctor
    {
    public:
        CheckStackIDFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual bool UseDefaultStackIfNoMatch() const;

        unsigned int uiStackID;
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl();

        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    class ModifyModDataFunctor : public StackDataWriteFunctor
    {
    public:
        ModifyModDataFunctor(BGSMod::Attachment::Mod* apMod, char acRank, bool abAttach, bool* apSuccess)
            : pMod(apMod), pFoundObj(0), pSuccess(apSuccess), cRank(acRank), bAttach(abAttach), bNeedsReset(false)
        {
        }
        virtual void WriteDataImpl();

        BGSMod::Attachment::Mod* pMod;
        TESBoundObject* pFoundObj;
        bool* pSuccess;
        char cRank;
        bool bAttach;
        bool bNeedsReset;
    };
};

// src: PC_PDB_2019 (BGSInventoryList)
class BGSInventoryList
{
public:
    static bool StandardObjectCompareCallbackFn(TESBoundObject* apObj1, TESBoundObject* apObj2);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompare, BGSInventoryItem::StackDataWriteFunctor& arWrite, bool (*apObjCompFn)(TESBoundObject*, TESBoundObject*), bool abAllStacks);
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

extern const char string_1236[];
extern const char string_1237[];

void GameScript_PostModifyInventoryItemMod(TESObjectREFR* apContainer, TESBoundObject* apObject, bool abNeedsReset);

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
} // namespace GameScript

// GameScript::`anonymous namespace'::ModifyInventoryItemMod
// src: PC_PDB_2019 0x1414038b0
bool GameScript_ModifyInventoryItemMod_BGSTESObjectREFRBindings(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apContainer, TESForm* apBaseObject, BGSMod::Attachment::Mod* apMod, bool abAttach)
{
    TESBoundObject* ptemp = (apBaseObject && apBaseObject->IsBoundObject()) ? reinterpret_cast<TESBoundObject*>(apBaseObject) : 0;
    bool bsuccess = false;
    if (!ptemp)
    {
        GameScript::LogFormError(apBaseObject, "is not a valid inventory item", apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
    }
    else
    {
        unsigned int uiCount = apContainer->GetInventoryObjectCount(ptemp);
        if (uiCount == 0)
        {
            char sbuffer[1024];
            FormatTextBuffer(sbuffer, sizeof(sbuffer), string_1236, apBaseObject->GetFullName(), apBaseObject->GetFormID());
            GameScript::LogFormError(reinterpret_cast<TESForm*>(apContainer), sbuffer, apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
        }
        else if (uiCount > 1)
        {
            char sbuffer[1024];
            FormatTextBuffer(sbuffer, sizeof(sbuffer), string_1237, apBaseObject->GetFullName(), apBaseObject->GetFormID());
            GameScript::LogFormError(reinterpret_cast<TESForm*>(apContainer), sbuffer, apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
        }
        else
        {
            BGSInventoryItem::CheckStackIDFunctor compareFunc(0);
            int cRank = 0xff;
            if (abAttach)
                cRank = 0;
            BGSInventoryItem::ModifyModDataFunctor recreateFunc(apMod, cRank, abAttach, &bsuccess);
            bsuccess = true;
            apContainer->FindAndWriteStackDataForInventoryItem(ptemp, compareFunc, recreateFunc, BGSInventoryList::StandardObjectCompareCallbackFn, false);
            GameScript_PostModifyInventoryItemMod(apContainer, ptemp, recreateFunc.bNeedsReset);
        }
    }
    return bsuccess;
}
}   // namespace ns_GameScript_ModifyInventoryItemMod_BGSTESObjectREFRBindings

// @f4 0x141403a70
namespace ns_GameScript_ModifyInventoryItemMod_TESObjectREFR_u_short_BGSMod_Attachment_Mod_u_char_bool {
extern char GameScript_UniqueIDCompareFunctor_vftable_2[];
extern unsigned char BGSInventoryItem_ModifyModDataFunctor_vftable[];
void TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESObjectREFR_2(void*, void*, void*, unsigned int);
void GameScript_PostModifyInventoryItemMod(void*, void*, unsigned int);

struct CompareFunctor
{
    void* vftable;
    unsigned short uniqueID;
};

struct RecreateFunctor
{
    void* vftable;
    uint8_t m8;
    uint8_t m9;
    uint8_t pada[0x6];
    void* mod;
    void* m18;
    bool* outSuccess;
    uint8_t attachIndex;
    uint8_t attach;
    uint8_t success;
};

bool GameScript_ModifyInventoryItemMod_TESObjectREFR_u_short_BGSMod_Attachment_Mod_u_char_bool(void* apContainer, unsigned short ausUniqueID, void* apMod, unsigned char aucAttachIndex, bool abAttach)
{
    CompareFunctor compareFunc;
    RecreateFunctor recreateFunc;
    bool bsuccess;

    recreateFunc.m8 = 1;
    recreateFunc.m9 = 0;
    recreateFunc.mod = apMod;
    recreateFunc.attachIndex = aucAttachIndex;
    recreateFunc.m18 = 0;
    compareFunc.vftable = GameScript_UniqueIDCompareFunctor_vftable_2;
    recreateFunc.vftable = BGSInventoryItem_ModifyModDataFunctor_vftable;
    compareFunc.uniqueID = ausUniqueID;
    recreateFunc.outSuccess = &bsuccess;
    recreateFunc.success = 0;
    bsuccess = true;
    recreateFunc.attach = abAttach;
    TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESObjectREFR_2(apContainer, &compareFunc, &recreateFunc, 0);
    GameScript_PostModifyInventoryItemMod(apContainer, recreateFunc.m18, recreateFunc.success);
    return bsuccess;
}
}   // namespace ns_GameScript_ModifyInventoryItemMod_TESObjectREFR_u_short_BGSMod_Attachment_Mod_u_char_bool

// @f4 0x141403bf0
namespace ns_GameScript_mem_ObjectReference_AttachModToInventoryItem {
void GameScript_ModifyInventoryItemMod_BGSTESObjectREFRBindings(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void GameScript_mem_ObjectReference_AttachModToInventoryItem(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	GameScript_ModifyInventoryItemMod_BGSTESObjectREFRBindings(auiArg0, auiArg1, auiArg2, auiArg3, auiArg4, 1);
}
}   // namespace ns_GameScript_mem_ObjectReference_AttachModToInventoryItem

// @f4 0x141403d70
namespace ns_GameScript_mem_ObjectReference_AttachTo {
extern "C" bool TESForm_IsCreated(void* self);
extern "C" void GameScript_AttachRefHelper(void* self, void* other);
extern "C" void GameScript_LogFormError_BGSGameScriptUtils(void* self, const char* msg, void* a, uint32_t b, uint32_t c);
extern "C" char string_1238;

extern "C" void GameScript_mem_ObjectReference_AttachTo(void* self, uint32_t edx, void* r8, void* r9)
{
    if (r9 != nullptr) {
        if (TESForm_IsCreated(r8)) {
            GameScript_AttachRefHelper(r9, r8);
        } else {
            GameScript_LogFormError_BGSGameScriptUtils(r8, &string_1238, self, edx, 2);
        }
    } else {
        GameScript_LogFormError_BGSGameScriptUtils(r8, "cannot be attached to a None reference", self, edx, 2);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_AttachTo

// @f4 0x141403f20
namespace ns_GameScript_mem_ObjectReference_CanFastTravelToMarker {
char* TESObjectREFR_GetMapMarkerData(char*);
void GameScript_LogFormError_BGSGameScriptUtils(char*, const char*, char*, uint32_t, uint32_t);
bool MapMarkerData_GetTravelLoc(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool GameScript_mem_ObjectReference_CanFastTravelToMarker(char* arg0, uint32_t arg1, char* arg2)
{
    char* result1 = TESObjectREFR_GetMapMarkerData(arg2);
    if (result1 != 0) {
        return MapMarkerData_GetTravelLoc(result1);
    }
    GameScript_LogFormError_BGSGameScriptUtils(arg2, "is not a marker", arg0, arg1, 0x2);
    return false;
}
}   // namespace ns_GameScript_mem_ObjectReference_CanFastTravelToMarker

// @f4 0x141403f90
namespace ns_GameScript_mem_ObjectReference_CanProduceForWorkshop {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Workshop_CanProduce(void*, void*, void*);

void GameScript_mem_ObjectReference_CanProduceForWorkshop(void* apArg1, void* apArg2, void* apArg3)
{
    Workshop_CanProduce(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_mem_ObjectReference_CanProduceForWorkshop

// @f4 0x141403fa0
namespace ns_GameScript_latentMem_ObjectReference_ClearDestruction {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// A handle to a reference.
struct ObjectRefHandle {
    uint32_t value;
};

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle() throw();
};

// The script machine; counted, with the count after the virtual table.
class VirtualMachine {
public:
    virtual ~VirtualMachine() throw();

    long refCount;
};

// Holds one reference to the script machine.
struct MachinePointer {
    MachinePointer(VirtualMachine* machine) throw() : machine(machine)
    {
        if (this->machine) {
            _InterlockedIncrement(&this->machine->refCount);
        }
    }

    VirtualMachine* machine;
};

// Something the game runs later on behalf of a script stack; counted and deleted through its virtual destructor.
class __declspec(novtable) StackFunctor {
public:
    StackFunctor(uint32_t stackId) throw() : refCount(0), stackId(stackId) {}
    virtual ~StackFunctor() throw();

    void* operator new(size_t size) throw() { return GetMemoryManager()->Allocate(size, 0, false); }

    long refCount;
    uint32_t stackId;
};

// The virtual function table of the functor that clears a reference's destruction. That class lives in an unnamed
// namespace in the game (GameScript, ClearDestructionFunctor), so its table is referred to by address here.
extern const void* const GameScript_ClearDestructionFunctor_vftable[];

// Stands for the unnamed class's own table: sets it where the compiler would.
class __declspec(novtable) ClearDestructionTable : public StackFunctor {
public:
    ClearDestructionTable(uint32_t stackId) throw() : StackFunctor(stackId)
    {
        *reinterpret_cast<const void* const**>(this) = GameScript_ClearDestructionFunctor_vftable;
    }
};

// Clears the destruction of a reference when it is run.
class __declspec(novtable) ClearDestructionFunctor : public ClearDestructionTable {
public:
    ClearDestructionFunctor(const ObjectRefHandle& handle, VirtualMachine* machine, uint32_t stackId) throw()
        : ClearDestructionTable(stackId), handle(handle), machine(machine)
    {
    }

    ObjectRefHandle handle;
    MachinePointer machine;
};

// Holds one reference to a functor.
struct FunctorPointer {
    FunctorPointer(StackFunctor* functor) throw() : functor(functor)
    {
        if (this->functor) {
            _InterlockedIncrement(&this->functor->refCount);
        }
    }
    ~FunctorPointer() throw()
    {
        StackFunctor* current = functor;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }

    StackFunctor* functor;
};

struct GameMachine;
bool GameVM_QueuePostRenderCall(GameMachine* game, FunctorPointer* functor) throw();
extern GameMachine* BSTSingletonSDMBase_pinstanceS_45;

// Script function: queues clearing the destruction of the reference; true when it was queued.
bool GameScript_latentMem_ObjectReference_ClearDestruction(VirtualMachine* machine, uint32_t stackId, TESObjectREFR* reference)
{
    FunctorPointer functor(new ClearDestructionFunctor(reference->GetHandle(), machine, stackId));
    return GameVM_QueuePostRenderCall(BSTSingletonSDMBase_pinstanceS_45, &functor);
}
}   // namespace ns_GameScript_latentMem_ObjectReference_ClearDestruction
