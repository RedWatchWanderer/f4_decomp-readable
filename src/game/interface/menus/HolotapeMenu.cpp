// Functions of game/interface/menus/HolotapeMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <new>
#include "NiObject.h"

// @f4 0x140b81d00
namespace ns_HolotapeMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool HolotapeMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_HolotapeMenu_lambda_3917b636_operator_call

// @f4 0x140b81d50
namespace ns_HolotapeMenu_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HolotapeMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_HolotapeMenu_lambda_4b841932_operator_call

// @f4 0x140b81da0
namespace ns_HolotapeDataManager_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// The array's heap block, set up by the engine's constructor for it.
struct HeapBlock : BSTArrayHeapAllocator {
    HeapBlock() throw() { BSTArrayHeapAllocator_ctor(this); }
};

// The array's element count, set up by the engine's constructor for it.
struct ElementCount : BSTArrayBase {
    ElementCount() throw() { BSTArrayBase_ctor(this); }
};

// The engine's dynamic array, as far as its construction goes.
struct Array : HeapBlock, ElementCount {};

class HolotapeDataManager;

// The one instance of the manager.
extern HolotapeDataManager* BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;

// Makes a class keep a pointer to its single instance.  src: modding community (BSTSingletonSDM)
template <class T>
struct BSTSingletonSDM {
    BSTSingletonSDM() throw() { BSTSingletonSDMBase_pinstanceS_HolotapeDataManager = static_cast<T*>(this); }

    uint8_t unk00;
};

// Keeps the data of the holotapes.  src: RTTI
class HolotapeDataManager : public BSTSingletonSDM<HolotapeDataManager> {
public:
    HolotapeDataManager() throw();
    virtual void Unk00() throw();

    Array unk10;
};

// Registers itself as the single instance and starts out with an empty array.
HolotapeDataManager::HolotapeDataManager() throw()
{
}
}   // namespace ns_HolotapeDataManager_ctor

// @f4 0x140b81e00
namespace ns_HolotapeDataManager_dtor {
void BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_dtor(char*);
extern char HolotapeDataManager_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void HolotapeDataManager_dtor(char* p0)
{
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x10)) = HolotapeDataManager_vftable;
    BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_dtor((p0 + 0x10));
    BSTSingletonSDMBase_pinstanceS_HolotapeDataManager = 0;
}
}   // namespace ns_HolotapeDataManager_dtor

// @f4 0x140b81e30
namespace ns_HolotapeDataManager_QueryHolotapeData {
struct Tag {};

struct HolotapeDataManager;
struct Object2;
struct Object3;
struct Object4;

struct HolotapeDataManager
{
    uint8_t pad0[0x10];
    Object4* m10;
    uint8_t pad18[0x8];
    int m20;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

extern "C" void BSFixedString_operator_assign(void*, void*);

bool HolotapeDataManager_QueryHolotapeData(HolotapeDataManager* apThis, Object2* astrKey, void* val, Tag)
{
    int value;
    Object4* value2;
    void* value3;
    int cur = 0;
    Object3* cur2;
    value = apThis->m20;
    if (value != 0)
    {
        value2 = apThis->m10;
        value3 = astrKey->m0;
        cur2 = (Object3*)value2;
        do
        {
            if ((void*)cur2->m0 == (void*)value3)
            {
                goto L_37;
            }
            cur = cur + 1;
            cur2 = (Object3*)((uint8_t*)cur2 + 0x10);
        } while (((unsigned int)(cur)) < (unsigned int)value);
    }
    return false;
    L_37: ;
    BSFixedString_operator_assign(val, (uint8_t*)&value2->m8 + (((unsigned __int64)(unsigned int)cur) << 4));
    return true;
}
}   // namespace ns_HolotapeDataManager_QueryHolotapeData

// @f4 0x140b81fb0
namespace ns_HolotapeDataManager_SaveGame {
// addr: 0x140b81fb0

class BSFixedString
{
public:
    const char* BSFixedString_QString() const;   // QString
    void* pData;
};

struct HolotapeSaveData
{
    BSFixedString name;
    BSFixedString value;
};

class BGSSaveGameBuffer
{
public:
    void* pUnk00;
    char* pBuffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t auiSize);   // ExpandBuffer
    void BGSSaveGameBuffer_SaveString(const char* apString, uint32_t auiFlags);   // SaveString
    void BGSSaveGameBuffer_SaveVariableSizedValue_part(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta);   // SaveDataEndian
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = iBufferPosition + auiSize;
        if (uiNewPos > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiNewPos;
    }
    void SaveData(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta)
    {
        if (auiSize == 4)
            Put(*static_cast<const uint32_t*>(apData), auiSize);
        else
            BGSSaveGameBuffer_SaveVariableSizedValue_part(apData, auiSize, auiType, auiMeta);
    }
};

class LocalHolotapeDataManager
{
public:
    uint8_t pad00[16];
    HolotapeSaveData* pHolotapesData;
    uint32_t uiCapacity;
    uint32_t uiPad1c;
    uint32_t uiSize;
    void HolotapeDataManager_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: public symbol name, PC_PDB_2019 0x140b81fb0 HolotapeDataManager::SaveGame
void LocalHolotapeDataManager::HolotapeDataManager_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t uiNum = uiSize;
    apSaveGameBuffer->SaveData(&uiNum, 4, 1, 0);
    for (uint32_t i = 0; i < uiNum; ++i)
    {
        apSaveGameBuffer->BGSSaveGameBuffer_SaveString(pHolotapesData[i].name.BSFixedString_QString(), 0);
        apSaveGameBuffer->BGSSaveGameBuffer_SaveString(pHolotapesData[i].value.BSFixedString_QString(), 0);
    }
}
}   // namespace ns_HolotapeDataManager_SaveGame

// @f4 0x140b82230
namespace ns_HolotapeDataManager_Revert {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Pair
{
    BSFixedString first;        // 0x00
    BSFixedString second;       // 0x08
};

struct PairArray : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10

    void Clear();
};

void PairArray::Clear()
{
    if (data)
    {
        uint32_t count = base.size;
        if (count)
        {
            Pair* p = (Pair*)data;
            for (uint32_t i = 0; i < count; ++i)
            {
                p[i].second.~BSFixedString();
                p[i].first.~BSFixedString();
            }
        }
        Deallocate();
        base.size = 0;
    }
}

struct Owner
{
    char pad00[0x10];
    PairArray array;      // 0x10

    void HolotapeDataManager_Revert();
};

void Owner::HolotapeDataManager_Revert()
{
    array.Clear();
}
}   // namespace ns_HolotapeDataManager_Revert

// @f4 0x140b824f0
namespace ns_HolotapeMenu_dtor {
extern const void* HolotapeMenu_vftable_SWFToCodeFunctionHandler[];   // HolotapeMenu, SWFToCodeFunctionHandler part
extern const void* HolotapeMenu_vftable_BSInputEventUser[];   // HolotapeMenu, BSInputEventUser part
extern const void* HolotapeMenu_vftable[];   // HolotapeMenu, menu open/close sink part
extern const void* BSTEventSink_MenuOpenCloseEvent_vftable[];   // BSTEventSink<MenuOpenCloseEvent>

// The menu open/close event source inside UI.
struct MenuEventSource {
    void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(void* sink);
};

struct UIStandIn {
    void* unk00;
    void* unk08;
    void* unk10;
    MenuEventSource menuOpenCloseEventSource;   // 0x18
};

class MenuCursor {
public:
    void UnregisterCursor();
};

extern UIStandIn* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern MenuCursor* BSTSingletonSDMBase_pinstanceS_MenuCursor;

// Sound handle array: heap block and count.
struct SoundHandleArray {
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    static void BSTArrayBase_dtor(BSTArrayBase* array);
    static void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
};

class HolotapeMenu;
void GameMenuBase_dtor(HolotapeMenu* menu);

class HolotapeMenu {
public:
    const void* const* vtable;            // 0x00
    void* unk08;
    const void* const* inputVtable;       // 0x10
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    const void* const* sinkVtable;        // 0xE0
    SoundHandleArray RegisteredSoundsA;   // 0xE8
    bool bUseOwnCursor;                   // 0x100
    bool bIsMinigame;                     // 0x101

