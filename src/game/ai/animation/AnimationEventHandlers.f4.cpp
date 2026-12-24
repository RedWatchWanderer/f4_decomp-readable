// Functions of game/ai/animation/AnimationEventHandlers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "Setting.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include <stdlib.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140f6b1d0
namespace ns_WeaponSwingHandler_executeHandler {
class BSFixedString;
class NiAVObject;
class BGSSoundDescriptorForm;

// src: PC_PDB_2019 (TBO_InstanceData: reference counted, the count after the virtual table)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    unsigned int uiRefCount;     // 0x08
};

// src: PC_PDB_2019 (TESObjectWEAP: its own instance data at 0x198)
class TESObjectWEAP
{
public:
    // src: PC_PDB_2019 (TESObjectWEAP::InstanceData: the attack sound at 0x10)
    class InstanceData : public TBO_InstanceData
    {
    public:
        BGSSoundDescriptorForm* pAttackSound;   // 0x10
    };

    char cData000[0x198];
    InstanceData kWeaponData;   // 0x198
};

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && !_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)))
            delete pOld;
    }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>: an object and its instance data)
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;                                        // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // 0x08
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}

    unsigned int uiIndex;
};

enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_SWING = 2
};

namespace BGSAudio
{
    void PlayOneShot(const BGSSoundDescriptorForm* apDescriptor, unsigned int auiFlags, const NiPoint3* apPosition, NiAVObject* apFollowObject);
}

__declspec(noalias) BGSEquipIndex GetMeleeEquipIndexFromPayload_AnimationEventHandlers();

// src: PC_PDB_2019 (Actor: the virtual slots this function uses, its position at 0xd0)
class Actor
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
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
    virtual NiAVObject* Get3D() const;   // slot 140 (name assumed)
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
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual void unresolved_vfunc_229();
    virtual void unresolved_vfunc_230();
    virtual void unresolved_vfunc_231();
    virtual void unresolved_vfunc_232();
    virtual void unresolved_vfunc_233();
    virtual void unresolved_vfunc_234();
    virtual void unresolved_vfunc_235();
    virtual void unresolved_vfunc_236();
    virtual void unresolved_vfunc_237();
    virtual void unresolved_vfunc_238();
    virtual void unresolved_vfunc_239();
    virtual void unresolved_vfunc_240();
    virtual void unresolved_vfunc_241();
    virtual void unresolved_vfunc_242();
    virtual void unresolved_vfunc_243();
    virtual void unresolved_vfunc_244();
    virtual void unresolved_vfunc_245();
    virtual void unresolved_vfunc_246();
    virtual void unresolved_vfunc_247();
    virtual void unresolved_vfunc_248();
    virtual void unresolved_vfunc_249();
    virtual void unresolved_vfunc_250();
    virtual void unresolved_vfunc_251();
    virtual void unresolved_vfunc_252();
    virtual void unresolved_vfunc_253();
    virtual void unresolved_vfunc_254();
    virtual void unresolved_vfunc_255();
    virtual void unresolved_vfunc_256();
    virtual void unresolved_vfunc_257();
    virtual void unresolved_vfunc_258();
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);   // slot 259 (name assumed)

    void SetAttackState(BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM aeState);
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;

    char cData008[0xd0 - 0x08];
    NiPoint3 kLocation;   // 0xd0
};

// src: PC_PDB_2019 (WeaponSwingHandler, an IHandlerFunctor<Actor, BSFixedString>)
class WeaponSwingHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// The weapon's attack sound, from the instance data or else from the weapon itself.
inline BGSSoundDescriptorForm* GetAttackSound(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    const TBO_InstanceData* pData = arWeapon.spInstanceData;
    return pData ? static_cast<const TESObjectWEAP::InstanceData*>(pData)->pAttackSound : arWeapon.pObject->kWeaponData.pAttackSound;
}

// Puts the actor's weapon into its swing and plays the weapon's attack sound at the actor.
// src: PC_PDB_2019 0x140f6b1d0
bool WeaponSwingHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    const BGSEquipIndex equipIndex = GetMeleeEquipIndexFromPayload_AnimationEventHandlers();
    arActor.SetAttackState(equipIndex, ATTACK_STATE_SWING);
    const BGSObjectInstanceT<TESObjectWEAP> kWeapon = arActor.GetCurrentWeapon(equipIndex);
    if (kWeapon.pObject && GetAttackSound(kWeapon))
        BGSAudio::PlayOneShot(GetAttackSound(kWeapon), 0, &arActor.kLocation, arActor.Get3D());
    arActor.WeaponSwingCallBack(equipIndex);
    return true;
}
}   // namespace ns_WeaponSwingHandler_executeHandler

// @f4 0x140f6b7b0
namespace ns_WeaponBeginSheatheHandler_executeHandler {
class Actor;
class BSFixedString;

// Captures of the per-item visitor: the event's slot type and the actor being sheathed.
struct SheatheActorCapture {
    Actor** actor;
};

struct SheatheItemVisitor {
    uint8_t* type;
    SheatheActorCapture* capture;
};

struct EquippedItemArray {
    void BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1dd05823(SheatheItemVisitor& visitor);
};

class AIProcess {
public:
    BSSpinLock* GetEquippedItemArrayLock();
    EquippedItemArray* GetEquippedItemArray();
};

class Actor {
public:
    AIProcess* GetCurrentProcess() const {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const uint8_t*>(this) + 0x300);
    }
};

template <class Object, class Key> class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(Object& object, const Key& key) = 0;

    uint32_t refCount; // +0x08
};

class WeaponBeginSheatheHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// Runs the sheathe visitor over the actor's equipped items while holding the item lock.
bool WeaponBeginSheatheHandler::executeHandler(Actor& arActor, const BSFixedString&) // src: PC_PDB_2019 0x140f6b7b0
{
    AIProcess* process = arActor.GetCurrentProcess();
    Actor* actor = &arActor;
    SheatheActorCapture capture = {&actor};
    uint8_t type = 0x2b;
    BSAutoLock<BSSpinLock> locker(process->GetEquippedItemArrayLock());
    EquippedItemArray* items = process->GetEquippedItemArray();
    if (items) {
        SheatheItemVisitor visitor = {&type, &capture};
        items->BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1dd05823(visitor);
    }
    return true;
}
}   // namespace ns_WeaponBeginSheatheHandler_executeHandler

