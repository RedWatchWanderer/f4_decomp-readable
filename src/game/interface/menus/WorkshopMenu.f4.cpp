// Functions of game/interface/menus/WorkshopMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPointer.h"
#include "Setting.h"
#include "TESForm.h"
#include <string.h>
#include "BSFixedString.h"
#include <new>
#include <type_traits>

// @f4 0x140bef5e0
namespace ns_WorkshopMenu_ProcessMessage {


namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    const char* QString() const;
    unsigned int QLength() const;
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Hide = 3,
    kMessage_ScaleformEvent = 5,
    kMessage_UserEvent = 6,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
    kMessageResult_PassOn = 2,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 UIMessage)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString menu;           // +08
    UI_MESSAGE_TYPE type;         // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BSString;

// A message that carries a string.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4
// BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* string;              // +18
    BSFixedString fixedString;     // +20
    union {
        unsigned int u;
        bool b;
        float f;
        void* p;
    } data;                        // +28
};

// A reference-counted object.  src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

// A reference-counted object that handles can point to; the low 10 bits of the count are references.
// src: PC_PDB_2019 (class name)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~TESForm();
    uint64_t unknown08;   // +08
    uint64_t unknown10;   // +10
    uint64_t unknown18;   // +18
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class BGSLocation;
class BGSKeyword;


// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int iHandle;
};

// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};

class HandleManager;

// The handle table.  src: PC_PDB_2019 (class name, Entry members)
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
public:
    class Entry {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into pointers.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PC_PDB_2019 0x14000ab60
    // Q14: the engine's own body, defined so the caller knows what the out-of-line call may write
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iHandle) {
            const unsigned int uiEntryIndex = aHandle.iHandle & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iHandle & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (static_cast<unsigned int>(spSmartPointerOut->refCount) >> 11) != uiEntryIndex) {
                aHandle.iHandle = 0;
                spSmartPointerOut = 0;
            }
        } else {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// A counted pointer got from a handle.  src: PC_PDB_2019 (class name)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name); virtual order src: PC_PDB_2019 (the vtable's names); layout src: modding
// community (CommonLibF4 IMenu: menuObj at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
    // src: PC_PDB_2019 (bound names)
    void SetMenuCanBeVisible(bool visible);
    bool IsMenuDisplayEnabled() const;

    uint64_t unknown08;   // +08
    uint64_t unknown10;   // +10
    uint64_t unknown18;   // +18
    Scaleform::GFx::Value menuObj;   // +20
};


// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    uint32_t size() const { return base.size; }
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }
    T* begin() { return base.size == 0 ? 0 : static_cast<T*>(allocator.data); }
    T* end() { return base.size == 0 ? 0 : static_cast<T*>(allocator.data) + base.size; }

    Allocator allocator;
    BSTArrayBase base;
};

namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QClosingAllMenus();
}

class Actor;
// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter;
// The player singleton.  src: reasoned
extern Actor* pPlayer_2;

// The conditions of a form.  src: PC_PDB_2019 (class name)
class TESCondition {
public:
    // src: PC_PDB_2019 (bound name)
    bool IsTrue(TESObjectREFR* subject, TESObjectREFR* target) const;
};

class TESObjectCELL;
class TESWorldSpace;

// A recipe of the workshop menu.  src: PC_PDB_2019 (class name); layout src: reasoned (the conditions at +58)
class BGSConstructibleObject : public TESForm {
public:
    uint64_t unknown20;        // +20
    uint64_t unknown28;        // +28
    uint64_t unknown30;        // +30
    uint64_t unknown38;        // +38
    uint64_t unknown40;        // +40
    uint64_t unknown48;        // +48
    uint64_t unknown50;        // +50
    TESCondition conditions;   // +58
};

// The workshop mode's functions.  src: PC_PDB_2019 (namespace name)
namespace Workshop {
    // One entry of the workshop's build menu.  src: PC_PDB_2019 (class name); layout src: reasoned
    class WorkshopMenuNode {
    public:
        BGSKeyword* pFilterKeyword;                      // +00
        WorkshopMenuNode* pParent;                       // +08
        WorkshopMenuNode** childData;                    // +10
        uint32_t childCapacity;                          // +18
        uint32_t unknown1c;                              // +1C
        uint32_t childSize;                              // +20
        uint32_t unknown24;                              // +24
        BGSConstructibleObject* pRecipe;                 // +28
        BGSConstructibleObject* pSourceFormListRecipe;   // +30
        TESForm* pForm;                                  // +38
        unsigned int uiUniqueID;                         // +40
        unsigned short uiRow;                            // +44
        unsigned short uiColumn;                         // +46
        bool bSelected;                                  // +48
    };

    // What the player works on.  src: PC_PDB_2019 (struct name and layout)
    struct ContextData {
        // src: PC_PDB_2019 (bound name)
        ContextData(const Actor& arActor);
        float LookPos[3];               // +00
        float LookDir[3];               // +0C
        float fZAngle;                  // +18
        TESObjectCELL* pParentCell;     // +20
        TESWorldSpace* pWorldSpace;     // +28
    };

    // src: PC_PDB_2019 (bound names)
    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int depth, unsigned int& index);
    bool GetAvailableCount(unsigned int& count, unsigned int depth, unsigned int index);
    unsigned int GetStoredItemCount(const TESForm& form);
    unsigned int GetWorkshopMenuNodeOriginFileIndex(const WorkshopMenuNode& node);
    bool QNewItemMode();
    bool IsPlacementItemWire();
    void ToggleEditMode(const ContextData& context);
    bool QEnabled();
    void RequestExitWorkshop(bool playSound);
}

// The depth of the open workshop menu.  src: reasoned
extern uint16_t Workshop_uiCurrentRow;
// The workshop's references.  src: reasoned
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;
extern BSPointerHandle<TESObjectREFR> Workshop_hLastWorkshop;
// The user events the workshop menu reacts to.  src: reasoned
extern BSFixedString strUpdateButtons;
extern BSFixedString strItemScrapped_WorkshopMenu;
extern BSFixedString strPlacementStatusChanged;
// The name of the workshop's 3D renderer.  src: reasoned
extern BSFixedString strWorkshopMenu3D;
// The frame's time and its length.  src: reasoned
extern unsigned __int64 appTimer_uiLastTime;
extern float appTimer_fDelta;

// The 3D view of a menu.  src: PC_PDB_2019 (namespace name)
namespace Interface3D {
    // src: PC_PDB_2019 (class name)
    class Renderer {
    public:
        // src: PC_PDB_2019 (bound names)
        static Renderer* GetByName(const BSFixedString& name);
        void Enable(bool fadeIn);
    };
}

class NiAVObject;

// Owns an animation graph.  src: PC_PDB_2019 (class name)
class IAnimationGraphManagerHolder {
public:
    // src: PC_PDB_2019 (bound name)
    bool UpdateAnimationGraphManager(float timeDelta);
    virtual ~IAnimationGraphManagerHolder();
    uint64_t unknown08;   // +08
    uint64_t unknown10;   // +10
    uint64_t unknown18;   // +18
    NiAVObject* root;     // +20  src: reasoned
};

// A simple animation graph holder.  src: PC_PDB_2019 (class name)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
    friend class WorkshopMenu;
protected:
    // src: PC_PDB_2019 (bound name)
    bool IsAnimationLoadingComplete() const;
};

// The workshop menu's 3D display.  src: PC_PDB_2019 (class name)
class WorkshopMenuGeometry : public SimpleAnimationGraphManagerHolder {
public:
    void UpdateRoot(float afTime);
};


class EaseOutInterpolator;
class GetCurrentPositionFunctor;

// Moves a value over time.  src: PC_PDB_2019 (class name); layout src: reasoned (the menu sets it up)
template <class T, class Interpolator, class Functor>
class BSTInterpolator {
    friend class WorkshopMenu;
protected:
    // src: PC_PDB_2019 (bound name)
    T GetInterpolationValue();
public:

    uint32_t unknown00;
    T startValue;       // +04
    T endValue;         // +08
    T currentValue;     // +0C
    float startTime;    // +10
    bool finished;      // +14
};
typedef BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> FloatInterpolator;

class TESBoundObject;
class NiAVObject;

// The inventory data of a menu item (16-byte aligned: the display tuple's stride is 0x60).  src: PC_PDB_2019
struct __declspec(align(16)) BaseLoadedInventoryModel {
    // src: PC_PDB_2019 (bound name)
    BaseLoadedInventoryModel(const BaseLoadedInventoryModel& other);
    // src: PC_PDB_2019 (bound name)
    ~BaseLoadedInventoryModel();
    TESForm* spForm;              // +00
    TESBoundObject* pBoundObject; // +08
    NiAVObject* spModel;          // +10
    uint64_t unknown018;          // +18
    uint64_t unknown020;          // +20
    float unknown028;             // +28
    float unknown02c;             // +2C
    float unknown030;             // +30
    float unknown034;             // +34
    float unknown038;             // +38
};

// One item of the workshop menu.  src: PC_PDB_2019 (struct name and layout)
struct DisplayItemModel : BaseLoadedInventoryModel {
    float fItemRotation;          // +40
    unsigned int uiUniqueIndex;   // +44
    unsigned short uiColumn;      // +48
    unsigned short uiIndex;       // +4A
    unsigned short uiRow;         // +4C
};

// A pair.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// What an update of a scene graph needs.  src: PC_PDB_2019 (class name and layout)
class NiUpdateData {
public:
    NiUpdateData(float afTime, unsigned int auiFlags)
        : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;                  // +00
    void* pCamera;                // +08
    unsigned int uiFlags;         // +10
    unsigned int uiRenderObjects; // +14
    unsigned int uiFadeNodeDepth; // +18
};

