// Functions of game/interface/menus/Workshop_CaravanMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include "Setting.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <atomic>
#include <stdint.h>
#include <cstdint>
#include <new>
#include <string.h>

// @f4 0x140c00a10
namespace ns_Workshop_CaravanMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Workshop_CaravanMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_3917b636_operator_call

// @f4 0x140c00a60
namespace ns_Workshop_CaravanMenu_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Workshop_CaravanMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_Workshop_CaravanMenu_lambda_4b841932_operator_call

// @f4 0x140c00c60
namespace ns_Workshop_CaravanMenu_dtor {
extern "C" void* Workshop_CaravanMenu_vftable_SWFToCodeFunctionHandler;
extern "C" void* Workshop_CaravanMenu_vftable_BSInputEventUser;
extern "C" void* HUDMode_QWorkshopCaravanMode();
extern "C" void SendHUDMessage_PopHudMode(void* self);
extern "C" void nsWS_Caravan_MessageData_dtor(void* self);
extern "C" void GameMenuBase_dtor(void* self);

extern "C" void Workshop_CaravanMenu_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &Workshop_CaravanMenu_vftable_SWFToCodeFunctionHandler;
    *reinterpret_cast<void**>(p + 0x10) = &Workshop_CaravanMenu_vftable_BSInputEventUser;
    void* obj = HUDMode_QWorkshopCaravanMode();
    SendHUDMessage_PopHudMode(obj);
    nsWS_Caravan_MessageData_dtor(p + 0xE0);
    GameMenuBase_dtor(p);
}
}   // namespace ns_Workshop_CaravanMenu_dtor

// @f4 0x140c00f20
namespace ns_Workshop_CaravanMenu_MapCodeObjectFunctions {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void Workshop_CaravanMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "populateCaravanList", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onLocationConfirm", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "closeMenu", 2);
}
}   // namespace ns_Workshop_CaravanMenu_MapCodeObjectFunctions

// @f4 0x140c01420
namespace ns_Workshop_CaravanMenu_lambda_2f8dd3ac_operator_call {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// Workshop_CaravanMenu_lambda_2f8dd3ac_operator_call: notify the optional object, then report success.
int Workshop_CaravanMenu_lambda_2f8dd3ac_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_2f8dd3ac_operator_call

// @f4 0x140c01450
namespace ns_Workshop_CaravanMenu_lambda_2f8dd3ac_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int Workshop_CaravanMenu_lambda_2f8dd3ac_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_2f8dd3ac_helper_func_cdecl

// @f4 0x140c01830
namespace ns_Workshop_CaravanMenu_lambda_68481d89_operator_call {

class BGSLocation;
class HandleManager;

template <class TRefObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TRefObject* pObject) : m_pObject(pObject) {}

    operator TRefObject*() const { return m_pObject; }
    TRefObject* operator->() const { return m_pObject; }
    TRefObject& operator*() const { return *m_pObject; }

    TRefObject* m_pObject;
};

template <class TRef, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<TRef, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<TRef>& pointer) throw();  // Q14: declared nothrow; the game has no exception frame here
};

// src: PC_PDB_2019 (the handle smart pointer the lookup fills; it drops its reference on destruction)
template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    ~BSPointerHandleSmartPointer() throw()  // Q14: declared nothrow; the game has no exception frame here
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

namespace Workshop
{
    bool IsWorkshopActi(const TESObjectREFR& arRef);
    const BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& QAllWorkshopsArray();
}

extern const float fPotentialVassalDistance_uValue_str;    // the distance below which another workshop counts as near
extern const __m128 DirectX_g_XMInfinity;   // the zero vector the length is masked against

// src: PC_PDB_2019 0x140c01830
struct lambda_68481d895b0608c25fd6435dd0ff3933
{
    unsigned int& count;

    bool operator()(TESObjectREFR*, BGSLocation*, TESObjectREFR* apScriptRef) const;
};

bool lambda_68481d895b0608c25fd6435dd0ff3933::operator()(TESObjectREFR*, BGSLocation*, TESObjectREFR* apScriptRef) const
{
    if (!Workshop::IsWorkshopActi(*apScriptRef)) {
        ++count;
    } else {
        const BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& rWorkshops = Workshop::QAllWorkshopsArray();
        typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > WorkshopHandle;
        const WorkshopHandle* pBegin = rWorkshops.size == 0 ? 0 : static_cast<const WorkshopHandle*>(rWorkshops.data);
        const WorkshopHandle* pEnd = rWorkshops.size == 0 ? 0 : static_cast<const WorkshopHandle*>(rWorkshops.data) + rWorkshops.size;
        bool bFound = false;
        for (const WorkshopHandle* pWorkshop = pBegin; pWorkshop != pEnd; ++pWorkshop) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcheckWorkshop;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*pWorkshop, spcheckWorkshop);
            if (spcheckWorkshop != apScriptRef) {
                __m128 vDelta = _mm_sub_ps(_mm_load_ps(&spcheckWorkshop->data.Location.x), _mm_load_ps(&apScriptRef->data.Location.x));
                __m128 vSaved;   // Q14: the saved position difference, kept for the bytes (no such local is listed)
                _mm_store_ps((float*)&vSaved, vDelta);
                __m128 vSum = _mm_mul_ps(vDelta, vDelta);
                __m128 vPart = _mm_shuffle_ps(vSum, vSum, 0x66);
                vSum = _mm_add_ss(vSum, vPart);
                vPart = _mm_shuffle_ps(vPart, vPart, 0x55);
                vSum = _mm_add_ss(vSum, vPart);
                vSum = _mm_shuffle_ps(vSum, vSum, 0);
                __m128 vLength = _mm_sqrt_ps(vSum);
                vLength = _mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, vLength), vLength);
                float fDistance = _mm_cvtss_f32(vLength);
                if (!(fDistance >= fPotentialVassalDistance_uValue_str)) {
                    bFound = true;
                    break;
                }
            }
        }
        if (bFound)
            ++count;
    }
    return true;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_68481d89_operator_call

// @f4 0x140c019b0
namespace ns_Workshop_CaravanMenu_lambda_830a8caa_operator_call {
namespace Scaleform {
namespace GFx {

class Movie;

// src: Scaleform GFx value representation and member names.
class __declspec(align(16)) Value
{
public:
    enum ValueType : unsigned int
    {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface
    {
    public:
        unsigned int GetArraySize(void* data) const;
        void ObjectRelease(Value* value, void* data);
        bool PushBack(void* data, const Value& value);
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
    };

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    void ReleaseManagedValue()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value,
                                           (Type & VTC_TypeMask) == VT_DisplayObject);
    }

    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union
    {
        void* pData;
        const char* pString;
        unsigned char BValue;
        unsigned int UValue;
    } mValue;
    size_t DataAux;
};

}
}