// @f4 0x140f6be60
namespace ns_PlayerTerminalEnterHandler_executeHandler {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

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
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class Actor;
class BSFixedString;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // The base object (OBJ_REFR data, +0xe0).
    TESForm* QBaseObject() const { return *reinterpret_cast<TESForm* const*>(reinterpret_cast<const char*>(this) + 0xe0); }
};

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null handle

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetCurrentFurniture() const; // AIProcess::GetOccupiedFurniture (bound under a stand-in name)
};

class BGSTerminal : public TESForm
{
public:
    void Show(TESObjectREFR* apTerminalRef);
};

class Actor : public TESObjectREFR
{
public:
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    // Bits 18-19 of the ActorState flags word at +0x134 (the modding community calls them the interacting state).
    unsigned int QStateBits18() const { return (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x134) >> 18) & 3; }
};

extern Actor* TESObjectREFR_pPlayerRefr;

class PlayerTerminalEnterHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6be60
bool PlayerTerminalEnterHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    if (arActor.QStateBits18() == 1)
    {
        BSPointerHandle<TESObjectREFR> curFur = arActor.QCurrentProcess() ? BSPointerHandle<TESObjectREFR>(arActor.QCurrentProcess()->GetCurrentFurniture())
                                                                              : BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull);
        NiPointer<TESObjectREFR> spfurniture;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(curFur, spfurniture);
        const BSPointerHandle<TESObjectREFR> furHandle = arActor.QCurrentProcess() ? BSPointerHandle<TESObjectREFR>(arActor.QCurrentProcess()->GetCurrentFurniture())
                                                                                   : BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull);
        NiPointer<TESObjectREFR> spfurptr = GetReference(furHandle);
        if (&arActor == TESObjectREFR_pPlayerRefr && spfurptr && spfurptr->QBaseObject() && spfurptr->QBaseObject()->cFormType == 0x37)
            static_cast<BGSTerminal*>(spfurptr->QBaseObject())->Show(spfurptr);
    }
    return false;
}
}   // namespace ns_PlayerTerminalEnterHandler_executeHandler

// @f4 0x140f6d030
namespace ns_ActionActivateDoneHandler_executeHandler {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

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
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObjectToGet, int aiCount, bool abDefaultProcessingOnly,
                     bool abFromScript, bool abLooping);
};

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetDoorActivated() const;
    void SetDoorActivated(BSPointerHandle<TESObjectREFR> ahDoor, bool abActivated);
    void SetPickNewIdle(bool abPick);
};

class Actor : public TESObjectREFR
{
public:
    // pCurrentProcess (offset 0x300) is not in the shared headers yet.
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};

class BSFixedString;

// Handles the animation event that ends an activation: the actor opens the door it was walking through.
class ActionActivateDoneHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6d030
bool ActionActivateDoneHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    if (arActor.QCurrentProcess())
    {
        NiPointer<TESObjectREFR> spdoor = GetReference(arActor.QCurrentProcess()->GetDoorActivated());
        arActor.QCurrentProcess()->SetDoorActivated(BSUntypedPointerHandle_21_5_hNull, false);
        if (spdoor)
            spdoor->ActivateRef(&arActor, 0, 1, false, false, false);
        arActor.QCurrentProcess()->SetPickNewIdle(true);
    }
    return true;
}
}   // namespace ns_ActionActivateDoneHandler_executeHandler

// @f4 0x140f6d3c0
namespace ns_AddRagdollHandler_executeHandler {
class BSStringPool
{
public:
    struct Entry;
};

class BSFixedString
{
public:
    BSStringPool::Entry* pData;
};

class NiAVObject;
class bhkWorld;
class AIProcessData;

// The collision filter word: layer in the low half, system group in the high half.
class CFilter
{
public:
    CFilter();
    unsigned int QSystemGroup() const { return uiFilter >> 16; }
    unsigned int uiFilter;
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject
{
};

class BSAnimationGraphManager;

namespace RagdollSystemUtils
{
struct GetRagdollPhysicsWorldFunctor
{
    GetRagdollPhysicsWorldFunctor() : pWorld(0), pUnk08(0), bUnk10(false) {}
    bhkWorld* pWorld;
    void* pUnk08;
    bool bUnk10;
};

struct ResetRagdollFunctor
{
    ResetRagdollFunctor() : bUnk00(false) {}
    bool bUnk00;
};

struct HasRagdollFunctor
{
    HasRagdollFunctor() : bHasRagdoll(false) {}
    bool bHasRagdoll;
};
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);
    long iRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { Release(pObject); }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
    T* pObject;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class AIProcess
{
public:
    void SetAllowDeathForce(bool abAllow);
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual NiAVObject* Get3D() const;
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    long m_uiRefCount;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool abFlag);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const
    {
        return GetAnimationGraphManagerImpl(arspManager);
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    char cUnk50[0x68];
    TESObjectCELL* pParentCell;     // +0xB8
};

class Actor : public TESObjectREFR
{
public:
    bhkCharacterController* GetCharController() const;
    bool QFlag08() const { return (uiFlags >> 8) & 1; }