// A node of a scene graph.  src: PC_PDB_2019 (class name)
class NiAVObject {
public:
    // src: PC_PDB_2019 (bound name)
    void Update(NiUpdateData& updateData);
};
typedef BSTTuple<DisplayItemModel, TESObjectREFR*> DisplayItem;

// A counted pointer to an object that counts its own references.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

// A model loading for the menu.  src: reasoned
struct ItemLoadTask {
    struct Task {
        uint64_t unknown00;   // +00
        uint64_t unknown08;   // +08
        uint64_t unknown10;   // +10
        uint64_t unknown18;   // +18
        uint64_t unknown20;   // +20
        uint64_t unknown28;   // +28
        uint32_t unknown30;   // +30
        int state;   // +34
    };
    Task* task;
    uint64_t unknown08[2];
};

class WorkshopMenu;

// The lambdas of WorkshopMenu::ProcessMessage.  src: PC_PDB_2019 (lambda names); captures src: reasoned
struct lambda_09f6a210ec1ef9c343be8cd7f7cee69a {
    WorkshopMenu* menu;
    unsigned int* index;
    Workshop::WorkshopMenuNode** node;
    // src: PC_PDB_2019 (bound name)
    bool lambda_09f6a210_operator_call(DisplayItem item, unsigned short depth) const;
};
struct lambda_1292e8dece64b31a4fd9c75fac82193e {
    WorkshopMenu* menu;
    int* selected;
    // src: PC_PDB_2019 (bound name)
    int lambda_1292e8de_operator_call(DisplayItem& item) const;
};

// The workshop's build menu.  src: PC_PDB_2019 (class name and layout)
class WorkshopMenu : public IMenu {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
    // src: PC_PDB_2019 (bound names)
    void UpdateButtonText();
protected:
    void LoadDisplay3D(bool animate, bool force);
    void UpdateRequirements(bool force);
    void FinishItemLoadTask(unsigned int index);
    void UpdateHappinessBar();

    // GameMenuBase's fields, the event sinks and Item3DPositions (src: PC_PDB_2019 layout; not used here)
    uint64_t unknown0x40;   // +0x40
    uint64_t unknown048;   // +48
    uint64_t unknown050;   // +50
    uint64_t unknown058;   // +58
    uint64_t unknown060;   // +60
    uint64_t unknown068;   // +68
    uint64_t unknown070;   // +70
    uint64_t unknown078;   // +78
    uint64_t unknown080;   // +80
    uint64_t unknown088;   // +88
    uint64_t unknown090;   // +90
    uint64_t unknown098;   // +98
    uint64_t unknown0a0;   // +A0
    uint64_t unknown0a8;   // +A8
    uint64_t unknown0b0;   // +B0
    uint64_t unknown0b8;   // +B8
    uint64_t unknown0c0;   // +C0
    uint64_t unknown0c8;   // +C8
    uint64_t unknown0d0;   // +D0
    uint64_t unknown0d8;   // +D8
    uint64_t unknown0e0;   // +E0
    uint64_t unknown0e8;   // +E8
    uint64_t unknown0f0;   // +F0
    uint64_t unknown0f8;   // +F8
    uint64_t unknown100;   // +100
    uint64_t unknown108;   // +108
    uint64_t unknown110;   // +110
    uint64_t unknown118;   // +118
    uint64_t unknown120;   // +120
    uint64_t unknown128;   // +128
    uint64_t unknown130;   // +130
    uint64_t unknown138;   // +138
    uint64_t unknown140;   // +140
    uint64_t unknown148;   // +148
    uint64_t unknown150;   // +150
    uint64_t unknown158;   // +158
    BSTArray<DisplayItem, BSTArrayHeapAllocator> DisplayItemModelsA;                 // +160
    // the icon caches, their lock and the 3D model manager (src: PC_PDB_2019 layout; not used here)
    uint64_t unknown0x178;   // +0x178
    uint64_t unknown180;   // +180
    uint64_t unknown188;   // +188
    uint64_t unknown190;   // +190
    uint64_t unknown198;   // +198
    uint64_t unknown1a0;   // +1A0
    uint64_t unknown1a8;   // +1A8
    uint64_t unknown1b0;   // +1B0
    uint64_t unknown1b8;   // +1B8
    uint64_t unknown1c0;   // +1C0
    uint64_t unknown1c8;   // +1C8
    uint64_t unknown1d0;   // +1D0
    uint64_t unknown1d8;   // +1D8
    uint64_t unknown1e0;   // +1E0
    uint64_t unknown1e8;   // +1E8
    uint64_t unknown1f0;   // +1F0
    uint64_t unknown1f8;   // +1F8
    uint64_t unknown200;   // +200
    uint64_t unknown208;   // +208
    uint64_t unknown210;   // +210
    uint64_t unknown218;   // +218
    uint64_t unknown220;   // +220
    uint64_t unknown228;   // +228
    uint64_t unknown230;   // +230
    uint64_t unknown238;   // +238
    uint64_t unknown240;   // +240
    uint64_t unknown248;   // +248
    uint64_t unknown250;   // +250
    uint64_t unknown258;   // +258
    uint64_t unknown260;   // +260
    uint64_t unknown268;   // +268
    uint64_t unknown270;   // +270
    uint64_t unknown278;   // +278
    uint64_t unknown280;   // +280
    uint64_t unknown288;   // +288
    uint64_t unknown290;   // +290
    uint64_t unknown298;   // +298
    uint64_t unknown2a0;   // +2A0
    uint64_t unknown2a8;   // +2A8
    uint64_t unknown2b0;   // +2B0
    uint64_t unknown2b8;   // +2B8
    uint64_t unknown2c0;   // +2C0
    uint64_t unknown2c8;   // +2C8
    uint64_t unknown2d0;   // +2D0
    uint64_t unknown2d8;   // +2D8
    uint64_t unknown2e0;   // +2E0
    uint64_t unknown2e8;   // +2E8
    BSTArray<ItemLoadTask, BSTArrayHeapAllocator> spLoadTaskA;                       // +2F0
    FloatInterpolator UpDownGlassAnimationInterpolator;                              // +308
    FloatInterpolator LeftRightGlassAnimationInterpolator[4];                        // +320
    BSTSmartPointer<WorkshopMenuGeometry> spDisplayGeometry;                         // +380
    BSFixedString DPadInput;                                                         // +388
    // IncludeList, ExcludeList and LastBudget (src: PC_PDB_2019 layout; not used here)
    uint64_t unknown0x390;   // +0x390
    uint64_t unknown398;   // +398
    uint64_t unknown3a0;   // +3A0
    uint64_t unknown3a8;   // +3A8
    uint64_t unknown3b0;   // +3B0
    uint64_t unknown3b8;   // +3B8
    uint64_t unknown3c0;   // +3C0
    uint64_t unknown3c8;   // +3C8
    uint64_t unknown3d0;   // +3D0
    uint64_t unknown3d8;   // +3D8
    uint64_t unknown3e0;   // +3E0
    uint64_t unknown3e8;   // +3E8
    uint64_t unknown3f0;   // +3F0
    uint64_t unknown3f8;   // +3F8
    uint64_t unknown400;   // +400
    uint64_t unknown408;   // +408
    uint64_t unknown410;   // +410
    uint64_t unknown418;   // +418
    uint64_t unknown420;   // +420
    unsigned short uiTopMenuCount;                                                   // +428
    bool bInputAdjustMode;                                                           // +42A
    bool bVerticalAdjustment;                                                        // +42B
    bool bDisableAdjustOnThumbEvent;                                                 // +42C
    bool bInitialized;                                                               // +42D
};

// Q14: the scene-graph update of the display as an inline member of the geometry (the root is read through its own this)
inline void WorkshopMenuGeometry::UpdateRoot(float afTime)
{
    NiUpdateData updateData(afTime, 1);
    root->Update(updateData);
}

// The two unsigned tick conversions share the same 2^64 correction (L0462).
extern const float real_5f800000;
static __forceinline float TickFloat(uint64_t ticks, float wrap)
{
    const __int64 n = static_cast<__int64>(ticks);
    float result = static_cast<float>(n);
    if (n < 0)
        result += wrap;
    return result;
}