    void HolotapeMenu_dtor();

protected:
    void ClearSounds();
};

// Destroys the holotape menu: stops its sounds, leaves the menu event source and releases the cursor.
void HolotapeMenu::HolotapeMenu_dtor()
{
    vtable = HolotapeMenu_vftable_SWFToCodeFunctionHandler;
    inputVtable = HolotapeMenu_vftable_BSInputEventUser;
    sinkVtable = HolotapeMenu_vftable;
    ClearSounds();
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuOpenCloseEventSource.BSTEventSource_MenuOpenCloseEvent_UnregisterSink(&sinkVtable);
    if (bUseOwnCursor)
        BSTSingletonSDMBase_pinstanceS_MenuCursor->UnregisterCursor();
    RegisteredSoundsA.Destroy();
    sinkVtable = BSTEventSink_MenuOpenCloseEvent_vftable;
    GameMenuBase_dtor(this);
}
}   // namespace ns_HolotapeMenu_dtor

// @f4 0x140b825c0
namespace ns_HolotapeMenu_OnButtonEventRelease {
class BSFixedString {
public:
    explicit BSFixedString(const char* apStr) throw();
    BSFixedString(const BSFixedString& arRhs);
    ~BSFixedString();

    void* pData;
};


namespace Scaleform {
namespace GFx {

class Movie;

class Value {
public:
    enum ValueType : uint32_t {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,
        VT_Closure = 0x0B,
        VT_TypeMask = 0x8F,
        VT_ManagedBit = 0x40
    };

    union ValueUnion {
        long IValue;
        unsigned long UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        const wchar_t* pStringW;
        void* pData;
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj) throw();
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj) throw();
        bool RemoveElements(void* pdata, uint32_t idx, int count);
    };

    __forceinline Value() throw() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    __forceinline Value(uint32_t v) : pObjectInterface(nullptr), Type(VT_UInt) { mValue.UIValue = v; }
    __forceinline Value(bool v) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.BValue = v; }
    __forceinline Value(double v) : pObjectInterface(nullptr), Type(VT_Number) { mValue.NValue = v; }

    __forceinline ~Value() throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    __forceinline bool IsManagedValue() const throw() {
        return (Type & VT_ManagedBit) != 0;
    }

    __forceinline bool IsDisplayObject() const throw() {
        return (Type & VT_TypeMask) == VT_DisplayObject;
    }

    __forceinline void ReleaseManagedValue() throw() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    __forceinline void SetBoolean(bool v) throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    __forceinline void SetUInt(uint32_t v) throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }

    __forceinline void SetNumber(double v) throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    __forceinline void SetString(const char* p) throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = p;
    }

    __forceinline bool GetBool() const throw() { return mValue.BValue; }
    __forceinline int32_t GetInt() const throw() { return mValue.IValue; }
    __forceinline uint32_t GetUInt() const throw() { return mValue.UIValue; }
    __forceinline double GetNumber() const throw() { return mValue.NValue; }

    __forceinline bool GetMember(const char* name, Value* pval) const throw() {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    __forceinline bool SetMember(const char* name, const Value& val) throw() {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    __forceinline bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs) throw() {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    __forceinline bool ClearElements() throw() {
        return pObjectInterface->RemoveElements(mValue.pData, 0, -1);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        uint32_t ArgCount;
        void* pUserData;
    };

    virtual ~FunctionHandler();
    virtual void Call(const Params& aParams) = 0;

    uint32_t RefCount;
};

}
}


class HolotapeMenu {
public:
    virtual ~HolotapeMenu();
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
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName) throw();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Close() throw();
    char pad0[0x18];
    Scaleform::GFx::Value uiMovie;
    char pad1[0x101 - 0x40];
    bool bIsMinigame;
};

extern BSFixedString UserEvents_QCancel_CancelStr;
extern int UserEvents_QCancel_local_static_guard;
extern void atexit_UserEvents_QCancel_CancelStr();
int atexit(void (*)());

// src: PC_PDB_2019 0x140b825c0
bool HolotapeMenu::OnButtonEventRelease(const BSFixedString& arEventName) throw()
{
    bool bhandledVal = false;
    if (!(UserEvents_QCancel_local_static_guard & 1)) {
        UserEvents_QCancel_local_static_guard |= 1;
        new (&UserEvents_QCancel_CancelStr) BSFixedString("Cancel");
        atexit(atexit_UserEvents_QCancel_CancelStr);
    }
    if (arEventName.pData == UserEvents_QCancel_CancelStr.pData) {
        if (bIsMinigame) {
            uiMovie.Invoke("ConfirmQuit", 0, 0, 0);
        } else {
            Scaleform::GFx::Value result;
            if (uiMovie.IsDisplayObject()) {
                uiMovie.Invoke("HandleCancelPress", &result, 0, 0);
            }
            if (!((result.Type & Scaleform::GFx::Value::VT_TypeMask) == Scaleform::GFx::Value::VT_Boolean && result.GetBool())) {
                Close();
                bhandledVal = true;
            }
        }
    }
    return bhandledVal;
}
}   // namespace ns_HolotapeMenu_OnButtonEventRelease

// @f4 0x140b82720
namespace ns_HolotapeMenu_MapCodeObjectFunctions {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(char*, const char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HolotapeMenu_MapCodeObjectFunctions(char* arg0)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "executeCommand", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "notifyScripts", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "closeHolotape", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "playSound", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "registerSound", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "playRegisteredSound", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "pauseRegisteredSound", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "stopRegisteredSound", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "getTextReplaceID", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "getTextReplaceValue", 9);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "getHighscore", 0xA);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "setHighscore", 0xB);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "getSaveData", 0xC);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "setSaveData", 0xD);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "playActionAnim", 0xE);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "playLeftAnim", 0xF);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "playRightAnim", 0x10);
}
}   // namespace ns_HolotapeMenu_MapCodeObjectFunctions

// @f4 0x140b831d0
namespace ns_HolotapeMenu_ShowHolotapeInPipboy {
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern unsigned char HolotapeMenu_strHolotapePath[];

void BSFixedString_operator_assign(void*, void*);
void* InterfaceStrings_QPipboyHolotapeMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void HolotapeMenu_ShowHolotapeInPipboy(void* object)
{
    BSFixedString_operator_assign(HolotapeMenu_strHolotapePath, object);
    void* value = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QPipboyHolotapeMenu(), 1);
}
}   // namespace ns_HolotapeMenu_ShowHolotapeInPipboy

// @f4 0x140b83210
namespace ns_HolotapeMenu_ShowHolotapeInTerminal {
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern unsigned char HolotapeMenu_strHolotapePath[];

void BSFixedString_operator_assign(void*, void*);
void* InterfaceStrings_QTerminalHolotapeMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void HolotapeMenu_ShowHolotapeInTerminal(void* object)
{
    BSFixedString_operator_assign(HolotapeMenu_strHolotapePath, object);
    void* value = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QTerminalHolotapeMenu(), 1);
}
}   // namespace ns_HolotapeMenu_ShowHolotapeInTerminal

// @f4 0x140b83250
namespace ns_HolotapeMenu_CanHandleWhenDisabled {
extern "C" void BSFixedString_ctor_char(void* self, const char* str);
extern "C" void atexit_atonexit(void* self);

extern "C" uint32_t UserEvents_QJump_local_static_guard;
extern "C" uint64_t UserEvents_QJump_JumpStr;
extern "C" uint8_t atexit_UserEvents_QJump_JumpStr;

extern "C" bool HolotapeMenu_CanHandleWhenDisabled(void* unused, void* obj)
{
    if ((UserEvents_QJump_local_static_guard & 1U) == 0) {
        UserEvents_QJump_local_static_guard |= 1U;
        BSFixedString_ctor_char(&UserEvents_QJump_JumpStr, "Jump");
        atexit_atonexit(&atexit_UserEvents_QJump_JumpStr);
    }
    return *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(obj) + 0x28) == UserEvents_QJump_JumpStr;
}
}   // namespace ns_HolotapeMenu_CanHandleWhenDisabled

