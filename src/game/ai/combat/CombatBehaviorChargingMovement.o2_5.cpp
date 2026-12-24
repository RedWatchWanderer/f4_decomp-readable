// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>

// @f4 0x14084e230
namespace ns_CombatBehaviorFlipDynamicObject_LoadGame {
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A typed handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();

    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    void LoadData(class NiPoint3A* apData, uint32_t auiSize);

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObject {
};

class TESObjectREFR;

// A point in game time.  src: PC_PDB_2019 AITimeStamp
class AITimeStamp {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;
};

// A countdown in game time.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    float fStartTime;
    float fTargetTime;
};

// A 16-byte aligned point.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement)
class CombatBehaviorContextChargingMovement;

// The action base of a behavior with a charging-movement context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// src: PC_PDB_2019 (CombatNonSupportContactEvent)
class CombatNonSupportContactEvent;

// The event-sink base of a behavior.  src: PC_PDB_2019 CombatBehaviorEventSink
template <class Behavior, class Event>
class CombatBehaviorEventSink {
};

// Flips a dynamic object out of the way.  src: PC_PDB_2019 CombatBehaviorFlipDynamicObject
class CombatBehaviorFlipDynamicObject : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>, public CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject, const CombatNonSupportContactEvent> {
public:
    // src: PC_PDB_2019 CombatBehaviorFlipDynamicObject::FLIP_STATE
    enum FLIP_STATE {
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    AITimer fFlipTimer;
    AITimeStamp AllowRecheckPath;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefToFlip;
    FLIP_STATE ePhase;
    NiPoint3A FlipPoint;
};

// Reads the path, the aim controller, the object, the phase and the flip point from a save game.
// src: PC_PDB_2019 0x14084e230
void CombatBehaviorFlipDynamicObject::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spAimController = static_cast<CombatAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hRefToFlip);
    AllowRecheckPath.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&ePhase, sizeof(ePhase), sizeof(ePhase));
    if (apLoadGameBuffer->GetVersion() >= 6) {
        apLoadGameBuffer->LoadData(&FlipPoint, sizeof(FlipPoint));
    }
}
}   // namespace ns_CombatBehaviorFlipDynamicObject_LoadGame