// src: RTTI and modding community form layout.
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned int formData;
};

// src: reasoned name for the optional form's identifier.
inline unsigned int GetFormID(const TESForm* form)
{
    if (form)
        return form->formID;
    return 0;
}

class TESObjectREFR;
class BGSLocation : public TESForm {};

// src: GetFullName and IsFormReserved symbols.
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* form);
};

class TESQuest
{
public:
    static bool IsFormReserved(unsigned int formID);
};

// src: RTTI and modding community actor value layout.
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

// src: RTTI base classes for world references.
class BSHandleRefObject : public NiRefObject {};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase
{
protected:
    ActorValueOwner actorValueOwner;
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor
{
public:
    const ActorValueOwner& GetActorValueOwner() const { return actorValueOwner; }
};

class ActorValue
{
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    ActorValueInfo* charisma;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: RTTI. Member names describe their roles when building the destination list.
class Workshop_CaravanMenu
{
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    Scaleform::GFx::Movie* movie;

private:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    TESObjectREFR* sourceWorkshop;

private:
    uint64_t : 64;
    uint64_t : 64;

public:
    BGSLocation* selectedLocation;

private:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;

public:
    bool checkReservations;
};

extern SettingT<GameSettingCollection> iWorkshopSettlerPopulationMax; // src: setting name
extern TESObjectREFR* WorkshopAssignHome_DO_pForm;
extern PlayerCharacter* pPlayer_2;

extern unsigned int Workshop_GetPopulation(const TESForm* workshop);
extern void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value,
                          const char* className, const Scaleform::GFx::Value* args,
                          unsigned int argCount);

// src: PC_PDB_2019 0x140c019b0
struct lambda_830a8caa0c7b4d97ea59150812389743
{
    Workshop_CaravanMenu* menu;
    unsigned int* selectedIndex;
    Scaleform::GFx::Value* destinations;

