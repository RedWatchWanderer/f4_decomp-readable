// Functions of game/interface/menus/ContainerMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <memory>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140b09790
namespace ns_DisableHeavyItemsFunc_FindEncumbrance {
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its form type at 0x1a, its BSHandleRefObject at 0x20; slot 192 tells whether it is dead)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)

    float GetWeightInContainer() throw();
    float GetCarryWeight() throw();   // the map's name for Actor::GetMaxCarryWeight
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x1a - 8];
    unsigned char cFormType;              // 0x1a
    char cFormData2[0x20 - 0x1b];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// The reference as an actor, or null.
inline TESObjectREFR* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? apRef : 0;
}

// src: PC_PDB_2019 (DisableHeavyItemsFunc, 16 bytes)
class DisableHeavyItemsFunc
{
private:
    void FindEncumbrance(BSPointerHandle<TESObjectREFR> arContainerRef);

public:
    float fPlayerCurrEncumbrance;       // 0x00
    float fPlayerMaxEncumbrance;        // 0x04
    float fContainerCurrEncumbrance;    // 0x08
    float fContainerMaxEncumbrance;     // 0x0c
};

// Reads how much the container actor carries and can carry (nothing and no limit for a dead or missing actor),
// and resets the player's limits.
// src: PC_PDB_2019 0x140b09790
void DisableHeavyItemsFunc::FindEncumbrance(BSPointerHandle<TESObjectREFR> arContainerRef)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arContainerRef, spRef);
    TESObjectREFR* pActor = spRef ? AsActor(spRef) : 0;
    if (pActor && !pActor->IsDead(false))
    {
        fContainerCurrEncumbrance = pActor->GetWeightInContainer();
        fContainerMaxEncumbrance = pActor->GetCarryWeight();
    }
    else
    {
        fContainerCurrEncumbrance = 0.0f;
        fContainerMaxEncumbrance = FLT_MAX;
    }
    fPlayerCurrEncumbrance = 0.0f;
    fPlayerMaxEncumbrance = FLT_MAX;
}
}   // namespace ns_DisableHeavyItemsFunc_FindEncumbrance

// @f4 0x140b0a3a0
namespace ns_ContainerMenuBase_Call {
class BSFixedString;
class TESObjectREFR;

namespace Scaleform {
namespace GFx {

class Movie;

// A value passed between the game and ActionScript.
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
        VT_DisplayObject = 10
    };
    enum { VTC_ConvertBit = 0x80, VTC_ManagedBit = 0x40, VTC_TypeMask = VTC_ConvertBit | 0x0f };

    class ObjectInterface {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, uint64_t nargs, bool isdobj);
    };

    Value(bool v) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const char* ps) : pObjectInterface(nullptr), Type(VT_String) { mValue.pString = ps; }
    ~Value() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    int GetInt() const { return mValue.IValue; }
    unsigned GetUInt() const { return mValue.UIValue; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    __forceinline void SetUInt(unsigned v) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    __forceinline void SetBoolean(bool v) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    bool SetMember(const char* name, const Value& val) {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult, const Value* pargs, uint64_t nargs) {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = nullptr) { return Invoke(name, presult, nullptr, 0); }

    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    union ValueUnion {
        int IValue;
        unsigned UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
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
        unsigned ArgCount;
        void* pUserData;
    };

    virtual ~FunctionHandler();
    virtual void Call(const Params& params) = 0;

    volatile int RefCount;
};

}  // namespace GFx
}  // namespace Scaleform

namespace UIUtils {
void PlayMenuSound(const char* apSoundID);
}

namespace UserEvents {
const BSFixedString& QCancel();
const BSFixedString& QXButton();
const BSFixedString& QYButton();
}

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : hHandle(arHandle.hHandle) {}

    Handle hHandle;
};

class ContainerMenuBase;

// Greys out the items the player cannot carry.
class DisableHeavyItemsFunc {
    friend class ContainerMenuBase;

private:
    void FindEncumbrance(BSPointerHandle<TESObjectREFR> ahContainer);

    uint8_t ucData[0x10];
};

// The labels of the sort buttons, by sort type.
extern const char* nsContainerMenuUtils_ppSortButtonLabelsA[];

class ContainerMenuBase : public Scaleform::GFx::FunctionHandler {
public:
    // Sorts one of the two item lists.
    class ItemSorter {
    public:
        void IncrementSort();
        const char* GetSortLabel() const { return nsContainerMenuUtils_ppSortButtonLabelsA[aSorts[uiCurrentSort]]; }

        int32_t aSorts[14];
        uint32_t uiCurrentSort;
    };

    virtual void Call(const Params& params);
    virtual void MenuSlot02();
    virtual void MenuSlot03();
    virtual void MenuSlot04();
    virtual void MenuSlot05();
    virtual void MenuSlot06();
    virtual void MenuSlot07();
    virtual void MenuSlot08();
    virtual void MenuSlot09();
    virtual void MenuSlot10();
    virtual void MenuSlot11();
    virtual void MenuSlot12();
    virtual void MenuSlot13();
    virtual void MenuSlot14();
    virtual void OnUserEvent(const BSFixedString& arEvent);
    virtual void MenuSlot16();
    virtual void MenuSlot17();
    virtual void MenuSlot18();
    virtual void MenuSlot19();
    virtual void OnAccept();
    virtual void TransferItem(uint32_t auiIndex, uint32_t auiCount, bool abFromContainer);
    virtual void MenuSlot22();
    virtual bool CanTransfer(int aiIndex, bool abFromContainer);
    virtual bool IsItemEquipped(int aiIndex, bool abFromContainer);
    virtual void SelectItem(int aiIndex, bool abFromContainer);
    virtual uint32_t GetItemValue(int aiIndex, bool abFromContainer);
    virtual void MenuSlot27();
    virtual void MenuSlot28();
    virtual void MenuSlot29();
    virtual void MenuSlot30();
    virtual void SetItemCount(int aiIndex, bool abFromContainer, uint32_t auiCount);
    virtual void UpdateList(bool abContainer);

protected:
    void UpdatePlayerHasJunk();
    void ShowCurrent3D(int aiIndex, bool abFromContainer);
    void InspectItem();

public:
    uint8_t ucMenuData10[0x10];
    Scaleform::GFx::Value menuObj;
    uint8_t ucMenuData40[0xb0];
    ItemSorter ContainerItemSorter;
    ItemSorter PlayerItemSorter;
    uint8_t ucData168[0x2b0];
    DisableHeavyItemsFunc DisableHeavyFunc;
    BSPointerHandle<TESObjectREFR> hContainerRef;
    bool Suppressed;
    bool bMenuOpening;
};