    char cUnkC0[0x240];
    AIProcess* pCurrentProcess;     // +0x300
    char cUnk308[0x134];
    unsigned int uiFlags;           // +0x43C
};

enum BIPED_PART
{
};

class TaskQueueInterface
{
public:
    void QueueAddRagdollToWorld(Actor* apActor);
    void QueueHavokAdd(NiAVObject* __restrict apObject, bhkWorld* apWorld, unsigned int auiGroup, BIPED_PART aePart);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

namespace TESHavokUtilities
{
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR& arRef, bool abFlag);
}

template <class Actor, class Payload>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(Actor& arActor, const Payload& arPayload) = 0;
    long iRefCount;
};

class AddRagdollHandler : public IHandlerFunctor<Actor, BSFixedString>
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6d3c0
bool AddRagdollHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    bhkWorld* pWorld = arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
    bhkCharacterController* pController = arActor.GetCharController();
    const unsigned int uiGroup = pController ? pController->GetCollisionFilterInfo().QSystemGroup() : 0;
    NiAVObject* p3D = arActor.Get3D();
    if (pWorld && p3D)
    {
        RagdollSystemUtils::GetRagdollPhysicsWorldFunctor getRagdollWorldFunc;
        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(getRagdollWorldFunc);
        }
        if (arActor.pCurrentProcess)
            arActor.pCurrentProcess->SetAllowDeathForce(false);
        if (!getRagdollWorldFunc.pWorld)
        {
            RagdollSystemUtils::ResetRagdollFunctor resetRagdollFunc;
            {
                BSTSmartPointer<BSAnimationGraphManager> spManager;
                if (arActor.GetAnimationGraphManager(spManager))
                    spManager.pObject->ForEachAnimationGraph(resetRagdollFunc);
            }
            TaskQueueInterface_pInstance->QueueAddRagdollToWorld(&arActor);
            TaskQueueInterface_pInstance->QueueHavokAdd(p3D, pWorld, uiGroup, static_cast<BIPED_PART>(32));
            RagdollSystemUtils::HasRagdollFunctor hasRagdollFunct;
            {
                BSTSmartPointer<BSAnimationGraphManager> spManager;
                if (arActor.GetAnimationGraphManager(spManager))
                    spManager.pObject->ForEachAnimationGraph(hasRagdollFunct);
            }
            if (!hasRagdollFunct.bHasRagdoll && !arActor.QFlag08())
                TESHavokUtilities::NotifyReferenceOfDynamicMovement(arActor, true);
        }
    }
    return true;
}
}   // namespace ns_AddRagdollHandler_executeHandler

// @f4 0x140f6d5e0
namespace ns_MotionDrivenHandler_executeHandler {
// src: PC_PDB_2019 0x140f6d5e0

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* apData) { _InterlockedIncrement(&apData->iRefCount); }
    template <class T> static void Release(T* apData)
    {
        if (_InterlockedDecrement(&apData->iRefCount) == 0) {
            delete apData;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { if (pPtr) RefManager::Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefManager::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class BSFixedString;

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

// The motion-driven query interface of a movement controller.
class IMovementMotionDrivenControl : public IMovementInterface {
public:
    virtual void Unknown08();
    virtual void ReleaseInterface();      // 0x10
    virtual void Unknown18();
    virtual bool IsMotionDriven();        // 0x20
    virtual void Unknown28();
    virtual bool IsAllowRotation();       // 0x30
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual IMovementInterface* QueryMovementInterface(const void* apID);   // 0x18

    long iRefCount;   // 0x08
};

extern const char IMovementMotionDrivenControl_TypeString;   // the interface's ID

template <class T>
T* QueryMovementInterface(const BSTSmartPointer<MovementControllerNPC>& arspController)
{
    MovementControllerNPC* pController = arspController.pPtr;
    if (pController) _InterlockedIncrement(&pController->iRefCount);
    T* pInterface = 0;
    if (pController) {
        pInterface = static_cast<T*>(pController->QueryMovementInterface(&IMovementMotionDrivenControl_TypeString));
        if (_InterlockedDecrement(&pController->iRefCount) == 0) delete pController;
    }
    return pInterface;
}

class Actor;

class CombatMotionStateChangeEvent {
public:
    CombatMotionStateChangeEvent(Actor* apActor, unsigned int aeState) : pActor(apActor), eNewState(aeState), uiUnknown0C(0) {}
    Actor* pActor;              // 0x00
    unsigned int eNewState;     // 0x08
    unsigned int uiUnknown0C;   // 0x0c
};

class CombatEventSource {
    friend class MotionDrivenHandler;
protected:
    template <class T> bool NotifyInternal(T& arEvent);
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    unsigned char unknown0[0x328];
    CombatEventSource* pCombatEventSource;   // 0x328
};

template <class A, class B>
class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(A& arActor, const B& arName) = 0;

    long iRefCount;
};

class MotionDrivenHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

bool MotionDrivenHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    MemoryContextScope Context(0x4c);
    IMovementMotionDrivenControl* pControl = QueryMovementInterface<IMovementMotionDrivenControl>(arActor.QMovementControllerNPC());
    if (pControl) {
        if (arActor.pCombatEventSource && !pControl->IsMotionDriven()) {
            const CombatMotionStateChangeEvent kEvent(&arActor, pControl->IsAllowRotation() ? 2u : 1u);
            arActor.pCombatEventSource->NotifyInternal(kEvent);
        }
        pControl->ReleaseInterface();
    }
    return true;
}
}   // namespace ns_MotionDrivenHandler_executeHandler

// @f4 0x140f6d6f0
namespace ns_AnimationDrivenHandler_executeHandler {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* apData) { _InterlockedIncrement(&apData->iRefCount); }
    template <class T> static void Release(T* apData)
    {
        if (_InterlockedDecrement(&apData->iRefCount) == 0) {
            delete apData;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { if (pPtr) RefManager::Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefManager::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class BSFixedString;

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

// The motion-driven query interface of a movement controller.
class IMovementMotionDrivenControl : public IMovementInterface {
public:
    virtual void EndQuery();              // 0x08
    virtual void ReleaseInterface();      // 0x10
    virtual void Unknown18();
    virtual bool IsMotionDriven();        // 0x20
    virtual bool IsAnimationDriven();     // 0x28
    virtual bool IsAllowRotation();       // 0x30
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual IMovementInterface* QueryMovementInterface(const void* apID);   // 0x18

    long iRefCount;   // 0x08
};

extern const char IMovementMotionDrivenControl_TypeString;   // the interface's ID

template <class T>
T* QueryMovementInterface(const BSTSmartPointer<MovementControllerNPC>& arspController)
{
    MovementControllerNPC* pController = arspController.pPtr;
    if (pController) _InterlockedIncrement(&pController->iRefCount);
    T* pInterface = 0;
    if (pController) {
        pInterface = static_cast<T*>(pController->QueryMovementInterface(&IMovementMotionDrivenControl_TypeString));
        if (_InterlockedDecrement(&pController->iRefCount) == 0) delete pController;
    }
    return pInterface;
}

class Actor;

class CombatMotionStateChangeEvent {
public:
    CombatMotionStateChangeEvent(Actor* apActor, unsigned int aeNewState, unsigned int aeOldState) : pActor(apActor), eNewState(aeNewState), eOldState(aeOldState) {}
    Actor* pActor;              // 0x00
    unsigned int eNewState;     // 0x08
    unsigned int eOldState;     // 0x0c
};

class CombatEventSource {
    friend class AnimationDrivenHandler;
protected:
    template <class T> bool NotifyInternal(T& arEvent);
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    unsigned char unknown0[0x328];
    CombatEventSource* pCombatEventSource;   // 0x328
};

template <class A, class B>
class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(A& arActor, const B& arName) = 0;

    long iRefCount;
};

class AnimationDrivenHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6d6f0
bool AnimationDrivenHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    MemoryContextScope Context(0x4c);
    IMovementMotionDrivenControl* pControl = QueryMovementInterface<IMovementMotionDrivenControl>(arActor.QMovementControllerNPC());
    if (pControl) {
        if (arActor.pCombatEventSource && !pControl->IsAnimationDriven()) {
            const CombatMotionStateChangeEvent kEvent(&arActor, pControl->IsAllowRotation() ? 2u : 0u, 1u);
            arActor.pCombatEventSource->NotifyInternal(kEvent);
        }
        pControl->EndQuery();
    }
    return true;
}
}   // namespace ns_AnimationDrivenHandler_executeHandler