// @f4 0x140b833d0
namespace ns_HolotapeMenu_ShouldHandleEvent {
extern "C" bool IMenu_ShouldHandleEvent(void* self, void* param);

extern "C" bool HolotapeMenu_ShouldHandleEvent(uint8_t* self, uint8_t* param)
{
    if (self[0xF1] == 0 || self[0xF0] == 0 || *reinterpret_cast<uint32_t*>(param + 0x10) != 4) {
        if (!IMenu_ShouldHandleEvent(self, param)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_HolotapeMenu_ShouldHandleEvent

// @f4 0x140b834d0
namespace ns_HolotapeMenu_ClearSounds {
// src: PC_PDB_2019 0x140b834d0
// HolotapeMenu::ClearSounds
// Releases every registered sound handle and frees the menu's sound list.

class MenuOpenCloseEvent;

// One entry of the menu's sound list.
class BSSoundHandle
{
public:
	bool Release(bool a_fadeOut);

	uint32_t m_handle;   // 0x0
	bool m_playing;      // 0x4
};

// The menu's sound list: element storage from the heap allocator, count in the base.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink();
	virtual void Receive(const Event* a_event);
};

// The menu base: nothing here is used by the sound list, only its extent matters.
class GameMenuBase
{
private:
	unsigned char m_state[224];
};

class HolotapeMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent>
{
protected:
	void ClearSounds();

	BSTArray<BSSoundHandle, BSTArrayHeapAllocator> RegisteredSoundsA;   // 0xe8
	bool bUseOwnCursor;                                                 // 0x100
	bool bIsMinigame;                                                   // 0x101
};

void HolotapeMenu::ClearSounds()
{
	BSTArray<BSSoundHandle, BSTArrayHeapAllocator>& sounds = RegisteredSoundsA;
	BSSoundHandle* pSound = sounds.size == 0 ? 0 : static_cast<BSSoundHandle*>(sounds.data);
	BSSoundHandle* pEnd = sounds.size == 0 ? 0 : static_cast<BSSoundHandle*>(sounds.data) + sounds.size;
	while (pSound != pEnd)
	{
		pSound->Release(false);
		++pSound;
	}
	if (sounds.data)
	{
		sounds.Deallocate();
		sounds.size = 0;
	}
}
}   // namespace ns_HolotapeMenu_ClearSounds

// @f4 0x140b835d0
namespace ns_HolotapeMenu_GetTextReplaceFormID {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
};

struct MovieValue {
    void* objects;
    uint32_t type;
    union {
        uint32_t number;
        void* data;
    } value;
};

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objects, MovieValue* value, void* data);
TESForm* HolotapeMenu_GetTextReplaceForm(void* a, void* b);
bool TESFile_GetSmallFile(TESFile* file);

void HolotapeMenu_GetTextReplaceFormID(void* a, void* b, MovieValue* out)
{
    TESForm* form = HolotapeMenu_GetTextReplaceForm(a, b);
    if (form) {
        TESFile* file = form->GetFile(0);
        uint32_t mask;
        if (file && TESFile_GetSmallFile(file))
            mask = 0xfff;
        else
            mask = 0xffffff;
        uint32_t id = form->formID & mask;
        if ((bool)((out->type >> 6) & 1)) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(out->objects, out, out->value.data);
            out->objects = 0;
        }
        out->type = 4;
        out->value.number = id;
    }
}
}   // namespace ns_HolotapeMenu_GetTextReplaceFormID

// @f4 0x140b83740
namespace ns_HolotapeMenu_lambda_1992e45b_operator_call {
class Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Update();      // 0x30
};

struct Visitor
{
    uint32_t HolotapeMenu_lambda_1992e45b_operator_call(Object* object);
};

// Visit callback: updates the object (if any) and continues (1).
uint32_t Visitor::HolotapeMenu_lambda_1992e45b_operator_call(Object* object)
{
    if (object)
        object->Update();
    return 1;
}
}   // namespace ns_HolotapeMenu_lambda_1992e45b_operator_call

// @f4 0x140b83770
namespace ns_HolotapeMenu_lambda_1992e45b_helper_func_cdecl {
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
int HolotapeMenu_lambda_1992e45b_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_HolotapeMenu_lambda_1992e45b_helper_func_cdecl

// @f4 0x140b837c0
namespace ns_HolotapeMenu_lambda_ea6bc415_operator_call {
void ExtraDataList_GetUniqueID(char*, char*, char*);
char* ExtraDataList_GetOriginalReference(char*, uint64_t*);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(char*, char*);
extern char* pPlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t HolotapeMenu_lambda_ea6bc415_operator_call(char* arg0, char* arg1)
{
    uint64_t out1;
    char* value1 = pPlayer_2;
    char* value2 = *reinterpret_cast<char**>((value1 + 0xA40));
    char* value3 = *reinterpret_cast<char**>(arg1);
    if (value3 == value2) {
        char* value4 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value6 = *reinterpret_cast<char**>(arg0);
        char* value7 = *reinterpret_cast<char**>((value4 + 0x18));
        ExtraDataList_GetUniqueID(value7, value6, value5);
        char* value9 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value10 = *reinterpret_cast<char**>((value9 + 0x18));
        char* result11 = ExtraDataList_GetOriginalReference(value10, &out1);
        char* value12 = *reinterpret_cast<char**>((arg0 + 0x10));
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(result11, value12);
    }
    char* value15 = *reinterpret_cast<char**>(arg0);
    uint16_t value16 = *reinterpret_cast<uint16_t*>(value15);
    bool value17 = value16 == 0;
    return value17;
}
}   // namespace ns_HolotapeMenu_lambda_ea6bc415_operator_call

// @f4 0x140b83850
namespace ns_HolotapeMenu_lambda_c18c960f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool HolotapeMenu_lambda_c18c960f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_HolotapeMenu_lambda_c18c960f_operator_call

// @f4 0x140b838d0
namespace ns_HolotapeMenu_lambda_024f705e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool HolotapeMenu_lambda_024f705e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_HolotapeMenu_lambda_024f705e_operator_call

// @f4 0x140b83950
namespace ns_HolotapeMenu_lambda_0a2d529a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool HolotapeMenu_lambda_0a2d529a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_HolotapeMenu_lambda_0a2d529a_operator_call

// @f4 0x140b839d0
namespace ns_HolotapeMenu_lambda_b00bfedc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool HolotapeMenu_lambda_b00bfedc_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_HolotapeMenu_lambda_b00bfedc_operator_call

// @f4 0x140b83a50
namespace ns_HolotapeMenu_lambda_f4c58d94_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool HolotapeMenu_lambda_f4c58d94_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_HolotapeMenu_lambda_f4c58d94_operator_call

// @f4 0x140b83ae0
namespace ns_HolotapeMenu_lambda_ed6d6aa6_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HolotapeMenu_lambda_ed6d6aa6_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_HolotapeMenu_lambda_ed6d6aa6_operator_call

// @f4 0x140b83b30
namespace ns_HolotapeMenu_lambda_ed6d6aa6_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HolotapeMenu_lambda_ed6d6aa6_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_HolotapeMenu_lambda_ed6d6aa6_helper_func_cdecl

// @f4 0x140b83bb0
namespace ns_HolotapeMenu_lambda_9145afbe_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HolotapeMenu_lambda_9145afbe_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_HolotapeMenu_lambda_9145afbe_operator_call

// @f4 0x140b83bd0
namespace ns_HolotapeMenu_lambda_9145afbe_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool HolotapeMenu_lambda_9145afbe_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_HolotapeMenu_lambda_9145afbe_helper_func_cdecl

// @f4 0x140b83c20
namespace ns_HolotapeMenu_lambda_a70a7345_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HolotapeMenu_lambda_a70a7345_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_HolotapeMenu_lambda_a70a7345_operator_call

// @f4 0x140b83c70
namespace ns_HolotapeMenu_lambda_a70a7345_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HolotapeMenu_lambda_a70a7345_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_HolotapeMenu_lambda_a70a7345_helper_func_cdecl

// @f4 0x140b83cd0
namespace ns_HolotapeMenu_lambda_5e11f943_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool HolotapeMenu_lambda_5e11f943_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_HolotapeMenu_lambda_5e11f943_operator_call

// @f4 0x140b83cf0
namespace ns_HolotapeMenu_lambda_5e11f943_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool HolotapeMenu_lambda_5e11f943_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, sink);
    return true;
}
}   // namespace ns_HolotapeMenu_lambda_5e11f943_helper_func_cdecl