// Handles the calls the menu's ActionScript makes into the game.
// src: PC_PDB_2019 0x140b0a3a0
void ContainerMenuBase::Call(const Params& params) {
    switch (static_cast<int>(reinterpret_cast<uint64_t>(params.pUserData))) {
    case 0:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_String) {
            UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        }
        break;
    case 1:
        menuObj.SetMember("playFocusSounds", false);
        if (params.pArgs[1].IsInt()) {
            TransferItem(params.pArgs[0].GetUInt(), params.pArgs[1].GetInt(), params.pArgs[2].GetBool());
        } else if (params.pArgs[1].IsUInt()) {
            TransferItem(params.pArgs[0].GetUInt(), params.pArgs[1].GetUInt(), params.pArgs[2].GetBool());
        }
        DisableHeavyFunc.FindEncumbrance(hContainerRef);
        menuObj.SetMember("playFocusSounds", true);
        UpdatePlayerHasJunk();
        break;
    case 2:
        bMenuOpening = false;
        break;
    case 3:
        ShowCurrent3D(params.pArgs[0].GetInt(), params.pArgs[1].GetBool());
        break;
    case 4:
        OnUserEvent(UserEvents::QCancel());
        break;
    case 5:
    case 12:
        OnUserEvent(UserEvents::QXButton());
        break;
    case 13:
        OnUserEvent(UserEvents::QYButton());
        break;
    case 6:
        params.pRetVal->SetUInt(GetItemValue(params.pArgs[0].GetInt(), params.pArgs[1].GetBool()));
        break;
    case 7:
        SetItemCount(params.pArgs[0].GetInt(), params.pArgs[1].GetBool(), params.pArgs[2].GetUInt());
        break;
    case 8:
        params.pRetVal->SetBoolean(CanTransfer(params.pArgs[0].GetInt(), params.pArgs[1].GetBool()));
        break;
    case 9:
        params.pRetVal->SetBoolean(IsItemEquipped(params.pArgs[0].GetInt(), params.pArgs[1].GetBool()));
        break;
    case 10:
        SelectItem(params.pArgs[0].GetInt(), params.pArgs[1].GetBool());
        break;
    case 11:
        OnAccept();
        break;
    case 16: {
        const bool bContainer = params.pArgs[0].GetBool();
        const uint32_t uiSort = params.pArgs[1].GetUInt();
        const bool bIncrement = params.pArgs[2].GetBool();
        ItemSorter& rSorter = bContainer ? ContainerItemSorter : PlayerItemSorter;
        rSorter.uiCurrentSort = uiSort;
        if (bIncrement) {
            rSorter.IncrementSort();
        }
        UpdateList(bContainer);
        menuObj.Invoke("InvalidateLists");
        break;
    }
    case 17:
        InspectItem();
        break;
    case 15: {
        const bool bContainer = params.pArgs[0].GetBool();
        const uint32_t uiSort = params.pArgs[1].GetUInt();
        ItemSorter& rSorter = bContainer ? ContainerItemSorter : PlayerItemSorter;
        rSorter.uiCurrentSort = uiSort;
        menuObj.SetMember("sortButtonLabel", rSorter.GetSortLabel());
        break;
    }
    default:
        break;
    }
}
}   // namespace ns_ContainerMenuBase_Call

// @f4 0x140b0ab50
namespace ns_ContainerMenuBase_ProcessEvent_ContainerMenuBase {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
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
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};
}  // namespace GFx
}  // namespace Scaleform

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// A placed object.  src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> GetHandle();
};
// The player.  src: reasoned
extern TESObjectREFR* pPlayer_2;

// What happened to a list of inventory entries.  src: PC_PDB_2019 (class name); layout src: reasoned
struct InvInterfaceStateChangeEvent {
    // The kinds of changes.  src: reasoned
    enum Type {
        kAdded = 0,
        kRemoved = 1,
    };
    Type eType;                // +00  src: PC_PDB_2019 (field names)
    unsigned int uiItemIndex;  // +04
};

// Whether a sink wants more events.  src: PC_PDB_2019 (enum name)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,   // src: reasoned
};

// A source of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    uint8_t pad00[0x58];
};
// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
class InventoryUserUIInterfaceEntry {
public:
    uint8_t pad00[0x20];
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60)
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent> {
public:
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)] : InventoryUserUIInterface_INVALID_ENTRY;
    }

    uint8_t pad58[8];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint8_t pad74[0xc];
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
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
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;            // +20
    Scaleform::GFx::Movie* uiMovie;           // +40
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
public:
    uint8_t pad48[0x98];
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and virtual order)
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent> {
public:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    // src: PC_PDB_2019 (vtable entry name)
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR> owner, const InventoryUserUIInterfaceEntry& entry,
        Scaleform::GFx::Value& menuObject);

    // src: PC_PDB_2019 (bound name)
    virtual BSEventNotifyControl ProcessEvent(const InvInterfaceStateChangeEvent& arEvent,
        BSTEventSource<InvInterfaceStateChangeEvent>* apSource);

    uint8_t padE8[0xb8];
    InventoryUserUIInterface PlayerInv;            // +1A0  src: PC_PDB_2019 (field names)
    InventoryUserUIInterface ContainerInv;         // +220
    uint8_t pad2A0[0x188];
    BSPointerHandle<TESObjectREFR> hContainerRef;  // +428
};