// Handles a message to the workshop menu: user events that move through the menu (and may leave the item placing),
// closing (which leaves the workshop), and the frame update (the menu's animations, finished item loads, the
// selected item's state and the happiness bar). The message is always passed on.
// src: PC_PDB_2019 0x140bef5e0
UI_MESSAGE_RESULTS WorkshopMenu::ProcessMessage(UIMessage& message)
{
    MemoryContextScope context(0x42);
    switch (message.type) {
    case kMessage_UserEvent:
        if (message.QData()) {
            const BSFixedString& event = static_cast<BSUIMessageData*>(message.QData())->fixedString;
            bool placementStatusChanged = event == strPlacementStatusChanged;
            if (event == strUpdateButtons || event == strItemScrapped_WorkshopMenu || placementStatusChanged) {
                if (!placementStatusChanged) {
                    unsigned int index = 0;
                    unsigned int childIndex = 0;
                    Workshop::WorkshopMenuNode* node = Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, index);
                    if (!Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow + 1, childIndex)) {
                        unsigned int available;
                        if ((!Workshop::GetAvailableCount(available, Workshop_uiCurrentRow, index) ? 0 : available) == 0 || (node && node->pRecipe && Workshop::GetStoredItemCount(*node->pForm) == 0
                            && !node->pRecipe->conditions.IsTrue(reinterpret_cast<TESObjectREFR*>(pPlayer_2),
                                reinterpret_cast<TESObjectREFR*>(pPlayer_2)))) {
                            Workshop::ContextData data(*pPlayer_2);
                            if (Workshop::QNewItemMode() && !Workshop::IsPlacementItemWire()) {
                                Workshop::ToggleEditMode(data);
                            }
                        }
                    }
                    float menuOffset = UpDownGlassAnimationInterpolator.endValue - 1.0f;
                    uint64_t item = (menuOffset < 0.0f ? -menuOffset : menuOffset) > 0.01f ? 1 : 2;
                    float itemOffset = LeftRightGlassAnimationInterpolator[item].endValue - 1.0f;
                    LoadDisplay3D((itemOffset < 0.0f ? -itemOffset : itemOffset) > 0.01f, true);
                    UpdateRequirements(false);
                }
                UpdateButtonText();
            }
        }
        break;
    case kMessage_Hide: {
        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
        if (!spworkshop) {
            NiPointer<TESObjectREFR> other;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hLastWorkshop, other);
            spworkshop = other;
        }
        bool closingAll = false;
        if (message.QData()) {
            const BSFixedString& name = static_cast<BSUIMessageData*>(message.QData())->fixedString;
            closingAll = name == InterfaceStrings::QClosingAllMenus();
        }
        if (Workshop::QEnabled()) {
            Workshop::RequestExitWorkshop(!closingAll);
        }
        break;
    }
    case kMessage_Update: {
        bool animating = false;
        bool loadingComplete = spDisplayGeometry->IsAnimationLoadingComplete();
        const float wrap = real_5f800000;
        if (loadingComplete && !bInitialized) {
            bInitialized = true;
            SetMenuCanBeVisible(true);
            UpDownGlassAnimationInterpolator.startValue = 0.0f;
            UpDownGlassAnimationInterpolator.endValue = 1.0f;
            UpDownGlassAnimationInterpolator.startTime = TickFloat(appTimer_uiLastTime, wrap);
            UpDownGlassAnimationInterpolator.currentValue = 0.0f;
            UpDownGlassAnimationInterpolator.finished = false;
            if (IsMenuDisplayEnabled()) {
                if (Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(strWorkshopMenu3D)) {
                    renderer->Enable(false);
                }
            }
        }
        if (!UpDownGlassAnimationInterpolator.finished) {
            UpDownGlassAnimationInterpolator.GetInterpolationValue();
            animating = true;
        }
        for (unsigned int i = 0; i < 4; ++i) {
            if (!LeftRightGlassAnimationInterpolator[i].finished) {
                LeftRightGlassAnimationInterpolator[i].GetInterpolationValue();
                animating = true;
            }
        }
        bool loaded = false;
        if (!animating) {
            for (unsigned int i = 0; i < spLoadTaskA.size(); ++i) {
                ItemLoadTask::Task* task = spLoadTaskA[i].task;
                if (task && task->state == 5) {
                    loaded = true;
                    FinishItemLoadTask(i);
                }
            }
        }
        unsigned int index = 0;
        Workshop::WorkshopMenuNode* node = Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, index);
        if (loaded && node) {
            {
                unsigned int uiCount = node->pForm ? Workshop::GetStoredItemCount(*node->pForm) : 0u;
                Scaleform::GFx::Value aArgs[1];
                aArgs[0].SetUInt(uiCount);
                menuObj.Invoke("SetItemCount", 0, aArgs, 1);
            }
            {
                unsigned int uiOriginFile = Workshop::GetWorkshopMenuNodeOriginFileIndex(*node);
                Scaleform::GFx::Value aArgs[1];
                aArgs[0].SetUInt(uiOriginFile);
                menuObj.Invoke("SetItemIsNew", 0, aArgs, 1);
            }
        }
        lambda_09f6a210ec1ef9c343be8cd7f7cee69a isSelected = { this, &index, &node };
        unsigned int found = 0xFFFFFFFF; // Q14: an unsigned index (an int -1 shares one register with the reference-count decrement)
        unsigned int count = DisplayItemModelsA.size();
        for (unsigned int i = 0; i < count; ++i) {
            if (found != -1) {
                break;
            }
            if (isSelected.lambda_09f6a210_operator_call(DisplayItemModelsA[i], Workshop_uiCurrentRow)) {
                found = i;
            }
        }
        int selected = found;
        lambda_1292e8dece64b31a4fd9c75fac82193e update = { this, &selected };
        for (DisplayItem* it = DisplayItemModelsA.begin(), * last = DisplayItemModelsA.end(); it != last; ++it) {
            int result = update.lambda_1292e8de_operator_call(*it);
            if (result != 1) {
                break;
            }
        }
        WorkshopMenuGeometry* holder = spDisplayGeometry.pObject;
        holder->UpdateAnimationGraphManager(appTimer_fDelta);
        holder->UpdateRoot(TickFloat(appTimer_uiLastTime, wrap) * 0.001f);
        UpdateHappinessBar();
        break;
    }
    }
    return kMessageResult_PassOn;
}
}   // namespace ns_WorkshopMenu_ProcessMessage

// @f4 0x140befd00
namespace ns_WorkshopMenu_ShowWorkshopMenu {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void AddMessage(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QWorkshopMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& QWorkshopMenu();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class WorkshopMenu {
public:
    static void ShowWorkshopMenu();
};

// Asks the Workshop Menu to open.  src: modding community (Buffout 4 PDB)
void WorkshopMenu::ShowWorkshopMenu()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_35;
    queue->AddMessage(InterfaceStrings::QWorkshopMenu(), kShow);
}
}   // namespace ns_WorkshopMenu_ShowWorkshopMenu

// @f4 0x140befd70
namespace ns_WorkshopMenu_HideWorkshopMenu {
class BSFixedString;
class IPromptMenuRequest;
class MemoryManager;
class UIMessageQueue;
enum UI_MESSAGE_TYPE {};
class WorkshopMenu;
namespace nsPromptMenu { void ShowMenu(IPromptMenuRequest *); }
namespace InterfaceStrings { BSFixedString const & QWorkshopMenu(); }
class MemoryManager {
    friend class WorkshopMenu;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class UIMessageQueue {
public:
    void AddMessage(BSFixedString const &, UI_MESSAGE_TYPE);
};
class WorkshopMenu {
public:
    static void HideWorkshopMenu(bool aAllowReentry);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_35;
extern __declspec(thread) uint32_t etMemContextS_2;

uint64_t nsWorkshopMenu_WorkshopMenuPromptRequest_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140befd70
void WorkshopMenu::HideWorkshopMenu(bool aAllowReentry)
{
    uint8_t *self;
    uint8_t *this_00;
    uint8_t *v2;
    uint8_t *v3;

    MemoryContextScope ctx0(0x42);
    if (aAllowReentry) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x28, 0, false)));
        v2 = (uint8_t *)0x0;
        nsPromptMenu::ShowMenu((IPromptMenuRequest *)((this_00 != (uint8_t *)0x0 ? (uint8_t *)nsWorkshopMenu_WorkshopMenuPromptRequest_ctor(this_00) : v2)));
    }
    self = BSTSingletonSDMBase_pinstanceS_35;
    v3 = ((uint8_t *)&(InterfaceStrings::QWorkshopMenu()));
    ((UIMessageQueue *)(self))->AddMessage(*(BSFixedString const *)(v3), (UI_MESSAGE_TYPE)(3));
    return;
}
}   // namespace ns_WorkshopMenu_HideWorkshopMenu

// @f4 0x140bf28f0
namespace ns_WorkshopMenu_UpdateDisplayName {
namespace Scaleform {
namespace GFx {
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VT_TypeMask = 0x8f
    };
    class ObjectInterface {
    public:
        void ObjectRelease(Value *val, void *pobj);
        bool SetMember(void *pdata, const char *name, const Value &value, bool isdobj);
    };
    union ValueUnion {
        const char *pString;
        void *pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(const char *pstring) : pObjectInterface(0), Type(VT_String) { mValue.pString = pstring; }
    ~Value() {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    Value &operator=(const char *pstring) {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = pstring;
        return *this;
    }
    ValueType GetType() const { return ValueType(Type & VT_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetMember(const char *name, const Value &value) {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface *pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}
using Scaleform::GFx::Value;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    unsigned int uiRefCount;
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleIndex() const { return uiRefCount >> 11; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsSpline() const;
    const char *GetDisplayFullName();
};
template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *pObject) {
        T *pold = m_pObject;
        if (pold != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T &operator*() const { return *m_pObject; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                                NiPointer<T> &spSmartPointerOut);
};
// header template: resolves the handle, clears it when it is stale
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            spSmartPointerOut->QHandleIndex() != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int QSize() const { return size; }
};

class BGSConstructibleObject;
class TESFullName {
public:
    static const char *GetFullName(const TESForm *apObj);
};
namespace Workshop {
class WorkshopMenuNode {
public:
    TESForm *filterKeyword;
    WorkshopMenuNode *parent;
    BSTArray<WorkshopMenuNode *> children;
    BGSConstructibleObject *recipe;
    BGSConstructibleObject *sourceFormListRecipe;
    TESForm *form;
};
WorkshopMenuNode *GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int &auiColumn);
bool ItemNeedsRepair(const TESObjectREFR *apItem);
bool GetPathTextToWorkshopMenuNode(char *pPath, const char *pDelimiter);
unsigned int GetBuildCount(const WorkshopMenuNode &arNode, unsigned int &arStoredCount);
const char *GetRecipeDisplayName(const BGSConstructibleObject &arRecipe);
}
namespace SplineUtils {
void GetEndPointsForSpline(const TESObjectREFR &arSpline, ObjectRefHandle &arhSplineAttachPoint0,
                           unsigned int &arLinkType0, ObjectRefHandle &arhSplineAttachPoint1,
                           unsigned int &arLinkType1);
}
int BSsprintf(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...);

extern unsigned short Workshop_uiCurrentRow;
extern ObjectRefHandle Workshop_hPlacementItem;
extern SettingT<GameSettingCollection> sWireDisplayName;
extern SettingT<GameSettingCollection> sTo;
extern SettingT<GameSettingCollection> sMisc;

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    unsigned int refCount;
};
class InputEvent;
class BSInputEventUser {
public:
    virtual bool ShouldHandleEvent(const InputEvent *);
    bool enabled;
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Value MenuObj;
};
class WorkshopMenu : public IMenu {
public:
    char menuData[0x3ee];
    bool bInEditMode;