// @f4 0x140f6d800
namespace ns_AllowRotationHandler_executeHandler {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* apData) { _InterlockedIncrement(&apData->iRefCount); }
    template <class T> static void Release(T* apData)
    {
        if (_InterlockedDecrement(&apData->iRefCount) == 0) {
            delete apData;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { if (pPtr) RefManager::Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefManager::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class BSFixedString;

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

// The motion-driven query interface of a movement controller.
class IMovementMotionDrivenControl : public IMovementInterface {
public:
    virtual void EndQuery();              // 0x08
    virtual void ReleaseInterface();      // 0x10
    virtual void CancelQuery();           // 0x18
    virtual bool IsMotionDriven();        // 0x20
    virtual bool IsAnimationDriven();     // 0x28
    virtual bool IsAllowRotation();       // 0x30
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual IMovementInterface* QueryMovementInterface(const void* apID);   // 0x18

    long iRefCount;   // 0x08
};

extern const char IMovementMotionDrivenControl_TypeString;   // the interface's ID

template <class T>
T* QueryMovementInterface(const BSTSmartPointer<MovementControllerNPC>& arspController)
{
    MovementControllerNPC* pController = arspController.pPtr;
    if (pController) _InterlockedIncrement(&pController->iRefCount);
    T* pInterface = 0;
    if (pController) {
        pInterface = static_cast<T*>(pController->QueryMovementInterface(&IMovementMotionDrivenControl_TypeString));
        if (_InterlockedDecrement(&pController->iRefCount) == 0) delete pController;
    }
    return pInterface;
}

class Actor;

class CombatMotionStateChangeEvent {
public:
    CombatMotionStateChangeEvent(Actor* apActor, unsigned int aeNewState, unsigned int aeOldState) : pActor(apActor), eNewState(aeNewState), eOldState(aeOldState) {}
    Actor* pActor;              // 0x00
    unsigned int eNewState;     // 0x08
    unsigned int eOldState;     // 0x0c
};

class CombatEventSource {
    friend class AllowRotationHandler;
protected:
    template <class T> bool NotifyInternal(T& arEvent);
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    unsigned char unknown0[0x328];
    CombatEventSource* pCombatEventSource;   // 0x328
};

template <class A, class B>
class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(A& arActor, const B& arName) = 0;

    long iRefCount;
};

class AllowRotationHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6d800
bool AllowRotationHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    MemoryContextScope Context(0x4c);
    IMovementMotionDrivenControl* pControl = QueryMovementInterface<IMovementMotionDrivenControl>(arActor.QMovementControllerNPC());
    if (pControl) {
        if (arActor.pCombatEventSource && !pControl->IsAllowRotation()) {
            const CombatMotionStateChangeEvent kEvent(&arActor, pControl->IsAnimationDriven() ? 1u : 0u, 2u);
            arActor.pCombatEventSource->NotifyInternal(kEvent);
        }
        pControl->CancelQuery();
    }
    return true;
}
}   // namespace ns_AllowRotationHandler_executeHandler

// @f4 0x140f6d970
namespace ns_RagdollStartHandler_executeHandler {
class BSStringPool
{
public:
    struct Entry;
};

class BSFixedString
{
public:
    BSStringPool::Entry* pData;
};

class NiAVObject;
class AIProcessData;

// The collision filter word: layer in the low half, system group in the high half.
class CFilter
{
public:
    CFilter();
    unsigned int QSystemGroup() const { return uiFilter >> 16; }
    unsigned int uiFilter;
};

class hknpBSWorld;

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
    // bhkNPCollisionObject::AccessWorld
    hknpBSWorld* GetWorld();
};

class bhkCharacterController : public bhkNPCollisionObject
{
};

class hknpBSWorld
{
public:
    // the three world access markers (mark for write, unmark for write, unmark for read)
    void markForWrite();
    void unmarkForWrite();
    void unmarkForRead();
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC,
        DYNAMIC
    };
};

class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abActivate, bool abRecurse, bool abForce);
    char cUnk00[0x60];
    hknpBSWorld* pWorld;
};

namespace bhkUtilFunctions
{
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;   // set while this thread steps the physics world

// Marks a physics world for writing while it is in scope (nothing to do on the physics thread itself).
class WorldWriteLock
{
public:
    WorldWriteLock(hknpBSWorld* apWorld) : pWorld(apWorld), iMode(1)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                pWorld->markForWrite();
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    WorldWriteLock(bhkWorld* apWorld) : iMode(1)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? apWorld->pWorld : 0;
            if (pWorld)
                pWorld->markForWrite();
        }
        else
        {
            iMode = 2;
            pWorld = 0;
        }
    }
    ~WorldWriteLock()
    {
        if (pWorld)
        {
            if (iMode == 0)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }
    hknpBSWorld* pWorld;
    int iMode;
};

class BSAnimationGraphManager;

class bhkWorld;