// Keeps the menu's lists in step with the inventories: adds a new entry's object to the player's or the container's
// list, or removes the entry at an index.
// src: PC_PDB_2019 0x140b0ab50
BSEventNotifyControl ContainerMenuBase::ProcessEvent(const InvInterfaceStateChangeEvent& arEvent,
    BSTEventSource<InvInterfaceStateChangeEvent>* apSource)
{
    bool isPlayer = apSource == &PlayerInv;
    InventoryUserUIInterface* inventory = isPlayer ? &PlayerInv : &ContainerInv;
    BSPointerHandle<TESObjectREFR> owner = isPlayer ? pPlayer_2->GetHandle() : hContainerRef;
    Scaleform::GFx::Value listArray;
    if (menuObj.GetMember(isPlayer ? "playerListArray" : "containerListArray", &listArray) && listArray.IsArray()) {
        switch (arEvent.eType) {
        case InvInterfaceStateChangeEvent::kAdded: {
            const InventoryUserUIInterfaceEntry& entry = inventory->GetEntry(static_cast<int>(arEvent.uiItemIndex));
            Scaleform::GFx::Value newItemObj;
            uiMovie->CreateObject(&newItemObj, 0, 0, 0);
            PopulateMenuObj(owner, entry, newItemObj);
            Scaleform::GFx::Value spliceParams[3] = { Scaleform::GFx::Value(static_cast<int>(arEvent.uiItemIndex)),
                Scaleform::GFx::Value(0u), newItemObj };
            listArray.Invoke("splice", 0, spliceParams, 3);
            break;
        }
        case InvInterfaceStateChangeEvent::kRemoved: {
            Scaleform::GFx::Value spliceParams[2] = { Scaleform::GFx::Value(static_cast<int>(arEvent.uiItemIndex)),
                Scaleform::GFx::Value(1u) };
            listArray.Invoke("splice", 0, spliceParams, 2);
            break;
        }
        }
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_ContainerMenuBase_ProcessEvent_ContainerMenuBase

// @f4 0x140b0ae40
namespace ns_ContainerMenuBase_SetMessageBoxMode {
class GFxValue;

class ObjectInterface {
public:
    void ObjectRelease(GFxValue* value, void* data);
};

class GFxValue {
public:
    __forceinline explicit GFxValue(bool value) : objectInterface(0), type(2) {
        data.boolean = value;
    }
    __forceinline bool IsManaged() const {
        return ((type >> 6) & 1) != 0;
    }
    __forceinline ~GFxValue() {
        if (IsManaged()) {
            objectInterface->ObjectRelease(this, data.pointer);
        }
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    union {
        bool boolean;
        void* pointer;
    } data;
};

class MovieView {
public:
    bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* path, const char* name, const GFxValue& value, bool immediate);
};

struct MessageMenu {
    void ContainerMenuBase_SetMessageBoxMode(bool active);

    uint8_t unk00[0x20];
    MovieView* movie;
    uint32_t flags;
    uint32_t pad2c;
    void* root;
};

// Publishes whether the message box is active to the movie.
void MessageMenu::ContainerMenuBase_SetMessageBoxMode(bool active) {
    GFxValue value(active);
    movie->Scaleform_GFx_Value_ObjectInterface_SetMember(root, "messageBoxIsActive", value, (flags & 0x8f) == 0xa);
}
}   // namespace ns_ContainerMenuBase_SetMessageBoxMode

// @f4 0x140b0b840
namespace ns_ContainerMenuBase_InspectItem {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool GetBool() const { return mValue.BValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// A placed object.  src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> GetHandle();
};
// The player.  src: reasoned
extern TESObjectREFR* pPlayer_2;

// The game's inventory lists.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    // An item in the inventory lists.  src: PC_PDB_2019 (class name); layout src: reasoned (4 bytes)
    class Handle {
    public:
        unsigned int id;
    };
}

class BGSInventoryItem;

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    InventoryInterface::Handle hInvHandle;   // +00  src: PC_PDB_2019 (field names)
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10  (usStackIndexA: a BSTSmallArray<unsigned short,4> at +08)
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu {
public:
    // src: PC_PDB_2019 (bound name)
    static void ShowInspectMenu(BSPointerHandle<TESObjectREFR> inventorySource, const InventoryInterface::Handle& item,
        unsigned int stack, bool inspectMode, bool featuredItem, bool showFeaturedMessage);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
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
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;            // +20
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and virtual order)
class ContainerMenuBase : public IMenu {
protected:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    // The entry at an index of the container's or the player's list.  src: reasoned
    virtual const InventoryUserUIInterfaceEntry* GetEntry(bool container, unsigned int index);
    virtual void VirtualSlot28();
    // src: PC_PDB_2019 (vtable entry name)
    virtual void SetMenuSuppressed(bool suppressed);

    // src: PC_PDB_2019 (bound names)
    static bool GetPlayerOwnsItem(const BGSInventoryItem& item);
    void InspectItem();

    uint8_t pad40[0x3e8];
    BSPointerHandle<TESObjectREFR> hContainerRef;   // +428
};

// Opens the inspect view of the selected entry: hides this menu and shows the item, from the player's inventory or
// from the container's.
// src: PC_PDB_2019 0x140b0b840
void ContainerMenuBase::InspectItem()
{
    Scaleform::GFx::Value inContainer;
    Scaleform::GFx::Value selectedIndex;
    menuObj.GetMember("containerIsSelected", &inContainer);
    menuObj.GetMember("selectedIndex", &selectedIndex);
    const InventoryUserUIInterfaceEntry* entry = GetEntry(inContainer.GetBool(), selectedIndex.GetUInt());
    if (entry) {
        const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_49->RequestInventoryItem(entry->hInvHandle.id);
        if (item) {
            SetMenuSuppressed(true);
            ExamineMenu::ShowInspectMenu(GetPlayerOwnsItem(*item) ? pPlayer_2->GetHandle() : hContainerRef,
                entry->hInvHandle, entry->GetFirstStack(), true, false, true);
        }
    }
}
}   // namespace ns_ContainerMenuBase_InspectItem

// @f4 0x140b0bca0
namespace ns_ContainerMenuBase_PopulateMenuObj {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    bool operator!=(const BSUntypedPointerHandle& other) const { return handle != other.handle; }
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESForm;
class TESObjectREFR;
class TBO_InstanceData;
// The player's handle.  src: reasoned
extern BSPointerHandle<TESObjectREFR> hPlayer_2;

// The weight of a form.  src: PC_PDB_2019 (class name)
class TESWeightForm {
public:
    // src: PC_PDB_2019 (bound name)
    static float GetFormWeight(const TESForm* form, const TBO_InstanceData* instance);
};

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 (bound name)
    TBO_InstanceData* GetInstanceData(unsigned int stack) const;

    TESForm* object;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    unsigned int hInvHandle;                 // +00  src: PC_PDB_2019 (field names)
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10  (usStackIndexA: a BSTSmallArray<unsigned short,4> at +08)
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;

// The menus' inventory helpers.  src: PC_PDB_2019 (namespace name)
namespace InventoryUserUIUtils {
    // src: PC_PDB_2019 (bound names)
    void PopulateMenuObj(BSPointerHandle<TESObjectREFR> owner, const InventoryUserUIInterfaceEntry& entry,
        Scaleform::GFx::Value& menuObject);
    void PopulateItemCardInfo(const InventoryUserUIInterfaceEntry& entry, Scaleform::GFx::Value& menuObject);
}

// Tells whether an item is too heavy for the side it would go to.  src: PC_PDB_2019 (class name); layout src:
// reasoned (the weights and capacities of the container and the player)
class DisableHeavyItemsFunc {
public:
    float containerWeight;                   // +00
    float containerCapacity;                 // +04
    float playerWeight;                      // +08
    float playerCapacity;                    // +0C
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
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
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();

    uint8_t pad08[0x408];
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and virtual order)
class ContainerMenuBase : public IMenu {
public:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    // src: PC_PDB_2019 (vtable entry name)
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR> owner, const InventoryUserUIInterfaceEntry& entry,
        Scaleform::GFx::Value& menuObject);

    uint8_t pad410[8];
    DisableHeavyItemsFunc DisableHeavyFunc;  // +418  src: PC_PDB_2019 (field name)
};

// Fills the movie's object of one entry: the shared fields and item card, whether the item fits in the other side's
// carrying capacity, and whether it is in the container.
// src: PC_PDB_2019 0x140b0bca0
void ContainerMenuBase::PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef,
    const InventoryUserUIInterfaceEntry& arEntry, Scaleform::GFx::Value& arMenuObj)
{
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_49->RequestInventoryItem(arEntry.hInvHandle);
    if (item) {
        InventoryUserUIUtils::PopulateMenuObj(ahInventoryRef, arEntry, arMenuObj);
        InventoryUserUIUtils::PopulateItemCardInfo(arEntry, arMenuObj);
        bool inContainer = ahInventoryRef != hPlayer_2;
        unsigned int stack = arEntry.GetFirstStack();
        float weight = inContainer ? DisableHeavyFunc.containerWeight : DisableHeavyFunc.playerWeight;
        float capacity = inContainer ? DisableHeavyFunc.containerCapacity : DisableHeavyFunc.playerCapacity;
        TESForm* object = item->object;
        float itemWeight = TESWeightForm::GetFormWeight(object, item->GetInstanceData(stack));
        bool tooHeavy = itemWeight > 0.0f && itemWeight + weight > capacity;
        arMenuObj.SetMember("enabled", Scaleform::GFx::Value(!tooHeavy));
        arMenuObj.SetMember("inContainer", Scaleform::GFx::Value(ahInventoryRef != hPlayer_2));
    }
}
}   // namespace ns_ContainerMenuBase_PopulateMenuObj

// @f4 0x140b0be70
namespace ns_ContainerMenuBase_SetMenuSuppressed {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };
    union ValueUnion {
        bool BValue;
        unsigned int UIValue;
        void* pData;
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform


// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    void SetBackgroundEnabled(bool abEnabled);
};

// The 3D model of the item a menu shows.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound names)
    void DisableRendering(const BSFixedString& arName);
    void EnableRendering(const BSFixedString& arName);
    uint8_t pad00[0x140];
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;                    // +20
    uint8_t pad40[0x10];
    BSFixedString menuName;                           // +50
    uint8_t pad58[0x110];
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and field names)
class ContainerMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void SetMenuSuppressed(bool aSuppressed);

public:
    std::unique_ptr<BSGFxShaderFXTarget> pPlayerBracketBackground_mc;     // +168
    std::unique_ptr<BSGFxShaderFXTarget> pContainerBracketBackground_mc;  // +170
    uint8_t pad178[0x128];
    Inventory3DManager _3DModelManager;               // +2A0
    uint8_t pad3E0[0x4c];
    bool Suppressed;                                  // +42C
};

// Hides or shows the menu: its movie, the item model and the list backgrounds; tells the movie when the inspect
// view ends.  src: PC_PDB_2019 0x140b0be70
void ContainerMenuBase::SetMenuSuppressed(bool aSuppressed)
{
    bool visible = !aSuppressed;
    menuObj.SetMember("visible", Scaleform::GFx::Value(visible));
    if (aSuppressed) {
        _3DModelManager.DisableRendering(menuName);
    } else {
        _3DModelManager.EnableRendering(menuName);
    }
    pPlayerBracketBackground_mc->SetBackgroundEnabled(visible);
    pContainerBracketBackground_mc->SetBackgroundEnabled(visible);
    Suppressed = aSuppressed;
    if (!aSuppressed) {
        menuObj.Invoke("onEndInspect");
    }
}
}   // namespace ns_ContainerMenuBase_SetMenuSuppressed

