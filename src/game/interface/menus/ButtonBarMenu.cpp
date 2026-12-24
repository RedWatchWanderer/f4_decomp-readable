// Functions of game/interface/menus/ButtonBarMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>

// @f4 0x140b04c70
namespace ns_nsButtonBarMenu_ShowMenu {
extern void* BSTSingletonSDMBase_pinstanceS_35;

void* InterfaceStrings_QButtonBarMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void nsButtonBarMenu_ShowMenu()
{
    void* value = BSTSingletonSDMBase_pinstanceS_35;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QButtonBarMenu(), 1);
}
}   // namespace ns_nsButtonBarMenu_ShowMenu

// @f4 0x140b04ca0
namespace ns_nsButtonBarMenu_HideMenu {
extern void* BSTSingletonSDMBase_pinstanceS_35;

void* InterfaceStrings_QButtonBarMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void nsButtonBarMenu_HideMenu()
{
    void* value = BSTSingletonSDMBase_pinstanceS_35;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QButtonBarMenu(), 3);
}
}   // namespace ns_nsButtonBarMenu_HideMenu

// @f4 0x140b04cd0
namespace ns_nsButtonBarMenu_SetButtonHintData {
extern void* BSTSingletonSDMBase_pinstanceS_253;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_151;
extern char* BSTSingletonSDMBase_pinstanceS_8;

void* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(char* registry, char* base);
void BSTEventSource_ButtonBarMenuUpdateEvent_Notify(void* target, void* value);

struct ValueHolder {
    void* value;
    uint32_t flags;
};

void nsButtonBarMenu_SetButtonHintData(void* value)
{
    ValueHolder holder;
    holder.value = value;
    holder.flags = 0;

    void* instance = BSTSingletonSDMBase_pinstanceS_253;

    if (instance == 0)
    {
        instance = BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_151, BSTSingletonSDMBase_pinstanceS_8 + 0x10);
        BSTSingletonSDMBase_pinstanceS_253 = instance;
    }

    BSTEventSource_ButtonBarMenuUpdateEvent_Notify((char*)instance + 0x10, &holder);
}
}   // namespace ns_nsButtonBarMenu_SetButtonHintData

// @f4 0x140b04d30
namespace ns_nsButtonBarMenu_HideButtons {
extern "C" void* BSTSingletonSDMBase_pinstanceS_253;
extern "C" void* BSTSingletonSDMBase_pinstanceS_8;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_151;
extern "C" void* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(void* a, void* b);
extern "C" void BSTEventSource_ButtonBarMenuUpdateEvent_Notify(void* a, void* b);

struct Cls {
    void* ptr;
    uint32_t flag;
};

extern "C" void nsButtonBarMenu_HideButtons(void* self)
{
    void* p = BSTSingletonSDMBase_pinstanceS_253;
    Cls local;
    local.ptr = self;
    local.flag = 1;
    if (p == nullptr) {
        p = BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_151, static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_8) + 0x10);
        BSTSingletonSDMBase_pinstanceS_253 = p;
    }
    BSTEventSource_ButtonBarMenuUpdateEvent_Notify(static_cast<uint8_t*>(p) + 0x10, &local);
}
}   // namespace ns_nsButtonBarMenu_HideButtons

// @f4 0x140b04d90
namespace ns_ButtonHintData_ReadValues {
struct Object;

struct Member40_Object
{
	char data[0x51];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	unsigned char u91;
	unsigned char u92;
	unsigned char u93;
	unsigned char u94;
};

extern char string_626[];
extern char string_627[];
extern char string_628[];
extern char string_629[];
extern char string_630[];
unsigned __int64 BSGFxObject_GetMemberString(Object*, void*);
unsigned __int64 BSFixedStringCS_operator_shl(void*, unsigned __int64);
unsigned char BSGFxObject_GetMemberBool(Object*, void*);

void ButtonHintData_ReadValues(Object* apThis)
{
	unsigned __int64 r0 = BSGFxObject_GetMemberString(apThis, string_626);
	unsigned __int64 r1 = BSFixedStringCS_operator_shl(&apThis->k40, r0);
	unsigned __int64 v0 = r1;
	unsigned char r2 = BSGFxObject_GetMemberBool(apThis, string_627);
	apThis->u91 = (unsigned char)r2;
	unsigned __int64 v1 = r2;
	unsigned char r3 = BSGFxObject_GetMemberBool(apThis, string_628);
	apThis->u92 = (unsigned char)r3;
	unsigned __int64 v2 = r3;
	unsigned char r4 = BSGFxObject_GetMemberBool(apThis, string_629);
	apThis->u93 = (unsigned char)r4;
	unsigned __int64 v3 = r4;
	unsigned char r5 = BSGFxObject_GetMemberBool(apThis, string_630);
	unsigned __int64 v4 = r5;
	apThis->u94 = (unsigned char)v4;
}
}   // namespace ns_ButtonHintData_ReadValues