    void UpdateDisplayName();
};

// src: PC_PDB_2019 0x140bf28f0
void WorkshopMenu::UpdateDisplayName() {
    unsigned int uicolumn = 0;
    Workshop::WorkshopMenuNode *pnode = Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
    TESForm *pkeyword = pnode ? pnode->filterKeyword : 0;
    Value name;
    Value path;
    NiPointer<TESObjectREFR> spref;
    RefHandleManager::GetSmartPointer(Workshop_hPlacementItem, spref);
    bool bneedsRepair = Workshop::ItemNeedsRepair(spref);
    char displayPath[260] = "\0";
    char delimeter[2] = ";";
    if (Workshop::GetPathTextToWorkshopMenuNode(displayPath, delimeter)) {
        path = displayPath;
        MenuObj.SetMember("displayPath", path);
    }
    if (pnode && pnode->children.QSize() > 0) {
        if (spref && spref->IsSpline()) {
            ObjectRefHandle hendpoint1;
            unsigned int linkType1 = 0;
            ObjectRefHandle hendpoint2;
            unsigned int linkType2 = 0;
            SplineUtils::GetEndPointsForSpline(*spref, hendpoint1, linkType1, hendpoint2, linkType2);
            NiPointer<TESObjectREFR> spendpoint1;
            RefHandleManager::GetSmartPointer(hendpoint1, spendpoint1);
            NiPointer<TESObjectREFR> spendpoint2;
            RefHandleManager::GetSmartPointer(hendpoint2, spendpoint2);
            TESObjectREFR *pfirst = spendpoint1;
            TESObjectREFR *psecond = spendpoint2;
            if (spendpoint1 && spendpoint2) {
                if (linkType1 == 1) {
                    pfirst = spendpoint2;
                    psecond = spendpoint1;
                }
                const char *pto = sTo.uValue.str;
                const char *pwire = sWireDisplayName.uValue.str;
                char buffer[512];
                BSsprintf(buffer, 512, "%s: %s %s %s", pwire, pfirst->GetDisplayFullName(), pto,
                          psecond->GetDisplayFullName());
                name = buffer;
            } else {
                name = spref->GetDisplayFullName();
            }
        } else {
            name = spref ? spref->GetDisplayFullName() : "";
        }
        MenuObj.SetMember("displayName", name);
    } else if ((pnode && !pnode->recipe && !bneedsRepair) || bInEditMode) {
        name = bInEditMode ? "" : (pkeyword ? TESFullName::GetFullName(pkeyword) : sMisc.uValue.str);
        MenuObj.SetMember("displayName", name);
    } else if (MenuObj.IsDisplayObject()) {
        char tmpName[260] = "/0";
        unsigned int storedCount = 0;
        unsigned int count = (pnode && pnode->recipe) ? Workshop::GetBuildCount(*pnode, storedCount) : 0;
        bool bhasName = pnode && ((pnode->recipe && Workshop::GetRecipeDisplayName(*pnode->recipe)) ||
                                  (pnode->form && TESFullName::GetFullName(pnode->form)));
        if (count && bhasName) {
            BSsprintf(tmpName, 260, "%s (%u)",
                      (pnode->form && TESFullName::GetFullName(pnode->form) &&
                       strlen(TESFullName::GetFullName(pnode->form)))
                          ? TESFullName::GetFullName(pnode->form)
                          : Workshop::GetRecipeDisplayName(*pnode->recipe),
                      count);
        } else if (spref) {
            strncpy_s(tmpName, 261, spref->GetDisplayFullName() ? spref->GetDisplayFullName() : "", 260);
        } else if (bhasName) {
            strncpy_s(tmpName, 261,
                      (pnode->form && TESFullName::GetFullName(pnode->form) &&
                       strlen(TESFullName::GetFullName(pnode->form)))
                          ? TESFullName::GetFullName(pnode->form)
                          : (pnode->recipe ? Workshop::GetRecipeDisplayName(*pnode->recipe) : ""),
                      260);
        }
        Value arg(tmpName);
        MenuObj.SetMember("displayName", arg);
    }
}
}   // namespace ns_WorkshopMenu_UpdateDisplayName

// @f4 0x140bf30d0
namespace ns_WorkshopMenu_ProcessEvent_UserEventEnabledEvent_BSTEventSource_UserEventEnabledEvent {
// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS_2;

// Files the allocations of its scope under one memory context.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~Unknown_ContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

namespace InterfaceStrings {
const BSFixedString& QWorkshopMenu();  // src: PC_PDB_2019 0x14204ca50
}

// What a menu message asks for; the value names are not known (3 closes the menu).
enum UI_MESSAGE_TYPE {
    UI_MESSAGE_TYPE_3 = 3
};

// The queue of menu messages.  src: PC_PDB_2019 (UIMessageQueue)
class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);  // src: PC_PDB_2019 0x14204cb90
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;

namespace UserEvents {
// Who changed the enabled user events; the value names are not known.
enum SENDER_ID {
    SENDER_ID_2 = 2
};
}

// Sent when the enabled user events change.  src: PC_PDB_2019 (UserEventEnabledEvent)
class UserEventEnabledEvent {
public:
    int iNewUserEventFlag;
    int iOldUserEventFlag;
    UserEvents::SENDER_ID eSenderID;
};

// The workshop menu.  src: PC_PDB_2019 (WorkshopMenu); only the sink this function belongs to is modelled
class WorkshopMenu : public BSTEventSink<UserEventEnabledEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent& arEvent, BSTEventSource<UserEventEnabledEvent>*);
};

// Closes the menu when the first user event flag is switched off by anyone but sender 2.
// src: PC_PDB_2019 0x140bf30d0
BSEventNotifyControl WorkshopMenu::ProcessEvent(const UserEventEnabledEvent& arEvent, BSTEventSource<UserEventEnabledEvent>*)
{
    if (arEvent.eSenderID != UserEvents::SENDER_ID_2 && !(arEvent.iNewUserEventFlag & 1) && (arEvent.iOldUserEventFlag & 1)) {
        Unknown_ContextScope scope(0x42);
        UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_35;
        pQueue->AddMessage(InterfaceStrings::QWorkshopMenu(), UI_MESSAGE_TYPE_3);
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_WorkshopMenu_ProcessEvent_UserEventEnabledEvent_BSTEventSource_UserEventEnabledEvent

// @f4 0x140bf31c0
namespace ns_WorkshopMenu_InitialLoadDisplay3D {
extern uint8_t Workshop_RootNode[];
extern __declspec(thread) int32_t etMemContextS_2;

struct MemoryManagerAutoContext
{
    int32_t iPreviousContext;

    explicit MemoryManagerAutoContext(int32_t aiContext)
        : iPreviousContext(etMemContextS_2)
    {
        etMemContextS_2 = aiContext;
    }

    ~MemoryManagerAutoContext()
    {
        etMemContextS_2 = iPreviousContext;
    }
};

struct LoadDisplay3DFunctor
{
    class WorkshopMenu* pMenu;
};

void Workshop_WorkshopMenuNode_VisitSelectedChildren_lambda_f900566a(void* apNode, LoadDisplay3DFunctor& arLambda, uint16_t ausArg3, bool abArg4, bool abArg5);

class WorkshopMenu
{
protected:
    void InitialLoadDisplay3D();
    void UpdateValidDirectionArrows();
};

// src: PC_PDB_2019 0x140bf31c0
void WorkshopMenu::InitialLoadDisplay3D()
{
    MemoryManagerAutoContext kContext(0x42);
    LoadDisplay3DFunctor lambda = { this };
    Workshop_WorkshopMenuNode_VisitSelectedChildren_lambda_f900566a(Workshop_RootNode, lambda, 0, false, true);
    UpdateValidDirectionArrows();
}
}   // namespace ns_WorkshopMenu_InitialLoadDisplay3D

// @f4 0x140bf3be0
namespace ns_WorkshopMenu_UpdateValidDirectionArrows {
class Unknown_Interface;

// A script value with a type tag; managed values hold a reference through the interface.
class Unknown_Value {
public:
    Unknown_Value() : objectInterface(nullptr), type(0) {}
    ~Unknown_Value();
    bool IsManaged() const { return ((type >> 6) & 1) != 0; }
    void ReleaseManaged();
    void SetBoolean(bool value)
    {
        if (IsManaged()) {
            ReleaseManaged();
        }
        type = 2;
        data.boolean = value;
    }

    Unknown_Interface* objectInterface;
    uint32_t type;
    union {
        void* pointer;
        bool boolean;
    } data;
    uint64_t unk18;
};

class Unknown_Interface {
public:
    void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Unknown_Value* value, void* data);
};

inline void Unknown_Value::ReleaseManaged()
{
    objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, data.pointer);
    objectInterface = nullptr;
}

inline Unknown_Value::~Unknown_Value()
{
    if (IsManaged()) {
        ReleaseManaged();
    }
    type = 0;
}

class Unknown_Movie;
class Unknown_Target;
class Unknown_Result;
bool Scaleform_GFx_Value_ObjectInterface_Invoke(Unknown_Movie* movie, Unknown_Target* target, Unknown_Result* result, const char* name, Unknown_Value* args, uint64_t count, bool flag);

bool Workshop_CanGoLeft();
bool Workshop_CanGoRight();
bool Workshop_CanGoUp();
bool Workshop_CanGoDown();

class Unknown {
public:
    bool IsDisplayObject() const { return (flags & 0x8f) == 10; }
    void WorkshopMenu_UpdateValidDirectionArrows();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Unknown_Movie* movie;
    uint32_t flags;
    Unknown_Target* target;
};

// Tells the menu script which directions are currently allowed.  src: STRING "SetValidDirections"
void Unknown::WorkshopMenu_UpdateValidDirectionArrows()
{
    Unknown_Value args[4];
    args[0].SetBoolean(Workshop_CanGoLeft());
    args[1].SetBoolean(Workshop_CanGoRight());
    args[2].SetBoolean(Workshop_CanGoUp());
    args[3].SetBoolean(Workshop_CanGoDown());
    Scaleform_GFx_Value_ObjectInterface_Invoke(movie, target, nullptr, "SetValidDirections", args, 4, IsDisplayObject());
}
}   // namespace ns_WorkshopMenu_UpdateValidDirectionArrows

