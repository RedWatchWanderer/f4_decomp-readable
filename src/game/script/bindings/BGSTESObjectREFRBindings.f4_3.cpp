// Functions of game/script/bindings/BGSTESObjectREFRBindings in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdlib.h>
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"

// @f4 0x141401e70
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("VSLOT")
namespace ns_GameScript_ResetFunctor_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS

#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject : public NiRefObject
{
};

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning,
            kError,
            kFatal
        };
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual void GetErrorMessage(BSFixedString& arMessage) const;

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        Variable(const Variable& arOther)
        {
            kValue.p = 0;
            Assign(arOther);
        }
        ~Variable();

    private:
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    class IVirtualMachine
    {
    public:
        VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
        VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
        VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
        VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
        VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
        VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
        virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

        template <class T>
        void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;

        void TraceStack(const char* apMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity)
        {
            TraceStack(Internal::CachedErrorMessageImpl<const char*>(apMessage), auiStackID, aeSeverity);
        }
    };
}

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class TESObjectCELL;
class TESWorldSpace;

struct OBJ_REFR
{
    NiPoint3 angle;      // 00
    float pad0c;
    NiPoint3 location;   // 10
    float pad1c;
    void* pObjectReference;   // 20
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79) VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83)
    VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89) VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93)
    VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99) VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103)
    VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109) VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113)
    VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119) VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123)
    VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129) VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133)
    VSLOT(134) VSLOT(135)
    virtual void Set3D(NiAVObject* apObject, bool abQueueAttach);   // +0x440
    VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // +0x460
    VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149) VSLOT(150)
    VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159) VSLOT(160)
    VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169) VSLOT(170)
    VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176)
    virtual void ResetInventory(bool abLeveledOnly);   // +0x588
    VSLOT(178) VSLOT(179) VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187)
    VSLOT(188) VSLOT(189) VSLOT(190) VSLOT(191)
    virtual bool IsDead(bool abNotEssential) const;   // +0x600
    VSLOT(193) VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199) VSLOT(200) VSLOT(201)
    virtual void SetPosition(const NiPoint3& arPosition, bool abUpdateNode);   // +0x650
    VSLOT(203)
    virtual void Update3DPosition(bool abWarp, bool abUpdateAll);   // +0x660
    VSLOT(205) VSLOT(206) VSLOT(207) VSLOT(208) VSLOT(209) VSLOT(210) VSLOT(211) VSLOT(212) VSLOT(213) VSLOT(214)
    VSLOT(215) VSLOT(216) VSLOT(217) VSLOT(218) VSLOT(219) VSLOT(220) VSLOT(221) VSLOT(222) VSLOT(223) VSLOT(224)
    VSLOT(225) VSLOT(226) VSLOT(227) VSLOT(228) VSLOT(229) VSLOT(230) VSLOT(231) VSLOT(232) VSLOT(233) VSLOT(234)
    VSLOT(235) VSLOT(236) VSLOT(237) VSLOT(238) VSLOT(239) VSLOT(240) VSLOT(241) VSLOT(242) VSLOT(243) VSLOT(244)
    VSLOT(245) VSLOT(246) VSLOT(247) VSLOT(248) VSLOT(249) VSLOT(250) VSLOT(251) VSLOT(252) VSLOT(253) VSLOT(254)
    VSLOT(255) VSLOT(256) VSLOT(257) VSLOT(258) VSLOT(259) VSLOT(260)
    virtual void SetLifeState(unsigned int aeState);   // +0x828

    static void MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);
    void SetLocationOnReference(const NiPoint3& arLocation);
    bool MoveToEditorLocation(TESForm* apForm, bool abReset);
    TESWorldSpace* GetWorldspace();
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // B8
    OBJ_REFR data;                // C0
};

class Actor : public TESObjectREFR
{
public:
    bool RecalcLeveledActor(unsigned int auiFlags);
    void FadeOut();
    void SetCurrentTarget(TESObjectREFR* apTarget);
    void TryResetFadeDisable();

    uint8_t pad0e8[0x440 - 0xe8];
    unsigned int uiBoolBits;   // 440
};

inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

enum IO_TASK_PRIORITY
{
};

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abActive);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPosition);
};

// TES::pinstanceS (no decorated name in the shared symbol map)
extern TES* tes_2;

class ModelLoader
{
public:
    void QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority, bool abCheckPriority);
};

// ModelLoader::pinstanceS (no decorated name in the shared symbol map)
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_14;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

namespace GameScript
{
    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        volatile unsigned int uiRefCount;   // 08
        unsigned int uiStackID;             // 0C
    };

    namespace
    {
        class ResetFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            BSPointerHandle<TESObjectREFR> hObjToReset;    // 10
            BSPointerHandle<TESObjectREFR> hTarget;        // 14
            BSScript::IVirtualMachine* pVM;                // 18
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

// src: PC_PDB_2019 0x141401e70
BSScript::Variable GameScript::ResetFunctor::operator()()
{
    NiPointer<TESObjectREFR> pobjToReset;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hObjToReset, pobjToReset);
    NiPointer<TESObjectREFR> ptargetObject;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, ptargetObject);
    if (pobjToReset)
    {
        Actor* pactor = AsActor(pobjToReset);
        bool bDone = false;
        bool bReset = false;
        if (pactor)
        {
            pactor->uiBoolBits &= ~0x1000;
            if (ptargetObject && pactor->IsDead(false))
            {
                if (pactor->Get3D())
                {
                    pactor->SetLifeState(5);
                    pactor->FadeOut();
                    pactor->SetCurrentTarget(ptargetObject);
                }
                else
                {
                    pactor->SetPosition(ptargetObject->data.location, true);
                    TESObjectCELL* pcell = ptargetObject->pParentCell;
                    TESObjectREFR::MoveRefToNewSpace(pactor, pcell, ptargetObject->GetWorldspace());
                    pactor->Update3DPosition(true, true);
                }
                bDone = true;
            }
            else
            {
                pactor->RecalcLeveledActor(0xffffffff);
                if (pactor->Get3D())
                    pactor->Set3D(0, true);
                pactor->Update3DPosition(true, false);
                bReset = true;
            }
            pactor->TryResetFadeDisable();
        }
        if (!bDone)
        {
            if (!bReset)
                pobjToReset->ResetInventory(false);
            if (ptargetObject)
                pobjToReset->SetLocationOnReference(ptargetObject->data.location);
            else
                pobjToReset->MoveToEditorLocation(0, false);
            TESObjectCELL* pcell = pobjToReset->pParentCell;
            if (pcell)
            {
                if (pobjToReset->Get3D() && !tes_2->IsCellLoaded(pcell, false))
                    pobjToReset->Set3D(0, true);
                else if (!pobjToReset->Get3D() && tes_2->IsCellLoaded(pcell, false) && !pobjToReset->IsDisabled())
                {
                    ModelLoader* ploader = BSTSingletonSDMBase_pinstanceS_14;
                    ploader->QueueReference(pobjToReset, tes_2->GetCellPriority(pcell, 0), false);
                }
            }
        }
    }
    else
    {
        pVM->TraceStack("Cannot reset a None object", uiStackID, BSScript::ErrorLogger::kError);
    }

    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
        atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}
}   // namespace ns_GameScript_ResetFunctor_operator_call
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("VSLOT")

// @f4 0x1414097a0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("VSLOT")
namespace ns_GameScript_latentMem_ObjectReference_MoveTo {
#define NIPOINT3_SPECIAL_MEMBERS

#define VSLOT(n) virtual void VirtualSlot##n();

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;   // 00
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning,
            kError,
            kFatal
        };
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual void GetErrorMessage(BSFixedString& arMessage) const;

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        Variable(const Variable& arOther)
        {
            kValue.p = 0;
            Assign(arOther);
        }
        ~Variable();

    private:
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
        VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
        VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
        VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
        VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48)
        virtual bool ReturnFromLatent(unsigned int auiStackID, const Variable& arReturnValue);   // +0x188
        VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
        virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

        template <class T>
        void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;

        void TraceStack(const char* apMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity)
        {
            TraceStack(Internal::CachedErrorMessageImpl<const char*>(apMessage), auiStackID, aeSeverity);
        }
    };
}

class BSHandleRefObject : public NiRefObject
{
};

struct OBJ_REFR
{
    uint8_t pad00[0x20];
    TESForm* pObjectReference;   // 20
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : kHandle(arOther.kHandle) {}