// @f4 0x140b04e20
namespace ns_ButtonHintData_ctor {
void BSGFxObject_ctor_Scaleform_GFx_Value();
char* BSGFxObject_GetMemberString(char*, const char*);
void BSFixedStringCS_ctor_char(char*, char*);
uint32_t BSGFxObject_GetMemberUInt(char*, const char*);
void BSFixedStringCS_ctor_void(char*);
uint8_t BSGFxObject_GetMemberBool(char*, const char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ButtonHintData_ctor(char* arg0)
{
    BSGFxObject_ctor_Scaleform_GFx_Value();
    char* result2 = BSGFxObject_GetMemberString(arg0, "PCKey");
    BSFixedStringCS_ctor_char((arg0 + 0x38), result2);
    char* result4 = BSGFxObject_GetMemberString(arg0, "ButtonText");
    BSFixedStringCS_ctor_char((arg0 + 0x40), result4);
    char* result6 = BSGFxObject_GetMemberString(arg0, "XenonButton");
    BSFixedStringCS_ctor_char((arg0 + 0x48), result6);
    char* result8 = BSGFxObject_GetMemberString(arg0, "PSNButton");
    BSFixedStringCS_ctor_char((arg0 + 0x50), result8);
    char* result10 = BSGFxObject_GetMemberString(arg0, "SecondaryPCKey");
    BSFixedStringCS_ctor_char((arg0 + 0x58), result10);
    char* result12 = BSGFxObject_GetMemberString(arg0, "SecondaryXenonButton");
    BSFixedStringCS_ctor_char((arg0 + 0x60), result12);
    char* result14 = BSGFxObject_GetMemberString(arg0, "SecondaryPSNButton");
    BSFixedStringCS_ctor_char((arg0 + 0x68), result14);
    uint32_t result16 = BSGFxObject_GetMemberUInt(arg0, "Justification");
    *reinterpret_cast<uint32_t*>((arg0 + 0x70)) = result16;
    BSFixedStringCS_ctor_void((arg0 + 0x78));
    BSFixedStringCS_ctor_void((arg0 + 0x80));
    char* result19 = BSGFxObject_GetMemberString(arg0, "DynamicMovieClipName");
    BSFixedStringCS_ctor_char((arg0 + 0x88), result19);
    uint8_t result21 = BSGFxObject_GetMemberBool(arg0, "hasSecondaryButton");
    *reinterpret_cast<uint8_t*>((arg0 + 0x90)) = result21;
    uint8_t result22 = BSGFxObject_GetMemberBool(arg0, "ButtonDisabled");
    *reinterpret_cast<uint8_t*>((arg0 + 0x91)) = result22;
    uint8_t result23 = BSGFxObject_GetMemberBool(arg0, "SecondaryButtonDisabled");
    *reinterpret_cast<uint8_t*>((arg0 + 0x92)) = result23;
    uint8_t result24 = BSGFxObject_GetMemberBool(arg0, "ButtonVisible");
    *reinterpret_cast<uint8_t*>((arg0 + 0x93)) = result24;
    uint8_t result25 = BSGFxObject_GetMemberBool(arg0, "ButtonFlashing");
    *reinterpret_cast<uint8_t*>((arg0 + 0x94)) = result25;
    return arg0;
}
}   // namespace ns_ButtonHintData_ctor

// @f4 0x140b04fb0
namespace ns_ButtonHintData_ImportValues {
struct ButtonInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* text;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint8_t unk90;
    uint8_t buttonDisabled;
    uint8_t secondaryDisabled;
    uint8_t buttonVisible;
    uint8_t buttonFlashing;
};

void BSFixedStringCS_operator_assign_BSFixedString(void** dest, void** source);
const char* BSFixedStringCS_QString(void** text);
void BSGFxObject_SetMemberString(ButtonInfo* info, const char* name, const char* value);
void BSGFxObject_SetMemberBool(ButtonInfo* info, const char* name, uint8_t value);

void ButtonHintData_ImportValues(ButtonInfo* dest, ButtonInfo* source)
{
    BSFixedStringCS_operator_assign_BSFixedString(&dest->text, &source->text);
    BSGFxObject_SetMemberString(dest, "ButtonText", BSFixedStringCS_QString(&dest->text));
    dest->buttonDisabled = source->buttonDisabled;
    BSGFxObject_SetMemberBool(dest, "ButtonDisabled", dest->buttonDisabled);
    dest->secondaryDisabled = source->secondaryDisabled;
    BSGFxObject_SetMemberBool(dest, "SecondaryButtonDisabled", dest->secondaryDisabled);
    dest->buttonVisible = source->buttonVisible;
    BSGFxObject_SetMemberBool(dest, "ButtonVisible", dest->buttonVisible);
    dest->buttonFlashing = source->buttonFlashing;
    BSGFxObject_SetMemberBool(dest, "ButtonFlashing", dest->buttonFlashing);
}
}   // namespace ns_ButtonHintData_ImportValues

// @f4 0x140b05080
namespace ns_ButtonHintData_SetButtonText {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

extern char string_626[];
unsigned __int64 BSFixedStringCS_operator_assign_BSFixedString(void*);
unsigned __int64 BSFixedStringCS_QString(void*);
void BSGFxObject_SetMemberString(Object*, void*, unsigned __int64);

void ButtonHintData_SetButtonText(Object* apThis)
{
	unsigned __int64 r0 = BSFixedStringCS_operator_assign_BSFixedString(&apThis->k40);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = BSFixedStringCS_QString(&apThis->k40);
	BSGFxObject_SetMemberString(apThis, string_626, r1);
}
}   // namespace ns_ButtonHintData_SetButtonText