// @f4 0x140b0bf90
namespace ns_ContainerMenuBase_UpdateEncumbranceAndCaps {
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
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value& operator=(bool v)
    {
        SetBoolean(v);
        return *this;
    }
    Value& operator=(int v)
    {
        SetInt(v);
        return *this;
    }
    Value& operator=(unsigned int v)
    {
        SetUInt(v);
        return *this;
    }
    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    void SetInt(int v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Int;
        mValue.IValue = v;
    }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// A reference-counted object; the low 10 bits of the count are references from handles.  src: PC_PDB_2019 (class
// name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    unsigned int GetGoldAmount() const;

    virtual ~TESObjectREFR();
    uint8_t pad08[0x18];
    BSHandleRefObject handleRef;   // +20
};
// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter : public TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    void GetInventoryEncumbrance(float& current, float& max);
};
// The player.  src: reasoned
extern PlayerCharacter* pPlayer_2;

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    NiPointer(NiPointer&& other) : ptr(other.ptr) { other.ptr = 0; }
    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (ptr) {
                ptr->handleRef.DecRefCount();
            }
            ptr = other.ptr;
            other.ptr = 0;
        }
        return *this;
    }
    ~NiPointer()
    {
        if (ptr) {
            ptr->handleRef.DecRefCount();
        }
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
    T* ptr;
};

class HandleManager;
// Finds objects by handle.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& object);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;            // +20
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and layout)
class ContainerMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void UpdateEncumbranceAndCaps(bool abInContainer, int aCapsDifferential);

    uint8_t pad40[0x3e8];
    BSPointerHandle<TESObjectREFR> hContainerRef;   // +428
};

// Shows the weight and caps of the player, or the caps of the container, with the change to come.
// src: PC_PDB_2019 0x140b0bf90
void ContainerMenuBase::UpdateEncumbranceAndCaps(bool abInContainer, int aCapsDifferential)
{
    float fcurrenc = 0.0f;
    float fmaxenc = 0.0f;
    unsigned int caps = 0;
    if (!abInContainer) {
        pPlayer_2->GetInventoryEncumbrance(fcurrenc, fmaxenc);
        caps = pPlayer_2->GetGoldAmount();
    } else {
        NiPointer<TESObjectREFR> spcontainer;
        {
            NiPointer<TESObjectREFR> found;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hContainerRef, found);
            spcontainer = static_cast<NiPointer<TESObjectREFR>&&>(found);
        }
        if (spcontainer) {
            caps = spcontainer->GetGoldAmount();
        }
    }
    Scaleform::GFx::Value params[5];
    params[0] = abInContainer;
    params[1] = unsigned int(fcurrenc);
    params[2] = unsigned int(fmaxenc);
    params[3] = caps;
    params[4] = aCapsDifferential;
    menuObj.Invoke("UpdateEncumbranceAndCaps", 0, params, 5);
}
}   // namespace ns_ContainerMenuBase_UpdateEncumbranceAndCaps

// @f4 0x140b0c110
namespace ns_ContainerMenuBase_UpdatePlayerHasJunk {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESContainer;

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    template <class T>
    T* As()
    {
        if (cFormType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }

    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TESBoundObject : public TESForm
{
};

class TESObjectMISC;

enum
{
    FORM_TYPE_MISC = 35,   // 'MISC'
};

// src: PC_PDB_2019 (TESObjectMISC: its component list at 0x158)
class TESObjectMISC : public TESBoundObject
{
public:
    enum { kFormType = FORM_TYPE_MISC };

    struct ComponentList
    {
        void* pData;
        unsigned int uiCapacity;
        unsigned int uiPad0C;
        unsigned int uiSize;
    };

    char cOBJ_MISC[0x158 - sizeof(TESBoundObject)];
    ComponentList* pComponents;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* pInventoryList;
};

class PlayerCharacter : public TESObjectREFR
{
};

extern PlayerCharacter* pPlayer_2;   // the player
extern const char string_637[];

TESContainer* TESObjectREFR_HasContainer(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

namespace Scaleform
{
    namespace GFx
    {
        // src: Scaleform GFx 4 SDK (GFx::Value, 0x18 bytes)
        class Value
        {
        public:
            enum ValueType
            {
                VT_Boolean = 0x02,
                VT_DisplayObject = 0x0a,
                VTC_ManagedBit = 0x40,
                VTC_ConvertBit = 0x80,
                VTC_TypeMask = VTC_ConvertBit | 0x0f,
            };

            class ObjectInterface
            {
            public:
                bool SetMember(void* pData, const char* pName, const Value& value, bool isDObj);
                void ObjectRelease(Value* pVal, void* pObj);
            };

            Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
            }

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
            void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

            bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }

            union ValueUnion
            {
                bool BValue;
                void* pData;
            };

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;
        };
    }
}

// src: PC_PDB_2019 (ContainerMenuBase: its IMenu's menuObj at 0x20)
class ContainerMenuBase
{
public:
    void UpdatePlayerHasJunk();

    void* pVTable;
    char cIMenu[0x18];
    Scaleform::GFx::Value menuObj;
};

// The inner lambda: checks one stack of the item.
class StackHasJunkFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!arStack.spExtra->HasQuestObjectAlias())
        {
            TESBoundObject* pObject = rItem.pObject;
            TESObjectMISC* pMisc = (pObject && pObject->cFormType == TESObjectMISC::kFormType) ? pObject->As<TESObjectMISC>() : 0;
            if (pMisc && pMisc->pComponents && pMisc->pComponents->uiSize != 0)
                rbHasJunk = true;
        }
        return rbHasJunk ? BSContainer::Stop : BSContainer::Continue;
    }

    const BGSInventoryItem& rItem;
    bool& rbHasJunk;
};

// The lambda in ContainerMenuBase.cpp: an item that is not a quest item and is a misc object made of components is junk.
class PlayerHasJunkFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const StackHasJunkFunctor kStackFunctor = { arItem, rbHasJunk };
        arItem.ForEachStack(kStackFunctor);
        return rbHasJunk ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbHasJunk;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    const PlayerHasJunkFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_3e64961e(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// Tells the menu whether the player carries junk (misc items made of components).
// src: PC_PDB_2019 0x140b0c110
void ContainerMenuBase::UpdatePlayerHasJunk()
{
    bool hasJunk = false;
    const PlayerHasJunkFunctor func = { hasJunk };
    PlayerCharacter* pPlayer = pPlayer_2;
    BGSInventoryList* pList = pPlayer->pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (func(*it) != BSContainer::Continue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = TESObjectREFR_HasContainer(pPlayer);
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
            TESContainer_ForEachContainerObject_lambda_3e64961e(pContainer, kVisitor);
        }
    }
    menuObj.SetMember(string_637, Scaleform::GFx::Value(hasJunk));
}
}   // namespace ns_ContainerMenuBase_UpdatePlayerHasJunk

// @f4 0x140b0c430
#pragma push_macro("SF_INLINE")
namespace ns_ContainerMenuBase_FXQuantityMenu_ctor {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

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
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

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
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    SF_INLINE void SetString(const char* v)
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

}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct ApplyColorUpdateEvent;

// The Scaleform callbacks an object takes.  src: PC_PDB_2019 (class name)
class UsesBSGFXFunctionHandler {
public:
    uint8_t pad00[0x18];
};
// A movie object the game holds.  src: PC_PDB_2019 (class name, bases and size)
class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    // src: PC_PDB_2019 (bound names)
    BSGFxObject(const Scaleform::GFx::Value& value);
    Scaleform::GFx::Value GetMember(const char* name) const;
};
// A display object of a movie.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    BSGFxDisplayObject* pParentDisplayObject;   // +40
    uint8_t InitialState[8];                    // +48
};
// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableVerticalGradient();
    // src: PC_PDB_2019 (bound names)
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);

    uint8_t ShaderFX[0x38];                                  // +58
    PointerArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;     // +90
    HUDColorTypes eHUDColorType;                             // +A8
    BackgroundColorTypes eBackgroundColorType;               // +AC
};