namespace RagdollSystemUtils
{
struct GetRagdollPhysicsWorldFunctor
{
    GetRagdollPhysicsWorldFunctor() : pWorld(0), pRagdollWorld(0), bHasRagdoll(false) {}
    bhkWorld* pWorld;
    bhkWorld* pRagdollWorld;
    bool bHasRagdoll;
};

struct ResetRagdollFunctor
{
    ResetRagdollFunctor() : bUnk00(false) {}
    bool bUnk00;
};

struct HasRagdollFunctor
{
    HasRagdollFunctor() : bHasRagdoll(false) {}
    bool bHasRagdoll;
};

struct SetPhysicsWorldFunctor
{
    SetPhysicsWorldFunctor(bhkWorld* apWorld) : pWorld(apWorld), bUnk08(false) {}
    bhkWorld* pWorld;
    bool bUnk08;
};

struct EaseInRagdollConstraints
{
    EaseInRagdollConstraints(float afTime) : fTime(afTime), bUnk04(false) {}
    float fTime;
    bool bUnk04;
};

struct SetRagdollGraphSyncFunctor
{
    SetRagdollGraphSyncFunctor(bool abSync, bool abUnk01) : bSync(abSync), bUnk01(abUnk01) {}
    bool bSync;
    bool bUnk01;
};
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);
    long iRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { Release(pObject); }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
    T* pObject;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class AIProcess
{
public:
    void SetAllowDeathForce(bool abAllow);
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual NiAVObject* Get3D() const;
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    long m_uiRefCount;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool abFlag);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const
    {
        return GetAnimationGraphManagerImpl(arspManager);
    }
};

class BGSKeyword;
class TBO_InstanceData;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstance) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase
{
public:
    char cUnk58[0x60];
    TESObjectCELL* pParentCell;     // +0xB8
};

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
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}
    Handle kHandle;
};

class Actor : public TESObjectREFR
{
public:
    bhkCharacterController* GetCharController() const;
    BSPointerHandle<Actor> GetActorHandle();
    bool QFlag08() const { return (uiFlags >> 8) & 1; }
    // the sit/sleep state bits of ActorState (2 = sitting)
    unsigned int QSitSleepState() const { return (uiActorStateBits >> 18) & 3; }

    char cUnkC0[0x74];
    unsigned int uiActorStateBits;  // +0x134
    char cUnk138[0x1C8];
    AIProcess* pCurrentProcess;     // +0x300
    char cUnk308[0x134];
    unsigned int uiFlags;           // +0x43C
};

enum BIPED_PART
{
};

class TaskQueueInterface
{
public:
    void QueueActorSetWorldCharController(Actor* __restrict apActor, bhkWorld* apWorld);
    void QueueStopInteractingQuick(BSPointerHandle<Actor> ahActor, bool abUnk1, bool abUnk2);
    void QueueAddRagdollToWorld(Actor* apActor);
    void QueueHavokAdd(NiAVObject* __restrict apObject, bhkWorld* apWorld, unsigned int auiGroup, BIPED_PART aePart);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

namespace InteractionUtils
{
const BGSKeyword* GetStayInFurnitureOnDeathKeyword();
}

namespace TESHavokUtilities
{
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR& arRef, bool abFlag);
}

template <class Actor, class Payload>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(Actor& arActor, const Payload& arPayload) = 0;
    long iRefCount;
};

class RagdollStartHandler : public IHandlerFunctor<Actor, BSFixedString>
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6d970
bool RagdollStartHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    RagdollSystemUtils::HasRagdollFunctor hasRagdollFunct;
    {
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (arActor.GetAnimationGraphManager(spManager))
            spManager.pObject->ForEachAnimationGraph(hasRagdollFunct);
    }
    if (hasRagdollFunct.bHasRagdoll)
    {
        if (arActor.pCurrentProcess)
            arActor.pCurrentProcess->SetAllowDeathForce(true);
        RagdollSystemUtils::GetRagdollPhysicsWorldFunctor getRagdollWorldFunc;
        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(getRagdollWorldFunc);
        }
        bhkWorld* pWorld = arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
        if (getRagdollWorldFunc.bHasRagdoll && !getRagdollWorldFunc.pRagdollWorld)
        {
            RagdollSystemUtils::SetPhysicsWorldFunctor setRagdollWorldFunc(pWorld);
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(setRagdollWorldFunc);
        }
        {
            WorldWriteLock kLock(pWorld);
            RagdollSystemUtils::EaseInRagdollConstraints easeInRagdollFunc(3.0f);
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(easeInRagdollFunc);
        }
        RagdollSystemUtils::SetRagdollGraphSyncFunctor syncRagdollFunc(false, true);
        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(syncRagdollFunc);
        }
        arActor.uiFlags &= ~0x20000000;
        if (arActor.QSitSleepState() == 2 && arActor.HasKeyword(InteractionUtils::GetStayInFurnitureOnDeathKeyword(), 0))
        {
            TaskQueueInterface* pTaskQueue = TaskQueueInterface_pInstance;
            pTaskQueue->QueueStopInteractingQuick(arActor.GetActorHandle(), true, false);
        }
        TaskQueueInterface_pInstance->QueueActorSetWorldCharController(&arActor, 0);
    }
    else
    {
        NiAVObject* p3D = arActor.Get3D();
        arActor.uiFlags &= ~0x100;
        TESHavokUtilities::NotifyReferenceOfDynamicMovement(arActor, true);
        bhkNPCollisionObject* pCollision = bhkUtilFunctions::FindFirstCollisionObject(p3D);
        WorldWriteLock kLock(pCollision ? pCollision->GetWorld() : 0);
        bhkWorld::SetMotion(p3D, hknpMotionPropertiesId::DYNAMIC, true, true, true);
    }
    return true;
}
}   // namespace ns_RagdollStartHandler_executeHandler

// @f4 0x140f6dd50
namespace ns_MountDismountEndHandler_executeHandler {
class BSFixedString;

class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();          // 0x08
	volatile long m_uiRefCount;         // 0x08
};

class BSHandleRefObject : public NiRefObject
{
public:
	void DecRefCount()
	{
		if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
			DeleteThis();
	}
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
	bool GetMount(class NiPointerActor& arMount) const;   // Actor::GetMount
	void SetMountDismount(bool abFlag);                                    // Actor::SetMountDismount
};

class NiPointerActor
{
public:
	NiPointerActor() : m_pObject(0) {}
	~NiPointerActor()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	Actor* operator->() const { return m_pObject; }

	Actor* m_pObject;
};

template <class T, class K>
class IHandlerFunctor
{
public:
	virtual ~IHandlerFunctor();
	virtual bool executeHandler(T& arObject, const K& arKey) = 0;
};

// src: RTTI (class name)
class MountDismountEndHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
	virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6dd50