    bool operator()(const TESForm* apWorkshop, const BGSLocation* apLocation, bool) const;
};

// src: PC_PDB_2019 0x140c019b0
bool lambda_830a8caa0c7b4d97ea59150812389743::operator()(
    const TESForm* apWorkshop, const BGSLocation* apLocation, bool) const
{
    using Scaleform::GFx::Value;

    if (apLocation == menu->selectedLocation)
        *selectedIndex = destinations->GetArraySize();

    Value obj;
    obj.pObjectInterface = nullptr;
    obj.Type = Value::VT_Undefined;
    Scaleform_GFx_Movie_CreateObject(menu->movie, &obj, nullptr, nullptr, 0);

    {
        Value text;
        text.mValue.pString = TESFullName::GetFullName(apLocation);
        text.pObjectInterface = nullptr;
        text.Type = Value::VT_String;
        obj.SetMember("text", text);
        text.ReleaseManagedValue();
    }

    bool isReserved = false;
    if (menu->checkReservations)
        isReserved = TESQuest::IsFormReserved(apWorkshop->formID);

    unsigned int isFull;
    if (menu->sourceWorkshop == WorkshopAssignHome_DO_pForm)
    {
        const int baseLimit = iWorkshopSettlerPopulationMax.uValue.i;
        const ActorValueOwner& owner = pPlayer_2->GetActorValueOwner();
        const ActorValueInfo* charisma = BSTSingletonImplicit<ActorValue>::QInstance().charisma;
        if (static_cast<float>(Workshop_GetPopulation(apWorkshop)) >=
            owner.GetActorValue(*charisma) + static_cast<float>(baseLimit))
        {
            isFull = 1;
            goto populationChecked;
        }
    }
    isFull = 0;

populationChecked:
    // Q14: Share the disabled field write across both population outcomes.
    {
        Value disabled;
        disabled.mValue.BValue = static_cast<unsigned char>(isFull | static_cast<unsigned int>(isReserved));
        disabled.pObjectInterface = nullptr;
        disabled.Type = Value::VT_Boolean;
        obj.SetMember("disabled", disabled);
        disabled.ReleaseManagedValue();
    }

    {
        Value formID;
        formID.mValue.UValue = GetFormID(apLocation);
        formID.pObjectInterface = nullptr;
        formID.Type = Value::VT_UInt;
        obj.SetMember("formID", formID);
        formID.ReleaseManagedValue();
    }

    destinations->PushBack(obj);
    obj.ReleaseManagedValue();
    return true;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_830a8caa_operator_call

// @f4 0x140c01c60
namespace ns_Workshop_CaravanMenu_lambda_79b75940_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool Workshop_CaravanMenu_lambda_79b75940_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_79b75940_operator_call

// @f4 0x140c01ce0
namespace ns_Workshop_CaravanMenu_lambda_1545978c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool Workshop_CaravanMenu_lambda_1545978c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_1545978c_operator_call

// @f4 0x140c01d60
namespace ns_Workshop_CaravanMenu_lambda_aef0768a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Workshop_CaravanMenu_lambda_aef0768a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_aef0768a_operator_call

// @f4 0x140c01dd0
namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_Workshop_CaravanMenu {
struct RefCounted {
    virtual void DeleteThis(uint32_t flag);

    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeDesc() {}

    explicit TypeDesc(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct VariableValue {
    TypeDesc type;
    uint64_t data;
};

struct Info {
    uint8_t field_00[0x10];
    uint8_t field_10[8];
};

struct Factory {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void* slot_07(uint32_t code, void* name);
};

struct Context {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual bool slot_09(uint32_t code, RefCounted** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual bool slot_17(void* key, RefCounted** out);
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual bool slot_1f(void* handle, void* key, void* arg, RefCounted** out, bool flag);
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual Factory* slot_33();
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

TypeDesc* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeDesc* result, RefCounted** object, int flag);
Info* BSScript_TypeInfo_GetObjectTypeInfo(TypeDesc* type);
void* BSFixedString_QString(void* key);
void BSScript_Internal_BindCObject_BGSLocation_Workshop_CaravanMenu(RefCounted** object, void* name, Factory* factory, Context* context);
TypeDesc* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeDesc* result, Info* info, int flag);
void BSScript_Variable_Cleanup(VariableValue* variable);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, RefCounted** object);
int BSScript_Object_DecRef(RefCounted* object);
void BSScript_Object_dtor(RefCounted* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Drops one reference and frees the object when it was the last.
inline void ReleaseObject(RefCounted* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
    }
}
// Finds or builds an object for a name and stores it in a variable.
Variable BSScript_Internal_CreateVarFromValue_BGSLocation_Workshop_CaravanMenu(void* name, Context* context)
{
    Variable result;
    if (name != 0) {
        RefCounted* owner = 0;
        TypeDesc buffer;
        TypeDesc one;
        TypeDesc* source;
        if (context->slot_09(0x6b, &owner)) {
            source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&buffer, &owner, 0);
        } else {
            one.Init(1);
            source = &one;
        }
        TypeDesc type = *source;
        if (owner != 0)
            owner->DecRef();
        Info* info = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        RefCounted* found = 0;
        void* handle = context->slot_33()->slot_07(0x6b, name);
        void* key = BSFixedString_QString(&info->field_10);
        if (!context->slot_1f(handle, key, 0, &found, false)) {
            if (context->slot_17(&info->field_10, &found)) {
                if (found != 0)
                    BSScript_Internal_BindCObject_BGSLocation_Workshop_CaravanMenu(&found, name, context->slot_33(), context);
            }
        }
        if (found != 0) {
            TypeDesc other;
            TypeDesc newType = *BSScript_TypeInfo_ctor_ObjectTypeInfo(&other, info, 0);
            VariableValue old;
            old.type = result.type;
            result.type = newType;
            old.data = result.data;
            result.data = 0;
            BSScript_Variable_Cleanup(&old);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &found);
        }
        ReleaseObject(found);
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_Workshop_CaravanMenu

// @f4 0x140c02020
namespace ns_Workshop_CaravanMenu_lambda_378a8eb0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Workshop_CaravanMenu_lambda_378a8eb0_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_378a8eb0_operator_call

// @f4 0x140c02040
namespace ns_Workshop_CaravanMenu_lambda_378a8eb0_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool Workshop_CaravanMenu_lambda_378a8eb0_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_378a8eb0_helper_func_cdecl

// @f4 0x140c02090
namespace ns_Workshop_CaravanMenu_lambda_b3e6f338_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Workshop_CaravanMenu_lambda_b3e6f338_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_Workshop_CaravanMenu_lambda_b3e6f338_operator_call

// @f4 0x140c020e0
namespace ns_Workshop_CaravanMenu_lambda_b3e6f338_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Workshop_CaravanMenu_lambda_b3e6f338_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_Workshop_CaravanMenu_lambda_b3e6f338_helper_func_cdecl

// @f4 0x140c02140
namespace ns_Workshop_CaravanMenu_lambda_60e3b341_operator_call {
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
bool Workshop_CaravanMenu_lambda_60e3b341_operator_call(void* context, Entry** item)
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
}   // namespace ns_Workshop_CaravanMenu_lambda_60e3b341_operator_call

// @f4 0x140c02190
namespace ns_Workshop_CaravanMenu_lambda_60e3b341_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Workshop_CaravanMenu_lambda_60e3b341_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_Workshop_CaravanMenu_lambda_60e3b341_helper_func_cdecl

// @f4 0x140c02c10
namespace ns_BSScript_Internal_BindCObject_BGSLocation_Workshop_CaravanMenu {
struct Ref {
    virtual ~Ref() {}
    volatile long refCount;
    uint32_t unk0c;
    uint64_t val;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct LocalA1 {
    uint64_t unk00;
    Ref* ref;
};

struct LocalA3 {
    virtual void V0() {}
    virtual bool V1(uint32_t, void*) { return false; }
    virtual void V2() {}
    virtual void V3() {}
    virtual void V4() {}
    virtual void V5() {}
    virtual void* V6() { return 0; }
    virtual void* V7(uint32_t, void*) { return 0; }
};

struct LocalA4 {
    virtual void V0() {}
    virtual void V1() {}
    virtual void V2() {}
    virtual void V3() {}
    virtual void V4() {}
    virtual void V5() {}
    virtual void V6() {}
    virtual void V7() {}
    virtual void V8() {}
    virtual void V9() {}
    virtual void V10() {}
    virtual void V11() {}
    virtual bool V12(void*, uint32_t*) { return false; }
    virtual void V13() {}
    virtual void V14() {}
    virtual void V15() {}
    virtual void V16() {}
    virtual void V17() {}
    virtual void V18() {}
    virtual void V19() {}
    virtual void V20() {}
    virtual void V21() {}
    virtual void V22() {}
    virtual void V23() {}
    virtual void V24() {}
    virtual void V25() {}
    virtual void V26() {}
    virtual void V27() {}
    virtual void V28() {}
    virtual void V29() {}
    virtual void V30() {}
    virtual void V31() {}
    virtual void V32() {}
    virtual void V33() {}
    virtual void V34() {}
    virtual void V35() {}
    virtual void V36() {}
    virtual void V37() {}
    virtual void V38() {}
    virtual void V39() {}
    virtual void V40() {}
    virtual void V41() {}
    virtual void V42() {}
    virtual void V43() {}
    virtual void V44() {}
    virtual void V45() {}
    virtual void V46() {}
    virtual void V47() {}
    virtual void V48() {}
    virtual void V49() {}
    virtual void V50() {}
    virtual void V51() {}
    virtual void V52() {}
    virtual void* V53() { return 0; }
};

extern void BSScript_ObjectBindPolicy_BindObject(void* obj, LocalA1** a1, void* p);

void BSScript_Internal_BindCObject_BGSLocation_Workshop_CaravanMenu(LocalA1** a1, void* a2, LocalA3* a3, LocalA4* a4) {
    Ref* sp = 0;
    uint32_t tmp = 0;
    if ((*a1)->ref) {
        sp = (*a1)->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (a4->V12(&sp->val, &tmp)) {
        void* p = a3->V7(0x6b, a2);
        if (a3->V1(tmp, p) || p == a3->V6()) {
            BSScript_ObjectBindPolicy_BindObject(a4->V53(), a1, p);
        }
    }
    if (sp) {
        sp->DecRef();
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSLocation_Workshop_CaravanMenu

// @f4 0x140c02d00
namespace ns_Workshop_CaravanMenu_lambda_2a8c18b8_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Workshop_CaravanMenu_lambda_2a8c18b8_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_2a8c18b8_operator_call

// @f4 0x140c02d60
namespace ns_Workshop_CaravanMenu_lambda_e850dae1_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Workshop_CaravanMenu_lambda_e850dae1_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_e850dae1_operator_call

// @f4 0x140c02fa0
namespace ns_Workshop_CaravanMenu_lambda_e7c2bb6b_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Workshop_CaravanMenu_lambda_e7c2bb6b_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_e7c2bb6b_operator_call

// @f4 0x140c03000
namespace ns_Workshop_CaravanMenu_lambda_b032e544_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Workshop_CaravanMenu_lambda_b032e544_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace ns_Workshop_CaravanMenu_lambda_b032e544_operator_call

// @f4 0x140c03260
namespace ns_std_unique_ptr_operator_assign_Workshop_CaravanMenu {
struct std_unique_ptr_operator_assign_ExamineMenu_Struct {
    void* unk00;
};

extern "C" std_unique_ptr_operator_assign_ExamineMenu_Struct* std_unique_ptr_operator_assign_Workshop_CaravanMenu(std_unique_ptr_operator_assign_ExamineMenu_Struct* self, void** other)
{
    void* incoming = *other;
    *other = nullptr;
    void* current = self->unk00;
    if (incoming != current) {
        if (current != nullptr) {
            void** vtable = *reinterpret_cast<void***>(current);
            typedef void (*ReleaseFunc)(void*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
            release(current, 1);
        }
        self->unk00 = incoming;
    }
    return self;
}
}   // namespace ns_std_unique_ptr_operator_assign_Workshop_CaravanMenu

// @f4 0x140c032a0
namespace ns_UIMessageQueue_AddMessage_nsWS_Caravan_MessageData {
// UIMessageQueue::AddMessage<nsWS_Caravan::MessageData>  // src: PDB 1.10.155

extern const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_vftable[];

void BSSpinLock_Lock(BSSpinLock* lock, const char* formal);  // BSSpinLock::Lock  // src: PDB 1.10.155
void UIMessage_SetMenuAndType(void* message, const void* menu, uint32_t type);  // UIMessage::SetMenuAndType  // src: PDB 1.10.155

struct UIMessage
{
    virtual ~UIMessage() {}
};

struct CaravanMessageData : UIMessage
{
};

struct MessageHolder
{
    CaravanMessageData* message;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union Buffer
    {
        CaravanMessageData* internal[64];
        void* pExternal;
    } buffer;
};

struct SmallMessageArray
{
    SmallArrayCore core;
    BSTArrayBase base;
};

struct SmallArrayFunctor
{
    const void* vftable;
    SmallMessageArray* allocator;
};

struct UIMessageQueue
{
    char instanceData[8];
    SmallMessageArray messages;
    BSSpinLock uiMessagesLock;
};

struct ScopedLock
{
    BSSpinLock* lock;
    ScopedLock(UIMessageQueue* queue) : lock(&queue->uiMessagesLock) {}
};

void UIMessageQueue_AddMessage_nsWS_Caravan_MessageData(UIMessageQueue* this_, const void* arMenu, uint32_t aeType, MessageHolder* aspMessage)
{
    ScopedLock guard(this_);
    BSSpinLock_Lock(guard.lock, nullptr);

    UIMessage_SetMenuAndType(aspMessage->message, arMenu, aeType);

    CaravanMessageData* myPtr = aspMessage->message;
    SmallMessageArray* pMessages = &this_->messages;
    aspMessage->message = nullptr;

    uint32_t uiAllocSize = pMessages->core.uiAllocSize;

    SmallArrayFunctor arFunctor;
    arFunctor.vftable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_vftable;
    arFunctor.allocator = pMessages;

    uint32_t index = pMessages->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor), uiAllocSize, 8);

    CaravanMessageData** buffer = pMessages->core.uiUsingInternalBuffer != 0
        ? pMessages->core.buffer.internal
        : static_cast<CaravanMessageData**>(pMessages->core.buffer.pExternal);

    CaravanMessageData** slot = buffer + index;
    if (slot != nullptr) {
        *slot = myPtr;
    } else if (myPtr != nullptr) {
        delete myPtr;
    }

    if (guard.lock != nullptr)
    {
        long lockCount = static_cast<long>(guard.lock->lockCount);
        if (lockCount - 1 == 0)
        {
            guard.lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&guard.lock->lockCount, 0, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&guard.lock->lockCount);
        }
    }
}
}   // namespace ns_UIMessageQueue_AddMessage_nsWS_Caravan_MessageData

// @f4 0x140c03390
namespace ns_UIMessageDataFactory_CreateT_nsWS_Caravan_MessageData {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x24];
	unsigned __int64 u40;
	char pad48[0x8];
	unsigned __int64 u50;
	unsigned int u58;
};

struct Object
{
	Result1* p0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* nsWS_Caravan_MessageData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void UIMessage_ctor(Result1*);
void nsWS_Caravan_MessageData_Clear(Result1*);

Object* UIMessageDataFactory_CreateT_nsWS_Caravan_MessageData(Object* apThis)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x68, 0, false));
	if (r1)
	{
	UIMessage_ctor(r1);
	r1->pVtable = nsWS_Caravan_MessageData_vftable;
	r1->u18 = 0;
	r1->u40 = 0;
	r1->u50 = 0;
	r1->u58 = 0;
	nsWS_Caravan_MessageData_Clear(r1);
	apThis->p0 = r1;
	return apThis;
	}
	apThis->p0 = r1;
	return apThis;
}
}   // namespace ns_UIMessageDataFactory_CreateT_nsWS_Caravan_MessageData

// @f4 0x140c03430
namespace ns_BSTArray_ForEach_lambda_48aeedab {
// Predicate applied to one array element; returns 1 on success.
extern int Workshop_CaravanMenu_lambda_48aeedab_operator_call(void* context, int32_t* item);

// The game's dynamic array: heap allocator block followed by the base count.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;  // data @ 0x00, capacity @ 0x08
    BSTArrayBase base;                // size @ 0x10

    int32_t* begin() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data); }
    int32_t* end() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data) + base.size; }
};