// The HUD modes a part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// The base of the HUD's parts.  src: PC_PDB_2019 (class name and layout)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    HUDComponentBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& modes);
    // HUDComponentBase::DisableWidgetDisplay  // src: modding community (Buffout 4 PDB) 0x140a22ce0
    void HUDComponentBase_DisableWidgetDisplay();

    uint8_t padB0[0x48];
};

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// The base of the container menus.  src: PC_PDB_2019 (class name)
class ContainerMenuBase {
public:
    class FXQuantityMenu;
};
// The quantity box of a container menu.  src: PC_PDB_2019 (class name, base and field names)
class ContainerMenuBase::FXQuantityMenu : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    FXQuantityMenu(const BSGFxDisplayObject& arFlashObject, const char* pMemberName);
    virtual ~FXQuantityMenu();

    BSGFxShaderFXTarget Label_tf;                   // +B0
    BSGFxShaderFXTarget Value_tf;                   // +160
    BSGFxShaderFXTarget QuantityBracketHolder_mc;   // +210
};

// Builds a container menu's quantity box: the label, the value and the shaded bracket.
// src: PC_PDB_2019 0x140b0c430
ContainerMenuBase::FXQuantityMenu::FXQuantityMenu(const BSGFxDisplayObject& arFlashObject, const char* pMemberName)
    : BSGFxShaderFXTarget(arFlashObject, pMemberName),
      Label_tf(GetMember("Label_tf")),
      Value_tf(GetMember("Value_tf")),
      QuantityBracketHolder_mc(GetMember("QuantityBracketHolder_mc"))
{
    QuantityBracketHolder_mc.EnableShadedBackground(kBackgroundColor_HUD, real_3f800000);
    ShaderFXObjectsA.push_back(&Label_tf);
    ShaderFXObjectsA.push_back(&Value_tf);
    ShaderFXObjectsA.push_back(&QuantityBracketHolder_mc);
}
}   // namespace ns_ContainerMenuBase_FXQuantityMenu_ctor
#pragma pop_macro("SF_INLINE")

// @f4 0x140b0ca50
namespace ns_lambda_45b371ad_operator_call {
// src: PC_PDB_2019 0x140b0ca50

struct TESForm0600;
struct BGSInventoryItemStack0600;

struct TBO_InstanceData0600 {
    virtual void Release(uint32_t flags) = 0;
    uint32_t refCount;
};

struct BGSInventoryItem0600 {
    TESForm0600* form;
};

extern "C" float TESWeightForm_GetFormWeight(const void* form, const void* data);
extern "C" TBO_InstanceData0600* BGSInventoryItem_GetInstanceData(const void* self, uint32_t index);
extern "C" const void* BGSInventoryItem_GetStackAt(const void* self, uint32_t index);
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* obj, const void* form, const void* data);

struct BGSObjectInstance0600 {
    BGSObjectInstance0600(const TESForm0600* form, const TBO_InstanceData0600* data) {
        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(this, form, data);
    }
    ~BGSObjectInstance0600() {
        TBO_InstanceData0600* released = data;
        if (released && _InterlockedDecrement(reinterpret_cast<long*>(&released->refCount)) == 0)
            released->Release(1);
    }
    TESForm0600* form;
    TBO_InstanceData0600* data;
};

struct WeightHandler {
    virtual void unk00() = 0;       virtual void unk08() = 0;
    virtual void unk10() = 0;       virtual void unk18() = 0;
    virtual void unk20() = 0;       virtual void unk28() = 0;
    virtual void unk30() = 0;       virtual void unk38() = 0;
    virtual void unk40() = 0;       virtual void unk48() = 0;
    virtual void unk50() = 0;       virtual void unk58() = 0;
    virtual void unk60() = 0;       virtual void unk68() = 0;
    virtual void unk70() = 0;       virtual void unk78() = 0;
    virtual void unk80() = 0;       virtual void unk88() = 0;
    virtual void unk90() = 0;       virtual void unk98() = 0;
    virtual void unka0() = 0;       virtual void unka8() = 0;
    virtual void unkb0() = 0;       virtual void unkb8() = 0;
    virtual void unkc0() = 0;       virtual void unkc8() = 0;
    virtual void unkd0() = 0;       virtual void unkd8() = 0;
    virtual void unke0() = 0;       virtual void unke8() = 0;
    virtual void unkf0() = 0;       virtual void unkf8() = 0;
    virtual void unk100() = 0;      virtual void unk108() = 0;
    virtual void unk110() = 0;      virtual void unk118() = 0;
    virtual void unk120() = 0;      virtual void unk128() = 0;
    virtual void unk130() = 0;      virtual void unk138() = 0;
    virtual void unk140() = 0;      virtual void unk148() = 0;
    virtual void unk150() = 0;      virtual void unk158() = 0;
    virtual void unk160() = 0;      virtual void unk168() = 0;
    virtual void unk170() = 0;      virtual void unk178() = 0;
    virtual void unk180() = 0;      virtual void unk188() = 0;
    virtual void unk190() = 0;      virtual void unk198() = 0;
    virtual void unk1a0() = 0;      virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;      virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;      virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;      virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;      virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;      virtual void unk1f8() = 0;
    virtual void unk200() = 0;      virtual void unk208() = 0;
    virtual void unk210() = 0;      virtual void unk218() = 0;
    virtual void unk220() = 0;      virtual void unk228() = 0;
    virtual void unk230() = 0;      virtual void unk238() = 0;
    virtual void unk240() = 0;      virtual void unk248() = 0;
    virtual void unk250() = 0;      virtual void unk258() = 0;
    virtual void unk260() = 0;      virtual void unk268() = 0;
    virtual void unk270() = 0;      virtual void unk278() = 0;
    virtual void unk280() = 0;      virtual void unk288() = 0;
    virtual void unk290() = 0;      virtual void unk298() = 0;
    virtual void unk2a0() = 0;      virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;      virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;      virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;      virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;      virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;      virtual void unk2f8() = 0;
    virtual void unk300() = 0;      virtual void unk308() = 0;
    virtual void unk310() = 0;      virtual void unk318() = 0;
    virtual void unk320() = 0;      virtual void unk328() = 0;
    virtual void unk330() = 0;      virtual void unk338() = 0;
    virtual void unk340() = 0;      virtual void unk348() = 0;
    virtual void unk350() = 0;      virtual void unk358() = 0;
    virtual void unk360() = 0;      virtual void unk368() = 0;
    virtual void unk370() = 0;      virtual void unk378() = 0;
    virtual void unk380() = 0;      virtual void unk388() = 0;
    virtual void unk390() = 0;      virtual void unk398() = 0;
    virtual void unk3a0() = 0;      virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;      virtual void unk3b8() = 0;
    virtual void unk3c0() = 0;
    virtual float unk3c8(const TESForm0600* form, const BGSInventoryItemStack0600* stack,
                         float weight, void* extra) = 0;
};

extern WeightHandler* pPlayer_2;