bool MountDismountEndHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
	NiPointerActor spmount;
	if (arActor.GetMount(spmount)) {
		arActor.SetMountDismount(false);
		spmount->SetMountDismount(false);
	}
	return true;
}
}   // namespace ns_MountDismountEndHandler_executeHandler

// @f4 0x140f6eaf0
namespace ns_ReevaluateGraphStateHandler_executeHandler {
class BGSAction;
class BSStringPool;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

// AnimationSystemUtils::GetDefaultObjectForActionInstantInitializeToBaseState
BGSAction* AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        AP_QUEUED = 0,
        AP_SCRIPT = 1,
        AP_IMMEDIATE = 2
    };

    struct Data
    {
        Data() : fValue(0.0f) {}

        float fValue;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget,
                Data aData);

    char pad08[0x20];
};

struct BGSActionDataStrings
{
    BSFixedString strAnimEvent;        // 28
    BSFixedString strTargetAnimEvent;  // 30
};

class BGSActionData : public ActionInput, public BGSActionDataStrings
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget,
                  Data aData)
        : ActionInput(aePriority, apSource, apAction, apTarget, aData), uiFlags(0), pSequence(NULL), pSequenceData(NULL)
    {
    }
    virtual ~BGSActionData() {}

    uint32_t uiFlags;        // 38
    void* pSequence;         // 40
    void* pSequenceData;     // 48
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget,
                  Data aData)
        : BGSActionData(aePriority, apSource, apAction, apTarget, aData), uiResult(0), uiAnimFlags(0)
    {
    }
    virtual ~TESActionData() {}
    virtual bool DoIt();

    uint32_t uiResult;       // 50
    uint32_t pad54;          // 54
    uint32_t uiAnimFlags;    // 58
};

template <class Handler, class Parameter>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();

protected:
    virtual bool executeHandler(Handler& arHandler, const Parameter& arParameter) = 0;

    uint32_t uiRefCount;
};

class ReevaluateGraphStateHandler : public IHandlerFunctor<Actor, BSFixedString>
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6eaf0
bool ReevaluateGraphStateHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    TESActionData actionData(ActionInput::AP_IMMEDIATE, &arActor, AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState(), NULL, ActionInput::Data());
    return actionData.DoIt();
}
}   // namespace ns_ReevaluateGraphStateHandler_executeHandler

// @f4 0x140f6ef40
namespace ns_AttachReferenceHandler_executeHandler {
class Actor;
class BSFixedString;
class NiAVObject;
class TESObjectREFR;
class TESForm;
class BGSKeyword;
struct FormVirtuals { void* entries[51]; TESObjectREFR* (*asReference)(TESForm*); void* referenceEntries[88]; NiAVObject* (*get3D)(TESObjectREFR*); };
class TESForm { public: FormVirtuals* methods; };
class TESBoundObject : public TESForm {};
enum ENUM_FORM_ID { FormNone };
class TBO_InstanceData { public: virtual ~TBO_InstanceData(); long references; };
class BGSObjectInstance { TESForm* form; TBO_InstanceData* data; public: BGSObjectInstance(TESForm*,TBO_InstanceData*); ~BGSObjectInstance() { TBO_InstanceData* held=data; if(held && !_InterlockedDecrement(&held->references)) delete held; } };
class AIProcess { public: TESForm* GetCurrentRetrieveTarget() const; void SetCurrentRetrieveTarget(TESForm*,Actor*); };
class ExtraDataList { public: TBO_InstanceData* GetInstanceData() const; };
class TESObjectREFR : public TESForm { public:
    TESBoundObject* Base() const { return *reinterpret_cast<TESBoundObject*const*>(reinterpret_cast<const char*>(this)+0xe0); }
    ExtraDataList* Extras() const { return *reinterpret_cast<ExtraDataList*const*>(reinterpret_cast<const char*>(this)+0x100); }
    bool HasInventoryItem(const BGSObjectInstance&) const;
    bool ActivateRef(TESObjectREFR*,TESBoundObject*,int,bool,bool,bool);
};
class Actor : public TESObjectREFR { public: void QueueAttachDogObject(ENUM_FORM_ID,NiAVObject*,TESBoundObject*); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); virtual bool HasKeyword(BGSKeyword*,TBO_InstanceData*) const=0; };
class BGSKeywordForm { public: static BGSKeywordForm* GetFormAsKeywordForm(TESForm*); IKeywordFormBase* Keywords() { return reinterpret_cast<IKeywordFormBase*>(reinterpret_cast<char*>(this)+8); } };
namespace AttachReference { struct Event { Actor* actor; }; void SendEvent(Event&); }
extern BGSKeyword* DogmeatCanNotCarryKeyword_pForm;
extern TESObjectREFR* pPlayer_2;
extern int GetExtraDataStackCount(const void*);
class AttachReferenceHandler { protected: virtual bool executeHandler(Actor&,const BSFixedString&); };
// src: PC_PDB_2019 0x140f6ef40
bool AttachReferenceHandler::executeHandler(Actor& actor,const BSFixedString&) {
    AIProcess* process=*reinterpret_cast<AIProcess**>(reinterpret_cast<char*>(&actor)+0x300);
    if (process && process->GetCurrentRetrieveTarget()) {
        TESForm* target=process->GetCurrentRetrieveTarget();
        TESObjectREFR* ref=target->methods->asReference(target);
        if (ref) {
            BGSKeyword* keyword=DogmeatCanNotCarryKeyword_pForm;
            BGSKeywordForm* keywords=BGSKeywordForm::GetFormAsKeywordForm(ref->Base());
            BGSObjectInstance instance(ref,ref->Extras()->GetInstanceData());
            if (pPlayer_2->HasInventoryItem(instance)) { process->SetCurrentRetrieveTarget(0,&actor); return true; }
            if (keyword && keywords) {
                TBO_InstanceData* data=ref->Extras()->GetInstanceData();
                if (keywords->Keywords()->HasKeyword(keyword,data)) return true;
            }
            {
                NiAVObject* model=ref->methods->get3D(ref);
                int count=static_cast<short>(GetExtraDataStackCount(ref->Extras()));
                if (model) {
                    TESBoundObject* base=ref->Base();
                    actor.QueueAttachDogObject(static_cast<ENUM_FORM_ID>(reinterpret_cast<const unsigned char*>(base)[0x1a]),model,base);
                }
                ref->ActivateRef(&actor,0,count,false,false,false);
            }
            return true;
        }
    }
    AttachReference::Event event={&actor};
    AttachReference::SendEvent(event);
    return true;
}
}   // namespace ns_AttachReferenceHandler_executeHandler