// @f4 0x140bf5a60
namespace ns_WorkshopMenu_SetItemCount {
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
        VT_DisplayObject = 10,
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
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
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

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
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

// The workshop build menu.  src: RTTI
class WorkshopMenu {
public:
    // WorkshopMenu::SetItemCount  // src: modding community (Buffout 4 PDB)
    void SetItemCount(uint32_t count);

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
};

// Tells the menu movie how many items to show.  src: modding community (Buffout 4 PDB)
void WorkshopMenu::SetItemCount(uint32_t count)
{
    Scaleform::GFx::Value arg(count);
    menuObj.Invoke("SetItemCount", 0, &arg, 1);
}
}   // namespace ns_WorkshopMenu_SetItemCount

// @f4 0x140bf5ef0
namespace ns_WorkshopMenu_UpdateHappinessBar {
class BSHandleRefObject
{
public:
    void DecRef()
    {
        if ((_InterlockedDecrement(&handleRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
    virtual ~BSHandleRefObject();

protected:
    virtual void DeleteThis();

private:
    long handleRefCount;
};

class TESObjectREFR
{
public:
    unsigned char formData[0x20];
    BSHandleRefObject handleRefObject;

    void DecRef() { handleRefObject.DecRef(); }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : object(nullptr) {}
    NiPointer(NiPointer&& other) : object(other.object) { other.object = nullptr; }
    static NiPointer Adopt(T* object) { return NiPointer(object); }
    ~NiPointer()
    {
        if (object) {
            object->DecRef();
        }
    }
    T* get() const { return object; }

private:
    explicit NiPointer(T* object) : object(object) {}
    T* object;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
    uint32_t value;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
    Storage handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};

template <class Interface>
class BSPointerHandleSmartPointer
{
public:
    explicit BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR>& handle) : pointer(Acquire(handle)) {}

    TESObjectREFR* get() const { return pointer.get(); }

private:
    static NiPointer<TESObjectREFR> Acquire(BSPointerHandle<TESObjectREFR>& handle)
    {
        // The lookup hands ownership of its reference to this smart pointer.
        typedef NiPointer<TESObjectREFR> Reference;
        std::aligned_storage<sizeof(Reference), __alignof(Reference)>::type storage;
        Reference* result = new (&storage) Reference;
        Interface::GetSmartPointer(handle, *result);
        return Reference::Adopt(result->get());
    }

    NiPointer<TESObjectREFR> pointer;
};

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool SetMember(void* object, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* object);
    };

    Value(bool value) : objectInterface(nullptr), type(kBoolean) { data.boolean = value; }
    Value(int value) : objectInterface(nullptr), type(kInt) { data.integer = value; }
    Value(unsigned int value) : objectInterface(nullptr), type(kUInt) { data.unsignedInteger = value; }
    Value(double value) : objectInterface(nullptr), type(kNumber) { data.number = value; }

    ~Value()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
        }
    }

    bool SetMember(const char* name, const Value& value) const
    {
        return objectInterface->SetMember(data.object, name, value, (type & kTypeMask) == kDisplayObject);
    }

private:
    bool IsManagedValue() const { return (type & kManagedFlag) != 0; }

    enum ValueType
    {
        kBoolean = 2,
        kInt = 3,
        kUInt = 4,
        kNumber = 5,
        kDisplayObject = 10,
        kTypeMask = 0x8f,
        kManagedFlag = 0x40
    };

    ObjectInterface* objectInterface;
    ValueType type;
    union
    {
        bool boolean;
        int integer;
        unsigned int unsignedInteger;
        double number;
        void* object;
    } data;
    void* dataAux;
};
}
}

enum HUDColorTypes
{
    kHUDColorGameplay = 2,
    kHUDColorWarning = 6
};

class BSGFxShaderFXTarget
{
public:
    void SetToHUDColor(bool warning);
    void CreateAndSetFiltersToHUD(HUDColorTypes color, float multiplier);
};

class WorkshopMenu
{
protected:
    void UpdateHappinessBar();

private:
    class FXWorkshopMenu
    {
    public:
        unsigned char displayData[0x110];
        BSGFxShaderFXTarget* foodIndicator;
        BSGFxShaderFXTarget* waterIndicator;
        BSGFxShaderFXTarget* powerIndicator;
        BSGFxShaderFXTarget* safetyIndicator;
        BSGFxShaderFXTarget* bedsIndicator;
        unsigned char otherIndicators[0x18];
        BSGFxShaderFXTarget* happinessTargetIndicator;
        BSGFxShaderFXTarget* sizeIndicator;
    };

    unsigned char menuHeader[0x20];
    Scaleform::GFx::Value menuObject;
    unsigned char menuData[0x3e0];
    double lastBudgetFraction;
    unsigned char budgetData[0x10];
    FXWorkshopMenu* fxMenu;
};

namespace Workshop
{
int GetFoodRating(const TESObjectREFR& workshop);
int GetWaterRating(const TESObjectREFR& workshop);
int GetSafetyRating(const TESObjectREFR& workshop);
int GetBedsRating(const TESObjectREFR& workshop);
int GetHappinessTarget(const TESObjectREFR& workshop);
int GetPowerRating(const TESObjectREFR& workshop);
float GetBudgetFraction();
bool ShouldHideHappinessBar(TESObjectREFR& workshop);
}

namespace SendHUDMessage
{
void ShowHUDMessage(const char* message, const char* sound, bool, bool);
}

extern "C" {
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;
extern unsigned int LastHappinessBarData;
extern unsigned int LastHappinessBarData_food;
extern unsigned int LastHappinessBarData_water;
extern unsigned int LastHappinessBarData_beds;
extern unsigned int LastHappinessBarData_safety;
extern unsigned int LastHappinessBarData_population;
extern unsigned int LastHappinessBarData_happiness;
extern int LastHappinessBarData_foodRating;
extern int LastHappinessBarData_waterRating;
extern int LastHappinessBarData_safetyRating;
extern int LastHappinessBarData_happinessTarget;
extern int LastHappinessBarData_bedsRating;
extern bool LastHappinessBarData_firstTime;
extern const char* sWorkshopCanBuildNoMore_uValue_str;

unsigned int Workshop_GetGeneratedPower(const TESObjectREFR& workshop); // Power count.
unsigned int Workshop_GetFood(const TESObjectREFR& workshop); // Food count.
unsigned int Workshop_GetWater(const TESObjectREFR& workshop); // Water count.
unsigned int Workshop_GetBeds(const TESObjectREFR& workshop); // Beds count.
unsigned int Workshop_GetSafety(const TESObjectREFR& workshop); // Safety count.
unsigned int Workshop_GetPopulation(const TESObjectREFR& workshop); // Population.
unsigned int Workshop_GetHappiness(const TESObjectREFR& workshop); // Happiness.
}