// @f4 0x140b83d20
namespace ns_HolotapeMenu_lambda_ba16328c_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool HolotapeMenu_lambda_ba16328c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_HolotapeMenu_lambda_ba16328c_operator_call

// @f4 0x140b83d40
namespace ns_HolotapeMenu_lambda_ba16328c_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool HolotapeMenu_lambda_ba16328c_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, sink);
    return true;
}
}   // namespace ns_HolotapeMenu_lambda_ba16328c_helper_func_cdecl

// @f4 0x140b83e30
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ea6bc415 {
class TESObjectREFR;
class TESBoundObject;
class HandleManager;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : m_kHandle(other.m_kHandle) {}

    Handle m_kHandle;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arUniqueID, unsigned int& arBaseID) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReference() const;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        void* unk00;
        uint32_t uiRefCount;
        Stack* pNextStack;
        BSTSmartPointer<ExtraDataList> pExtra;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

struct DefaultObjectData
{
    TESBoundObject* GetHolotapeObject() const { return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const uint8_t*>(this) + 0xa40); }
};

extern DefaultObjectData* pPlayer_2;

struct HolotapeFinder
{
    unsigned short& uniqueID;
    unsigned int& baseID;
    NiPointer<TESObjectREFR>& reference;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const
    {
        if (item.pObject == pPlayer_2->GetHolotapeObject())
        {
            item.pStackData->pExtra->GetUniqueID(uniqueID, baseID);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(item.pStackData->pExtra->GetOriginalReference(), reference);
        }
        return static_cast<BSContainer::ForEachResult>(uniqueID == 0);
    }
};

struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const BGSInventoryItem* begin() const { return size == 0 ? 0 : static_cast<const BGSInventoryItem*>(data); }
    const BGSInventoryItem* end() const { return size == 0 ? 0 : static_cast<const BGSInventoryItem*>(data) + size; }

    BSContainer::ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ea6bc415(const HolotapeFinder& functor) const;
};


// src: PC_PDB_2019 0x140b83e30
BSContainer::ForEachResult InventoryItemArray::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ea6bc415(const HolotapeFinder& functor) const
{
    const BGSInventoryItem* it = begin();
    const BGSInventoryItem* last = end();
    if (it != last)
    {
        BSContainer::ForEachResult result;
        do
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
            ++it;
        } while (it != last);
        return result;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ea6bc415

// @f4 0x140b83f00
namespace ns_BGSInventoryList_ForEach_lambda_ea6bc415 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_ea6bc415(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ea6bc415(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ea6bc415 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_ea6bc415(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ea6bc415(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_ea6bc415

// @f4 0x140b83f50
namespace ns_TESContainer_ForEachContainerObject_lambda_34c92a66 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESBoundObject {};
class BGSNote : public TESBoundObject {};
class TESObjectREFR;
template <class T> class NiPointer;
class HandleManager;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle&);
    unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>&, NiPointer<T>&);
};

class ExtraDataList {
public:
    void GetUniqueID(unsigned short&, unsigned int&) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReference() const;
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* ptr;
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class PlayerCharacter {
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18; // meaning unknown
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38; // meaning unknown
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58; // meaning unknown
    uint64_t uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78; // meaning unknown
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98; // meaning unknown
    uint64_t uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8; // meaning unknown
    uint64_t uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8; // meaning unknown
    uint64_t uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8; // meaning unknown
    uint64_t uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118; // meaning unknown
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138; // meaning unknown
    uint64_t uiUnknown140, uiUnknown148, uiUnknown150, uiUnknown158; // meaning unknown
    uint64_t uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178; // meaning unknown
    uint64_t uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198; // meaning unknown
    uint64_t uiUnknown1A0, uiUnknown1A8, uiUnknown1B0, uiUnknown1B8; // meaning unknown
    uint64_t uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8; // meaning unknown
    uint64_t uiUnknown1E0, uiUnknown1E8, uiUnknown1F0, uiUnknown1F8; // meaning unknown
    uint64_t uiUnknown200, uiUnknown208, uiUnknown210, uiUnknown218; // meaning unknown
    uint64_t uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238; // meaning unknown
    uint64_t uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258; // meaning unknown
    uint64_t uiUnknown260, uiUnknown268, uiUnknown270, uiUnknown278; // meaning unknown
    uint64_t uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298; // meaning unknown
    uint64_t uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8; // meaning unknown
    uint64_t uiUnknown2C0, uiUnknown2C8, uiUnknown2D0, uiUnknown2D8; // meaning unknown
    uint64_t uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8; // meaning unknown
    uint64_t uiUnknown300, uiUnknown308, uiUnknown310, uiUnknown318; // meaning unknown
    uint64_t uiUnknown320, uiUnknown328, uiUnknown330, uiUnknown338; // meaning unknown
    uint64_t uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358; // meaning unknown
    uint64_t uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378; // meaning unknown
    uint64_t uiUnknown380, uiUnknown388, uiUnknown390, uiUnknown398; // meaning unknown
    uint64_t uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8; // meaning unknown
    uint64_t uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8; // meaning unknown
    uint64_t uiUnknown3E0, uiUnknown3E8, uiUnknown3F0, uiUnknown3F8; // meaning unknown
    uint64_t uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418; // meaning unknown
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438; // meaning unknown
    uint64_t uiUnknown440, uiUnknown448, uiUnknown450, uiUnknown458; // meaning unknown
    uint64_t uiUnknown460, uiUnknown468, uiUnknown470, uiUnknown478; // meaning unknown
    uint64_t uiUnknown480, uiUnknown488, uiUnknown490, uiUnknown498; // meaning unknown
    uint64_t uiUnknown4A0, uiUnknown4A8, uiUnknown4B0, uiUnknown4B8; // meaning unknown
    uint64_t uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8; // meaning unknown
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8; // meaning unknown
    uint64_t uiUnknown500, uiUnknown508, uiUnknown510, uiUnknown518; // meaning unknown
    uint64_t uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538; // meaning unknown
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558; // meaning unknown
    uint64_t uiUnknown560, uiUnknown568, uiUnknown570, uiUnknown578; // meaning unknown
    uint64_t uiUnknown580, uiUnknown588, uiUnknown590, uiUnknown598; // meaning unknown
    uint64_t uiUnknown5A0, uiUnknown5A8, uiUnknown5B0, uiUnknown5B8; // meaning unknown
    uint64_t uiUnknown5C0, uiUnknown5C8, uiUnknown5D0, uiUnknown5D8; // meaning unknown
    uint64_t uiUnknown5E0, uiUnknown5E8, uiUnknown5F0, uiUnknown5F8; // meaning unknown
    uint64_t uiUnknown600, uiUnknown608, uiUnknown610, uiUnknown618; // meaning unknown
    uint64_t uiUnknown620, uiUnknown628, uiUnknown630, uiUnknown638; // meaning unknown
    uint64_t uiUnknown640, uiUnknown648, uiUnknown650, uiUnknown658; // meaning unknown
    uint64_t uiUnknown660, uiUnknown668, uiUnknown670, uiUnknown678; // meaning unknown
    uint64_t uiUnknown680, uiUnknown688, uiUnknown690, uiUnknown698; // meaning unknown
    uint64_t uiUnknown6A0, uiUnknown6A8, uiUnknown6B0, uiUnknown6B8; // meaning unknown
    uint64_t uiUnknown6C0, uiUnknown6C8, uiUnknown6D0, uiUnknown6D8; // meaning unknown
    uint64_t uiUnknown6E0, uiUnknown6E8, uiUnknown6F0, uiUnknown6F8; // meaning unknown
    uint64_t uiUnknown700, uiUnknown708, uiUnknown710, uiUnknown718; // meaning unknown
    uint64_t uiUnknown720, uiUnknown728, uiUnknown730, uiUnknown738; // meaning unknown
    uint64_t uiUnknown740, uiUnknown748, uiUnknown750, uiUnknown758; // meaning unknown
    uint64_t uiUnknown760, uiUnknown768, uiUnknown770, uiUnknown778; // meaning unknown
    uint64_t uiUnknown780, uiUnknown788, uiUnknown790, uiUnknown798; // meaning unknown
    uint64_t uiUnknown7A0, uiUnknown7A8, uiUnknown7B0, uiUnknown7B8; // meaning unknown
    uint64_t uiUnknown7C0, uiUnknown7C8, uiUnknown7D0, uiUnknown7D8; // meaning unknown
    uint64_t uiUnknown7E0, uiUnknown7E8, uiUnknown7F0, uiUnknown7F8; // meaning unknown
    uint64_t uiUnknown800, uiUnknown808, uiUnknown810, uiUnknown818; // meaning unknown
    uint64_t uiUnknown820, uiUnknown828, uiUnknown830, uiUnknown838; // meaning unknown
    uint64_t uiUnknown840, uiUnknown848, uiUnknown850, uiUnknown858; // meaning unknown
    uint64_t uiUnknown860, uiUnknown868, uiUnknown870, uiUnknown878; // meaning unknown
    uint64_t uiUnknown880, uiUnknown888, uiUnknown890, uiUnknown898; // meaning unknown
    uint64_t uiUnknown8A0, uiUnknown8A8, uiUnknown8B0, uiUnknown8B8; // meaning unknown
    uint64_t uiUnknown8C0, uiUnknown8C8, uiUnknown8D0, uiUnknown8D8; // meaning unknown
    uint64_t uiUnknown8E0, uiUnknown8E8, uiUnknown8F0, uiUnknown8F8; // meaning unknown
    uint64_t uiUnknown900, uiUnknown908, uiUnknown910, uiUnknown918; // meaning unknown
    uint64_t uiUnknown920, uiUnknown928, uiUnknown930, uiUnknown938; // meaning unknown
    uint64_t uiUnknown940, uiUnknown948, uiUnknown950, uiUnknown958; // meaning unknown
    uint64_t uiUnknown960, uiUnknown968, uiUnknown970, uiUnknown978; // meaning unknown
    uint64_t uiUnknown980, uiUnknown988, uiUnknown990, uiUnknown998; // meaning unknown
    uint64_t uiUnknown9A0, uiUnknown9A8, uiUnknown9B0, uiUnknown9B8; // meaning unknown
    uint64_t uiUnknown9C0, uiUnknown9C8, uiUnknown9D0, uiUnknown9D8; // meaning unknown
    uint64_t uiUnknown9E0, uiUnknown9E8, uiUnknown9F0, uiUnknown9F8; // meaning unknown
    uint64_t uiUnknownA00, uiUnknownA08, uiUnknownA10, uiUnknownA18; // meaning unknown
    uint64_t uiUnknownA20, uiUnknownA28, uiUnknownA30, uiUnknownA38; // meaning unknown
    // Current holotape name is a guess.
    BGSNote* pCurrentHolotape;
};
static_assert(offsetof(PlayerCharacter, pCurrentHolotape) == 0xA40, "current holotape offset");
extern PlayerCharacter* pPlayer_2;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class ContainerObject {
public:
    unsigned int uiCount;
    TESBoundObject* pObject;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;

    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);
};

// The caller's own lambda (its type name is not in the symbols); capture names are inferred from the
// inventory and extra-data accesses.
struct HolotapeVisitor {
    unsigned short& uniqueID;
    unsigned int& ownerID;
    NiPointer<TESObjectREFR>& originalReference;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& current) const {
        if (current.pObject == pPlayer_2->pCurrentHolotape) {
            current.spStackData->spExtra->GetUniqueID(uniqueID, ownerID);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                current.spStackData->spExtra->GetOriginalReference(), originalReference);
        }
        return uniqueID == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

struct lambda_34c92a667274eb1602739241884cb969 {
    BGSInventoryItem& item;
    const HolotapeVisitor& visitor;

    BSContainer::ForEachResult operator()(const ContainerObject* entry) const {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (entry) {
            unsigned int count = entry->uiCount;
            BGSInventoryItem& current = item;
            current.pObject = entry->pObject;
            if (current.spStackData)
                current.spStackData->uiCount = count < 1 ? 1 : count;
            result = visitor(item);
        }
        return result;
    }
};

// src: PC_PDB_2019 0x140b83f50
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    using namespace BSContainer;
    ForEachResult result = kContinue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        result = arFunc(pContainerObjectsA[i]);
        if (result != kContinue)
            i = uiNumContainerObjects;
    }
    return result;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject(const lambda_34c92a667274eb1602739241884cb969&);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_34c92a66

// @f4 0x140b840e0
namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_ctor

// @f4 0x140b84100
namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_ctor_HolotapeMenu {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSSoundHandle_BSTArrayHeapAllocator_ctor_HolotapeMenu(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_ctor_HolotapeMenu

// @f4 0x140b84190
namespace ns_TMenuFactory_PipboyHolotapeMenu_g_pPipboyHolotapeMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_PipboyHolotapeMenu_g_pPipboyHolotapeMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PipboyHolotapeMenu creator with the UI, creating the UI on first use.  src: STRING "PipboyHolotapeMenu"
Registration* TMenuFactory_PipboyHolotapeMenu_g_pPipboyHolotapeMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PipboyHolotapeMenu", TMenuFactory_PipboyHolotapeMenu_g_pPipboyHolotapeMenuNameA_CreateMenu, argument);
    return registration;
}
}   // namespace ns_TMenuFactory_PipboyHolotapeMenu_g_pPipboyHolotapeMenuNameA_ctor

// @f4 0x140b841f0
namespace ns_TMenuFactory_TerminalHolotapeMenu_g_pTerminalHolotapeMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu_TerminalHolotapeMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the TerminalHolotapeMenu creator with the UI, creating the UI on first use.  src: STRING "TerminalHolotapeMenu"
Registration* TMenuFactory_TerminalHolotapeMenu_g_pTerminalHolotapeMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "TerminalHolotapeMenu", TMenuFactory_CreateMenu_TerminalHolotapeMenu, argument);
    return registration;
}
}   // namespace ns_TMenuFactory_TerminalHolotapeMenu_g_pTerminalHolotapeMenuNameA_ctor

