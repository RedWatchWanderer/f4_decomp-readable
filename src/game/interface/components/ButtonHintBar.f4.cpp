// Functions of game/interface/components/ButtonHintBar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x140a01430
namespace ns_ButtonHintBar_ctor_Scaleform_GFx_Value_char {
namespace Scaleform { namespace GFx {
class Value
{
public:
    Value() : pObjectInterface(0), Type(0) {}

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
    BSFixedStringCS(const char* s) throw();
    ~BSFixedStringCS() throw();
    void* pNode;
};

class BSGFxObject
{
public:
    bool Invoke(const char* name, Scaleform::GFx::Value* result) throw();
    bool GetMemberBool(const char* name) const throw();

    Scaleform::GFx::Value value;
};

class ButtonHintBar;

class UsesBSGFXFunctionHandler
{
public:
    template <class T>
    void AddFunction(T& obj, void (T::*func)(const Scaleform::GFx::FunctionHandler::Params&), const BSFixedStringCS& name) throw();

    unsigned char state[0x28];
};

class BSGFxDisplayObject : public BSGFxObject, public UsesBSGFXFunctionHandler
{
public:
    virtual void UpdateDisplay() = 0;
};

struct ApplyColorUpdateEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual void ProcessEvent() = 0;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject, const char* pMemberName) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

    unsigned char effects[0x58];
};

class ButtonHintBar : public BSGFxShaderFXTarget
{
public:
    ButtonHintBar(const Scaleform::GFx::Value& arFlashObject, const char* pMemberName);

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

    Scaleform::GFx::Value SourceButtons;    // 0xb0
    bool bRedirectToButtonBarMenu;          // 0xd0
    bool bIsTopButtonBar;                   // 0xd1

private:
    void Redirect_SetButtonHintData(const Scaleform::GFx::FunctionHandler::Params& params);
};

// src: PC_PDB_2019 0x140a01430
ButtonHintBar::ButtonHintBar(const Scaleform::GFx::Value& arFlashObject, const char* pMemberName)
    : BSGFxShaderFXTarget(arFlashObject, pMemberName)
{
    bRedirectToButtonBarMenu = GetMemberBool("bRedirectToButtonBarMenu");
    bIsTopButtonBar = false;
    if (bRedirectToButtonBarMenu) {
        AddFunction(*this, &ButtonHintBar::Redirect_SetButtonHintData, BSFixedStringCS("SetButtonHintData"));
        Invoke("onAcquiredByNativeCode", 0);
    }
}
}   // namespace ns_ButtonHintBar_ctor_Scaleform_GFx_Value_char

// @f4 0x140a01820
#pragma push_macro("BSFixedStringCS_140a76cb0")
#pragma push_macro("BSGFxFunctionBase_140a76cb0")
#pragma push_macro("BSTFunction_140a76cb0")
#pragma push_macro("ButtonHintBar_140a76cb0")
#pragma push_macro("FunctionHandler_140a76cb0")
#pragma push_macro("MemoryManager_140a76cb0")
#pragma push_macro("Params_140a76cb0")
#pragma push_macro("UsesBSGFXFunctionHandler_140a76cb0")
#pragma push_macro("Value_140a76cb0")
namespace ns_UsesBSGFXFunctionHandler_AddFunction_ButtonHintBar {
// addr: 0x140a01820
// src: Fallout UsesBSGFXFunctionHandler AddFunction for ButtonHintBar (PC_PDB_2019 0x140a01820)

#define MemoryManager_140a76cb0 MemoryManager
#define Value_140a76cb0 Value
#define Params_140a76cb0 Params
#define FunctionHandler_140a76cb0 FunctionHandler
#define BSFixedStringCS_140a76cb0 BSFixedStringCS
#define BSGFxFunctionBase_140a76cb0 BSGFxFunctionBase
#define UsesBSGFXFunctionHandler_140a76cb0 UsesBSGFXFunctionHandler
#define ButtonHintBar_140a76cb0 ButtonHintBar
#define BSTFunction_140a76cb0 BSTFunction

class MemoryManager_140a76cb0
{
    friend class BSGFxFunctionBase_140a76cb0;
protected:
    static void UpdateInitState(char* aManager, unsigned int* aState);
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager_140a76cb0 MemoryManager_Instance_cbuffer;

namespace Scaleform
{
    namespace GFx
    {
        class Value_140a76cb0
        {
        public:
            char pad00[0x18];
        };