// src: shared symbol map
void WorkshopMenu::UpdateHappinessBar()
{
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > workshopPointer(
        Workshop_hCurrentWorkshop);
    TESObjectREFR* const workshop = workshopPointer.get();
    if (!workshop) {
        return;
    }

    const unsigned int power = Workshop_GetGeneratedPower(*workshop);
    const unsigned int food = Workshop_GetFood(*workshop);
    const unsigned int water = Workshop_GetWater(*workshop);
    const unsigned int beds = Workshop_GetBeds(*workshop);
    const unsigned int safety = Workshop_GetSafety(*workshop);
    const unsigned int people = Workshop_GetPopulation(*workshop);
    const unsigned int happiness = Workshop_GetHappiness(*workshop);
    const int foodRating = Workshop::GetFoodRating(*workshop);
    const int waterRating = Workshop::GetWaterRating(*workshop);
    const int safetyRating = Workshop::GetSafetyRating(*workshop);
    const int bedsRating = Workshop::GetBedsRating(*workshop);
    const int happinessTarget = Workshop::GetHappinessTarget(*workshop);

    if (LastHappinessBarData_firstTime || LastHappinessBarData != power) {
        menuObject.SetMember("powerCount", power);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_food != food) {
        menuObject.SetMember("foodCount", food);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_water != water) {
        menuObject.SetMember("waterCount", water);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_beds != beds) {
        menuObject.SetMember("bedsCount", beds);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_safety != safety) {
        menuObject.SetMember("safetyCount", safety);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_population != people) {
        menuObject.SetMember("peopleCount", people);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_happiness != happiness) {
        menuObject.SetMember("happyCount", happiness);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_happinessTarget != happinessTarget) {
        menuObject.SetMember("happyTarget", happinessTarget);
        fxMenu->happinessTargetIndicator->SetToHUDColor(happinessTarget <= 0);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_foodRating != foodRating) {
        fxMenu->foodIndicator->SetToHUDColor(foodRating < 0);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_waterRating != waterRating) {
        fxMenu->waterIndicator->SetToHUDColor(waterRating < 0);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_safety != safety || LastHappinessBarData_population != people) {
        fxMenu->safetyIndicator->SetToHUDColor(safety < people);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_bedsRating != bedsRating) {
        fxMenu->bedsIndicator->SetToHUDColor(bedsRating < 0);
    }

    double budgetFraction = Workshop::GetBudgetFraction();
    if (budgetFraction > 1.0) {
        budgetFraction = 1.0;
    } else if (!(budgetFraction >= 0.0)) {
        budgetFraction = 0.0;
    }
    menuObject.SetMember("size", budgetFraction);

    if (budgetFraction >= 1.0) {
        if (lastBudgetFraction < 1.0) {
            SendHUDMessage::ShowHUDMessage(sWorkshopCanBuildNoMore_uValue_str, "UIMenuCancel", true, true);
        }
        fxMenu->sizeIndicator->CreateAndSetFiltersToHUD(kHUDColorWarning, 1.0f);
    } else if (budgetFraction >= 0.9) {
        fxMenu->sizeIndicator->CreateAndSetFiltersToHUD(kHUDColorWarning, 1.0f);
    } else {
        fxMenu->sizeIndicator->CreateAndSetFiltersToHUD(kHUDColorGameplay, 1.0f);
    }
    lastBudgetFraction = budgetFraction;
    BSGFxShaderFXTarget* powerIndicator = fxMenu->powerIndicator;
    powerIndicator->SetToHUDColor(Workshop::GetPowerRating(*workshop) < 0);
    menuObject.SetMember("happinessBarVisible", !Workshop::ShouldHideHappinessBar(*workshop));

    LastHappinessBarData = power;
    LastHappinessBarData_food = food;
    LastHappinessBarData_water = water;
    LastHappinessBarData_beds = beds;
    LastHappinessBarData_safety = safety;
    LastHappinessBarData_population = people;
    LastHappinessBarData_happiness = happiness;
    LastHappinessBarData_foodRating = foodRating;
    LastHappinessBarData_waterRating = waterRating;
    LastHappinessBarData_safetyRating = safetyRating;
    LastHappinessBarData_happinessTarget = happinessTarget;
    LastHappinessBarData_bedsRating = bedsRating;
    LastHappinessBarData_firstTime = false;
}
}   // namespace ns_WorkshopMenu_UpdateHappinessBar

// @f4 0x140bf78f0
namespace ns_WorkshopMenuGeometry_SetGeometryAlpha {
class BSFixedString
{
public:
    const char* data;
    BSFixedString(const char* apString);
    ~BSFixedString();
};

class BSEffectShaderMaterial
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    float fAlpha;
};

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSEffectShaderMaterial* pMaterial;
};

class BSEffectShaderProperty : public BSShaderProperty
{
public:
};

class NiNode;
class BSGeometry;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual NiNode* IsNode();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual BSGeometry* IsGeometry();
    virtual void VFunc48();
    virtual void VFunc50();
    virtual void VFunc58();
    virtual void VFunc60();
    virtual void VFunc68();
    virtual void VFunc70();
    virtual void VFunc78();
    virtual void VFunc80();
    virtual void VFunc88();
    virtual void VFunc90();
    virtual void VFunc98();
    virtual void VFuncA0();
    virtual void VFuncA8();
    virtual void VFuncB0();
    virtual void VFuncB8();
    virtual void VFuncC0();
    virtual void VFuncC8();
    virtual void VFuncD0();
    virtual void VFuncD8();
    virtual void VFuncE0();
    virtual void VFuncE8();
    virtual void VFuncF0();
    virtual void VFuncF8();
    virtual void VFunc100();
    virtual void VFunc108();
    virtual void VFunc110();
    virtual void VFunc118();
    virtual void VFunc120();
    virtual void VFunc128();
    virtual void VFunc130();
    virtual void VFunc138();
    virtual void VFunc140();
    virtual void VFunc148();
    virtual void VFunc150();
    virtual void VFunc158();
    virtual void VFunc160();
    virtual void VFunc168();
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk08[36];
    NiAVObject** pChildren;
};

class BSGeometry : public NiAVObject
{
public:
    uint64_t unk08[38];
    BSShaderProperty* pShaderProperty;
};

class SimpleAnimationGraphManagerHolder
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class BSIntrusiveRefCounted
{
public:
    uint64_t uiRefCount;
};

class WorkshopMenuGeometry : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    NiNode* spdbGlass;
    NiNode* spDisplay3DRoot;

    void SetGeometryAlpha(const char* apName, float afAlpha);
};

// src: PC_PDB_2019 0x140bf78f0
void WorkshopMenuGeometry::SetGeometryAlpha(const char* apName, float afAlpha)
{
    NiNode* pGlass = spdbGlass;
    NiAVObject* pObject = pGlass->GetObjectByName(BSFixedString(apName));
    if (pObject)
    {
        BSGeometry* pGeom = pObject->IsNode() ? pObject->IsNode()->pChildren[0]->IsGeometry() : pObject->IsGeometry();
        if (pGeom)
        {
            BSEffectShaderProperty* pEffect = dynamic_cast<BSEffectShaderProperty*>(pGeom->pShaderProperty);
            if (pEffect)
            {
                pEffect->pMaterial->fAlpha = afAlpha;
            }
        }
    }
}
}   // namespace ns_WorkshopMenuGeometry_SetGeometryAlpha

// @f4 0x140bf8260
namespace ns_Workshop_CanNavigate {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

// The player.  src: PC_PDB_2019 PlayerCharacter
class PlayerCharacter : public Actor {
public:
    // src: f4decomp_symbols.json (PlayerCharacter::GetActorDoingPlayerCommand)
    Actor* GetActorDoingPlayerCommand();
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The player.
extern PlayerCharacter* pPlayer_2;

namespace Workshop {
// src: f4decomp_symbols.json (Workshop::HasActiveEditItem)
bool HasActiveEditItem();
// src: f4decomp_symbols.json (Workshop::QNewItemMode)
bool QNewItemMode();
bool CanNavigate();
}

// The workshop's last highlighted reference.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hLastPlacedSplineMarker;

// Whether the workshop menu may navigate: nothing is highlighted, no item is being edited (outside new item mode) and
// the player is not commanding an actor.
// src: PC_PDB_2019 0x140bf8260
bool Workshop::CanNavigate()
{
    NiPointer<TESObjectREFR> splast;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hLastPlacedSplineMarker, splast);
    return !splast && (!HasActiveEditItem() || QNewItemMode()) && !pPlayer_2->GetActorDoingPlayerCommand();
}
}   // namespace ns_Workshop_CanNavigate