int32_t lambda_45b371ad_operator_call(void* context, BGSInventoryItem0600* item1, uint32_t index1,
                      BGSInventoryItem0600* item2, uint32_t index2)
{
    int32_t result = 0;
    {
        TESForm0600* form = item1->form;
        TBO_InstanceData0600* data1 = BGSInventoryItem_GetInstanceData(item1, index1);
        BGSObjectInstance0600 itemInstance1(form, data1);

        form = item2->form;
        TBO_InstanceData0600* data2 = BGSInventoryItem_GetInstanceData(item2, index2);
        BGSObjectInstance0600 itemInstance2(form, data2);

        float weight1 = TESWeightForm_GetFormWeight(item1->form, itemInstance1.data);
        weight1 = (0.0f < weight1) ? weight1 : 0.0f;

        float weight2 = TESWeightForm_GetFormWeight(item2->form, itemInstance2.data);
        weight2 = (0.0f < weight2) ? weight2 : 0.0f;

        if (item1->form && BGSInventoryItem_GetStackAt(item1, index1))
            {
                WeightHandler* h = pPlayer_2;
                TESForm0600* f1 = item1->form;
                weight1 = h->unk3c8(f1, static_cast<const BGSInventoryItemStack0600*>(BGSInventoryItem_GetStackAt(item1, index1)), weight1, 0);
            }

        if (item1->form && BGSInventoryItem_GetStackAt(item1, index2))
            {
                WeightHandler* h = pPlayer_2;
                TESForm0600* f2 = item2->form;
                weight2 = h->unk3c8(f2, static_cast<const BGSInventoryItemStack0600*>(BGSInventoryItem_GetStackAt(item2, index2)), weight2, 0);
            }

        if (weight2 > weight1) result = 1; else result = (weight1 > weight2) ? -1 : 0;
    }
    return result;
}
}   // namespace ns_lambda_45b371ad_operator_call

// @f4 0x140b0e270
namespace ns_lambda_626af7a8_operator_call {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_SmallFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

class Unknown_IndexArray;

// BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >::BSTArray(const BSTArray&).  src: f4decomp_symbols.json
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_BSTArray_u_short_BSTSmallArrayHeapAllocator_8(Unknown_IndexArray* apArray, const Unknown_IndexArray& arCopy);

// A BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 (layout)
class Unknown_IndexArray {
public:
    Unknown_IndexArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    Unknown_IndexArray(const Unknown_IndexArray& arCopy) { BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_BSTArray_u_short_BSTSmallArrayHeapAllocator_8(this, arCopy); }
    ~Unknown_IndexArray()
    {
        if (Data()) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    uint16_t* Data()
    {
        uint16_t* pData;
        if (allocator.bLocal) {
            pData = local;
        } else {
            pData = static_cast<uint16_t*>(heap);
        }
        return pData;
    }

    void Add(const uint16_t& item)
    {
        Unknown_SmallFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(uint16_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            uint16_t* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint16_t local[4];
    };
    BSTArrayBase base;
};


class ExtraDataList;

// The extra data of a stack of items.  src: f4decomp_symbols.json (ExtraDataList::CompareListForUI)
class ExtraDataList {
public:
    bool CompareListForUI(const ExtraDataList& arOther) const;
};

// A BSTSmartPointer<ExtraDataList>.  src: PC_PDB_2019 (BGSInventoryItem::Stack::spExtra)
class Unknown_ExtraPtr {
public:
    ExtraDataList* operator->() const { return pObject; }
    ExtraDataList& operator*() const { return *pObject; }

    ExtraDataList* pObject;
};

// A stack of an inventory item.  src: PC_PDB_2019 BGSInventoryItem::Stack
class Unknown_Stack {
public:
    virtual ~Unknown_Stack();

    uint32_t uiRefCount;
    Unknown_Stack* spNextStack;
    Unknown_ExtraPtr spExtra;
    uint32_t uiCount;
    uint16_t usFlags;
};

// The stacks that show as one entry, and their indices.  src: PC_PDB_2019 0x140b0e270 (local newEntryInfo)
struct Unknown_EntryInfo {
    const Unknown_Stack* pStack;
    Unknown_IndexArray StackIndices;
};

// A position in the entry array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_EntryInfo* item) : item(item) {}
    Unknown_EntryInfo*& Get() { return item; }
    Unknown_EntryInfo& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_EntryInfo* item;
};

// A BSScrapArray<EntryInfo>.
class Unknown_EntryArray {
public:
    Unknown_Iterator begin()
    {
        Unknown_EntryInfo* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown_EntryInfo*>(allocator.data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_EntryInfo* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_EntryInfo*>(allocator.data) + base.size;
        }
        return Unknown_Iterator(last);
    }

    void Add(const Unknown_EntryInfo& item)
    {
        Unknown_ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_EntryInfo));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_EntryInfo*>(allocator.data) + index) Unknown_EntryInfo(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class Unknown_Item;

// Decides whether a stack is listed.
class Unknown_Filter {
public:
    virtual bool operator()(const Unknown_Item& arItem, uint16_t ausIndex) = 0;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1,
};

// The lambda that sorts the stacks of an item into entries.  src: PC_PDB_2019 0x140b0e270
struct Unknown {
    Unknown_EntryArray& entries;
    uint16_t& usIndex;
    Unknown_Filter& filter;
    const Unknown_Item& item;

    // operator(): adds the stack to the entry whose extra data matches, or makes a new entry when the filter lets it.
    Unknown_Result lambda_626af7a8_operator_call(const Unknown_Stack& arStack) const;
};

Unknown_Result Unknown::lambda_626af7a8_operator_call(const Unknown_Stack& arStack) const
{
    bool bFound = false;
    for (auto& entry : entries) {
        if (!arStack.spExtra->CompareListForUI(*entry.pStack->spExtra)) {
            entry.StackIndices.Add(usIndex);
            bFound = true;
        }
    }
    if (!bFound && filter(item, usIndex)) {
        Unknown_EntryInfo newEntryInfo;
        newEntryInfo.pStack = &arStack;
        newEntryInfo.StackIndices.Add(usIndex);
        entries.Add(newEntryInfo);
    }
    ++usIndex;
    return kContinue;
}
}   // namespace ns_lambda_626af7a8_operator_call

// @f4 0x140b0e5e0
namespace ns_InventoryUserUIInterface_AddEntries_lambda_7fe1c1d2_ContainerMenuBase_ItemSorter {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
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

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem> Items;  // name is a guess
    float fCachedWeight;               // name is a guess
    BSPointerHandle<TESObjectREFR> hOwner;  // name is a guess
    BSReadWriteLock Lock;              // name is a guess
};

class ContainerMenuBase
{
public:
    class ItemSorter;
};
class InvInterfaceStateChangeEvent;
// Stands for the anonymous <lambda_7fe1c1d2ea0b83bb8783bb95b160ac89> validation lambda.
class lambda_7fe1c1d2ea0b83bb8783bb95b160ac89;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_3dafc9562918b247d90c56c317a96471>;
// lambda_3dafc956_operator_call is its operator().
struct EntryVisitor;
BSContainer::ForEachResult lambda_3dafc956_operator_call(const EntryVisitor&, BGSInventoryItem&);

struct EntryVisitor
{
    const lambda_7fe1c1d2ea0b83bb8783bb95b160ac89& validation;
    InventoryUserUIInterface* owner;
    const ContainerMenuBase::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return lambda_3dafc956_operator_call(*this, item);
    }
};

// src: PC_PDB_2019 0x140b0e5e0
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_7fe1c1d2ea0b83bb8783bb95b160ac89& arValidationFunc,
    const ContainerMenuBase::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            EntryVisitor visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            list->Items.ForEach(visitor);
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_AddEntries_lambda_7fe1c1d2_ContainerMenuBase_ItemSorter

// @f4 0x140b0e6d0
namespace ns_InventoryUserUIInterface_AddEntries_ContainerMenuBase_IValidFunc_ContainerMenuBase_ItemSorter {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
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

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem> Items;  // name is a guess
    float fCachedWeight;               // name is a guess
    BSPointerHandle<TESObjectREFR> hOwner;  // name is a guess
    BSReadWriteLock Lock;              // name is a guess
};

class ContainerMenuBase
{
public:
    class ItemSorter;
    class IValidFunc;
};
class InvInterfaceStateChangeEvent;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
protected:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

public:
    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_dfe16f1f34cd310db60cc908a919e8a2>;
// lambda_dfe16f1f_operator_call is its operator().
struct ContainerMenuEntryVisitor;
BSContainer::ForEachResult lambda_dfe16f1f_operator_call(const ContainerMenuEntryVisitor&, BGSInventoryItem&);