// @f4 0x140f6f150
namespace ns_UseStimpakHandler_executeHandler {
// src: PC_PDB_2019 0x140f6f150
// Game/AI/Animation/AnimationEventHandlers.cpp

class TESForm;
class TBO_InstanceData;
class Actor;
class BSFixedString;
class BGSEquipSlot;

enum COMMAND_TYPE : int {
    COMMAND_TYPE_NONE = 0,
    COMMAND_TYPE_HEAL = 9,
};

class AIProcess {
public:
    COMMAND_TYPE QCommandType();
};

class PlayerCharacter {
public:
    Actor* GetActorDoingPlayerCommand();
    bool FinishCommandHealTarget();

    uint8_t unk00[0x300];
    AIProcess* pCurrentProcess;   // 0x300
};

// A pooled string entry: vtable at +0, intrusive refcount at +8.
struct BSStringPoolEntry {
    virtual void Release(int iFree) = 0;
    long uiRefCount;   // 0x08
};

class BSFixedString {
public:
    BSStringPoolEntry* pData;

    ~BSFixedString()
    {
        BSStringPoolEntry* const pEntry = pData;
        if (pEntry) {
            if (_InterlockedDecrement(&pEntry->uiRefCount) == 0)
                pEntry->Release(1);
        }
    }
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apInstanceData);

    TESForm* pForm;          // 0x00
    BSFixedString sName;     // 0x08
};

class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& aInstance,
        unsigned int auiSlot3, unsigned int auiSlot4, const BGSEquipSlot* apSlot,
        bool abArg6, bool abArg7, bool abArg8, bool abArg9, bool abArg10);
};

class PipboyManager {
public:
    uint8_t unk00[0x1b0];
    TESForm* pCurrentItem;   // 0x1b0
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern TESForm* StimpakObject_pForm;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_76;
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;

bool IsTrackedFormActiveForOwner(void* pOwner);

class UseStimpakHandler {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arEventName);
};

bool UseStimpakHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    if (&arActor == TESObjectREFR_pPlayerRefr) {
        AIProcess* const pProcess = pPlayer_2->pCurrentProcess;
        if (pProcess->QCommandType() == COMMAND_TYPE_HEAL) {
            if (pPlayer_2->GetActorDoingPlayerCommand())
                return pPlayer_2->FinishCommandHealTarget();
        }
    }

    if (IsTrackedFormActiveForOwner(&arActor)) {
        if (&arActor != TESObjectREFR_pPlayerRefr || BSTSingletonSDMBase_pinstanceS_76->pCurrentItem != StimpakObject_pForm) {
            BGSObjectInstance kInstance(StimpakObject_pForm, nullptr);
            BSTSingletonSDMBase_pinstanceS_71->EquipObject(&arActor, kInstance, 0, 1, nullptr,
                false, true, true, false, false);
        }
    }

    if (&arActor == TESObjectREFR_pPlayerRefr)
        BSTSingletonSDMBase_pinstanceS_76->pCurrentItem = nullptr;

    return true;
}
}   // namespace ns_UseStimpakHandler_executeHandler

// @f4 0x140f6f770
namespace ns_WeaponAttachHandler_executeHandler {
// src: PC_PDB_2019 0x140f6f770

class BSFixedString
{
public:
    uint32_t QLength() const;
    const char* QString() const;
};

class TESForm;
class TESObjectWEAP;

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);

    volatile long m_uiRefCount;
};

struct InstanceDataPtr
{
    TBO_InstanceData* pData;

    ~InstanceDataPtr()
    {
        TBO_InstanceData* p = pData;
        if (p && _InterlockedDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis(1);
    }
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    InstanceDataPtr spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData = 0)
        : BGSObjectInstance(reinterpret_cast<TESForm*>(apObject), apInstanceData)
    {
    }
};

struct BGSEquipIndex
{
    uint32_t uiIndex;

    BGSEquipIndex() : uiIndex(0) {}
    BGSEquipIndex(uint32_t auiIndex) : uiIndex(auiIndex) {}
};

class Actor
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arInstance) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

class TaskQueueInterface
{
public:
    void QueueAttachWeapon(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

class WeaponAttachHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

bool WeaponAttachHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex kEquipIndex;
    kEquipIndex = arPayload.QLength() == 0
        ? arActor.GetWeaponEquipIndex(static_cast<TESObjectWEAP*>(0))
        : BGSEquipIndex(static_cast<uint32_t>(atoi(arPayload.QString())));

    BGSObjectInstanceT<TESObjectWEAP> kWeapon(arActor.GetCurrentWeapon(kEquipIndex));
    if (kWeapon.pObject)
    {
        TaskQueueInterface_pInstance->QueueAttachWeapon(&arActor, kWeapon, kEquipIndex);
    }
    return true;
}
}   // namespace ns_WeaponAttachHandler_executeHandler