// @f4 0x140bf9040
namespace ns_lambda_2aeb1de8_operator_call {
namespace BSStringPool { class Entry; }

class BSFixedStringCS
{
public:
    const char* QString() const;
private:
    BSStringPool::Entry* pData;
};

namespace BSContainer
{
    enum ForEachResult { Stop = 0, Continue = 1 };   // value names are guesses
}

namespace Scaleform {
template <class T> class Ptr
{
public:
    T* GetPtr() const { return pObject; }
private:
    T* pObject;
};

namespace GFx {
class Movie;

class Value
{
public:
    enum ValueType {
        VT_Undefined = 0, VT_Boolean = 2, VT_Int = 4, VT_String = 6, VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40, VTC_TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool PushBack(void* pdata, const Value& value);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    void SetString(const char* pstr)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = pstr;
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool PushBack(const Value& val)
    {
        return pObjectInterface->PushBack(mValue.pData, val);
    }

private:
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    union ValueUnion {
        int IValue;
        bool BValue;
        const char* pString;
        void* pData;
    };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

// Movie::CreateObject(Value*, const char* className, const Value* args, unsigned nargs)
void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName,
                   const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);

namespace Private
{
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};
}

class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;   // slot 7
    virtual const char* GetFullName() const;          // slot 8
    BSFixedString strFullName;
};

class TESDescription : public BaseFormComponent
{
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    unsigned int uiDescriptionText;   // meaning unknown
};

class TESIcon : public BaseFormComponent
{
public:
    BSFixedString strTextureName;
};

class BGSPerk;

class Actor
{
public:
    unsigned char GetPerkRank(const BGSPerk* apPerk);
};

class PlayerCharacter : public Actor {};
extern PlayerCharacter* pPlayer_2;

class BGSPerk : public TESForm, public TESFullName, public TESDescription, public TESIcon
{
public:
    struct Data
    {
        bool bTrait;
        signed char cLevel;
        signed char cNumRanks;
        bool bPlayable;
        bool bHidden;
    };
    Data data;
    void* pConditions;          // TESCondition, layout not needed
    Private::BSTArray<void*> perkEntries;  // BGSPerkEntry*
    BGSPerk* pNextPerk;
    void* pSound;               // BGSSoundDescriptorForm*
    BSFixedStringCS strSWFFile;
};

class WorkshopMenu
{
public:
    char pad00[0x40];
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;
};

struct lambda_2aeb1de86f17743bd64d1ff2035c6686
{
    WorkshopMenu* __this;
    Scaleform::GFx::Value* perkArray;
    BSContainer::ForEachResult operator()(BGSPerk* apPerk) const;
};

// src: PC_PDB_2019 0x140bf9040
BSContainer::ForEachResult lambda_2aeb1de86f17743bd64d1ff2035c6686::operator()(BGSPerk* apPerk) const
{
    Scaleform::GFx::Value tmpVal;
    Scaleform_GFx_Movie_CreateObject(__this->uiMovie.GetPtr(), &tmpVal, 0, 0, 0);
    Scaleform::GFx::Value perkInfo;

    BGSPerk* pFirstRank = 0;
    for (BGSPerk* pPerk = apPerk; pPerk && pPerk->pNextPerk && !pFirstRank; ) {
        // Q14: the game reads this rank's level before stepping to the next rank
        signed char cLevel = pPerk->data.cLevel;
        pPerk = pPerk->pNextPerk;
        if (cLevel > pPerk->data.cLevel)
            pFirstRank = pPerk;
    }
    if (!pFirstRank)
        pFirstRank = apPerk;

    if (pFirstRank) {
        perkInfo.SetString(static_cast<TESFullName*>(pFirstRank)->GetFullName());
        tmpVal.SetMember("perkName", perkInfo);
        tmpVal.SetMember("perkLocked", Scaleform::GFx::Value(pPlayer_2->GetPerkRank(apPerk) == 0));
        tmpVal.SetMember("perkID", Scaleform::GFx::Value(static_cast<int>(pFirstRank->iFormID)));
        tmpVal.SetMember("swfName", Scaleform::GFx::Value(apPerk->strSWFFile.QString()));

        int iRank = 1;
        for (BGSPerk* pPerk = pFirstRank; pPerk && pPerk->pNextPerk && pPerk != apPerk; pPerk = pPerk->pNextPerk)
            ++iRank;
        tmpVal.SetMember("perkRank", Scaleform::GFx::Value(iRank));
        perkArray->PushBack(tmpVal);
    }
    return BSContainer::Continue;
}
}   // namespace ns_lambda_2aeb1de8_operator_call

// @f4 0x140bfd0b0
namespace ns_ExtraDataList_ForEachPowerLink_lambda_94233652 {
// ExtraDataList_ForEachPowerLink_lambda_94233652: under the owner's read lock, finds the owner's item of kind 0xD0; then hands each of its entries to
// lambda_94233652_operator_call with the visitor, as the handle of the entry's form (the null handle when the form id is not loaded)
// and the entry's value, as long as the visitor answers 1. The owner, the item and its entries are private stand-ins
// in own words; the handle after CommonLibF4 BSPointerHandle (a 32-bit value class).

struct BSReadWriteLock
{
    uint8_t unknown000[0x8];
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);   // takes the lock for reading
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);   // gives the read lock back

class ReadLock
{
public:
    explicit ReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(this->lock); }
    ~ReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

class Handle
{
public:
    Handle() {}
    Handle(const Handle& other) : handle(other.handle) {}

    uint32_t handle;
};

class TESForm;
class Visitor;
struct ItemList
{
    uint8_t unknown000[0x18];
};

struct FormEntry
{
    uint32_t formID;
    uint32_t value;
};

struct FormEntryArray
{
    bool empty() const { return base.size == 0; }
    FormEntry* begin() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data); }
    FormEntry* end() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Item
{
    uint8_t unknown000[0x18];
    FormEntryArray entries;
};

struct Owner
{
    uint8_t unknown000[0x8];
    ItemList items;
    BSReadWriteLock lock;
};

extern Handle BSUntypedPointerHandle_21_5_hNull;   // the null handle
Item* BaseExtraList_GetExtraData(ItemList* items, uint8_t kind);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);               // the form with an id
Handle* TESObjectREFR_GetHandle(TESForm* form, Handle* handle);  // the form's handle
uint32_t lambda_94233652_operator_call(Visitor* visitor, Handle* handle, uint32_t value);

void ExtraDataList_ForEachPowerLink_lambda_94233652(Owner* owner, Visitor* visitor)
{
    Item* item;
    {
        ReadLock guard(&owner->lock);
        item = BaseExtraList_GetExtraData(&owner->items, 0xD0);
    }
    if (item)
    {
        for (FormEntry& entry : item->entries)
        {
            TESForm* form = TESForm_GetFormByNumericID(entry.formID);
            Handle temporary;
            Handle handle = form ? Handle(*TESObjectREFR_GetHandle(form, &temporary)) : Handle(BSUntypedPointerHandle_21_5_hNull);
            if (lambda_94233652_operator_call(visitor, &handle, entry.value) != 1)
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink_lambda_94233652

// @f4 0x140bfd180
namespace ns_ExtraDataList_ForEachPowerLink_lambda_9946887a {
// ExtraDataList_ForEachPowerLink_lambda_9946887a: under the owner's read lock, finds the owner's item of kind 0xD0; then hands each of its entries to
// lambda_9946887a_operator_call with the visitor, as the handle of the entry's form (the null handle when the form id is not loaded)
// and the entry's value, as long as the visitor answers 1. The owner, the item and its entries are private stand-ins
// in own words; the handle after CommonLibF4 BSPointerHandle (a 32-bit value class).

struct BSReadWriteLock
{
    uint8_t unknown000[0x8];
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);   // takes the lock for reading
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);   // gives the read lock back

class ReadLock
{
public:
    explicit ReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(this->lock); }
    ~ReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

class Handle
{
public:
    Handle() {}
    Handle(const Handle& other) : handle(other.handle) {}

    uint32_t handle;
};

class TESForm;
class Visitor;
struct ItemList
{
    uint8_t unknown000[0x18];
};

struct FormEntry
{
    uint32_t formID;
    uint32_t value;
};

struct FormEntryArray
{
    bool empty() const { return base.size == 0; }
    FormEntry* begin() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data); }
    FormEntry* end() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Item
{
    uint8_t unknown000[0x18];
    FormEntryArray entries;
};

struct Owner
{
    uint8_t unknown000[0x8];
    ItemList items;
    BSReadWriteLock lock;
};

extern Handle BSUntypedPointerHandle_21_5_hNull;   // the null handle
Item* BaseExtraList_GetExtraData(ItemList* items, uint8_t kind);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);               // the form with an id
Handle* TESObjectREFR_GetHandle(TESForm* form, Handle* handle);  // the form's handle
uint32_t lambda_9946887a_operator_call(Visitor* visitor, Handle* handle, uint32_t value);

void ExtraDataList_ForEachPowerLink_lambda_9946887a(Owner* owner, Visitor* visitor)
{
    Item* item;
    {
        ReadLock guard(&owner->lock);
        item = BaseExtraList_GetExtraData(&owner->items, 0xD0);
    }
    if (item)
    {
        for (FormEntry& entry : item->entries)
        {
            TESForm* form = TESForm_GetFormByNumericID(entry.formID);
            Handle temporary;
            Handle handle = form ? Handle(*TESObjectREFR_GetHandle(form, &temporary)) : Handle(BSUntypedPointerHandle_21_5_hNull);
            if (lambda_9946887a_operator_call(visitor, &handle, entry.value) != 1)
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink_lambda_9946887a

// @f4 0x140bff920
namespace ns_BSTArray_Add_BSTTuple_DisplayItemModel_TESObjectREFR {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESForm;
class TESBoundObject;
class NiAVObject;
class TESObjectREFR;

// A 2D point.  src: PC_PDB_2019 (layout)
struct NiPoint2 {
    float x;
    float y;
};

// The 3D model of an inventory item.  src: PC_PDB_2019 BaseLoadedInventoryModel (layout), f4decomp_symbols.json
// (copy constructor); 16-byte aligned (its tuples are 96 bytes with the second member at 80).
struct __declspec(align(16)) BaseLoadedInventoryModel {
    BaseLoadedInventoryModel(const BaseLoadedInventoryModel& other);

    TESForm* spItemBase;
    TESBoundObject* pModelObj;
    NiAVObject* spModel;
    NiPoint2 PanMinima;
    NiPoint2 PanMaxima;
    float fInitialDistance;
    float fBoundRadius;
    float HorizontalBound;
    float VerticalBound;
    float VerticalBoundOffset;
};

// A workshop menu item's model and its place in the menu.  src: PC_PDB_2019 DisplayItemModel (layout)
struct DisplayItemModel : BaseLoadedInventoryModel {
    float fItemRotation;
    uint32_t uiUniqueIndex;
    uint16_t uiColumn;
    uint16_t uiIndex;
    uint16_t uiRow;
};

// A BSTTuple<DisplayItemModel, TESObjectREFR*>.  src: PC_PDB_2019 (layout)
struct Unknown_Tuple {
    DisplayItemModel First;
    TESObjectREFR* Second;
};

// A BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR*>, BSTArrayHeapAllocator>.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR*> >::Add  src: PC_PDB_2019 0x140bff920
    uint32_t BSTArray_Add_BSTTuple_DisplayItemModel_TESObjectREFR(const Unknown_Tuple& aValue);
};

// Appends a copy of aValue; returns its index, or -1 when the array cannot grow.
uint32_t Unknown_Array::BSTArray_Add_BSTTuple_DisplayItemModel_TESObjectREFR(const Unknown_Tuple& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Tuple));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<Unknown_Tuple*>(data) + index) Unknown_Tuple(aValue);
    }
    return index;
}

}   // namespace ns_BSTArray_Add_BSTTuple_DisplayItemModel_TESObjectREFR