struct ContainerMenuEntryVisitor
{
    const ContainerMenuBase::IValidFunc& validation;
    InventoryUserUIInterface* owner;
    const ContainerMenuBase::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return lambda_dfe16f1f_operator_call(*this, item);
    }
};

// src: PC_PDB_2019 0x140b0e6d0
template <>
void InventoryUserUIInterface::AddEntries(
    const ContainerMenuBase::IValidFunc& arValidationFunc,
    const ContainerMenuBase::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            ContainerMenuEntryVisitor visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            list->Items.ForEach(visitor);
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_AddEntries_ContainerMenuBase_IValidFunc_ContainerMenuBase_ItemSorter

// @f4 0x140b0e7e0
namespace ns_BSTArray_ConditionalRemove_lambda_59b55d5b_bool {
// src: PC_PDB_2019 0x140b0e7e0
// BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::ConditionalRemove<lambda>(const lambda& aFunctor,
//     bool abRemoveFast) (Game/Interface/Menus/ContainerMenuBase.cpp): walks the menu's inventory entries and drops
// the ones whose object needs a partial update, announcing each removal by index. Its lambda's type name cannot be
// written in source, so it is a FUN_ member here.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

class TESBoundObject;

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

struct PartialUpdateRemoveFunctor;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }

        T* pItem;
    };

    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    __forceinline iterator begin() { return iterator(this->size == 0 ? 0 : (T*)this->data); }
    __forceinline iterator end() { return iterator(this->size == 0 ? 0 : (T*)this->data + this->size); }
    __forceinline iterator at(unsigned int auiIndex) { return iterator(this->size == 0 ? 0 : (T*)this->data + auiIndex); }

    // Remove (not bound yet)
    void Remove(unsigned int auiIndex, unsigned int auiCount);

    __forceinline void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiRest = this->size - auiIndex - auiCount;
        unsigned int uiMoveCount = uiRest < auiCount ? uiRest : auiCount;
        T* items = (T*)this->data + auiIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
            items[i].~T();
        MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        this->size -= auiCount;
    }

    // ConditionalRemove<lambda>
    void ConditionalRemove(const PartialUpdateRemoveFunctor& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != end() && result == BSContainer::kContinue) {
            bool bShouldDelete = false;
            result = aFunctor(*it, bShouldDelete);
            if (bShouldDelete) {
                if (abRemoveFast) {
                    unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                    RemoveFast(index, 1);
                    it = at(index);
                } else {
                    unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                    Remove(index, 1);
                    it = at(index);
                }
            } else {
                ++it;
            }
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace InventoryInterface {

// src: PC_PDB_2019 (InventoryInterface::Handle; its destructor is InventoryInterface_Handle_dtor)
struct Handle
{
    ~Handle() { InventoryInterface_Handle_dtor(); }
    void InventoryInterface_Handle_dtor();

    uint32_t uiID;
};

}   // namespace InventoryInterface

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, reduced)
struct InventoryUserUIInterfaceEntry
{
    InventoryInterface::Handle hItem;           // 00
    BSTSmallArray<unsigned short, 4> StacksA;   // 08
};

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    TESBoundObject* GetObjectA(const uint32_t& arHandleID) const;
};
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;   // BGSInventoryInterface::pinstanceS

namespace InventoryUserUIUtils {
bool ShouldPerformPartialUpdate(const TESBoundObject* apObject, const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arObjects,
                                bool abFirst, bool abSecond);
}

// src: PC_PDB_2019 (InvInterfaceStateChangeEvent)
struct InvInterfaceStateChangeEvent
{
    InvInterfaceStateChangeEvent(uint32_t auiChangeType, uint32_t auiIndex) : uiChangeType(auiChangeType), uiIndex(auiIndex) {}

    uint32_t uiChangeType;   // 00 (1: an entry was removed)
    uint32_t uiIndex;        // 04
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

// The objects a partial update is checked against (captured by reference by the menu code).
struct PartialUpdateArgs
{
    const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& rObjects;
    const bool& rbFirst;
    const bool& rbSecond;
};

// The lambda of ContainerMenuBase.cpp handed to ConditionalRemove.
struct PartialUpdateRemoveFunctor
{
    BSContainer::ForEachResult operator()(InventoryUserUIInterfaceEntry& arEntry, bool& abShouldDelete) const
    {
        const PartialUpdateArgs& args = rArgs;
        if (InventoryUserUIUtils::ShouldPerformPartialUpdate(BSTSingletonSDMBase_pinstanceS_49->GetObjectA(arEntry.hItem.uiID), args.rObjects,
                                                             args.rbFirst, args.rbSecond)) {
            InvInterfaceStateChangeEvent event(1, ruiIndex);
            rSource.Notify(event);
            abShouldDelete = true;
        } else {
            ++ruiIndex;
        }
        return BSContainer::kContinue;
    }