// @f4 0x140b050d0
namespace ns_ButtonHintData_SetButtonDisabled {
void BSGFxObject_SetMemberBool(char*, const char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonHintData_SetButtonDisabled(char* p0, uint8_t p1)
{
    *reinterpret_cast<uint8_t*>((p0 + 0x91)) = p1;
    BSGFxObject_SetMemberBool(p0, "ButtonDisabled", p1);
}
}   // namespace ns_ButtonHintData_SetButtonDisabled

// @f4 0x140b050f0
namespace ns_ButtonHintData_SetSecondaryButtonDisabled {
void BSGFxObject_SetMemberBool(char*, const char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonHintData_SetSecondaryButtonDisabled(char* p0, uint8_t p1)
{
    *reinterpret_cast<uint8_t*>((p0 + 0x92)) = p1;
    BSGFxObject_SetMemberBool(p0, "SecondaryButtonDisabled", p1);
}
}   // namespace ns_ButtonHintData_SetSecondaryButtonDisabled

// @f4 0x140b05110
namespace ns_ButtonHintData_SetButtonVisible {
void BSGFxObject_SetMemberBool(char*, const char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonHintData_SetButtonVisible(char* p0, uint8_t p1)
{
    *reinterpret_cast<uint8_t*>((p0 + 0x93)) = p1;
    BSGFxObject_SetMemberBool(p0, "ButtonVisible", p1);
}
}   // namespace ns_ButtonHintData_SetButtonVisible

// @f4 0x140b05130
namespace ns_ButtonHintData_SetButtonFlashing {
// ButtonHintData_SetButtonFlashing: sets the button-flashing state and forwards it to the movie's
// "ButtonFlashing" property.

struct FlashingWidget
{
    void ButtonHintData_SetButtonFlashing(bool a_flashing);
    void BSGFxObject_SetMemberBool(const char* a_property, bool a_value);

    unsigned char pad00[0x94];
    bool flashing;
};

void FlashingWidget::ButtonHintData_SetButtonFlashing(bool a_flashing)
{
    flashing = a_flashing;
    BSGFxObject_SetMemberBool("ButtonFlashing", a_flashing);
}
}   // namespace ns_ButtonHintData_SetButtonFlashing

// @f4 0x140b05390
namespace ns_ButtonHintDataWithClone_onAnnounceDataChange {
void ButtonHintData_ReadValues(char*);
void ButtonHintData_ImportValues(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonHintDataWithClone_onAnnounceDataChange(char* p0)
{
    ButtonHintData_ReadValues(p0);
    ButtonHintData_ImportValues((p0 + 0x98), p0);
}
}   // namespace ns_ButtonHintDataWithClone_onAnnounceDataChange

// @f4 0x140b053c0
namespace ns_ButtonHintDataWithClone_onTextClick {
namespace Scaleform { namespace GFx {
class Value;
class FunctionHandler
{
public:
    struct Params;
};
} }

class BSGFxObject
{
public:
    bool Invoke(const char* methodName, Scaleform::GFx::Value* result);
};

class ButtonHintDataWithClone : public BSGFxObject
{
public:
    void onTextClick(const Scaleform::GFx::FunctionHandler::Params& params);
};

// Handler registered under the name "onTextClick": passes the click on to the movie object.
void ButtonHintDataWithClone::onTextClick(const Scaleform::GFx::FunctionHandler::Params&)
{
    Invoke("onTextClick", nullptr);
}
}   // namespace ns_ButtonHintDataWithClone_onTextClick

// @f4 0x140b056d0
namespace ns_ButtonHintDataVector_ctor {
struct Localm28;
struct Object;

struct Localm28
{
	char pad00[0x20];
};

struct Member58_Object
{
	char data[0x10];
};

struct Member68_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned int u40;
	char pad44[0x14];
	Member58_Object k58;
	Member68_Object k68;
};

extern char string_631[];
unsigned __int64 BSGFxObject_BSGFxObjectInit_ctor(void*, void*, unsigned int, unsigned int);
void BSGFxObject_ctor_Scaleform_GFx_Movie_BSGFxObject_BSGFxObjectInit(Object*, unsigned __int64, unsigned __int64);
void BSFixedStringCS_dtor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);

Object* ButtonHintDataVector_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	Localm28 kLocalm28;
	unsigned __int64 r0 = BSGFxObject_BSGFxObjectInit_ctor(&kLocalm28, string_631, 0, 0);
	BSGFxObject_ctor_Scaleform_GFx_Movie_BSGFxObject_BSGFxObjectInit(apThis, auiArg1, r0);
	BSFixedStringCS_dtor(&kLocalm28);
	apThis->u38 = 0;
	apThis->u40 = 0;
	BSTArrayHeapAllocator_ctor(&apThis->k58);
	BSTArrayBase_ctor(&apThis->k68);
	return apThis;
}
}   // namespace ns_ButtonHintDataVector_ctor

// @f4 0x140b05a20
namespace ns_ButtonHintDataVector_ClearSourceButtons {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetUndefined()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// A Scaleform object the game holds.  src: modding community (Buffout 4 PDB)
class BSGFxObject : public Scaleform::GFx::Value {
public:
    // BSGFxObject::Invoke  // src: modding community (Buffout 4 PDB)
    bool BSGFxObject_Invoke_char_Scaleform_GFx_Value_Scaleform_GFx_Value_u_int(const char* name, Scaleform::GFx::Value* result, Scaleform::GFx::Value* args, uint32_t count);
    // BSGFxObject::ClearElements  // src: modding community (Buffout 4 PDB)
    void ClearElements();
};

// One button hint.  src: modding community (Buffout 4 PDB)
struct ButtonHintDataWithClone;

// The button hints of a menu: a movie array of buttons.  src: modding community (Buffout 4 PDB)
class ButtonHintDataVector : public BSGFxObject {
public:
    // The hints, each owned by the array.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct HintArray {
        // BSTArray<std::unique_ptr<ButtonHintDataWithClone>,BSTArrayHeapAllocator>::Clear  // src: modding community (Buffout 4 PDB)
        void BSTArray_Clear_ButtonBarMenu(bool freeMemory);

        uint8_t storage[0x18];
    };

    // ButtonHintDataVector::ClearSourceButtons  // src: modding community (Buffout 4 PDB)
    void ClearSourceButtons();