// @f4 0x140bffcc0
namespace ns_TMenuFactory_WorkshopMenu_g_pWorkshopMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class WorkshopMenu : public IMenu {
public:
    // WorkshopMenu::WorkshopMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    WorkshopMenu* WorkshopMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pWorkshopMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a WorkshopMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<WorkshopMenu, &g_pWorkshopMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x440);  // sizeof(WorkshopMenu)
    if (memory) {
        return static_cast<WorkshopMenu*>(memory)->WorkshopMenu_ctor(message);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_WorkshopMenu_g_pWorkshopMenuNameA_CreateMenu

// @f4 0x142a8dcd0
namespace ns_init_bWorkshopAutoSaveOnExit {
// src: PC_PDB_2019 0x142a8dcd0: bWorkshopAutoSaveOnExit. One definition, two functions: its dynamic initializer 0x142a8dcd0 and its atexit
// destructor 0x142bd1e70.
SettingT<INISettingCollection> bWorkshopAutoSaveOnExit("bWorkshopAutoSaveOnExit:Workshop", false);
}   // namespace ns_init_bWorkshopAutoSaveOnExit

// @f4 0x142a8e410
namespace ns_init_iWorkshopMenuBuildRequirementsFormat {
// src: PC_PDB_2019 0x142a8e410: iWorkshopMenuBuildRequirementsFormat. One definition, two functions: its dynamic initializer 0x142a8e410 and its atexit
// destructor 0x142bd2230.
SettingT<INISettingCollection> iWorkshopMenuBuildRequirementsFormat("iWorkshopMenuBuildRequirementsFormat:Workshop", 0);
}   // namespace ns_init_iWorkshopMenuBuildRequirementsFormat

// @f4 0x142bd1e70
namespace ns_atexit_bWorkshopAutoSaveOnExit {
// src: PC_PDB_2019 0x142a8dcd0: bWorkshopAutoSaveOnExit. One definition, two functions: its dynamic initializer 0x142a8dcd0 and its atexit
// destructor 0x142bd1e70.
SettingT<INISettingCollection> bWorkshopAutoSaveOnExit("bWorkshopAutoSaveOnExit:Workshop", false);
}   // namespace ns_atexit_bWorkshopAutoSaveOnExit

// @f4 0x142bd1eb0
namespace ns_atexit_fWorkshopAnimTime {
// src: PC_PDB_2019 0x142a8ddb0: fWorkshopAnimTime. One definition, two functions: its dynamic initializer 0x142a8ddb0 and its atexit
// destructor 0x142bd1eb0.
SettingT<INISettingCollection> fWorkshopAnimTime("fWorkshopAnimTime:Interface", 500.0f);
}   // namespace ns_atexit_fWorkshopAnimTime

// @f4 0x142bd1ef0
namespace ns_atexit_fWorkshopDirectionalLIghtDimmer {
// src: PC_PDB_2019 0x142a8de20: fWorkshopDirectionalLIghtDimmer. One definition, two functions: its dynamic initializer 0x142a8de20 and its atexit
// destructor 0x142bd1ef0.
SettingT<INISettingCollection> fWorkshopDirectionalLIghtDimmer("fWorkshopDirectionalLIghtDimmer:Interface", 3.0f);
}   // namespace ns_atexit_fWorkshopDirectionalLIghtDimmer

// @f4 0x142bd1f30
namespace ns_atexit_fWorkshopDirectionalLightColorB {
// src: PC_PDB_2019 0x142a8de90: fWorkshopDirectionalLightColorB. One definition, two functions: its dynamic initializer 0x142a8de90 and its atexit
// destructor 0x142bd1f30.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorB("fWorkshopDirectionalLightColorB:Interface", 0.65f);
}   // namespace ns_atexit_fWorkshopDirectionalLightColorB

// @f4 0x142bd1f70
namespace ns_atexit_fWorkshopDirectionalLightColorG {
// src: PC_PDB_2019 0x142a8df00: fWorkshopDirectionalLightColorG. One definition, two functions: its dynamic initializer 0x142a8df00 and its atexit
// destructor 0x142bd1f70.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorG("fWorkshopDirectionalLightColorG:Interface", 0.7f);
}   // namespace ns_atexit_fWorkshopDirectionalLightColorG

// @f4 0x142bd1fb0
namespace ns_atexit_fWorkshopDirectionalLightColorR {
// src: PC_PDB_2019 0x142a8df70: fWorkshopDirectionalLightColorR. One definition, two functions: its dynamic initializer 0x142a8df70 and its atexit
// destructor 0x142bd1fb0.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorR("fWorkshopDirectionalLightColorR:Interface", 0.7f);
}   // namespace ns_atexit_fWorkshopDirectionalLightColorR

// @f4 0x142bd1ff0
namespace ns_atexit_fWorkshopDirectionalLightXYAngle {
// src: PC_PDB_2019 0x142a8dfe0: fWorkshopDirectionalLightXYAngle. One definition, two functions: its dynamic initializer 0x142a8dfe0 and its atexit
// destructor 0x142bd1ff0.
SettingT<INISettingCollection> fWorkshopDirectionalLightXYAngle("fWorkshopDirectionalLightXYAngle:Interface", -80.0f);
}   // namespace ns_atexit_fWorkshopDirectionalLightXYAngle

// @f4 0x142bd2030
namespace ns_atexit_fWorkshopDirectionalLightZAngle {
// src: PC_PDB_2019 0x142a8e050: fWorkshopDirectionalLightZAngle. One definition, two functions: its dynamic initializer 0x142a8e050 and its atexit
// destructor 0x142bd2030.
SettingT<INISettingCollection> fWorkshopDirectionalLightZAngle("fWorkshopDirectionalLightZAngle:Interface", -20.0f);
}   // namespace ns_atexit_fWorkshopDirectionalLightZAngle

// @f4 0x142bd2070
namespace ns_atexit_fWorkshopFadeOut3DAlpha {
// src: PC_PDB_2019 0x142a8e0c0: fWorkshopFadeOut3DAlpha. One definition, two functions: its dynamic initializer 0x142a8e0c0 and its atexit
// destructor 0x142bd2070.
SettingT<INISettingCollection> fWorkshopFadeOut3DAlpha("fWorkshopFadeOut3DAlpha:Interface", 0.75f);
}   // namespace ns_atexit_fWorkshopFadeOut3DAlpha

// @f4 0x142bd20b0
namespace ns_atexit_fWorkshopMenuItem3DCameraFOV {
// src: PC_PDB_2019 0x142a8e130: fWorkshopMenuItem3DCameraFOV. One definition, two functions: its dynamic initializer 0x142a8e130 and its atexit
// destructor 0x142bd20b0.
SettingT<INISettingCollection> fWorkshopMenuItem3DCameraFOV("fWorkshopMenuItem3DCameraFOR:Interface", 53.0f);
}   // namespace ns_atexit_fWorkshopMenuItem3DCameraFOV

// @f4 0x142bd20f0
namespace ns_atexit_fWorkshopMenuItem3DScale {
// src: PC_PDB_2019 0x142a8e1a0: fWorkshopMenuItem3DScale. One definition, two functions: its dynamic initializer 0x142a8e1a0 and its atexit
// destructor 0x142bd20f0.
SettingT<INISettingCollection> fWorkshopMenuItem3DScale("fWorkshopMenuItem3DScale:Interface", 6.0f);
}   // namespace ns_atexit_fWorkshopMenuItem3DScale

// @f4 0x142bd2130
namespace ns_atexit_fWorkshopMenuItemGlassPosition {
// src: PC_PDB_2019 0x142a8e210: fWorkshopMenuItemGlassPosition. One definition, two functions: its dynamic initializer 0x142a8e210 and its atexit
// destructor 0x142bd2130.
SettingT<INISettingCollection> fWorkshopMenuItemGlassPosition("fWorkshopMenuItemGlassPosition:Interface", 570.0f);
}   // namespace ns_atexit_fWorkshopMenuItemGlassPosition

// @f4 0x142bd2170
namespace ns_atexit_fWorkshopReenterTime {
// src: PC_PDB_2019 0x142a8e280: fWorkshopReenterTime. One definition, two functions: its dynamic initializer 0x142a8e280 and its atexit
// destructor 0x142bd2170.
SettingT<INISettingCollection> fWorkshopReenterTime("fWorkshopReenterTime:Interface", 45.0f);
}   // namespace ns_atexit_fWorkshopReenterTime

// @f4 0x142bd21b0
namespace ns_atexit_fWorkshopRepeatTime {
// src: PC_PDB_2019 0x142a8e2f0: fWorkshopRepeatTime. One definition, two functions: its dynamic initializer 0x142a8e2f0 and its atexit
// destructor 0x142bd21b0.
SettingT<INISettingCollection> fWorkshopRepeatTime("fWorkshopRepeatTime:Interface", 0.25f);
}   // namespace ns_atexit_fWorkshopRepeatTime

// @f4 0x142bd21f0
namespace ns_atexit_fWorkshopRotateSpeed {
// src: PC_PDB_2019 0x142a8e360: fWorkshopRotateSpeed. One definition, two functions: its dynamic initializer 0x142a8e360 and its atexit
// destructor 0x142bd21f0.
SettingT<INISettingCollection> fWorkshopRotateSpeed("fWorkshopRotateSpeed:Interface", 1.0f);
}   // namespace ns_atexit_fWorkshopRotateSpeed

// @f4 0x142bd2230
namespace ns_atexit_iWorkshopMenuBuildRequirementsFormat {
// src: PC_PDB_2019 0x142a8e410: iWorkshopMenuBuildRequirementsFormat. One definition, two functions: its dynamic initializer 0x142a8e410 and its atexit
// destructor 0x142bd2230.
SettingT<INISettingCollection> iWorkshopMenuBuildRequirementsFormat("iWorkshopMenuBuildRequirementsFormat:Workshop", 0);
}   // namespace ns_atexit_iWorkshopMenuBuildRequirementsFormat