// BSTArray_ForEach_lambda_48aeedab: walks the array until the predicate reports a failure.
int BSTArray_ForEach_lambda_48aeedab(ItemArray* items, void* context)
{
    int32_t* it = items->begin();
    int32_t* end = items->end();
    int result = 1;
    while (it != end && (result = Workshop_CaravanMenu_lambda_48aeedab_operator_call(context, it)) == 1)
        ++it;
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_48aeedab

// @f4 0x140c034a0
namespace ns_BSTArray_ForEach_lambda_b3fdab52 {
int Workshop_CaravanMenu_lambda_b3fdab52_operator_call(void* visitor, uint32_t* item);

struct ItemList
{
    uint32_t* data;             // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    uint32_t* begin() { return size == 0 ? 0 : data; }
    uint32_t* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach_lambda_b3fdab52(ItemList* list, void* visitor)
{
    uint32_t* it = list->begin();
    uint32_t* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = Workshop_CaravanMenu_lambda_b3fdab52_operator_call(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_b3fdab52

// @f4 0x140c03510
namespace ns_BGSListForm_ForEachInList_lambda_2a8c18b8 {
struct Item
{
    uint8_t unknown000[1];
};

class Worker
{
public:
    virtual void unknown000();
    virtual bool unknown008(Item* item, uint8_t flags);
};

struct Container
{
    uint8_t unknown000[0x50];
    Worker worker;
};

struct Output
{
    Container** container;
    bool* flag;
};

class ItemArray
{
public:
    void BGSListForm_ForEachInList_lambda_2a8c18b8(Output* output);

    uint8_t unknown000[0x20];
    Item** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ItemArray::BGSListForm_ForEachInList_lambda_2a8c18b8(Output* output)
{
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        if ((*output->container)->worker.unknown008(*element, 0))
            *output->flag = true;
        if (*output->flag)
            break;
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_2a8c18b8

// @f4 0x140c03590
namespace ns_BGSListForm_ForEachInList_lambda_b032e544 {
struct Item
{
    uint8_t unknown000[1];
};

class Worker
{
public:
    virtual void unknown000();
    virtual bool unknown008(Item* item, uint8_t flags);
};

struct Container
{
    uint8_t unknown000[0x50];
    Worker worker;
};

struct Output
{
    Container** container;
    bool* flag;
};

class ItemArray
{
public:
    void BGSListForm_ForEachInList_lambda_b032e544(Output* output);

    uint8_t unknown000[0x20];
    Item** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ItemArray::BGSListForm_ForEachInList_lambda_b032e544(Output* output)
{
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        if ((*output->container)->worker.unknown008(*element, 0))
            *output->flag = true;
        if (*output->flag)
            break;
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_b032e544

// @f4 0x140c03610
namespace ns_BGSListForm_ForEachInList_lambda_e7c2bb6b {
struct Item
{
    uint8_t unknown000[1];
};

class Worker
{
public:
    virtual void unknown000();
    virtual bool unknown008(Item* item, uint8_t flags);
};

struct Container
{
    uint8_t unknown000[0x50];
    Worker worker;
};

struct Output
{
    Container** container;
    bool* flag;
};

class ItemArray
{
public:
    void BGSListForm_ForEachInList_lambda_e7c2bb6b(Output* output);

    uint8_t unknown000[0x20];
    Item** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ItemArray::BGSListForm_ForEachInList_lambda_e7c2bb6b(Output* output)
{
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        if ((*output->container)->worker.unknown008(*element, 0))
            *output->flag = true;
        if (*output->flag)
            break;
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_e7c2bb6b

// @f4 0x140c03690
namespace ns_BGSListForm_ForEachInList_lambda_e850dae1 {
struct Item
{
    uint8_t unknown000[1];
};

class Worker
{
public:
    virtual void unknown000();
    virtual bool unknown008(Item* item, uint8_t flags);
};

struct Container
{
    uint8_t unknown000[0x50];
    Worker worker;
};

struct Output
{
    Container** container;
    bool* flag;
};

class ItemArray
{
public:
    void BGSListForm_ForEachInList_lambda_e850dae1(Output* output);

    uint8_t unknown000[0x20];
    Item** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ItemArray::BGSListForm_ForEachInList_lambda_e850dae1(Output* output)
{
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        if ((*output->container)->worker.unknown008(*element, 0))
            *output->flag = true;
        if (*output->flag)
            break;
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_e850dae1

// @f4 0x140c03710
namespace ns_nsWS_Caravan_ForEachValidWorkshop_lambda_68481d89 {
// nsWS_Caravan::ForEachValidWorkshop<<lambda_68481d895b0608c25fd6435dd0ff3933> >  // src: PC_PDB_2019 0x140c03710

extern "C" unsigned BSUntypedPointerHandle_21_5_hNull;
extern "C" unsigned __int64 Workshop_WorkshopLocationLinkKeyword_pForm;

struct RefCounted_3710
{
    void** vtable;
    long refCount;
};

struct Target_3710
{
    void* vtable;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    RefCounted_3710 ref;
};

struct Manager_3710
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned handle;
    unsigned unk1c;
};

struct SmartPointer_3710
{
    Target_3710* m_pObject;
};

struct CallArgs_3710
{
    Manager_3710* manager;
    void** result;
    unsigned* state;
    void** argument;
    Target_3710** target;
};

struct ValueList_3710 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ValueListSpan_3710 : ValueList_3710
{
    bool empty() const { return size == 0; }
    unsigned* begin() const { return empty() ? 0 : (unsigned*)data; }
    unsigned* end() const { return empty() ? 0 : (unsigned*)data + size; }
};

struct LambdaArg_3710
{
    void* p;
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned* handle, SmartPointer_3710* result);
extern "C" void* Workshop_GetWorkshop(void* object);
extern "C" void* TESObjectREFR_GetCurrentLocation(void* object);
extern "C" void* BGSLocation_FindLocationWithKeyword(void* value, void* table);
extern "C" bool Workshop_IsWorkshopActi(Target_3710* target);
extern "C" ValueList_3710* Workshop_QAllWorkshopsArray();
extern "C" int Workshop_CaravanMenu_lambda_b3fdab52_operator_call(CallArgs_3710* args, unsigned* value);

void nsWS_Caravan_ForEachValidWorkshop_lambda_68481d89(Manager_3710* manager, LambdaArg_3710 argument)
{
    unsigned state = BSUntypedPointerHandle_21_5_hNull;
    SmartPointer_3710 spscriptNPCRef;
    spscriptNPCRef.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&manager->handle, &spscriptNPCRef);
    Target_3710* target = spscriptNPCRef.m_pObject;

    void* intermediate = nullptr;
    if (target != nullptr)
    {
        intermediate = Workshop_GetWorkshop(target);
    }
    else
    {
        intermediate = nullptr;
    }

    void* result = nullptr;
    if (intermediate != nullptr && TESObjectREFR_GetCurrentLocation(intermediate) != nullptr)
    {
        result = BGSLocation_FindLocationWithKeyword(TESObjectREFR_GetCurrentLocation(intermediate), (void*)Workshop_WorkshopLocationLinkKeyword_pForm);
    }

    CallArgs_3710 args;
    args.manager = manager;
    args.result = &result;
    args.state = &state;
    args.argument = &argument.p;
    args.target = &spscriptNPCRef.m_pObject;

    if (Workshop_IsWorkshopActi(spscriptNPCRef.m_pObject))
    {
        state = manager->handle;
    }

    ValueListSpan_3710* list = (ValueListSpan_3710*)Workshop_QAllWorkshopsArray();
    unsigned* it = list->begin();
    unsigned* endIt = list->end();
    while (it != endIt)
    {
        if (Workshop_CaravanMenu_lambda_b3fdab52_operator_call(&args, it) != 1)
        {
            break;
        }
        ++it;
    }

    if (spscriptNPCRef.m_pObject != nullptr)
    {
        RefCounted_3710* refObject = &spscriptNPCRef.m_pObject->ref;
        if ((_InterlockedDecrement(&refObject->refCount) & 0x3ff) == 0)
        {
            ((void (__fastcall *)(RefCounted_3710*))refObject->vtable[1])(refObject);
        }
    }
}
}   // namespace ns_nsWS_Caravan_ForEachValidWorkshop_lambda_68481d89

// @f4 0x140c039e0
namespace ns_TMenuFactory_Workshop_CaravanMenu_g_pWorkshop_CaravanMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu_Workshop_CaravanMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the Workshop_CaravanMenu creator with the UI, creating the UI on first use.  src: STRING "Workshop_CaravanMenu"
Registration* TMenuFactory_Workshop_CaravanMenu_g_pWorkshop_CaravanMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "Workshop_CaravanMenu", TMenuFactory_CreateMenu_Workshop_CaravanMenu, argument);
    return registration;
}
}   // namespace ns_TMenuFactory_Workshop_CaravanMenu_g_pWorkshop_CaravanMenuNameA_ctor

// @f4 0x140c03aa0
namespace ns_nsWS_Caravan_MessageData_ctor {
void nsWS_Caravan_MessageData_Clear(char*);
void UIMessage_ctor(char*);
extern char nsWS_Caravan_MessageData_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* nsWS_Caravan_MessageData_ctor(char* arg0)
{
    UIMessage_ctor(arg0);
    *reinterpret_cast<char**>(arg0) = nsWS_Caravan_MessageData_vftable;
    *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x40)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x50)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x58)) = 0;
    nsWS_Caravan_MessageData_Clear(arg0);
    return arg0;
}
}   // namespace ns_nsWS_Caravan_MessageData_ctor

// @f4 0x140c03b20
namespace ns_Workshop_CaravanMenu_FXWorkshopCaravanMenu_dtor {
void BSGFxShaderFXTarget_dtor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Workshop_CaravanMenu_FXWorkshopCaravanMenu_dtor(char* arg0)
{
    BSGFxShaderFXTarget_dtor((arg0 + 0x2C0));
    BSGFxShaderFXTarget_dtor((arg0 + 0x210));
    BSGFxShaderFXTarget_dtor((arg0 + 0x160));
    BSGFxShaderFXTarget_dtor((arg0 + 0xB0));
    BSGFxShaderFXTarget_dtor(arg0);
}
}   // namespace ns_Workshop_CaravanMenu_FXWorkshopCaravanMenu_dtor

// @f4 0x140c03b70
namespace ns_nsWS_Caravan_MessageData_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void UIMessage_dtor(void* self);
extern "C" uint8_t MemoryManager_Instance_uiinitFence[];
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint8_t IUIMessageData_vftable[];

struct Cls {
    void* vftable;
    uint8_t unk08[0x38];
    void* unk40;
    uint8_t unk48[8];
    void* unk50;
};

struct RefCounted {
    void** vtbl;
    volatile long refCount;
};

extern "C" void nsWS_Caravan_MessageData_dtor(Cls* self)
{
    void* ptr = self->unk50;
    if (ptr != nullptr) {
        if (*reinterpret_cast<uint32_t*>(MemoryManager_Instance_uiinitFence) != 2U) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, false);
        self->unk50 = nullptr;
    }
    RefCounted* rc = static_cast<RefCounted*>(self->unk40);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = rc->vtbl;
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    self->vftable = IUIMessageData_vftable;
    UIMessage_dtor(self);
}
}   // namespace ns_nsWS_Caravan_MessageData_dtor

// @f4 0x140c03c00
namespace ns_BSTSmartPointer_operator_assign_Workshop_CaravanMenu {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_Workshop_CaravanMenu(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_Workshop_CaravanMenu(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_Workshop_CaravanMenu

// @f4 0x140c03cd0
namespace ns_Workshop_CaravanMenu_FXWorkshopCaravanMenu_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0xb0];
};

struct Member210
{
	char data[0xb0];
};

struct Member2c0
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
	Member210 k210;
	Member2c0 k2c0;
};
void BSGFxShaderFXTarget_dtor(void* apThis);

Object* Workshop_CaravanMenu_FXWorkshopCaravanMenu_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	BSGFxShaderFXTarget_dtor(&apThis->k2c0);
	BSGFxShaderFXTarget_dtor(&apThis->k210);
	BSGFxShaderFXTarget_dtor(&apThis->k160);
	BSGFxShaderFXTarget_dtor(&apThis->kb0);
	BSGFxShaderFXTarget_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_Workshop_CaravanMenu_FXWorkshopCaravanMenu_scalar_deleting_dtor

// @f4 0x140c03d60
namespace ns_nsWS_Caravan_MessageData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace nsWS_Caravan {
    class MessageData;
}

void nsWS_Caravan_MessageData_dtor(nsWS_Caravan::MessageData* object);  // nsWS_Caravan::MessageData's destructor

// src: RTTI (slot 0 of nsWS_Caravan::MessageData's vtable, .?AVMessageData@nsWS_Caravan@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsWS_Caravan::MessageData* object, unsigned int flags)
{
    nsWS_Caravan_MessageData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsWS_Caravan_MessageData_scalar_deleting_dtor

// @f4 0x140c03dc0
namespace ns_Workshop_CaravanMenu_scalar_deleting_dtor {
struct Object;
class Type;

struct Membere0_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0xc8];
	Membere0_Object ke0;
};

class Type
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
	virtual void V12(Object*);
};

extern Type* Scaleform_Memory_pGlobalHeap;
extern void* Workshop_CaravanMenu_vftable_SWFToCodeFunctionHandler[];
extern void* Workshop_CaravanMenu_vftable_BSInputEventUser[];
unsigned __int64 HUDMode_QWorkshopCaravanMode();
void SendHUDMessage_PopHudMode(unsigned __int64);
void nsWS_Caravan_MessageData_dtor(void*);
void GameMenuBase_dtor(Object*);

Object* Workshop_CaravanMenu_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = Workshop_CaravanMenu_vftable_SWFToCodeFunctionHandler;
	apThis->pVtable10 = Workshop_CaravanMenu_vftable_BSInputEventUser;
	unsigned __int64 r0 = HUDMode_QWorkshopCaravanMode();
	SendHUDMessage_PopHudMode(r0);
	nsWS_Caravan_MessageData_dtor(&apThis->ke0);
	GameMenuBase_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Workshop_CaravanMenu_scalar_deleting_dtor

// @f4 0x140c03e30
namespace ns_nsWS_Caravan_MessageData_Clear {
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);
class DispatchInterface_50 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern unsigned char str_empty[];

uint64_t nsWS_Caravan_MessageData_Clear(uint64_t arg1)
{
    const uint32_t value1 = BSUntypedPointerHandle_21_5_hNull;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = BSStringT_char_1_DynamicMemoryManagementPol_Set((arg1 + 0x50), reinterpret_cast<uintptr_t>(str_empty), 0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (value7 == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x100;
        return callResult1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    const uint32_t atomicValue9 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue9 != 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x100;
        return callResult1;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_50*>(value7)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1));
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x100;
    return callResult2;
}
}   // namespace ns_nsWS_Caravan_MessageData_Clear

// @f4 0x140c03ea0
namespace ns_nsWS_Caravan_MessageData_CopyData {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, void* str, uint32_t flags);
extern "C" uint8_t str_empty[];

struct Cls {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1c[0x1c];
    void* unk38;
    void* unk40;
    uint32_t unk48;
    uint8_t unk4c[0x14];
    uint8_t unk60;
    uint8_t unk61;
    uint8_t unk62;
    uint8_t unk63;
    uint8_t unk64;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void nsWS_Caravan_MessageData_CopyData(Cls* self, Cls* other)
{
    self->unk18 = other->unk18;
    uint8_t* dst = reinterpret_cast<uint8_t*>(self) + 0x50;
    *reinterpret_cast<void**>(dst - 0x30) = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x20);
    *reinterpret_cast<void**>(dst - 0x28) = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x28);
    *reinterpret_cast<void**>(dst - 0x20) = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x30);
    void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x50);
    void* rdx = str_empty;
    if (rax != nullptr) {
        rdx = rax;
    }
    BSStringT_char_1_DynamicMemoryManagementPol_Set(dst, rdx, 0);
    void* rax2 = other->unk40;
    void* rcx = self->unk40;
    if (rax2 != rcx) {
        if (rax2 != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax2)->refCount);
        }
        self->unk40 = rax2;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    self->unk48 = other->unk48;
    self->unk38 = other->unk38;
    self->unk60 = other->unk60;
    self->unk61 = other->unk61;
    self->unk62 = other->unk62;
    self->unk63 = other->unk63;
    self->unk64 = other->unk64;
}
}   // namespace ns_nsWS_Caravan_MessageData_CopyData