    uint8_t pad020[0x18];  // src: reasoned (the source buttons start at +0x38)
    Scaleform::GFx::Value sourceButtons;
    HintArray hints;  // src: reasoned (+0x58)
};

// Forgets the source buttons and every hint, then empties the movie array.
void ButtonHintDataVector::ClearSourceButtons()
{
    sourceButtons.SetUndefined();
    hints.BSTArray_Clear_ButtonBarMenu(false);
    ClearElements();
}
}   // namespace ns_ButtonHintDataVector_ClearSourceButtons

// @f4 0x140b05a80
namespace ns_ButtonBarMenu_ctor {
class ButtonBarMenuUpdateEvent;
class BSGFxShaderFXTarget;
class BSGFxDisplayObject;

extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_52;
extern void* BSTSingletonSDMBase_pinstanceS_8;
extern void* BSTSingletonSDMBase_pinstanceS_253;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_151[0x68];
}

void GameMenuBase_ctor(void* menu);
void BSTValueEventSink_SaveLoadMessageStringEvent_ctor(void* sink);
bool BSScaleformManager_LoadMovie(void* scaleformMgr, void* menu, void* moviePtr, const char* menuName, const char* rootPath, uint32_t scaleMode, float backgroundAlpha);
void BSGFxObject_make_unique_ptr_ButtonHintDataVector_Scaleform_GFx_Movie(void* targetPtr, void* movie);
void BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(void* filterHolderPtr, void* menuObj);
void GameMenuBase_SetUpButtonBar(void* menu, void* filterHolder, const char* path, uint32_t colorType);
void BSGFxObject_make_unique_ptr_ButtonBarMenu_2(void* targetPtr, void* filterHolder, const char* path);
void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(void* shaderFXTarget, uint32_t colorType, float alpha);
void* BSGFxDisplayObjectScopedUpdate_ctor(void* displayInfo, void* displayObject);
void BSGFxDisplayObjectScopedUpdate_SetVisible(void* displayInfo, bool visible);
void BSGFxDisplayObjectScopedUpdate_dtor(void* displayInfo);
void BSGFxObject_make_unique_ptr_ButtonBarMenu(void* textFieldPtr, void* parentTarget, const char* path);
void BSGFxDisplayObject_SetText(void* textField, const char* text);
void* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(void* storage, void* globalEvent);
void BSTEventSource_ButtonBarMenuUpdateEvent_RegisterSink(void* eventSource, void* eventSink);

struct BSDisplayInfo {
    uint8_t data[0x1c8];
};

struct SaveLoadMessageSink {
    SaveLoadMessageSink() {
        BSTValueEventSink_SaveLoadMessageStringEvent_ctor(this);
    }

    uint8_t data[0x30];
};

struct BSTArrayShaderFXTarget {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void PushBack(BSGFxShaderFXTarget* const& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(BSGFxShaderFXTarget*));
        BSGFxShaderFXTarget** slot = static_cast<BSGFxShaderFXTarget**>(allocator.data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

class __declspec(novtable) GameMenuBase {
public:
    GameMenuBase() {
        GameMenuBase_ctor(this);
    }
    virtual void HandleSWFFunction();
    uint64_t refCountPad;
};

class __declspec(novtable) BSInputEventUser {
public:
    virtual void HandleInputEvent();
    uint8_t inputEventHandlingEnabled;
    uint8_t pad19[7];
    uint8_t menuObj[0x20];
    void* uiMovie;
    uint64_t customRendererName;
    uint64_t menuName;
    uint32_t menuFlags;
    uint32_t pad5c;
    uint32_t pad60;
    uint8_t depthPriority;
    uint8_t pad65[0xb];
    BSTArrayShaderFXTarget shaderFXObjects;
    BSGFxShaderFXTarget* filterHolder;
    BSGFxShaderFXTarget* buttonHintBar;
    uint8_t pad98[0x48];
};

template <class T>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent();
};

class ButtonBarMenu : public GameMenuBase, public BSInputEventUser, public BSTEventSink<ButtonBarMenuUpdateEvent> {
public:
    ButtonBarMenu();

    void* codeObject;
    BSGFxShaderFXTarget* messageHolder;
    BSGFxDisplayObject* messageTextField;
    SaveLoadMessageSink saveLoadMessageSink;
    bool showingMessage;
};

// src: RTTI
ButtonBarMenu::ButtonBarMenu()
    : codeObject(0),
      messageHolder(0),
      messageTextField(0),
      saveLoadMessageSink()
{
    menuFlags |= 0x80c900;
    showingMessage = false;
    depthPriority = 0x10;
    BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_52, this, &uiMovie, "ButtonBarMenu", "root1", 2, 0.0f);
    BSGFxObject_make_unique_ptr_ButtonHintDataVector_Scaleform_GFx_Movie(&codeObject, uiMovie);
    BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(&filterHolder, menuObj);
    BSGFxShaderFXTarget* holder = filterHolder;
    GameMenuBase_SetUpButtonBar(this, holder, "ButtonBarHolder_mc.ButtonHintBar_mc", 2);
    BSGFxObject_make_unique_ptr_ButtonBarMenu_2(&messageHolder, holder, "PromptMenuPanel_mc.MessageHolder_mc");

    BSGFxShaderFXTarget* msgHolder = messageHolder;
    shaderFXObjects.PushBack(msgHolder);

    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(msgHolder, 2, 1.0f);

    BSDisplayInfo displayInfo;
    BSGFxDisplayObjectScopedUpdate_SetVisible(BSGFxDisplayObjectScopedUpdate_ctor(&displayInfo, msgHolder), false);
    BSGFxDisplayObjectScopedUpdate_dtor(&displayInfo);

    BSGFxObject_make_unique_ptr_ButtonBarMenu(&messageTextField, msgHolder, "textField");
    BSGFxDisplayObject_SetText(messageTextField, 0);

    void* eventSource = BSTSingletonSDMBase_pinstanceS_253;
    if (!eventSource) {
        eventSource = BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_151, static_cast<char*>(BSTSingletonSDMBase_pinstanceS_8) + 0x10);
        BSTSingletonSDMBase_pinstanceS_253 = eventSource;
    }
    BSTEventSource_ButtonBarMenuUpdateEvent_RegisterSink(static_cast<char*>(eventSource) + 0x10, static_cast<BSTEventSink<ButtonBarMenuUpdateEvent>*>(this));
}
}   // namespace ns_ButtonBarMenu_ctor

// @f4 0x140b05de0
namespace ns_ButtonBarMenu_SetButtonHintData {
uint64_t BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(uint64_t, uint32_t, float);
uint64_t ButtonHintDataVector_SetSourceButtons(uint64_t, uint64_t);
uint64_t BSGFxObject_Invoke_char_Scaleform_GFx_Value_Scaleform_GFx_Value_u_int(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t);
uint64_t Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(uint64_t, uint64_t, uint64_t);

extern float real_3f800000;
extern unsigned char string_564[];

void ButtonBarMenu_SetButtonHintData(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe8);
    const float value2 = real_3f800000;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(value4, value3, value2);
    ButtonHintDataVector_SetSourceButtons(value1, arg2 + 0xb0);
    localState1.value1 = 0;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    localState1.value2 = value8;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    localState1.value3 = value10;
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    localState1.value4 = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    if ((static_cast<uint8_t>((value14 >> 6)) & 1) == 0) {
        const uint64_t value15 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
        const uint64_t callResult3 = BSGFxObject_Invoke_char_Scaleform_GFx_Value_Scaleform_GFx_Value_u_int((value15 + 8), reinterpret_cast<uintptr_t>(string_564), 0, reinterpret_cast<uintptr_t>(&localState1), 1);
        const uint32_t value17 = localState1.value2;
        *reinterpret_cast<uint32_t*>(arg1 + 0x58) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x58) | 0x404);
        if ((static_cast<uint8_t>((value17 >> 6)) & 1) == 0) {
            return;
        }
        const uint64_t value19 = localState1.value3;
        const uint64_t value20 = localState1.value1;
        const uint64_t callResult4 = Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value20, reinterpret_cast<uintptr_t>(&localState1), value19);
        return;
    }
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value1);
    localState1.value1 = value15;
    const uint64_t callResult3 = Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(value15, reinterpret_cast<uintptr_t>(&localState1), value10);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    const uint64_t callResult4 = BSGFxObject_Invoke_char_Scaleform_GFx_Value_Scaleform_GFx_Value_u_int((value18 + 8), reinterpret_cast<uintptr_t>(string_564), 0, reinterpret_cast<uintptr_t>(&localState1), 1);
    const uint32_t value20 = localState1.value2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x58) | 0x404);
    if ((static_cast<uint8_t>((value20 >> 6)) & 1) == 0) {
        return;
    }
    const uint64_t value22 = localState1.value3;
    const uint64_t value23 = localState1.value1;
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value23, reinterpret_cast<uintptr_t>(&localState1), value22);
    return;
}
}   // namespace ns_ButtonBarMenu_SetButtonHintData

// @f4 0x140b05ed0
namespace ns_ButtonBarMenu_HideButtons {
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* apVal, void* apData) throw();
        void ObjectRelease(Value* apVal, void* apData) throw();
    };
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    void* mValue;
    void* mExtra;

    bool IsManaged() const { return (Type >> 6) & 1; }
    Value(const Value& other)
        : pObjectInterface(0), Type(other.Type), mValue(other.mValue), mExtra(other.mExtra) {
        if (IsManaged()) {
            pObjectInterface = other.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue);
        }
    }
    ~Value() {
        if (IsManaged())
            pObjectInterface->ObjectRelease(this, mValue);
    }
    void SetUndefined() {
        if (IsManaged()) {
            pObjectInterface->ObjectRelease(this, mValue);
            pObjectInterface = 0;
        }
        Type = 0;
    }
    bool operator==(const Value& other) const throw();
};
}
}

class ButtonHintDataWithClone;

template <class T, class Allocator>
class BSTArray {
public:
    void Clear(bool freeMem) throw();
};

class BSGFxObject : public Scaleform::GFx::Value {
public:
    void* unknown20;
    void* unknown28;
    void* unknown30;
    Scaleform::GFx::Value SourceButtons;
    BSTArray<std::unique_ptr<ButtonHintDataWithClone>, BSTArrayHeapAllocator> hints;

    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, unsigned count) throw();
    void ClearElements() throw();
};

struct ButtonHintBar {
    char unused[0xb0];
    Scaleform::GFx::Value SourceButtons;
};

struct MovieHolder {
    void* header;
    BSGFxObject root;
};

struct GameMenuBase {
    char unused[0x58];
    unsigned int flags;
    char unused2[0x34];
    struct MovieHolder* movie;
};

struct ButtonBarMenu : GameMenuBase {
    char unused3[0x50];
    BSGFxObject* spButtonHintDataVector;
    char unused4[0x40];
    bool QueueCollectGarbage;
    void HideButtons(const ButtonHintBar& arSourceButtonBar);
};

// src: PC_PDB_2019 0x140b05ed0
void ButtonBarMenu::HideButtons(const ButtonHintBar& arSourceButtonBar) {
    BSGFxObject* hintObject = spButtonHintDataVector;
    if (hintObject->SourceButtons == arSourceButtonBar.SourceButtons) {
        hintObject->SourceButtons.SetUndefined();
        hintObject->hints.Clear(false);
        hintObject->ClearElements();
        Scaleform::GFx::Value gfxParamsA(*hintObject);
        movie->root.Invoke("SetButtonHintData", 0, &gfxParamsA, 1);
        flags &= 0xfffffbfb;
        QueueCollectGarbage = true;
    }
}
}   // namespace ns_ButtonBarMenu_HideButtons

// @f4 0x140b05ff0
namespace ns_ButtonBarMenu_ShouldHandleEvent {
struct A2
{
    uint8_t  m_auGap00[8];
    uint32_t m_uField8;
    uint8_t  m_auGap0c[4];
    uint32_t m_uField10;
};

struct Self
{
    uint8_t m_auGap00[0x48];
    uint8_t m_uFlags48;
};

extern "C" bool IMenu_ShouldHandleEvent(void* self, A2* a2);

bool ButtonBarMenu_ShouldHandleEvent(Self* self, A2* a2)
{
    return (self->m_uFlags48 & 4) > 0
        && (IMenu_ShouldHandleEvent(self, a2)
            || (a2->m_uField8 == 1 && a2->m_uField10 == 1));
}
}   // namespace ns_ButtonBarMenu_ShouldHandleEvent

// @f4 0x140b06030
namespace ns_ButtonBarMenu_ProcessMessage {
struct Event
{
    uint8_t  unk00[0x10];
    uint32_t type; // 0x10
};

struct Object;
int IMenu_ProcessMessage(Object* object, const Event* event);

struct Object
{
    int ButtonBarMenu_ProcessMessage(const Event* event);

    uint8_t unk00[0x58];
    uint8_t flags; // 0x58
};

int Object::ButtonBarMenu_ProcessMessage(const Event* event)
{
    switch (event->type)
    {
    case 1:
    case 3:
        return 0;
    case 5:
        if ((flags & 4) > 0)
        {
            IMenu_ProcessMessage(this, event);
        }
        break;
    case 11:
        return IMenu_ProcessMessage(this, event);
    }
    return 2;
}
}   // namespace ns_ButtonBarMenu_ProcessMessage

// @f4 0x140b062c0
namespace ns_ButtonBarMenu_ProcessEvent {
struct Owner_140b062c0;
void ButtonBarMenu_SetButtonHintData(Owner_140b062c0* owner, void* data); // kind 0
void ButtonBarMenu_HideButtons(Owner_140b062c0* owner, void* data); // kind 1


struct Event
{
    void*    data; // 0x00
    uint32_t kind; // 0x08
};

// The owner's event sink, embedded at 0xe0.
struct Sink
{
    int ButtonBarMenu_ProcessEvent(const Event* event);

    Owner_140b062c0* Owner() { return (Owner_140b062c0*)((char*)this - 0xe0); }
};

int Sink::ButtonBarMenu_ProcessEvent(const Event* event)
{
    switch (event->kind)
    {
    case 0:
        ButtonBarMenu_SetButtonHintData(Owner(), event->data);
        break;
    case 1:
        ButtonBarMenu_HideButtons(Owner(), event->data);
        break;
    }
    return 0;
}
}   // namespace ns_ButtonBarMenu_ProcessEvent

// @f4 0x140b06320
namespace ns_lambda_3224a76e_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3224a76e_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3224a76e_operator_call

// @f4 0x140b063a0
namespace ns_lambda_77af5f3f_operator_call {
struct TrackedObject;
struct ObjectTracker;

// Singleton holding the tracker at 0x200.
struct TrackerOwner
{
    uint8_t pad000[0x200];
    uint8_t tracker[8];  // 0x200
};

extern TrackerOwner* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* tracker, TrackedObject* object, uint32_t value);

// Visitor that hands every object to the global tracker with a fixed value.
struct TrackObjectVisitor
{
    uint32_t value;

    bool lambda_77af5f3f_operator_call(TrackedObject* const& object);
};

// Tracks one object (if any); never stops the walk.
bool TrackObjectVisitor::lambda_77af5f3f_operator_call(TrackedObject* const& object)
{
    if (object)
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->tracker, object, value);
    return false;
}
}   // namespace ns_lambda_77af5f3f_operator_call

// @f4 0x140b06430
namespace ns_lambda_73d131a8_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_73d131a8_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_73d131a8_operator_call

// @f4 0x140b06480
namespace ns_lambda_73d131a8_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_73d131a8_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_73d131a8_helper_func_cdecl

// @f4 0x140b06500
namespace ns_lambda_9399ab74_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_9399ab74_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_9399ab74_operator_call

// @f4 0x140b06520
namespace ns_lambda_9399ab74_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_9399ab74_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, sink);
    return true;
}
}   // namespace ns_lambda_9399ab74_helper_func_cdecl