// @f4 0x140f71b00
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_GetRagdollPhysicsWorldFunctor {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t etMemContextS_2;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_operator_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS_2; etMemContextS_2 = value; }
    ~TagScope() { etMemContextS_2 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_GetRagdollPhysicsWorldFunctor(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_operator_call(context, &container->list.begin()[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_GetRagdollPhysicsWorldFunctor

// @f4 0x140f71da0
namespace ns_AIProcess_ForEachEquippedItem_lambda_75e11f0a {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class TESForm {public:virtual ~TESForm();void* SourceFiles;unsigned int formFlags,formID;unsigned short inGameFlags;unsigned char formType;};
class TESBoundObject:public TESForm {};
class TBO_InstanceData;
struct BGSObjectInstance {TESBoundObject* object;TBO_InstanceData* instanceData;};
class BGSEquipSlot;
struct BGSEquipIndex {unsigned int value;};
class EquippedItemData;
class EquippedWeaponData {
public:unsigned int AttackState()const{return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+56);}
};
template<class T>class NiPointer {public:T* object;};
class EquippedItem {public:BGSObjectInstance Item;const BGSEquipSlot* pEquipSlot;BGSEquipIndex EquipIndex;NiPointer<EquippedItemData> spData;};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}const T* operator->()const{return item;}
 bool operator!=(const T* end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
};
struct AttackStateResult {
 bool& found;
 BSContainer::ForEachResult operator()(const EquippedItemData* data)const {
  unsigned int state=reinterpret_cast<const EquippedWeaponData*>(data)->AttackState();
  found=found||(state>=1&&state<=6);
  return state!=0&&state>=15&&state<=17?BSContainer::Stop:BSContainer::Continue;
 }
};
struct EquippedAttackVisitor {
 AttackStateResult& result;
 BSContainer::ForEachResult operator()(const EquippedItem& item)const{return result(item.spData.object);}
};
class AIProcess {public:template<class F>BSContainer::ForEachResult ForEachEquippedItem(unsigned char,const F&)const;};
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess*);
const BSTArray<EquippedItem>* AIProcess_GetEquippedItemArray(const AIProcess*);
// src: PC_PDB_2019 0x140f71da0
// src: reasoned names for attack-state visitor captures
template<>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<EquippedAttackVisitor>(unsigned char aeFormType,const EquippedAttackVisitor& arFunctor)const {
 BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(this));
 const BSTArray<EquippedItem>* items=AIProcess_GetEquippedItemArray(this);
 BSContainer::ForEachResult result=BSContainer::Continue;
 if(items){
  BSTArrayConstIterator<EquippedItem> current=items->begin();const EquippedItem* end=items->end();
  for(;current!=end;++current){
   if(current->Item.object->formType==aeFormType){if(arFunctor(*current)==BSContainer::Stop){result=BSContainer::Stop;break;}}
  }
 }
 return result;
}

}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_75e11f0a

// @f4 0x140f72180
namespace ns_CombatEventSource_IsRegistered_CombatMotionStateChangeEvent {
// CombatEventSource_IsRegistered_CombatMotionStateChangeEvent: under the object's spin lock, looks up the entry for the key in CombatEventT_CombatMotionStateChangeEvent_uiEventID and, when there is
// one, returns what IsInArray_CombatController_2 says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t CombatEventT_CombatMotionStateChangeEvent_uiEventID;

bool IsInArray_CombatController_2(Value* value, Argument* argument);

struct LockedTable
{
    bool CombatEventSource_IsRegistered_CombatMotionStateChangeEvent(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool LockedTable::CombatEventSource_IsRegistered_CombatMotionStateChangeEvent(Argument* argument)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = CombatEventT_CombatMotionStateChangeEvent_uiEventID;
    Value* value;
    if (table.GetAt(key, value))
        result = IsInArray_CombatController_2(value, argument);
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatMotionStateChangeEvent

// @f4 0x140f72280
namespace ns_CombatEventSource_NotifyInternal_CombatMotionStateChangeEvent {
struct Callback;
struct CallbackTable;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatMotionStateChangeEvent(CallbackTable* table, Callback* callback);

extern uint32_t CombatEventT_CombatMotionStateChangeEvent_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct Callback {
    void* field_00;
    void* field_08;
    void (*function)(Callback* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct CallbackArray {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            Callback* heap;
            Callback buffer[16];
        };
    };

    CallbackArray() { BSTArrayBase_ctor(&base); }

    ~CallbackArray()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Callback* data() { return allocator.local ? allocator.buffer : allocator.heap; }

    Allocator allocator;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct TableEntry {
    uint32_t key;
    void* value;
    TableEntry* next;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    TableEntry* entry;
    bool found;
};

struct CallbackTable {
    uint8_t field_00[0xc];
    uint32_t capacity;
    uint8_t field_10[0x8];
    TableEntry* sentinel;
    uint8_t field_20[0x8];
    TableEntry* entries;
    BSSpinLock lock;
    uint32_t enabledMask;
    uint32_t stamp;

    TableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        TableEntry* result = NULL;
        if (entries) {
            TableEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource_NotifyInternal_CombatMotionStateChangeEvent(CallbackTable* table, void* argument)
{
    bool called = false;
    if ((table->enabledMask & (1 << CombatEventT_CombatMotionStateChangeEvent_uiEventID)) > 0) {
        ScopedLock guard(&table->lock);

        uint32_t key = CombatEventT_CombatMotionStateChangeEvent_uiEventID;
        uint32_t stamp = table->stamp;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);

        TableLookup found = table->find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray callbacks;
            BSTArray_CopyTo_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384(list, &callbacks);

            for (uint32_t i = 0; i < callbacks.base.size; ++i) {
                Callback* callback = &callbacks.data()[i];
                if (table->stamp == stamp || CombatEventSource_IsRegistered_CombatMotionStateChangeEvent(table, callback)) {
                    callback->function(callback, argument);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatMotionStateChangeEvent

// @f4 0x142ab3660
namespace ns_init_sDragonCrashEffectModel {
// src: PC_PDB_2019 0x142ab3660: sDragonCrashEffectModel. One definition, two functions: its dynamic initializer 0x142ab3660 and its atexit
// destructor 0x142be7d10.
SettingT<GameSettingCollection> sDragonCrashEffectModel("sDragonCrashEffectModel", "effects/dragoncrash/fxdragoncrashfurrow01.nif");
}   // namespace ns_init_sDragonCrashEffectModel

// @f4 0x142be7480
namespace ns_atexit_fKnockdownTargetMagnitude {
// src: PC_PDB_2019 0x142ab3570: fKnockdownTargetMagnitude. One definition, two functions: its dynamic initializer 0x142ab3570 and its atexit
// destructor 0x142be7480.
SettingT<INISettingCollection> fKnockdownTargetMagnitude("fKnockdownTargetMagnitude:Gameplay", 100.0f);
}   // namespace ns_atexit_fKnockdownTargetMagnitude

// @f4 0x142be7d10
namespace ns_atexit_sDragonCrashEffectModel {
// src: PC_PDB_2019 0x142ab3660: sDragonCrashEffectModel. One definition, two functions: its dynamic initializer 0x142ab3660 and its atexit
// destructor 0x142be7d10.
SettingT<GameSettingCollection> sDragonCrashEffectModel("sDragonCrashEffectModel", "effects/dragoncrash/fxdragoncrashfurrow01.nif");
}   // namespace ns_atexit_sDragonCrashEffectModel