    const PartialUpdateArgs& rArgs;
    uint32_t& ruiIndex;
    BSTEventSource<InvInterfaceStateChangeEvent>& rSource;
};

template void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::ConditionalRemove(
    const PartialUpdateRemoveFunctor& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_59b55d5b_bool

// @f4 0x140b0f180
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_3a6dacf1 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3a6dacf1(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_3e64961e(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_3a6dacf1(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3a6dacf1(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_3e64961e(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_3a6dacf1

// @f4 0x140b0f210
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_3dafc956 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3dafc956(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_d8c9897b(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_3dafc956(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3dafc956(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_d8c9897b(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_3dafc956

// @f4 0x140b0f2a0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_dfe16f1f {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dfe16f1f(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_26f6d9d0(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_dfe16f1f(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dfe16f1f(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_26f6d9d0(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_dfe16f1f

// @f4 0x140b0f870
namespace ns_InventoryUserUIInterface_RemoveEntries_lambda_1726fa33 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes the element (the order is kept) and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    TESBoundObject* GetObjectA(const unsigned int& auiHandleID) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;   // BGSInventoryInterface singleton

namespace InventoryUserUIUtils
{
    bool ShouldPerformPartialUpdate(const TESBoundObject* apObject, const BSTArray<const TESBoundObject*>& arObjects, bool abFlagA, bool abFlagB);
}

// src: PC_PDB_2019 (InvInterfaceStateChangeEvent: the change and the entry index)
struct InvInterfaceStateChangeEvent
{
    int eChange;
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (BSTEventSource)
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, 32 bytes: the inventory handle first, then the stack indices)
class InventoryUserUIInterfaceEntry
{
public:
    unsigned int uiHandleID;
    char cData04[0x1c];
};

// The removal test of a partial update: whether an entry's object is among the changed objects.
class lambda_1726fa33ba5fe02f2861e3f0136c0e87
{
public:
    bool operator()(const InventoryUserUIInterfaceEntry& arEntry) const
    {
        return InventoryUserUIUtils::ShouldPerformPartialUpdate(BSTSingletonSDMBase_pinstanceS_49->GetObjectA(arEntry.uiHandleID), rObjects, rbFlagA, rbFlagB);
    }

    const BSTArray<const TESBoundObject*>& rObjects;   // the captures, by reference
    const bool& rbFlagA;
    const bool& rbFlagB;
};

// src: PC_PDB_2019 (InventoryUserUIInterface, 128 bytes: its event source first, the stacked entries at 0x60)
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class F>
    void RemoveEntries(const F& arRemovalFunc);

    char cEventSource[0x58];
    unsigned int hInventoryRef;                                  // 0x58
    unsigned int uiPad5C;
    BSTArray<InventoryUserUIInterfaceEntry> StackedEntriesA;     // 0x60
    bool bEntriesInvalid;                                        // 0x78
};

// Removes the entries the function picks, telling the listeners the index of each one removed.
// src: PC_PDB_2019 0x140b0f870
template <class F>
void InventoryUserUIInterface::RemoveEntries(const F& arRemovalFunc)
{
    unsigned int uiIndex = 0;
    BSTArrayIterator<InventoryUserUIInterfaceEntry> it = StackedEntriesA.begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != StackedEntriesA.end() && eResult == BSContainer::Continue)
    {
        if (arRemovalFunc(*it))
        {
            InvInterfaceStateChangeEvent kEvent = { 1, uiIndex };
            Notify(kEvent);
            it = StackedEntriesA.RemoveAt(it);
        }
        else
        {
            ++uiIndex;
            ++it;
        }
    }
}

template void InventoryUserUIInterface::RemoveEntries<lambda_1726fa33ba5fe02f2861e3f0136c0e87>(const lambda_1726fa33ba5fe02f2861e3f0136c0e87& arRemovalFunc);
}   // namespace ns_InventoryUserUIInterface_RemoveEntries_lambda_1726fa33

// @f4 0x142a83130
namespace ns_init_fUIHUDGlass_TranslateY {
// src: PC_PDB_2019 0x142a83130: fUIHUDGlass_TranslateY. One definition, two functions: its dynamic initializer 0x142a83130 and its atexit
// destructor 0x142bcbd50.
SettingT<INISettingCollection> fUIHUDGlass_TranslateY("fUIHUDGlass_TranslateY:Interface", 350.0f);
}   // namespace ns_init_fUIHUDGlass_TranslateY

// @f4 0x142a83210
namespace ns_init_sHUDGlassMesh_Shadow {
// src: PC_PDB_2019 0x142a83210: sHUDGlassMesh_Shadow. One definition, two functions: its dynamic initializer 0x142a83210 and its atexit
// destructor 0x142bcbdd0.
SettingT<INISettingCollection> sHUDGlassMesh_Shadow("sHUDGlassMesh_Shadow:Interface", "HUDShadow");
}   // namespace ns_init_sHUDGlassMesh_Shadow

// @f4 0x142a83270
namespace ns_init_sHUDGlassNif {
// src: PC_PDB_2019 0x142a83270: sHUDGlassNif. One definition, two functions: its dynamic initializer 0x142a83270 and its atexit
// destructor 0x142bcbe10.
SettingT<INISettingCollection> sHUDGlassNif("sHUDGlassNif:Interface", "Interface/Objects/HUDGlassFlat.nif");
}   // namespace ns_init_sHUDGlassNif

// @f4 0x142bcbb90
namespace ns_atexit_fContainer3DItemScreenPosX {
// src: PC_PDB_2019 0x142a82da0: fContainer3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142a82da0 and its atexit
// destructor 0x142bcbb90.
SettingT<INISettingCollection> fContainer3DItemScreenPosX("fContainer3DItemScreenPosX:Interface", 0.5f);
}   // namespace ns_atexit_fContainer3DItemScreenPosX

// @f4 0x142bcbbd0
namespace ns_atexit_fContainer3DItemScreenPosY {
// src: PC_PDB_2019 0x142a82e10: fContainer3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142a82e10 and its atexit
// destructor 0x142bcbbd0.
SettingT<INISettingCollection> fContainer3DItemScreenPosY("fContainer3DItemScreenPosY:Interface", 0.35f);
}   // namespace ns_atexit_fContainer3DItemScreenPosY

// @f4 0x142bcbc10
namespace ns_atexit_fContainerMenu_MaxZoomDistance {
// src: PC_PDB_2019 0x142a82e80: fContainerMenu_MaxZoomDistance. One definition, two functions: its dynamic initializer 0x142a82e80 and its atexit
// destructor 0x142bcbc10.
SettingT<INISettingCollection> fContainerMenu_MaxZoomDistance("fContainerMenu_MaxZoomDistance:Interface", 40.0f);
}   // namespace ns_atexit_fContainerMenu_MaxZoomDistance

// @f4 0x142bcbc50
namespace ns_atexit_fContainerMenu_MinZoomDistance {
// src: PC_PDB_2019 0x142a82ef0: fContainerMenu_MinZoomDistance. One definition, two functions: its dynamic initializer 0x142a82ef0 and its atexit
// destructor 0x142bcbc50.
SettingT<INISettingCollection> fContainerMenu_MinZoomDistance("fContainerMenu_MinZoomDistance:Interface", -40.0f);
}   // namespace ns_atexit_fContainerMenu_MinZoomDistance

// @f4 0x142bcbc90
namespace ns_atexit_fContainerMenu_ThumbstickAxisMin {
// src: PC_PDB_2019 0x142a82f60: fContainerMenu_ThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142a82f60 and its atexit
// destructor 0x142bcbc90.
SettingT<INISettingCollection> fContainerMenu_ThumbstickAxisMin("fContainerMenu_ThumbstickMin:Interface", 0.35f);
}   // namespace ns_atexit_fContainerMenu_ThumbstickAxisMin

// @f4 0x142bcbcd0
namespace ns_atexit_fContainerMenu_ThumbstickToZoomSpeed {
// src: PC_PDB_2019 0x142a82fd0: fContainerMenu_ThumbstickToZoomSpeed. One definition, two functions: its dynamic initializer 0x142a82fd0 and its atexit
// destructor 0x142bcbcd0.
SettingT<INISettingCollection> fContainerMenu_ThumbstickToZoomSpeed("fContainerMenu_ThumbstickToZoomSpeed:Interface", 35.0f);
}   // namespace ns_atexit_fContainerMenu_ThumbstickToZoomSpeed

// @f4 0x142bcbd10
namespace ns_atexit_fUIHUDGlass_TranslateX {
// src: PC_PDB_2019 0x142a830c0: fUIHUDGlass_TranslateX. One definition, two functions: its dynamic initializer 0x142a830c0 and its atexit
// destructor 0x142bcbd10.
SettingT<INISettingCollection> fUIHUDGlass_TranslateX("fUIHUDGlass_TranslateX:Interface", 0.0f);
}   // namespace ns_atexit_fUIHUDGlass_TranslateX

// @f4 0x142bcbd50
namespace ns_atexit_fUIHUDGlass_TranslateY {
// src: PC_PDB_2019 0x142a83130: fUIHUDGlass_TranslateY. One definition, two functions: its dynamic initializer 0x142a83130 and its atexit
// destructor 0x142bcbd50.
SettingT<INISettingCollection> fUIHUDGlass_TranslateY("fUIHUDGlass_TranslateY:Interface", 350.0f);
}   // namespace ns_atexit_fUIHUDGlass_TranslateY

// @f4 0x142bcbd90
namespace ns_atexit_fUIHUDGlass_TranslateZ {
// src: PC_PDB_2019 0x142a831a0: fUIHUDGlass_TranslateZ. One definition, two functions: its dynamic initializer 0x142a831a0 and its atexit
// destructor 0x142bcbd90.
SettingT<INISettingCollection> fUIHUDGlass_TranslateZ("fUIHUDGlass_TranslateZ:Interface", 0.0f);
}   // namespace ns_atexit_fUIHUDGlass_TranslateZ

// @f4 0x142bcbdd0
namespace ns_atexit_sHUDGlassMesh_Shadow {
// src: PC_PDB_2019 0x142a83210: sHUDGlassMesh_Shadow. One definition, two functions: its dynamic initializer 0x142a83210 and its atexit
// destructor 0x142bcbdd0.
SettingT<INISettingCollection> sHUDGlassMesh_Shadow("sHUDGlassMesh_Shadow:Interface", "HUDShadow");
}   // namespace ns_atexit_sHUDGlassMesh_Shadow

// @f4 0x142bcbe10
namespace ns_atexit_sHUDGlassNif {
// src: PC_PDB_2019 0x142a83270: sHUDGlassNif. One definition, two functions: its dynamic initializer 0x142a83270 and its atexit
// destructor 0x142bcbe10.
SettingT<INISettingCollection> sHUDGlassNif("sHUDGlassNif:Interface", "Interface/Objects/HUDGlassFlat.nif");
}   // namespace ns_atexit_sHUDGlassNif