// @f4 0x140b06550
namespace ns_BSTArray_Add_BSTFunction_ButtonHintDataWithClone {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BSTFunction_ButtonHintDataWithClone(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_Add_BSTFunction_ButtonHintDataWithClone

// @f4 0x140b065b0
namespace ns_BSTArray_Add_ButtonHintDataWithClone {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_ButtonHintDataWithClone(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_Add_ButtonHintDataWithClone

// @f4 0x140b06610
namespace ns_UsesBSGFXFunctionHandler_AddFunction_ButtonHintDataWithClone_ButtonBarMenu {
namespace Scaleform { namespace GFx {
class Value
{
public:
    void* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uint64_t DataAux;
};
class FunctionHandler { public: struct Params; };
} }

class BSFixedStringCS
{
public:
    void* pData;
};

extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern unsigned int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, unsigned int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSGFxObject
{
public:
    Scaleform::GFx::Value value;
};

class BSGFxFunctionBase;

class UsesBSGFXFunctionHandler : public BSTArrayHeapAllocator
{
public:
    template <class T>
    void AddFunction(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler::Params&), const BSFixedStringCS& arFuncName);

    BSTArrayBase base;      // 0x10
};

class BSGFxFunctionBase
{
public:
    BSGFxFunctionBase(UsesBSGFXFunctionHandler& arOwner, const BSFixedStringCS& arFuncName, const Scaleform::GFx::Value& arFlashObject) throw();
    virtual void Call(void* params);

    char pad[0x18];
};

class ButtonHintData : public BSGFxObject, public UsesBSGFXFunctionHandler
{
public:
    char pad[0x78];
};

class ButtonHintDataWithClone : public ButtonHintData
{
public:
    void Dummy(const Scaleform::GFx::FunctionHandler::Params& params);
    ButtonHintData ClonedButton;
};

template <class T>
class BSTFunction : public BSGFxFunctionBase
{
public:
    typedef void (T::*Fn)(const Scaleform::GFx::FunctionHandler::Params&);

    BSTFunction(T* apOwner, Fn aFunc, const BSFixedStringCS& arFuncName)
        : BSGFxFunctionBase(*apOwner, arFuncName, apOwner->value), pFunc(aFunc), pOwner(apOwner)
    {
    }

    virtual void Call(void* params);

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    Fn pFunc;       // 0x20
    T* pOwner;      // 0x30
};

// src: PC_PDB_2019 0x140b06610
template <>
void UsesBSGFXFunctionHandler::AddFunction<ButtonHintDataWithClone>(ButtonHintDataWithClone& arOwner,
    void (ButtonHintDataWithClone::*pMemberFunc)(const Scaleform::GFx::FunctionHandler::Params&),
    const BSFixedStringCS& arFuncName)
{
    BSGFxFunctionBase* pFunc;
    {
        pFunc = new BSTFunction<ButtonHintDataWithClone>(&arOwner, pMemberFunc, arFuncName);
    }
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, 8);
    if (index != 0xffffffff)
    {
        BSGFxFunctionBase** slot = (BSGFxFunctionBase**)data + index;
        if (slot)
            *slot = pFunc;
    }
}
}   // namespace ns_UsesBSGFXFunctionHandler_AddFunction_ButtonHintDataWithClone_ButtonBarMenu

// @f4 0x140b06710
namespace ns_UsesBSGFXFunctionHandler_AddFunction_ButtonHintDataWithClone_ButtonBarMenu_2 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

// First base of the hint data: 0x20 bytes with its own vtable.
struct HintPrimaryBase {
    virtual void Unk00();
    uint8_t unk08[0x18];
};

// Second base of the hint at +0x20; the callback base keeps a pointer to it.
struct HintCallbackTarget {
    uint64_t unk00;
};

// src: RTTI
class ButtonHintDataWithClone : public HintPrimaryBase, public HintCallbackTarget {
};

// Shared part of every bound callback; built by its own constructor.
struct FunctionBase {
    uint8_t unk08[0x18];
};

void BSGFxFunctionBase_ctor(void* function, HintCallbackTarget* target, void* arg1, void* arg2);

// A member function of an object, called back later.  src: RTTI (class key)
template <class T>
class BSTFunction : public FunctionBase {
public:
    typedef void (T::*Method)();

    BSTFunction(T* object, Method method) : method(method), object(object) {}
    virtual void Invoke();

    Method method;
    T* object;
};

typedef BSTFunction<ButtonHintDataWithClone> HintFunction;

// Builds the shared part with its constructor, then the bound method on top of it.
inline HintFunction* ConstructHintFunction(void* memory, ButtonHintDataWithClone* hint, HintFunction::Method method, void* arg1, void* arg2)
{
    BSGFxFunctionBase_ctor(memory, hint, arg1, arg2);
    return new (memory) HintFunction(hint, method);
}

// Array of the hint's bound callbacks.
struct HintFunctionArray : BSTArrayHeapAllocator, BSTArrayBase {
    // Appends one callback pointer.
    void PushBack(HintFunction* function)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(HintFunction*));
        if (index != 0xFFFFFFFF)
            new (static_cast<HintFunction**>(data) + index) HintFunction*(function);
    }

    void UsesBSGFXFunctionHandler_AddFunction_ButtonHintDataWithClone(ButtonHintDataWithClone* hint, HintFunction::Method method, void* arg1, void* arg2);
};

// Binds a method of the hint into a new callback and appends it to the array (a null entry when allocation fails).
void HintFunctionArray::UsesBSGFXFunctionHandler_AddFunction_ButtonHintDataWithClone(ButtonHintDataWithClone* hint, HintFunction::Method method, void* arg1, void* arg2)
{
    void* memory = MemoryManager_Allocate(GetMemoryManager(), sizeof(HintFunction), 0, false);
    HintFunction* function = memory ? ConstructHintFunction(memory, hint, method, arg1, arg2) : 0;
    PushBack(function);
}
}   // namespace ns_UsesBSGFXFunctionHandler_AddFunction_ButtonHintDataWithClone_ButtonBarMenu_2