// @f4 0x140c03fe0
namespace ns_BSScript_TypeTraits_BGSLocation_CreateVarFromValue_Workshop_CaravanMenu {
void BSScript_Internal_CreateVarFromValue_BGSLocation_Workshop_CaravanMenu(void* apThis);

void* BSScript_TypeTraits_BGSLocation_CreateVarFromValue_Workshop_CaravanMenu(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSLocation_Workshop_CaravanMenu(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocation_CreateVarFromValue_Workshop_CaravanMenu

// @f4 0x140c04000
namespace ns_BSScript_Variable_QNoneValue {
extern uint64_t BSScript_Variable_QNoneValue_noneVar;
extern uint64_t noneVar_uiValue;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern const char atexit_BSScript_Variable_QNoneValue_noneVar;

void atexit_atonexit(const char* name);

uint64_t* BSScript_Variable_QNoneValue()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar = 0;
        *(uint32_t*)&BSScript_Variable_QNoneValue_noneVar = 0;
        noneVar_uiValue = 0;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return &BSScript_Variable_QNoneValue_noneVar;
}
}   // namespace ns_BSScript_Variable_QNoneValue

// @f4 0x140c04050
namespace ns_BSScript_TypeTraits_BGSLocation_QTypeInfo_Workshop_CaravanMenu {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSLocation_QTypeInfo_Workshop_CaravanMenu(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[0x48 / 8](obj, 0x6b, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocation_QTypeInfo_Workshop_CaravanMenu

// @f4 0x142a8e5a0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu

// @f4 0x142a8e5d0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Workshop_CaravanMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Workshop_CaravanMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Workshop_CaravanMenu

// @f4 0x142a8e5e0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Workshop_CaravanMenu {
struct Matrix34
{
    float entry[3][4];
};

extern Matrix34 Scaleform_Render_Matrix3x4_float_Identity;

// Sets Scaleform_Render_Matrix3x4_float_Identity to the identity rotation.
void init_Scaleform_Render_Matrix3x4_float_Identity_Workshop_CaravanMenu()
{
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column)
            Scaleform_Render_Matrix3x4_float_Identity.entry[row][column] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Workshop_CaravanMenu

// @f4 0x142a8e630
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Workshop_CaravanMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Workshop_CaravanMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Workshop_CaravanMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Workshop_CaravanMenu

// @f4 0x142a8e640
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Workshop_CaravanMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Workshop_CaravanMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Workshop_CaravanMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Workshop_CaravanMenu

// @f4 0x142a8e650
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Workshop_CaravanMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Workshop_CaravanMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Workshop_CaravanMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Workshop_CaravanMenu

// @f4 0x142a8e660
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Workshop_CaravanMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Workshop_CaravanMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Workshop_CaravanMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Workshop_CaravanMenu

// @f4 0x142a8e670
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Workshop_CaravanMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Workshop_CaravanMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Workshop_CaravanMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Workshop_CaravanMenu

// @f4 0x142a8e680
namespace ns_init_DEG_15_Workshop_CaravanMenu {
extern float DEG_1_Workshop_CaravanMenu;
extern float DEG_15_Workshop_CaravanMenu;

// Derives one global setting from another at startup.
void init_DEG_15_Workshop_CaravanMenu()
{
    DEG_15_Workshop_CaravanMenu = DEG_1_Workshop_CaravanMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_Workshop_CaravanMenu

// @f4 0x142a8e6a0
namespace ns_init_DEG_1_Workshop_CaravanMenu {
extern float DEG_TO_RAD_Workshop_CaravanMenu;
extern float DEG_1_Workshop_CaravanMenu;

void init_DEG_1_Workshop_CaravanMenu()
{
    DEG_1_Workshop_CaravanMenu = DEG_TO_RAD_Workshop_CaravanMenu;
}
}   // namespace ns_init_DEG_1_Workshop_CaravanMenu

// @f4 0x142a8e6c0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Workshop_CaravanMenu {
extern unsigned char EmptyIdentifierSC_Workshop_CaravanMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Workshop_CaravanMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Workshop_CaravanMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Workshop_CaravanMenu

// @f4 0x142a8e6d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_Workshop_CaravanMenu {
extern float fHk2BSScaleSC_Workshop_CaravanMenu;
extern float fBS2HkScaleSC_Workshop_CaravanMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_Workshop_CaravanMenu()
{
    fBS2HkScaleSC_Workshop_CaravanMenu = 1.0f / fHk2BSScaleSC_Workshop_CaravanMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Workshop_CaravanMenu

// @f4 0x142a8e6f0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Workshop_CaravanMenu {
extern float DEG_15_Workshop_CaravanMenu;
extern float fMaxAngleToConsiderForwardC_Workshop_CaravanMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Workshop_CaravanMenu()
{
    fMaxAngleToConsiderForwardC_Workshop_CaravanMenu = DEG_15_Workshop_CaravanMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Workshop_CaravanMenu

// @f4 0x142a8e710
namespace ns_init_Movement_Constants_fSmallAngleS_Workshop_CaravanMenu {
extern float DEG_1_Workshop_CaravanMenu;
extern float fSmallAngleS_Workshop_CaravanMenu;

void init_Movement_Constants_fSmallAngleS_Workshop_CaravanMenu()
{
    fSmallAngleS_Workshop_CaravanMenu = DEG_1_Workshop_CaravanMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Workshop_CaravanMenu

// @f4 0x142a8e730
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Workshop_CaravanMenu {
extern float DEG_1_Workshop_CaravanMenu;
extern float fSmallAngleSpeedS_Workshop_CaravanMenu;

void init_Movement_Constants_fSmallAngleSpeedS_Workshop_CaravanMenu()
{
    fSmallAngleSpeedS_Workshop_CaravanMenu = DEG_1_Workshop_CaravanMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Workshop_CaravanMenu

// @f4 0x142a8e750
namespace ns_init_g_Workshop_CaravanMenuFactory {
struct MenuRegistry;
struct MenuRegistryStorage;
struct CaravanMenu;

extern MenuRegistry* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern MenuRegistryStorage BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;

MenuRegistry* UI_ctor(MenuRegistryStorage* storage);
CaravanMenu* TMenuFactory_CreateMenu_Workshop_CaravanMenu();
void UI_RegisterMenu(MenuRegistry* registry, const char* name, CaravanMenu* (*create)(), void* context);

void init_g_Workshop_CaravanMenuFactory()
{
    MenuRegistry* registry = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!registry)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = registry = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);

    return UI_RegisterMenu(registry, "Workshop_CaravanMenu", TMenuFactory_CreateMenu_Workshop_CaravanMenu, 0);
}
}   // namespace ns_init_g_Workshop_CaravanMenuFactory

// @f4 0x142a8e790
namespace ns_init_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_Workshop_CaravanMenu;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_Workshop_CaravanMenu, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu

// @f4 0x142a8e7c0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_Workshop_CaravanMenu[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu();

void init_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu()
{
    BSFixedString_ctor_char(sEmptyStateNameC_Workshop_CaravanMenu, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu

// @f4 0x142a8e7f0
namespace ns_init_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_Workshop_CaravanMenu;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu()
{
    BSFixedString_ctor_char(&sSelfVarNameC_Workshop_CaravanMenu, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu

// @f4 0x142a8e820
namespace ns_init_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu {
struct BSFixedString;
extern BSFixedString sStateVarNameC_Workshop_CaravanMenu;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu()
{
    BSFixedString_ctor_char(&sStateVarNameC_Workshop_CaravanMenu, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu

// @f4 0x142a8e850
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_Workshop_CaravanMenu[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_Workshop_CaravanMenu, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu

// @f4 0x142a8e880
namespace ns_init_bhkConvert_vBS2HkScaleSC_Workshop_CaravanMenu {
extern float fBS2HkScaleSC_Workshop_CaravanMenu;
extern float vBS2HkScaleSC_Workshop_CaravanMenu;
extern float vBS2HkScaleSC_m128_f32_1_Workshop_CaravanMenu;
extern float vBS2HkScaleSC_m128_f32_2_Workshop_CaravanMenu;

void init_bhkConvert_vBS2HkScaleSC_Workshop_CaravanMenu()
{
    const float value = fBS2HkScaleSC_Workshop_CaravanMenu;
    vBS2HkScaleSC_Workshop_CaravanMenu = value;
    vBS2HkScaleSC_m128_f32_1_Workshop_CaravanMenu = value;
    vBS2HkScaleSC_m128_f32_2_Workshop_CaravanMenu = value;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Workshop_CaravanMenu

// @f4 0x142a8e8b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_Workshop_CaravanMenu {
extern float fHk2BSScaleSC_Workshop_CaravanMenu;
extern float vHk2BSScaleSC_Workshop_CaravanMenu;
extern float vHk2BSScaleSC_m128_f32_1_Workshop_CaravanMenu;
extern float vHk2BSScaleSC_m128_f32_2_Workshop_CaravanMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_Workshop_CaravanMenu()
{
    vHk2BSScaleSC_Workshop_CaravanMenu = fHk2BSScaleSC_Workshop_CaravanMenu;
    vHk2BSScaleSC_m128_f32_1_Workshop_CaravanMenu = fHk2BSScaleSC_Workshop_CaravanMenu;
    vHk2BSScaleSC_m128_f32_2_Workshop_CaravanMenu = fHk2BSScaleSC_Workshop_CaravanMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Workshop_CaravanMenu

// @f4 0x142bd2310
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu

// @f4 0x142bd2370
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Workshop_CaravanMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Workshop_CaravanMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Workshop_CaravanMenu

// @f4 0x142bd2380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Workshop_CaravanMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Workshop_CaravanMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Workshop_CaravanMenu

// @f4 0x142bd2390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Workshop_CaravanMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Workshop_CaravanMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Workshop_CaravanMenu

// @f4 0x142bd23a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Workshop_CaravanMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Workshop_CaravanMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Workshop_CaravanMenu

// @f4 0x142bd23b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Workshop_CaravanMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Workshop_CaravanMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Workshop_CaravanMenu

// @f4 0x142bd23c0
namespace ns_atexit_BSScript_Variable_QNoneValue_noneVar {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSScript_Variable_QNoneValue_noneVar;
void BSScript_Variable_Cleanup(void *object);

void atexit_BSScript_Variable_QNoneValue_noneVar() { BSScript_Variable_Cleanup(&BSScript_Variable_QNoneValue_noneVar); }
}   // namespace ns_atexit_BSScript_Variable_QNoneValue_noneVar

// @f4 0x142bd23d0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_Workshop_CaravanMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu() { BSFixedString_dtor(&sBaseObjectNameC_Workshop_CaravanMenu); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu

// @f4 0x142bd23e0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_Workshop_CaravanMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu() { BSFixedString_dtor(&sEmptyStateNameC_Workshop_CaravanMenu); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu

// @f4 0x142bd23f0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_Workshop_CaravanMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu() { BSFixedString_dtor(&sSelfVarNameC_Workshop_CaravanMenu); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu

// @f4 0x142bd2400
namespace ns_atexit_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_Workshop_CaravanMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu() { BSFixedString_dtor(&sStateVarNameC_Workshop_CaravanMenu); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu

// @f4 0x142bd2410
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_Workshop_CaravanMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_Workshop_CaravanMenu); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu
