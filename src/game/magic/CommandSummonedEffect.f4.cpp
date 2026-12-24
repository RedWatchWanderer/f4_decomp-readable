// Functions of game/magic/CommandSummonedEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x140c58b80
namespace ns_CheckCommandSummonedTarget {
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

class Actor;

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // src: f4decomp_symbols.json (Actor::GetLevel)
    unsigned short GetLevel() const;
    // src: f4decomp_symbols.json (Actor::GetCommandingActor)
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCommandingActor() const;
};


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// Something spells can be cast at.  src: PC_PDB_2019 MagicTarget
class MagicTarget {
public:
    // src: f4decomp_symbols.json (MagicTarget::GetTargetAsActor)
    Actor* GetTargetAsActor();
};

class EffectSetting;
class MagicItem;

// src: PC_PDB_2019 ActiveEffectFactory
namespace ActiveEffectFactory {

// src: PC_PDB_2019 ActiveEffectFactory::CheckTargetArgs
struct CheckTargetArgs {
    // src: PC_PDB_2019 ActiveEffectFactory::CheckTargetArgs::FailReason
    enum FailReason {
    };

    MagicTarget* pTarget;
    Actor* pCaster;
    float fMagnitude;
    EffectSetting* pEffectSetting;
    MagicItem* pSpell;
    bool bDualCast;
    FailReason eFailReason;
};

// src: f4decomp_symbols.json (ActiveEffectFactory::CheckTargetLevelMagnitude)
bool CheckTargetLevelMagnitude(int aiLevel, CheckTargetArgs& arArgs);

}

namespace {

// A command-summoned effect only takes a target that someone other than the caster commands.
// src: PC_PDB_2019 0x140c58b80
bool CheckCommandSummonedTarget(ActiveEffectFactory::CheckTargetArgs& arArgs)
{
    if (arArgs.pTarget) {
        Actor* pActor = arArgs.pTarget->GetTargetAsActor();
        if (pActor && ActiveEffectFactory::CheckTargetLevelMagnitude(pActor->GetLevel(), arArgs)) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcommander(pActor->GetCommandingActor());
            return spcommander && spcommander != arArgs.pCaster;
        }
    }
    return false;
}

}
}   // namespace ns_CheckCommandSummonedTarget