// @f4 0x140b068b0
namespace ns_Find_ButtonBarMenu {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ButtonBarMenu(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ButtonBarMenu

// @f4 0x140b06900
namespace ns_Find_ButtonBarMenu_2 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_ButtonBarMenu_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ButtonBarMenu_2

// @f4 0x140b06950
namespace ns_BSTSingletonSDM_InitSDM_ButtonBarMenu {
struct GlobalEventRegistry;
struct ButtonBarMenuUpdateEventSource
{
    ButtonBarMenuUpdateEventSource* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(GlobalEventRegistry* registry);
};

extern ButtonBarMenuUpdateEventSource* BSTSingletonSDMBase_pinstanceS_253;
extern ButtonBarMenuUpdateEventSource BSTSingletonSDMOpStaticBuffer_cBuffer_151;

void BSTSingletonSDM_InitSDM_ButtonBarMenu(GlobalEventRegistry* registry)
{
    if (!BSTSingletonSDMBase_pinstanceS_253)
        BSTSingletonSDMBase_pinstanceS_253 = BSTSingletonSDMOpStaticBuffer_cBuffer_151.BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(registry);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_ButtonBarMenu

// @f4 0x140b06980
namespace ns_BSTSingletonSDMBase_InitSDM_ButtonBarMenu {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_151[];
extern void* BSTSingletonSDMBase_pinstanceS_253;
void* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_ButtonBarMenu(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_253 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_253 = BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_151, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ButtonBarMenu

// @f4 0x140b069b0
namespace ns_IsInArray_ButtonBarMenu {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTEventSink<ButtonBarMenuUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkButtonBarMenuUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkButtonBarMenuUpdateEvent* a, const BSTEventSinkButtonBarMenuUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkButtonBarMenuUpdateEventPtrArray& array, BSTEventSinkButtonBarMenuUpdateEvent*& key, BSTEventSinkButtonBarMenuUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkButtonBarMenuUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ButtonBarMenu

// @f4 0x140b06a10
namespace ns_IsInArray_ButtonBarMenu_2 {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkButtonBarMenuUpdateEventPtrArray& array, BSTEventSinkButtonBarMenuUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkButtonBarMenuUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ButtonBarMenu_2

// @f4 0x140b06a70
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_SaveLoadMessageStringEvent {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_187;
extern Owner* BSTSingletonSDMBase_pinstanceS_8;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_86;
Owner* BSTGlobalEvent_EventSource_ctor_HUDDataModel_4(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_SaveLoadMessageStringEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_SaveLoadMessageStringEvent(Item* item)
{
    if (!BSTSingletonSDMBase_pinstanceS_187)
        BSTSingletonSDMBase_pinstanceS_187 = BSTGlobalEvent_EventSource_ctor_HUDDataModel_4(&BSTSingletonSDMOpStaticBuffer_cBuffer_86, &BSTSingletonSDMBase_pinstanceS_8->part);
    BSTEventSource_BSTValueRequestEvent_SaveLoadMessageStringEvent_Notify(&BSTSingletonSDMBase_pinstanceS_187->part, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_SaveLoadMessageStringEvent

// @f4 0x140b06ac0
namespace ns_BSTGlobalEvent_Notify_ButtonBarMenuUpdateEvent {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_253;
extern Owner* BSTSingletonSDMBase_pinstanceS_8;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_151;
Owner* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_ButtonBarMenuUpdateEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_ButtonBarMenuUpdateEvent(Item* item)
{
    if (!BSTSingletonSDMBase_pinstanceS_253)
        BSTSingletonSDMBase_pinstanceS_253 = BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_151, &BSTSingletonSDMBase_pinstanceS_8->part);
    BSTEventSource_ButtonBarMenuUpdateEvent_Notify(&BSTSingletonSDMBase_pinstanceS_253->part, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_ButtonBarMenuUpdateEvent

// @f4 0x140b06b10
namespace ns_BSTGlobalEvent_RegisterSink_ButtonBarMenuUpdateEvent {
struct BSTEventSink;

struct BSTEventSource {
    void RegisterSink(BSTEventSink* sink);
};

struct EventHolder {
    uint8_t header[0x10];
    BSTEventSource source;
};

extern EventHolder* BSTSingletonSDMBase_pinstanceS_253;
extern EventHolder BSTSingletonSDMOpStaticBuffer_cBuffer_151;
// The object whose member at +0x10 is handed to the holder when it is first created.
struct HolderOwner {
    uint8_t header[0x10];
    uint8_t member;
};

extern HolderOwner* BSTSingletonSDMBase_pinstanceS_8;

EventHolder* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(EventHolder* holder, void* arg);

void BSTGlobalEvent_RegisterSink_ButtonBarMenuUpdateEvent(BSTEventSink* sink)
{
    if (!BSTSingletonSDMBase_pinstanceS_253) {
        BSTSingletonSDMBase_pinstanceS_253 = BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_151, &BSTSingletonSDMBase_pinstanceS_8->member);
    }
    BSTSingletonSDMBase_pinstanceS_253->source.RegisterSink(sink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_ButtonBarMenuUpdateEvent

// @f4 0x140b06cd0
namespace ns_BSGFxObject_make_unique_ptr_ButtonBarMenu_2 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_ButtonBarMenu_2(Object** slot, char* source, void* argument)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace ns_BSGFxObject_make_unique_ptr_ButtonBarMenu_2

// @f4 0x140b06f10
namespace ns_BSTArray_ctor_ButtonBarMenu {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ButtonBarMenu(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ButtonBarMenu

// @f4 0x140b06f30
namespace ns_BSTArray_ctor_ButtonBarMenu_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ButtonBarMenu_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ButtonBarMenu_2

// @f4 0x140b06fb0
namespace ns_BSTEventSource_ButtonBarMenuUpdateEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140B06FB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140B06FB0();
};

// Starts unlocked with empty lists.
LockedLists140B06FB0::LockedLists140B06FB0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ButtonBarMenuUpdateEvent_ctor