    Handle kHandle;
};

class TESObjectREFR;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;   // the null handle value

// member-wise float copy, as NiPoint3::operator= (the shared NiPoint3.h declares no copy; a plain struct copy moves the floats through eax)
inline void Set(NiPoint3& arDst, const NiPoint3& arSrc) { arDst.x = arSrc.x; arDst.y = arSrc.y; arDst.z = arSrc.z; }

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool CanBeMoved();
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint8_t pad030[0xc0 - 0x30];
    OBJ_REFR data;                 // C0
    uint8_t pad0e8[0x100 - 0xe8];
    ExtraDataList* spExtraList;    // 100
};

class Actor : public TESObjectREFR
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79) VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89) VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99) VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109) VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119) VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129) VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139) VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149) VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159) VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169) VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179) VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189) VSLOT(190) VSLOT(191)
    virtual bool IsDead(bool abNotEssential) const;   // +0x600
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // the player character singleton
extern const float DEG_TO_RAD_BGSTESObjectREFRBindings;     // DEG_TO_RAD (not in the shared symbol map)

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
        {
            __assume(apObject != 0);   // project rules: __assume (drops the redundant null test of delete)
            delete apObject;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pObject;
};

namespace GameScript
{
    class RefrOrInventoryObj
    {
    public:
        TESObjectREFR* pRef;          // 00
        TESObjectREFR* pContainer;    // 08
        unsigned short usUniqueID;    // 10
    };

    void LogFormError(const RefrOrInventoryObj& arObj, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    class __declspec(novtable) DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        unsigned int uiStackID;   // 0C
    };
}

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& arspFunctor);
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_45;   // GameVM::pinstanceS (BSTSingletonSDM storage, not in the shared symbol map)

namespace GameScript
{
    namespace
    {
        class MoveToBaseFunctor : public DelayFunctor
        {
        public:
            MoveToBaseFunctor(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, unsigned int auiFormID, unsigned short ausUniqueID) :
                DelayFunctor(auiStackID),
                spVM(apVM),
                uiFormID(auiFormID),
                usUniqueID(ausUniqueID),
                bUnused(false)
            {
            }
            virtual BSScript::Variable operator()();

            BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 10
            unsigned int uiFormID;                             // 18
            unsigned short usUniqueID;                         // 1C
            bool bUnused;                                      // 1E
        };

        class MoveToFunctor : public MoveToBaseFunctor
        {
        public:
            MoveToFunctor(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, unsigned int auiFormID, unsigned short ausUniqueID, const BSPointerHandle<TESObjectREFR>& ahDestination, const NiPoint3& arOffset, const NiPoint3& arRotationOffset, bool abMatchRotation, bool abExactTranslate) :
                MoveToBaseFunctor(apVM, auiStackID, auiFormID, ausUniqueID),
                hDestination(ahDestination)
            {
                Set(Offset, arOffset);
                Set(RotationOffset, arRotationOffset);
                bMatchRotation = abMatchRotation;
                bExactTranslate = abExactTranslate;
            }
            virtual BSScript::Variable MoveObject(TESObjectREFR& arObj);

            BSTSmartPointer<BSScript::IVirtualMachine> spUnused20;   // 20
            BSPointerHandle<TESObjectREFR> hDestination;   // 28
            NiPoint3 Offset;                               // 2C
            NiPoint3 RotationOffset;                       // 38
            bool bMatchRotation;                           // 44
            bool bExactTranslate;                          // 45
        };
    }
}

// NiPoint3::ZERO (not in the shared symbol map)
extern const NiPoint3 NiPoint3_ZERO_2;

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 0x1414097a0
        bool latentMem_ObjectReference_MoveTo(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, RefrOrInventoryObj* apSelf, RefrOrInventoryObj arg1, float arg2, float arg3, float arg4, bool arg5)
        {
            bool bResult = true;
            bool bFailed = false;
            TESObjectREFR* pRef = apSelf->pRef;
            if (pRef)
            {
                Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
                bool bIsPlayer = pRef == TESObjectREFR_pPlayerRefr;
                if (!pRef->CanBeMoved() || pRef->data.pObjectReference->cFormType == 0x5a)
                {
                    LogFormError(*apSelf, "cannot be moved", apVM, auiStackID, BSScript::ErrorLogger::kError);
                    bFailed = true;
                }
                else if (bIsPlayer && pActor->IsDead(false))
                {
                    apVM->PostErrorToLogger("Cannot move the player because they are dead", auiStackID, BSScript::ErrorLogger::kError);
                    bFailed = true;
                }
            }
            if (!bFailed && !arg1.pRef && !arg1.pContainer)
            {
                LogFormError(*apSelf, "cannot be moved to a None object's location", apVM, auiStackID, BSScript::ErrorLogger::kError);
                bFailed = true;
            }

            if (bFailed)
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                apVM->ReturnFromLatent(auiStackID, BSScript_Variable_QNoneValue_noneVar);
            }
            else
            {
                BSPointerHandle<TESObjectREFR> hDestination;
                if (arg1.pContainer)
                {
                    hDestination = arg1.pContainer->GetHandle();
                }
                else
                {
                    hDestination = arg1.pRef->spExtraList->GetContainerReferenceHandle();
                    if (hDestination.kHandle.iHandle == BSUntypedPointerHandle_21_5_hNull)
                        hDestination = arg1.pRef->GetHandle();
                }
                unsigned short usUniqueID = 0;
                unsigned int uiFormID;
                if (apSelf->pContainer)
                {
                    uiFormID = apSelf->pContainer->iFormID;
                    usUniqueID = apSelf->usUniqueID;
                }
                else
                {
                    uiFormID = apSelf->pRef->iFormID;
                }
                BSTSmartPointer<DelayFunctor> spFunctor(new MoveToFunctor(apVM, auiStackID, uiFormID, usUniqueID, hDestination, NiPoint3(arg2, arg3, arg4), NiPoint3_ZERO_2, arg5, false));
                bResult = BSTSingletonSDMBase_pinstanceS_45->QueuePostRenderCall(spFunctor);
            }
            return bResult;
        }
    }
}
}   // namespace ns_GameScript_latentMem_ObjectReference_MoveTo
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("VSLOT")

// @f4 0x14140ff30
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_GameScript_mem_ObjectReference_SplineTranslateTo {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiAVObject)
class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

// src: PC_PDB_2019 (NiPoint3A)
__declspec(align(16)) class NiPoint3A : public NiPoint3
{
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    void* pObjectReference;
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoReadLock)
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

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* pVTable;
    BSExtraData* pNext;
    unsigned char ucType;
};

// src: PC_PDB_2019 (ExtraRefrPath)
class ExtraRefrPath : public BSExtraData
{
public:
    ExtraRefrPath();
    void SetupSpline(const NiPoint3& arStartPos, const NiPoint3& arStartRot, const NiPoint3& arGoalPos, const NiPoint3& arGoalRot, float afSpeed, float afMaxRotSpeed, float afCurveFactor);

    NiPoint3 StartPos;
    NiPoint3 StartTangent;
    NiPoint3 StartEuler;
    NiPoint3 GoalPos;
    NiPoint3 GoalTangent;
    NiPoint3 GoalEuler;
    float fSpeed;
    float fMaxRotSpeed;
    float fCurrentParameter;
    int eType;
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;
    void* pPresence;
    void* pTail;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 (BSTSmartPointer<ExtraDataList>)
template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle
{
};

class TESObjectCELL;

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void AddChange(unsigned int auiChangeFlags);

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void Slot1E0();
    virtual void Slot1E8();
    virtual void Slot1F0();
    virtual void Slot1F8();
    virtual void Slot200();
    virtual void Slot208();
    virtual void Slot210();
    virtual void Slot218();
    virtual void Slot220();
    virtual void Slot228();
    virtual void Slot230();
    virtual void Slot238();
    virtual void Slot240();
    virtual void Slot248();
    virtual void Slot250();
    virtual void Slot258();
    virtual void Slot260();
    virtual void Slot268();
    virtual void Slot270();
    virtual void Slot278();
    virtual void Slot280();
    virtual void Slot288();
    virtual void Slot290();
    virtual void Slot298();
    virtual void Slot2A0();
    virtual void Slot2A8();
    virtual void Slot2B0();
    virtual void Slot2B8();
    virtual void Slot2C0();
    virtual void Slot2C8();
    virtual void Slot2D0();
    virtual void Slot2D8();
    virtual void Slot2E0();
    virtual void Slot2E8();
    virtual void Slot2F0();
    virtual void Slot2F8();
    virtual void Slot300();
    virtual void Slot308();
    virtual void Slot310();
    virtual void Slot318();
    virtual void Slot320();
    virtual void Slot328();
    virtual void Slot330();
    virtual void Slot338();
    virtual void Slot340();
    virtual void Slot348();
    virtual void Slot350();
    virtual void Slot358();
    virtual void Slot360();
    virtual void Slot368();
    virtual void Slot370();
    virtual void Slot378();
    virtual void Slot380();
    virtual void Slot388();
    virtual void Slot390();
    virtual void Slot398();
    virtual void Slot3A0();
    virtual void Slot3A8();
    virtual void Slot3B0();
    virtual void Slot3B8();
    virtual void Slot3C0();
    virtual void Slot3C8();
    virtual void Slot3D0();
    virtual void Slot3D8();
    virtual void Slot3E0();
    virtual void Slot3E8();
    virtual void Slot3F0();
    virtual void Slot3F8();
    virtual void Slot400();
    virtual void Slot408();
    virtual void Slot410();
    virtual void Slot418();
    virtual void Slot420();
    virtual void Slot428();
    virtual void Slot430();
    virtual void Slot438();
    virtual void Slot440();
    virtual void Slot448();
    virtual void Slot450();
    virtual void Slot458();
    virtual NiAVObject* Get3D() const;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    TESObjectCELL* GetParentCell() const { return pParentCell; }

    char pad30[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    void* pLoadedData;
    void* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    static void QueueMovingRefOperation(TESObjectREFR* apRef, bool abQueue);
};

// src: PC_PDB_2019 (TESObjectREFRTranslationEvent)
struct TESObjectREFRTranslationEvent
{
    enum REFR_TRANSLATION_EVENT_TYPE
    {
        TRANSLATION_FAILED = 0
    };
};

namespace TESObjectREFR_Events
{
void SendTranslationEvent(const NiPointer<TESObjectREFR>& arspRef, TESObjectREFRTranslationEvent::REFR_TRANSLATION_EVENT_TYPE aeType);
} // namespace TESObjectREFR_Events

// DEG_TO_RAD.
extern const float DEG_TO_RAD_BGSTESObjectREFRBindings;

// "Object reference has no 3D or no parent cell" style message.
extern const char string_1285[];

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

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

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);
};
} // namespace BSScript

namespace GameScript
{
// src: PC_PDB_2019 0x14140ff30
void mem_ObjectReference_SplineTranslateTo(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
{
    TESObjectCELL* pParentCell = apSelf->GetParentCell();
    NiPointer<NiAVObject> sp3D = apSelf->Get3D();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hself = apSelf->GetHandle();
    NiPointer<TESObjectREFR> spself;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hself, spself);
    if (pParentCell && sp3D)
    {
        ExtraRefrPath* pPath = static_cast<ExtraRefrPath*>(apSelf->spExtraList->GetByType(0xa1));
        if (!pPath)
        {
            pPath = new ExtraRefrPath;
            apSelf->spExtraList->AddExtra(pPath);
            apSelf->AddChange(0x80000000);
        }
        pPath->SetupSpline(apSelf->data.Location, apSelf->data.Angle, NiPoint3(arg1, arg2, arg3), NiPoint3(DEG_TO_RAD_BGSTESObjectREFRBindings * arg4, DEG_TO_RAD_BGSTESObjectREFRBindings * arg5, DEG_TO_RAD_BGSTESObjectREFRBindings * arg6), arg7, arg8, DEG_TO_RAD_BGSTESObjectREFRBindings * arg9);
        TESObjectCELL::QueueMovingRefOperation(apSelf, true);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(string_1285), auiStackID, BSScript::ErrorLogger::kError);
        TESObjectREFR_Events::SendTranslationEvent(spself, TESObjectREFRTranslationEvent::TRANSLATION_FAILED);
    }
}
} // namespace GameScript
}   // namespace ns_GameScript_mem_ObjectReference_SplineTranslateTo
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