        class FunctionHandler_140a76cb0
        {
        public:
            struct Params_140a76cb0
            {
                char pad00[0x8];
            };
        };
    }
}

class BSFixedStringCS_140a76cb0
{
public:
    void* pData;
};

class UsesBSGFXFunctionHandler_140a76cb0;

class BSGFxFunctionBase_140a76cb0
{
public:
    BSGFxFunctionBase_140a76cb0(UsesBSGFXFunctionHandler_140a76cb0& arHandler, const BSFixedStringCS_140a76cb0& arName, const Scaleform::GFx::Value_140a76cb0& arValue);
    virtual ~BSGFxFunctionBase_140a76cb0();
    virtual void Call(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0& arParams);

    static void* operator new(unsigned __int64 auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_140a76cb0::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
    }

    char pad08[0x18];
};

// One slot of the handler's function array (an owning pointer).
template <class T>
struct UniquePtr
{
    T* pPtr;
};

class UsesBSGFXFunctionHandler_140a76cb0
{
public:
    template <class T>
    void UsesBSGFXFunctionHandler_AddFunction_HUDPerkVaultBoy(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0&), const BSFixedStringCS_140a76cb0& arFuncName);

    void PushFunction(BSGFxFunctionBase_140a76cb0* apFunction)
    {
        unsigned int capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned int index = base.AddUninitialized(functor, capacity, sizeof(UniquePtr<BSGFxFunctionBase_140a76cb0>));
        if (index != 0xffffffff)
        {
            UniquePtr<BSGFxFunctionBase_140a76cb0>* pSlot = (UniquePtr<BSGFxFunctionBase_140a76cb0>*)allocator.data + index;
            if (pSlot)
                pSlot->pPtr = apFunction;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ButtonHintBarBase
{
public:
    virtual ~ButtonHintBarBase();

    Scaleform::GFx::Value_140a76cb0 value;
    char pad20[0x8];
};

class ButtonHintBar_140a76cb0 : public ButtonHintBarBase, public UsesBSGFXFunctionHandler_140a76cb0
{
};

template <class T>
class BSTFunction_140a76cb0 : public BSGFxFunctionBase_140a76cb0
{
public:
    typedef void (T::*MemberFunc)(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0&);

    BSTFunction_140a76cb0(T* apOwner, MemberFunc apFunc, const BSFixedStringCS_140a76cb0& arName)
        : BSGFxFunctionBase_140a76cb0(*apOwner, arName, apOwner->value)
    {
        pOwner = apOwner;
        pFunc = apFunc;
    }
    virtual ~BSTFunction_140a76cb0();
    virtual void Call(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0& arParams);

    MemberFunc pFunc;
    T* pOwner;
};

template <class T>
void UsesBSGFXFunctionHandler_140a76cb0::UsesBSGFXFunctionHandler_AddFunction_HUDPerkVaultBoy(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0&), const BSFixedStringCS_140a76cb0& arFuncName)
{
    BSGFxFunctionBase_140a76cb0* pFunction = new BSTFunction_140a76cb0<T>(&arOwner, pMemberFunc, arFuncName);
    PushFunction(pFunction);
}

template void UsesBSGFXFunctionHandler_140a76cb0::UsesBSGFXFunctionHandler_AddFunction_HUDPerkVaultBoy<ButtonHintBar_140a76cb0>(ButtonHintBar_140a76cb0&, void (ButtonHintBar_140a76cb0::*)(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0&), const BSFixedStringCS_140a76cb0&);
}   // namespace ns_UsesBSGFXFunctionHandler_AddFunction_ButtonHintBar
#pragma pop_macro("BSFixedStringCS_140a76cb0")
#pragma pop_macro("BSGFxFunctionBase_140a76cb0")
#pragma pop_macro("BSTFunction_140a76cb0")
#pragma pop_macro("ButtonHintBar_140a76cb0")
#pragma pop_macro("FunctionHandler_140a76cb0")
#pragma pop_macro("MemoryManager_140a76cb0")
#pragma pop_macro("Params_140a76cb0")
#pragma pop_macro("UsesBSGFXFunctionHandler_140a76cb0")
#pragma pop_macro("Value_140a76cb0")