// @f4 0x140b84250
namespace ns_HolotapeSaveData_ctor_HolotapeMenu {
void BSFixedString_ctor_2(NiObject* object1, NiObject* object2);

NiObject* HolotapeSaveData_ctor_HolotapeMenu(NiObject* object1, NiObject* object2)
{
    BSFixedString_ctor_2(object1, object2);
    BSFixedString_ctor_2(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace ns_HolotapeSaveData_ctor_HolotapeMenu

// @f4 0x140b84280
namespace ns_HolotapeSaveData_ctor_HolotapeMenu_2 {
// HolotapeSaveData_ctor_HolotapeMenu_2: runs BSFixedString_ctor on itself and BSFixedString_ctor on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part {
    uint64_t unk00;  // 00

    void BSFixedString_ctor();
};

struct Object {
    uint64_t unk00;  // 00
    Part part;  // 08

    void BSFixedString_ctor();
    Object* HolotapeSaveData_ctor_HolotapeMenu_2();
};

Object* Object::HolotapeSaveData_ctor_HolotapeMenu_2()
{
    BSFixedString_ctor();
    part.BSFixedString_ctor();
    return this;
}
}   // namespace ns_HolotapeSaveData_ctor_HolotapeMenu_2

// @f4 0x140b842a0
namespace ns_PipboyHolotapeMenu_ctor {
// PipboyHolotapeMenu construction.  // src: PDB 1.10.155
extern const unsigned char PipboyHolotapeMenu_vftable_SWFToCodeFunctionHandler[];
extern const unsigned char PipboyHolotapeMenu_vftable_BSInputEventUser[];
extern const unsigned char PipboyHolotapeMenu_vftable[];
extern unsigned char nsHolotapeMenu_RenderArea[];
extern unsigned char nsHolotapeMenu_RenderAreaPowerArmor[];
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_PipboyManager;

struct PipboyHolotapeMenu {  // src: PDB 1.10.155
    const unsigned char* primaryVftable;     // 0x000
    unsigned char pad0[8];                   // 0x008
    const unsigned char* inputEventVftable;  // 0x010
    unsigned char pad1[0xc8];                // 0x018
    const unsigned char* eventSinkVftable;   // 0x0e0
    unsigned char pad2[0x20];                // 0x0e8
    bool bWasPipboyActive;                   // 0x108

    PipboyHolotapeMenu(const void* arMessage);  // src: PDB 1.10.155
};

void HolotapeMenu_ctor(PipboyHolotapeMenu* p, const void* arMessage);
const void* InterfaceStrings_QPipboyMenu();
bool UI_GetMenuOpen_BSFixedString(void* ui, const void* menuName);
const void* HUDMode_QHolotape();
void SendHUDMessage_PushHudMode(const void* mode);
void TESAudio_ActivateCategoryDucking(int category);
void PipboyManager_AddMenuToPipboy(void* manager, PipboyHolotapeMenu* menu, const void* renderArea, const void* powerArmorArea);

PipboyHolotapeMenu::PipboyHolotapeMenu(const void* arMessage)
{
    HolotapeMenu_ctor(this, arMessage);
    primaryVftable = PipboyHolotapeMenu_vftable_SWFToCodeFunctionHandler;
    bWasPipboyActive = false;
    inputEventVftable = PipboyHolotapeMenu_vftable_BSInputEventUser;
    eventSinkVftable = PipboyHolotapeMenu_vftable;

    void* uiInstance = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    const void* menuName = InterfaceStrings_QPipboyMenu();
    if (UI_GetMenuOpen_BSFixedString(uiInstance, menuName))
        bWasPipboyActive = true;

    SendHUDMessage_PushHudMode(HUDMode_QHolotape());
    TESAudio_ActivateCategoryDucking(0);
    PipboyManager_AddMenuToPipboy(BSTSingletonSDMBase_pinstanceS_PipboyManager, this, nsHolotapeMenu_RenderArea, nsHolotapeMenu_RenderAreaPowerArmor);
}
}   // namespace ns_PipboyHolotapeMenu_ctor

// @f4 0x140b84340
namespace ns_TerminalHolotapeMenu_ctor {
struct Object;

struct Member48_Object
{
	char data[0x98];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x28];
	unsigned __int64 u40;
	Member48_Object k48;
	void** pVtablee0;
};

extern void* TerminalHolotapeMenu_vftable_SWFToCodeFunctionHandler[];
extern void* TerminalHolotapeMenu_vftable_BSInputEventUser[];
extern void* TerminalHolotapeMenu_vftable[];
void HolotapeMenu_ctor();
unsigned __int64 InterfaceStrings_QTerminalMenu();
void BSFixedString_operator_assign(void*, unsigned __int64);
void TESAudio_ActivateCategoryDucking(unsigned int);
void TerminalMenuUtils_PlayHolotapeMovie(unsigned __int64);

Object* TerminalHolotapeMenu_ctor(Object* apThis)
{
	HolotapeMenu_ctor();
	apThis->pVtable = TerminalHolotapeMenu_vftable_SWFToCodeFunctionHandler;
	apThis->pVtable10 = TerminalHolotapeMenu_vftable_BSInputEventUser;
	apThis->pVtablee0 = TerminalHolotapeMenu_vftable;
	unsigned __int64 r1 = InterfaceStrings_QTerminalMenu();
	unsigned __int64 v0 = r1;
	BSFixedString_operator_assign(&apThis->k48, v0);
	TESAudio_ActivateCategoryDucking(0);
	TerminalMenuUtils_PlayHolotapeMovie(apThis->u40);
	return apThis;
}
}   // namespace ns_TerminalHolotapeMenu_ctor

// @f4 0x140b843a0
namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_dtor {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;

  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_dtor

// @f4 0x140b84440
namespace ns_HolotapeSaveData_dtor {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void HolotapeSaveData_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_HolotapeSaveData_dtor

// @f4 0x140b84460
namespace ns_PipboyHolotapeMenu_dtor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0xc8];
	void** pVtablee0;
};

extern void* PipboyHolotapeMenu_vftable_SWFToCodeFunctionHandler[];
extern void* PipboyHolotapeMenu_vftable_BSInputEventUser[];
extern void* PipboyHolotapeMenu_vftable[];
unsigned __int64 TESAudio_DisableCategoryDucking(unsigned int);
unsigned __int64 HUDMode_QHolotape();
void SendHUDMessage_PopHudMode(unsigned __int64);
void HolotapeMenu_dtor(Object*);

void PipboyHolotapeMenu_dtor(Object* apThis)
{
	apThis->pVtable = PipboyHolotapeMenu_vftable_SWFToCodeFunctionHandler;
	apThis->pVtable10 = PipboyHolotapeMenu_vftable_BSInputEventUser;
	apThis->pVtablee0 = PipboyHolotapeMenu_vftable;
	unsigned __int64 r0 = TESAudio_DisableCategoryDucking(0);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = HUDMode_QHolotape();
	SendHUDMessage_PopHudMode(r1);
	HolotapeMenu_dtor(apThis);
}
}   // namespace ns_PipboyHolotapeMenu_dtor

// @f4 0x140b844b0
namespace ns_TerminalHolotapeMenu_dtor {
void HolotapeMenu_dtor(char*);
void TESAudio_DisableCategoryDucking(uint32_t);
extern char TerminalHolotapeMenu_vftable_SWFToCodeFunctionHandler[];
extern char TerminalHolotapeMenu_vftable_BSInputEventUser[];
extern char TerminalHolotapeMenu_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void TerminalHolotapeMenu_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = TerminalHolotapeMenu_vftable_SWFToCodeFunctionHandler;
    *reinterpret_cast<char**>((arg0 + 0x10)) = TerminalHolotapeMenu_vftable_BSInputEventUser;
    *reinterpret_cast<char**>((arg0 + 0xE0)) = TerminalHolotapeMenu_vftable;
    TESAudio_DisableCategoryDucking(0);
    HolotapeMenu_dtor(arg0);
}
}   // namespace ns_TerminalHolotapeMenu_dtor

// @f4 0x140b84518
namespace ns_HolotapeMenu_vector_deleting_dtor {
struct HolotapeMenuPrimaryBase {
    virtual ~HolotapeMenuPrimaryBase();
    char pad[0xd8];
};

struct HolotapeMenuSecondaryBase {
    virtual ~HolotapeMenuSecondaryBase();
};

class HolotapeMenu : public HolotapeMenuPrimaryBase, public HolotapeMenuSecondaryBase {
public:
    // src: RTTI 0x140b84518
    virtual ~HolotapeMenu();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<HolotapeMenu>();
}   // namespace ns_HolotapeMenu_vector_deleting_dtor

// @f4 0x140b84530
namespace ns_PipboyHolotapeMenu_vector_deleting_dtor {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void PipboyHolotapeMenu_scalar_deleting_dtor();
    char pad[0xd8];
};

struct ThunkSecondaryBase {
    virtual void PipboyHolotapeMenu_scalar_deleting_dtor();
};

class PipboyHolotapeMenu : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: RTTI 0x140b84530
    virtual void PipboyHolotapeMenu_scalar_deleting_dtor();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyHolotapeMenu>();
}   // namespace ns_PipboyHolotapeMenu_vector_deleting_dtor

// @f4 0x140b84548
namespace ns_TerminalHolotapeMenu_vector_deleting_dtor {
struct TerminalHolotapeMenuPrimaryBase {
    virtual ~TerminalHolotapeMenuPrimaryBase();
    char pad[0xd8];
};

struct TerminalHolotapeMenuSecondaryBase {
    virtual ~TerminalHolotapeMenuSecondaryBase();
};

class TerminalHolotapeMenu : public TerminalHolotapeMenuPrimaryBase, public TerminalHolotapeMenuSecondaryBase {
public:
    // src: RTTI 0x140b84548
    virtual ~TerminalHolotapeMenu();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TerminalHolotapeMenu>();
}   // namespace ns_TerminalHolotapeMenu_vector_deleting_dtor

// @f4 0x140b84560
namespace ns_HolotapeDataManager_scalar_deleting_dtor {
extern "C" void BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* HolotapeDataManager_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;

struct HolotapeDataManager {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" HolotapeDataManager* HolotapeDataManager_scalar_deleting_dtor(HolotapeDataManager* self, int flags)
{
    self->vtable = &HolotapeDataManager_vftable;
    BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_dtor(&self->unk10);
    BSTSingletonSDMBase_pinstanceS_HolotapeDataManager = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_HolotapeDataManager_scalar_deleting_dtor

// @f4 0x140b845d0
namespace ns_HolotapeMenu_scalar_deleting_dtor {
extern "C" void HolotapeMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *HolotapeMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::HolotapeMenu_scalar_deleting_dtor(unsigned int flag)
{
    HolotapeMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_HolotapeMenu_scalar_deleting_dtor

// @f4 0x140b84610
namespace ns_HolotapeSaveData_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* HolotapeSaveData_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_HolotapeSaveData_scalar_deleting_dtor

// @f4 0x140b84680
namespace ns_PipboyHolotapeMenu_scalar_deleting_dtor {
struct Object;
class Type;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0xc8];
	void** pVtablee0;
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
extern void* PipboyHolotapeMenu_vftable_SWFToCodeFunctionHandler[];
extern void* PipboyHolotapeMenu_vftable_BSInputEventUser[];
extern void* PipboyHolotapeMenu_vftable[];
unsigned __int64 TESAudio_DisableCategoryDucking(unsigned int);
unsigned __int64 HUDMode_QHolotape();
void SendHUDMessage_PopHudMode(unsigned __int64);
void HolotapeMenu_dtor(Object*);

Object* PipboyHolotapeMenu_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = PipboyHolotapeMenu_vftable_SWFToCodeFunctionHandler;
	apThis->pVtable10 = PipboyHolotapeMenu_vftable_BSInputEventUser;
	apThis->pVtablee0 = PipboyHolotapeMenu_vftable;
	unsigned __int64 r0 = TESAudio_DisableCategoryDucking(0);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = HUDMode_QHolotape();
	SendHUDMessage_PopHudMode(r1);
	HolotapeMenu_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_PipboyHolotapeMenu_scalar_deleting_dtor

// @f4 0x140b84700
namespace ns_TerminalHolotapeMenu_scalar_deleting_dtor {
struct Object;
class Type;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0xc8];
	void** pVtablee0;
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
extern void* TerminalHolotapeMenu_vftable_SWFToCodeFunctionHandler[];
extern void* TerminalHolotapeMenu_vftable_BSInputEventUser[];
extern void* TerminalHolotapeMenu_vftable[];
void TESAudio_DisableCategoryDucking(unsigned int);
void HolotapeMenu_dtor(Object*);

Object* TerminalHolotapeMenu_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = TerminalHolotapeMenu_vftable_SWFToCodeFunctionHandler;
	apThis->pVtable10 = TerminalHolotapeMenu_vftable_BSInputEventUser;
	apThis->pVtablee0 = TerminalHolotapeMenu_vftable;
	TESAudio_DisableCategoryDucking(0);
	HolotapeMenu_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_TerminalHolotapeMenu_scalar_deleting_dtor

// @f4 0x140b84770
namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_Add {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pair of strings.
struct Unknown_Item {
    BSFixedString unk00;
    BSFixedString unk08;
};

static const uint32_t kUnknown_ItemSize = 16;

// A BSTArray of string pairs on the heap allocator.
class Unknown_Array {
public:
    Unknown_Item* Data() const { return static_cast<Unknown_Item*>(allocator.data); }

    uint32_t Push(const Unknown_Item& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of the item and returns its index, or -1 when the array could not grow.
uint32_t Unknown_Array::Push(const Unknown_Item& item)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown_ItemSize);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (&Data()[index]) Unknown_Item(item);
    }
    return index;
}
}   // namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_Add

// @f4 0x140b84820
namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_AddUninitialized {
struct HolotapeSaveData;  // HolotapeSaveData

// BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>
struct HolotapeSaveDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HolotapeSaveDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(HolotapeSaveData) */);
}
}   // namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140b84860
namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_Clear {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_Clear(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;

  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_Clear

// @f4 0x140b848e0
namespace ns_TMenuFactory_PipboyHolotapeMenu_g_pPipboyHolotapeMenuNameA_CreateMenu {
struct Object;
struct ObjectDefinition;
struct Allocator;

struct AllocatorDispatch
{
    void (*otherOperations[10])();
    Object* (*allocate)(Allocator* allocator, size_t bytes, uint32_t alignment);
};

struct Allocator
{
    const AllocatorDispatch* dispatch;
};

extern __declspec(thread) int32_t etMemContextS;
extern Allocator* Scaleform_Memory_pGlobalHeap;

Object* PipboyHolotapeMenu_ctor(Object* object, const ObjectDefinition* definition);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

Object* TMenuFactory_PipboyHolotapeMenu_g_pPipboyHolotapeMenuNameA_CreateMenu(const ObjectDefinition* definition)
{
    AllocationContextScope scope;
    scope.Enter(0x42);

    Allocator* allocator = Scaleform_Memory_pGlobalHeap;
    Object* object = allocator->dispatch->allocate(allocator, 0x110, 0);
    if (object)
    {
        Object* initialized = PipboyHolotapeMenu_ctor(object, definition);
        scope.Leave();
        return initialized;
    }

    scope.Leave();
    return 0;
}
}   // namespace ns_TMenuFactory_PipboyHolotapeMenu_g_pPipboyHolotapeMenuNameA_CreateMenu

// @f4 0x140b84a70
namespace ns_PipboyHolotapeMenu_ProcessCancel {
extern "C" void* InterfaceStrings_QPipboyMenu();
extern "C" void BSUIMessageData_SendUIBoolMessage(void* self, int mode, uint8_t flag);
extern "C" void* InterfaceStrings_QPipboyHolotapeMenu();
extern "C" void UIMessageQueue_AddMessage(void* self, void* arg, int mode);
extern "C" void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

struct PipboyHolotapeMenu_ProcessCancel_Struct {
    uint8_t unk00[0x108];
    uint8_t unk108;
};

extern "C" void PipboyHolotapeMenu_ProcessCancel(PipboyHolotapeMenu_ProcessCancel_Struct* self)
{
    if (self->unk108 == 0) {
        void* obj = InterfaceStrings_QPipboyMenu();
        BSUIMessageData_SendUIBoolMessage(obj, 1, 1);
    }
    void* global = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    void* result = InterfaceStrings_QPipboyHolotapeMenu();
    UIMessageQueue_AddMessage(global, result, 3);
}
}   // namespace ns_PipboyHolotapeMenu_ProcessCancel

// @f4 0x140b84ac0
namespace ns_TerminalHolotapeMenu_ProcessCancel {
char* InterfaceStrings_QTerminalHolotapeMenu();
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
void UIUtils_PlayMenuSound_char(const char*);
void TerminalMenuUtils_StopHolotapeMovie(char*);
extern char* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TerminalHolotapeMenu_ProcessCancel(char* arg0)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    char* result2 = InterfaceStrings_QTerminalHolotapeMenu();
    UIMessageQueue_AddMessage(value1, result2, 3);
    UIUtils_PlayMenuSound_char("UITerminalHolotapeProgramQuit");
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x40));
    TerminalMenuUtils_StopHolotapeMovie(value5);
}
}   // namespace ns_TerminalHolotapeMenu_ProcessCancel

// @f4 0x140b84b10
namespace ns_HolotapeMenu_ProcessChatterImpl {
class HolotapeMenu;

// src: RTTI (slot 21 of HolotapeMenu's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void HolotapeMenu_ProcessChatterImpl(HolotapeMenu* object)
{
}
}   // namespace ns_HolotapeMenu_ProcessChatterImpl

// @f4 0x142a86c10
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HolotapeMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HolotapeMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HolotapeMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HolotapeMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HolotapeMenu

// @f4 0x142a86c40
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HolotapeMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HolotapeMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HolotapeMenu

// @f4 0x142a86c50
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_HolotapeMenu {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_HolotapeMenu

// @f4 0x142a86ca0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HolotapeMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HolotapeMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HolotapeMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HolotapeMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HolotapeMenu

// @f4 0x142a86cb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HolotapeMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HolotapeMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HolotapeMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HolotapeMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HolotapeMenu

// @f4 0x142a86cc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HolotapeMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HolotapeMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HolotapeMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HolotapeMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HolotapeMenu

// @f4 0x142a86cd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HolotapeMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HolotapeMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HolotapeMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HolotapeMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HolotapeMenu

// @f4 0x142a86ce0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HolotapeMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HolotapeMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HolotapeMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HolotapeMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HolotapeMenu

// @f4 0x142a86cf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HolotapeMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HolotapeMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HolotapeMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HolotapeMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HolotapeMenu

// @f4 0x142a86d00
namespace ns_init_HolotapeMenu_QuitMinigameMenuTitleKeySC {
struct BSFixedString;
extern BSFixedString HolotapeMenu_QuitMinigameMenuTitleKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_HolotapeMenu_QuitMinigameMenuTitleKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$LeaveMinigame" string and schedules its release.  src: STRING "$LeaveMinigame"
int init_HolotapeMenu_QuitMinigameMenuTitleKeySC()
{
    BSFixedStringCS_ctor_char(&HolotapeMenu_QuitMinigameMenuTitleKeySC, "$LeaveMinigame");
    return atexit_atonexit(atexit_HolotapeMenu_QuitMinigameMenuTitleKeySC);
}
}   // namespace ns_init_HolotapeMenu_QuitMinigameMenuTitleKeySC

// @f4 0x142a86d30
namespace ns_init_HolotapeMenu_strHolotapePath {
struct GlobalObject;
extern GlobalObject HolotapeMenu_strHolotapePath;
void BSFixedString_ctor(GlobalObject* object);
void atexit_HolotapeMenu_strHolotapePath();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_HolotapeMenu_strHolotapePath()
{
    BSFixedString_ctor(&HolotapeMenu_strHolotapePath);
    return atexit_atonexit(atexit_HolotapeMenu_strHolotapePath);
}
}   // namespace ns_init_HolotapeMenu_strHolotapePath

// @f4 0x142a86d50
namespace ns_init_DEG_15_HolotapeMenu {
extern float DEG_1_HolotapeMenu;
extern float DEG_15_HolotapeMenu;

// Derives one global setting from another at startup.
void init_DEG_15_HolotapeMenu()
{
    DEG_15_HolotapeMenu = DEG_1_HolotapeMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_HolotapeMenu

// @f4 0x142a86d70
namespace ns_init_DEG_1_HolotapeMenu {
extern float DEG_TO_RAD_HolotapeMenu;
extern float DEG_1_HolotapeMenu;

void init_DEG_1_HolotapeMenu()
{
    DEG_1_HolotapeMenu = DEG_TO_RAD_HolotapeMenu;
}
}   // namespace ns_init_DEG_1_HolotapeMenu

// @f4 0x142a86d90
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HolotapeMenu {
extern unsigned char EmptyIdentifierSC_HolotapeMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HolotapeMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HolotapeMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HolotapeMenu

// @f4 0x142a86da0
namespace ns_init_bhkConvert_fBS2HkScaleSC_HolotapeMenu {
extern float fHk2BSScaleSC_HolotapeMenu;
extern float fBS2HkScaleSC_HolotapeMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_HolotapeMenu()
{
    fBS2HkScaleSC_HolotapeMenu = 1.0f / fHk2BSScaleSC_HolotapeMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HolotapeMenu

// @f4 0x142a86dc0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HolotapeMenu {
extern float DEG_15_HolotapeMenu;
extern float fMaxAngleToConsiderForwardC_HolotapeMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HolotapeMenu()
{
    fMaxAngleToConsiderForwardC_HolotapeMenu = DEG_15_HolotapeMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HolotapeMenu

// @f4 0x142a86de0
namespace ns_init_Movement_Constants_fSmallAngleS_HolotapeMenu {
extern float DEG_1_HolotapeMenu;
extern float fSmallAngleS_HolotapeMenu;

void init_Movement_Constants_fSmallAngleS_HolotapeMenu()
{
    fSmallAngleS_HolotapeMenu = DEG_1_HolotapeMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HolotapeMenu

// @f4 0x142a86e00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HolotapeMenu {
extern float DEG_1_HolotapeMenu;
extern float fSmallAngleSpeedS_HolotapeMenu;

void init_Movement_Constants_fSmallAngleSpeedS_HolotapeMenu()
{
    fSmallAngleSpeedS_HolotapeMenu = DEG_1_HolotapeMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HolotapeMenu

// @f4 0x142a86e20
namespace ns_init_g_PipboyHolotapeMenuFactory {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_PipboyHolotapeMenu_g_pPipboyHolotapeMenuNameA_CreateMenu();

void init_g_PipboyHolotapeMenuFactory()
{
    void* p = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!p) {
        p = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = p;
    }
    UI_RegisterMenu(p, "PipboyHolotapeMenu", TMenuFactory_PipboyHolotapeMenu_g_pPipboyHolotapeMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_PipboyHolotapeMenuFactory

// @f4 0x142a86e60
namespace ns_init_g_TerminalHolotapeMenuFactory {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu_TerminalHolotapeMenu();

void init_g_TerminalHolotapeMenuFactory()
{
    void* p = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!p) {
        p = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = p;
    }
    UI_RegisterMenu(p, "TerminalHolotapeMenu", TMenuFactory_CreateMenu_TerminalHolotapeMenu, 0);
}
}   // namespace ns_init_g_TerminalHolotapeMenuFactory

// @f4 0x142a86ea0
namespace ns_init_bhkConvert_vBS2HkScaleSC_HolotapeMenu {
extern float fBS2HkScaleSC_HolotapeMenu;
extern float vBS2HkScaleSC_HolotapeMenu;
extern float vBS2HkScaleSC_m128_f32_1_HolotapeMenu;
extern float vBS2HkScaleSC_m128_f32_2_HolotapeMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_HolotapeMenu()
{
    vBS2HkScaleSC_HolotapeMenu = fBS2HkScaleSC_HolotapeMenu;
    vBS2HkScaleSC_m128_f32_1_HolotapeMenu = fBS2HkScaleSC_HolotapeMenu;
    vBS2HkScaleSC_m128_f32_2_HolotapeMenu = fBS2HkScaleSC_HolotapeMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HolotapeMenu

// @f4 0x142a86ed0
namespace ns_init_bhkConvert_vHk2BSScaleSC_HolotapeMenu {
extern float fHk2BSScaleSC_HolotapeMenu;
extern float vHk2BSScaleSC_HolotapeMenu;
extern float vHk2BSScaleSC_m128_f32_1_HolotapeMenu;
extern float vHk2BSScaleSC_m128_f32_2_HolotapeMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_HolotapeMenu()
{
    vHk2BSScaleSC_HolotapeMenu = fHk2BSScaleSC_HolotapeMenu;
    vHk2BSScaleSC_m128_f32_1_HolotapeMenu = fHk2BSScaleSC_HolotapeMenu;
    vHk2BSScaleSC_m128_f32_2_HolotapeMenu = fHk2BSScaleSC_HolotapeMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HolotapeMenu

// @f4 0x142bce530
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HolotapeMenu {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HolotapeMenu

// @f4 0x142bce590
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HolotapeMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HolotapeMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HolotapeMenu

// @f4 0x142bce5a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HolotapeMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HolotapeMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HolotapeMenu

// @f4 0x142bce5b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HolotapeMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HolotapeMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HolotapeMenu

// @f4 0x142bce5c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HolotapeMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HolotapeMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HolotapeMenu

// @f4 0x142bce5d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HolotapeMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HolotapeMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HolotapeMenu

// @f4 0x142bce5e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HolotapeMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HolotapeMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HolotapeMenu

// @f4 0x142bce5f0
namespace ns_atexit_HolotapeMenu_QuitMinigameMenuTitleKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HolotapeMenu_QuitMinigameMenuTitleKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_HolotapeMenu_QuitMinigameMenuTitleKeySC() { BSFixedStringCS_dtor(&HolotapeMenu_QuitMinigameMenuTitleKeySC); }
}   // namespace ns_atexit_HolotapeMenu_QuitMinigameMenuTitleKeySC

// @f4 0x142bce600
namespace ns_atexit_HolotapeMenu_strHolotapePath {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HolotapeMenu_strHolotapePath;
void BSFixedString_dtor(void *object);

void atexit_HolotapeMenu_strHolotapePath() { BSFixedString_dtor(&HolotapeMenu_strHolotapePath); }
}   // namespace ns_atexit_HolotapeMenu_strHolotapePath
