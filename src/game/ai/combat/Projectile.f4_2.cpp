// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"

// @f4 0x140fd0850
namespace ns_Projectile_DetermineMagicCaster {
class HandleManager;
class MagicCaster;
class MagicItem;

namespace MagicSystem
{
    // src: PC_PDB_2019 (MagicSystem::CastingSource)
    // which hand or source a spell is cast from; its values are not used here
    enum CastingSource
    {
    };
}
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    // src: PC_PDB_2019 0x140401f90 (slot 7c)
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8, the spell at 1c8, the casting source at 1d0)
class Projectile : public TESObjectREFR
{
public:
    MagicCaster* DetermineMagicCaster() const;

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
    uint64_t hSndHandle;                    // 1b0
    uint64_t hSndCountdown;                 // 1b8
    void* pExplosion;                       // 1c0
    MagicItem* pSpell;                      // 1c8
    MagicSystem::CastingSource eCastingSource;      // 1d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 0x140fd0850
MagicCaster* Projectile::DetermineMagicCaster() const
{
    // Only a projectile cast as a spell has a caster: the shooter's caster for the projectile's casting source.
    // Q14: the answer goes through a local set in the branch; returning it from inside the branch compiles to
    // different code (the saved register is stored at the top and the two empty exits share one block).
    MagicCaster* pCaster = 0;
    if (pSpell) {
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor compiles to different code. The handle is handed over as a copy from the getter; passing the
        // member itself also compiles to different code.
        BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
        if (spshooter)
            pCaster = spshooter->GetMagicCaster(eCastingSource);
    }
    return pCaster;
}
}   // namespace ns_Projectile_DetermineMagicCaster

// @f4 0x140fd08f0
namespace ns_Projectile_SetPosition {
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpBody;

struct hknpActivationBehavior
{
    enum Enum
    {
        MANUAL = 0,
        ACTIVATE = 1
    };
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld
{
public:
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior = hknpActivationBehavior::ACTIVATE);

    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
    hknpBodyId GetBodyId() const;
    hknpBSWorld* AccessWorld() const;   // AccessWorld
};

extern float fBS2HkScaleSC_Projectile;   // havok world scale

class Projectile
{
public:
    void SetPosition(const NiPoint3& arLoc);

    hkUint8 pad000[0x170];
    NiPointer<bhkNPCollisionObject> spCollisionObject;   // 170
};


__forceinline void NiPoint3ToHkVector4(const NiPoint3& arPoint, hkVector4f& arVector)
{
    arVector(0) = fBS2HkScaleSC_Projectile * arPoint.x;
    arVector(1) = fBS2HkScaleSC_Projectile * arPoint.y;
    arVector(2) = fBS2HkScaleSC_Projectile * arPoint.z;
    arVector(3) = 0.0f;
}

__forceinline hkVector4f NiPoint3ToHkVector4(const NiPoint3& arPoint)
{
    hkVector4f kVector;
    kVector(0) = fBS2HkScaleSC_Projectile * arPoint.x;
    kVector(1) = fBS2HkScaleSC_Projectile * arPoint.y;
    kVector(2) = fBS2HkScaleSC_Projectile * arPoint.z;
    kVector(3) = 0.0f;
    return kVector;
}

// src: PC_PDB_2019 0x140fd08f0
void Projectile::SetPosition(const NiPoint3& arLoc)
{
    if (spCollisionObject && spCollisionObject->GetBody())
    {
        hkVector4f transl;
        transl(0) = fBS2HkScaleSC_Projectile * arLoc.x;
        transl(1) = fBS2HkScaleSC_Projectile * arLoc.y;
        transl(2) = fBS2HkScaleSC_Projectile * arLoc.z;
        transl(3) = 0.0f;
        bhkWorldLock lock(spCollisionObject->AccessWorld(), bhkWorldLock::kWrite);
        spCollisionObject->AccessWorld()->setBodyPosition(spCollisionObject->GetBodyId(), transl);
    }
}
}   // namespace ns_Projectile_SetPosition

// @f4 0x140fd0e20
namespace ns_Projectile_GetFireNode {
class HandleManager;
class MagicItem;
class NiAVObject;
class TESObjectCELL;

namespace MagicSystem
{
    // src: PC_PDB_2019 (MagicSystem::CastingSource)
    // which hand or source a spell is cast from; its values are not used here
    enum CastingSource
    {
    };
}

// src: RTTI (MagicCaster)
// src: reasoned name (the node a caster's spells leave from, in virtual slot 0f; none of the other slots is used
// here, each carries its slot number)
class MagicCaster
{
public:
    virtual ~MagicCaster();                 // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e();
    virtual NiAVObject* GetMagicNode();     // 0f
};

// src: PC_PDB_2019 (BGSEquipIndex, a 4-byte index of an equipped item)
class BGSEquipIndex
{
public:
    uint32_t iIndex;
};

// src: PC_PDB_2019 (TESObjectWEAP)
class TESObjectWEAP
{
public:
    // src: PC_PDB_2019 0x14034cf40
    NiAVObject* GetFireNode(NiAVObject* apRoot, NiAVObject* apWeaponRoot, bool abFirstPerson) const;
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>: the object, then its instance data)
struct BGSObjectInstanceWEAP
{
    TESObjectWEAP* pObject;
    void* spInstanceData;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;
    virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8, the spell at 1c8, the casting source at 1d0)
class Projectile : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140fd0850
    MagicCaster* DetermineMagicCaster() const;
    NiAVObject* GetFireNode() const;

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
    uint64_t hSndHandle;                    // 1b0
    uint64_t hSndCountdown;                 // 1b8
    void* pExplosion;                       // 1c0
    MagicItem* pSpell;                      // 1c8
    MagicSystem::CastingSource eCastingSource;      // 1d0
    void* pAVEffect;                        // 1d8
    void* spProjectileDBFiles;              // 1e0
    void* hMuzzleFlashDBHandle;             // 1e8
    void* spMuzzleFlashArt;                 // 1f0
    void* pParticles;                       // 1f8
    uint32_t eTargetLimb;                   // 200
    void* spTargetLimbObj;                  // 208
    NiAVObject* pClonePoolKey;              // 210
    float fPower;                           // 218
    float fSpeedMult;                       // 21c
    float fRange;                           // 220
    float fAge;                             // 224
    float fDamage;                          // 228
    float fAlpha;                           // 22c
    float fExplosionTimer;                  // 230
    float fBlinkTimer;                      // 234
    BGSObjectInstanceWEAP WeaponSource;     // 238
    void* pAmmoSource;                      // 248
    BGSEquipIndex EquipIndex;               // 250
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d979b0
    NiAVObject* GetFireNode(BGSEquipIndex aEquipIndex) const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 0x140fd0e20
NiAVObject* Projectile::GetFireNode() const
{
    // A projectile cast as a spell leaves from the magic node of its caster.
    MagicCaster* pCaster = DetermineMagicCaster();
    NiAVObject* pFireNode = pCaster ? pCaster->GetMagicNode() : 0;
    // Q14: the caster is tested again with the node; testing the node alone compiles to different code (the
    // node is known to be null below, so its register and the separate early exit are dropped).
    if (pCaster && pFireNode)
        return pFireNode;

    // Otherwise the shooter decides: an actor fires from its equipped item, any other reference from the fire
    // node of the projectile's weapon on its 3D.
    // Q14: the holder lives in a block of its own that returns its own result; one result variable for the
    // whole function, or the holder in the function scope, compiles to different code (the result and the
    // zero trade registers and the exit without a shooter shares the last epilogue).
    {
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder
        // with a destructor compiles to different code. The handle is handed over as a copy from the getter.
        BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
        if (spshooter) {
            NiAVObject* pNode = 0;
            Actor* pActor = spshooter->formType == 0x41 ? static_cast<Actor*>(spshooter.m_pObject) : 0;
            if (pActor) {
                pNode = pActor->GetFireNode(EquipIndex);
            } else {
                TESObjectWEAP* pWeapon = WeaponSource.pObject;
                if (pWeapon)
                    pNode = pWeapon->GetFireNode(spshooter->Get3D(), 0, true);
            }
            return pNode;
        }
    }
    return pFireNode;
}
}   // namespace ns_Projectile_GetFireNode

// @f4 0x140fd0f10
namespace ns_Projectile_GetFireNodePos {
class HandleManager;
class TESObjectCELL;

// src: PC_PDB_2019 (NiPoint3: x, y, z)
class NiPoint3
{
public:
    // Q14: the assignment and the sum are written out member by member; with the implicit assignment the node's
    // position is copied through a different register and the function is 2 bytes shorter, and with the three
    // sums written in the body the first addition takes its operands the other way round.
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: RTTI (NiRefObject)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    // src: reasoned name (drops one reference and deletes the object with the last one)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: modding-community layout (NiTransform: a rotation of three 16-byte rows, the translation, the scale)
class NiTransform
{
public:
    float m_Rotate[12];         // 00
    NiPoint3 m_Translate;       // 30
    float m_fScale;             // 3c
};

// src: RTTI (NiAVObject)
// src: modding-community layout (parent at 10, local transform at 30, world transform at 70)
class NiAVObject : public NiRefObject
{
public:
    void* m_pParent;            // 10
    void* m_spCollisionObject;  // 18
    void* m_pBound;             // 20
    void* m_pUserData;          // 28
    NiTransform m_kLocal;       // 30
    NiTransform m_kWorld;       // 70
};

// src: reasoned name (holds one counted reference to a scene object and drops it when it goes out of scope)
class NiAVObjectRef
{
public:
    explicit NiAVObjectRef(NiAVObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiAVObjectRef()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator NiAVObject*() const { return m_pObject; }
    NiAVObject* operator->() const { return m_pObject; }

private:
    NiAVObjectRef(const NiAVObjectRef&);
    NiAVObjectRef& operator=(const NiAVObjectRef&);

    NiAVObject* m_pObject;
};


// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;
    virtual void Virtual8d();
    // src: reasoned name (slot 8e answers a yes/no question about the reference; nothing bound to the slot names
    // it, and the player's position is added to the fire node only when it says no)
    virtual bool Virtual8e() const;
    virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float angleW;                           // cc
    NiPoint3 location;                      // d0
    float locationW;                        // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (PlayerCharacter: its TESObjectREFR base is at 0)
class PlayerCharacter : public TESObjectREFR
{
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8)
class Projectile : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140fd0e20
    NiAVObject* GetFireNode() const;
    bool GetFireNodePos(NiPoint3& arPos) const;

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
};


// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: modding-community layout (the player as a reference, the player character)
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140fd0f10
bool Projectile::GetFireNodePos(NiPoint3& arPos) const
{
    // The position starts at the world position of the projectile's fire node, held for the whole function.
    // Q14: the node is kept in a named pointer and the test is made on it, not on the holder; testing the holder
    // (or building the holder straight from the call) makes the projectile and the node trade registers and the
    // node is read again for each member of the copy.
    NiAVObject* pFireNode = GetFireNode();
    NiAVObjectRef spfirenode(pFireNode);
    if (pFireNode)
        arPos = spfirenode->m_kWorld.m_Translate;

    // When the player fired it and slot 8e says no, the player's own position is added.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
    // destructor compiles to different code. The handle is handed over as a copy from the getter.
    BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
    if (spshooter && spshooter == TESObjectREFR_pPlayerRefr && !pPlayer_2->Virtual8e())
        arPos += spshooter->location;

    return spfirenode != 0;
}
}   // namespace ns_Projectile_GetFireNodePos

// @f4 0x140fd2080
namespace ns_Projectile_FreeCachedCollisionShapes {
// src: PC_PDB_2019 0x140fd2080

struct Ref {
    virtual void Delete(unsigned);
    virtual void slot1();
    virtual void slot2();
    virtual void Release() throw();
    union {
        long refs;
        struct {
            unsigned short count;
            unsigned short flags;
        };
    };
    void Drop() {
        if (flags) {
            long old, next;
            do {
                old = refs;
                next = (old & 0xffff0000) | ((old - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&refs, next, old) != old);
            if ((unsigned short)next == 0)
                Release();
        }
    }
};

inline void Reset(Ref*& ptr) {
    if (ptr)
        ptr->Drop();
    ptr = 0;
}

extern __declspec(thread) int etMemContextS_2;
extern Ref* Projectile_spPreCachedShape1S;
extern Ref* Projectile_spPreCachedShape2S;
extern Ref* Projectile_spPreCachedShape3S;
extern Ref* Projectile_spAtLargeCachedShapeS;

class Projectile {
public:
    static void FreeCachedCollisionShapes();
};

void Projectile::FreeCachedCollisionShapes() {
    struct ScopedCtx {
        int prev;
        ScopedCtx(int v) : prev(etMemContextS_2) { etMemContextS_2 = v; }
        ~ScopedCtx() { etMemContextS_2 = prev; }
    } ctx(0x37);
    Reset(Projectile_spPreCachedShape1S);
    Reset(Projectile_spPreCachedShape2S);
    Reset(Projectile_spPreCachedShape3S);
    Reset(Projectile_spAtLargeCachedShapeS);
}
}   // namespace ns_Projectile_FreeCachedCollisionShapes

// @f4 0x140fd22b0
namespace ns_Projectile_GetCollisionGroup {
class NiAVObject;
class bhkNPCollisionObject;

class CFilter {
public:
    uint16_t flagsAndLayer;
    uint16_t systemGroup;

    CFilter() : flagsAndLayer(0), systemGroup(0) {}
    uint16_t GetSystemGroup() const { return systemGroup; }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESForm {
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t cFormType;
    uint8_t pad1B[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0A();
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1A();
    virtual void VSlot1B();
    virtual void VSlot1C();
    virtual void VSlot1D();
    virtual void VSlot1E();
    virtual void VSlot1F();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot2A();
    virtual void VSlot2B();
    virtual void VSlot2C();
    virtual void VSlot2D();
    virtual void VSlot2E();
    virtual void VSlot2F();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot3A();
    virtual void VSlot3B();
    virtual void VSlot3C();
    virtual void VSlot3D();
    virtual void VSlot3E();
    virtual void VSlot3F();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot4A();
    virtual void VSlot4B();
    virtual void VSlot4C();
    virtual void VSlot4D();
    virtual void VSlot4E();
    virtual void VSlot4F();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot5A();
    virtual void VSlot5B();
    virtual void VSlot5C();
    virtual void VSlot5D();
    virtual void VSlot5E();
    virtual void VSlot5F();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot6A();
    virtual void VSlot6B();
    virtual void VSlot6C();
    virtual void VSlot6D();
    virtual void VSlot6E();
    virtual void VSlot6F();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual void VSlot76();
    virtual void VSlot77();
    virtual void VSlot78();
    virtual void VSlot79();
    virtual void VSlot7A();
    virtual void VSlot7B();
    virtual void VSlot7C();
    virtual void VSlot7D();
    virtual void VSlot7E();
    virtual void VSlot7F();
    virtual void VSlot80();
    virtual void VSlot81();
    virtual void VSlot82();
    virtual void VSlot83();
    virtual void VSlot84();
    virtual void VSlot85();
    virtual void VSlot86();
    virtual void VSlot87();
    virtual void VSlot88();
    virtual void VSlot89();
    virtual void VSlot8A();
    virtual void VSlot8B();
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR {
public:
    bool IsOnMount() const;
    CFilter GetCollisionFilter() const;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

namespace bhkUtilFunctions {
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

struct bhkCollisionFilter {
    uint32_t pad00[7];
    uint32_t uiNextSystemGroup;

    uint32_t GetNewSystemGroup() {
        uiNextSystemGroup = (uiNextSystemGroup + 1) & 0xFFFF;
        if (uiNextSystemGroup == 0) {
            uiNextSystemGroup = 10;
        }
        return uiNextSystemGroup;
    }
};

extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_53;

struct SmartPtr {
    TESObjectREFR* pObject;

    SmartPtr() : pObject(nullptr) {}
    ~SmartPtr() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
};

extern TESObjectREFR* g_handleLookupTable[];
extern uint32_t g_handleAgeTable[];
extern volatile long g_handleSpinLock;
extern void HandleManagerLock();
extern void HandleManagerUnlock();
extern void HandleManagerYield(uint32_t uiSpin);

inline bool ResolveHandle(const unsigned int* apHandle, SmartPtr& arOut) {
    if (!apHandle) {
        return false;
    }
    unsigned int h = *apHandle;
    if (h == 0) {
        if (arOut.pObject) {
            arOut.pObject->DecRefCount();
            arOut.pObject = nullptr;
        }
        return false;
    }
    uint32_t uiSpins = 0;
    while (_InterlockedCompareExchange(&g_handleSpinLock, 1, 0) != 0) {
        HandleManagerYield(++uiSpins);
    }
    HandleManagerLock();
    uint32_t uiIndex = h & 0x1FFFFF;
    uint32_t uiAge = (h >> 21) & 0x1F;
    TESObjectREFR* pFound = nullptr;
    if (g_handleAgeTable[uiIndex] == uiAge) {
        TESObjectREFR* pCandidate = g_handleLookupTable[uiIndex];
        if (pCandidate && (pCandidate->uiRefCount & 0x3FF) != 0) {
            _InterlockedIncrement(&pCandidate->uiRefCount);
            pFound = pCandidate;
        }
    }
    HandleManagerUnlock();
    _InterlockedExchange(&g_handleSpinLock, 0);
    if (pFound != arOut.pObject) {
        TESObjectREFR* pOld = arOut.pObject;
        arOut.pObject = pFound;
        if (pOld) {
            pOld->DecRefCount();
        }
    } else if (pFound) {
        pFound->DecRefCount();
    }
    return arOut.pObject != nullptr;
}

class Projectile {
public:
    virtual ~Projectile();
    uint64_t unk08[52];
    uint32_t hShooter;

    // src: PC_PDB_2019 0x140fd22b0
    virtual unsigned int GetCollisionGroup() const;
};

unsigned int Projectile::GetCollisionGroup() const {
    uint32_t uiGroup = 0;
    SmartPtr spshooter;
    uint32_t handle = hShooter;
    ResolveHandle(&handle, spshooter);

    TESObjectREFR* pShooter = spshooter.pObject;
    if (pShooter) {
        NiAVObject* p3D = pShooter->Get3D();
        Actor* pActor = (pShooter->cFormType == 0x41) ? static_cast<Actor*>(pShooter) : nullptr;
        if (pActor && !pActor->IsOnMount()) {
            uiGroup = static_cast<Actor*>(pShooter)->GetCollisionFilter().GetSystemGroup();
        } else if (p3D) {
            bhkNPCollisionObject* pCol = bhkUtilFunctions::FindFirstCollisionObject(p3D);
            if (pCol) {
                uiGroup = pCol->GetCollisionFilterInfo().GetSystemGroup();
            }
        }
    }

    if (uiGroup == 0) {
        uiGroup = BSTSingletonSDMBase_pinstanceS_53->GetNewSystemGroup();
    }

    return uiGroup;
}
}   // namespace ns_Projectile_GetCollisionGroup

// @f4 0x140fd2690
#pragma push_macro("REFR_VIRTUAL_1")
#pragma push_macro("REFR_VIRTUAL_10")
namespace ns_Projectile_Move_NiPoint3_NiPoint3 {
// Havok Physics (hknp) types used by the projectile sweep (hknpAllHitsCollector's out-of-line destructor is
// 0x140065550, its reset 0x140069620).
class hknpCollisionFilter;
class hknpShape;

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkUint32 m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint64 m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpAllHitsCollector() { reset(); }
    __forceinline virtual ~hknpAllHitsCollector() { reset(); }

    virtual void reset()
    {
        m_hits.clear();
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const { return m_hits.getSize() != 0; }
    virtual int getNumHits() const { return m_hits.getSize(); }
    virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }

    void sortHits();

    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpBody
{
public:
    const hkTransformf& getTransform() const { return m_transform; }

    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_aabb[0x10];
    hkUint32 m_id;
    hkUint32 m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkUint16 m_radiusOfComInWorld;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkInt16 m_motionToBodyRotation[4];
    hkUint64 m_userData;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    void setEndPoints(hkVector4fParameter start, hkVector4fParameter end)
    {
        hkVector4f direction;
        direction.setSub(end, start);
        hkVector4f dir;
        dir.setXYZ_W(direction, hkVector4f::getConstant<HK_QUADREAL_1>());
        dir.zeroIfTrue(dir.equalZero());
        m_direction = dir;
        hkVector4f invDir;
        invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        invDir.setInt24W(dir.greaterEqualZero().getMask(hkVector4ComparisonMask::MASK_XYZ));
        m_invDirection = invDir;
        m_origin = start;
    }

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hknpShapeCastQuery(const hknpBody& body, hkVector4fParameter target)
    {
        m_filterData.m_materialId = body.m_materialId;
        m_filterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_filterData.m_userData = body.m_userData;
        m_shape = body.m_shape;
        m_body = &body;
        m_accuracy = 0.001f;
        m_startTolerance = 0.0f;
        m_hitTolerance = 0.0f;
        m_ray.setEndPoints(body.getTransform().getTranslation(), target);
    }

    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint8 m_state[0x10];
};

// Holds read access to a world's thread-safety check for the lifetime of the scope.
struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpModifierManager
{
public:
    hkUint8 m_modifiers[0x5e8];
    hknpCollisionFilter* m_collisionFilter;
};

class hknpWorld
{
public:
    __forceinline hknpCollisionFilter* getCollisionFilter() const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }

    void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startPointCollector) const;

    hkUint8 m_header[0x150];
    hknpModifierManager* m_modifierManager;
    hkUint8 m_data[0x538];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// Bethesda's Havok wrappers.
class bhkWorld
{
public:
    hkUint8 m_object[0x60];
    hknpWorld* pWorld;
};

class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

class hknpAllHitsCollector;

#define REFR_VIRTUAL_1(n) virtual void VirtualSlot##n();
#define REFR_VIRTUAL_10(n) REFR_VIRTUAL_1(n##0) REFR_VIRTUAL_1(n##1) REFR_VIRTUAL_1(n##2) REFR_VIRTUAL_1(n##3) REFR_VIRTUAL_1(n##4) REFR_VIRTUAL_1(n##5) REFR_VIRTUAL_1(n##6) REFR_VIRTUAL_1(n##7) REFR_VIRTUAL_1(n##8) REFR_VIRTUAL_1(n##9)

// TESObjectREFR: the vftable of its TESForm base (slots 0-197 are not named here) and the parent cell.
class TESObjectREFR
{
public:
    REFR_VIRTUAL_10(00) REFR_VIRTUAL_10(01) REFR_VIRTUAL_10(02) REFR_VIRTUAL_10(03) REFR_VIRTUAL_10(04)
    REFR_VIRTUAL_10(05) REFR_VIRTUAL_10(06) REFR_VIRTUAL_10(07) REFR_VIRTUAL_10(08) REFR_VIRTUAL_10(09)
    REFR_VIRTUAL_10(10) REFR_VIRTUAL_10(11) REFR_VIRTUAL_10(12) REFR_VIRTUAL_10(13) REFR_VIRTUAL_10(14)
    REFR_VIRTUAL_10(15) REFR_VIRTUAL_10(16) REFR_VIRTUAL_10(17) REFR_VIRTUAL_10(18)
    REFR_VIRTUAL_1(190) REFR_VIRTUAL_1(191) REFR_VIRTUAL_1(192) REFR_VIRTUAL_1(193)
    REFR_VIRTUAL_1(194) REFR_VIRTUAL_1(195) REFR_VIRTUAL_1(196) REFR_VIRTUAL_1(197)

    void SetLocationOnReference(const NiPoint3& arPos);

    hkUint8 pFormData[0xb0];
    TESObjectCELL* pParentCell;
    hkUint8 kData[0xb0];
};

class Projectile : public TESObjectREFR
{
public:
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    REFR_VIRTUAL_10(20) REFR_VIRTUAL_10(21)
    REFR_VIRTUAL_1(220) REFR_VIRTUAL_1(221) REFR_VIRTUAL_1(222) REFR_VIRTUAL_1(223) REFR_VIRTUAL_1(224)
    REFR_VIRTUAL_1(225) REFR_VIRTUAL_1(226) REFR_VIRTUAL_1(227) REFR_VIRTUAL_1(228)

    void Move(const NiPoint3& arFrom, const NiPoint3& arTo);
    void SetPosition(const NiPoint3& arPos);
    void Kill();

protected:
    virtual bool HandleHits(const hknpAllHitsCollector& arCollector, const NiPoint3& arFrom, const NiPoint3& arTo);

public:
    NiPointer<bhkNPCollisionObject> spCollisionObject;
    void* spDroppedRefr;
    NiPoint3 MovementDirection;
    NiPoint3 Velocity;
    hkUint8 kProjectileData[0xbc];
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
};

float NiPoint3_UnitizeGetLength(NiPoint3* apVector);

extern const float fBS2HkScaleSC_Projectile;
extern const __m128 vHk2BSScaleSC_Projectile;
extern NiPoint3 LoadedAreaBound_MaxExtent;
extern NiPoint3 LoadedAreaBound_MinExtent;

// src: PC_PDB_2019 0x140fd2690
void Projectile::Move(const NiPoint3& arFrom, const NiPoint3& arTo)
{
    hknpAllHitsCollector col;
    if (spCollisionObject)
    {
        SetPosition(arFrom);
        if (pParentCell)
        {
            bhkWorld* pWorld = pParentCell->GetbhkWorld();
            if (pWorld)
            {
                hkRotationf rot;
                rot.setIdentity();
                hkVector4f toHk;
                toHk(0) = arTo.x * fBS2HkScaleSC_Projectile;
                toHk(1) = arTo.y * fBS2HkScaleSC_Projectile;
                toHk(2) = arTo.z * fBS2HkScaleSC_Projectile;
                toHk(3) = 0.0f;
                const hknpBody* pBody = spCollisionObject->GetBody();
                hknpShapeCastQuery query(*pBody, toHk);
                query.m_filter = pWorld->pWorld->getCollisionFilter();
                pWorld->pWorld->castShape(query, rot, &col, 0);
            }
        }
    }

    NiPoint3 kDirection;
    kDirection.x = arTo.x - arFrom.x;
    kDirection.y = arTo.y - arFrom.y;
    kDirection.z = arTo.z - arFrom.z;
    MovementDirection = kDirection;
    fMovementDelta = NiPoint3_UnitizeGetLength(&MovementDirection);
    fDistanceMoved += fMovementDelta;

    if (col.hasHit())
    {
        col.sortHits();
        if (!HandleHits(col, arFrom, arTo))
        {
            return;
        }
    }

    if (IsMissileProjectile() || IsGrenadeProjectile())
    {
        if (LoadedAreaBound_MaxExtent.x > LoadedAreaBound_MinExtent.x)
        {
            if (!(arTo.x <= LoadedAreaBound_MaxExtent.x && arTo.y <= LoadedAreaBound_MaxExtent.y && arTo.z <= LoadedAreaBound_MaxExtent.z &&
                  !(arTo.x < LoadedAreaBound_MinExtent.x) && !(arTo.y < LoadedAreaBound_MinExtent.y) && !(arTo.z < LoadedAreaBound_MinExtent.z)))
            {
                Kill();
                return;
            }
        }
    }

    SetPosition(arTo);
    {
        hkVector4f ptpos;
        if (spCollisionObject && spCollisionObject->GetBody())
        {
            ptpos.m_quad = _mm_mul_ps(spCollisionObject->GetBody()->getTransform().getTranslation().m_quad, vHk2BSScaleSC_Projectile);
        }
        SetLocationOnReference(reinterpret_cast<const NiPoint3&>(ptpos));
    }
}
}   // namespace ns_Projectile_Move_NiPoint3_NiPoint3
#pragma pop_macro("REFR_VIRTUAL_1")
#pragma pop_macro("REFR_VIRTUAL_10")

// @f4 0x140fd2b20
namespace ns_Projectile_AimProjectile {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
};
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &p) {
    Set(p.x, p.y, p.z, p.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 entry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
};
class NiAVObject {
public:
  char objectData[0x30];
  NiTransform local;
};
class Actor;
class Projectile;
class PlayerCharacter;
class Actor {
public:
  struct Methods {
    void *preceding[199];
    float (*heading)(Actor *);
  };
  Methods *methods;
};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *pPlayer_2;
extern unsigned hPlayer_2;
struct Camera {
  char state[64];
  int mode;
};
extern Camera *BSTSingletonSDMBase_pinstanceS_57;
extern __declspec(thread) unsigned etMemContextS_2;
struct HeapScope {
  unsigned previous;
  HeapScope() : previous(etMemContextS_2) { etMemContextS_2 = 106; }
  ~HeapScope() { etMemContextS_2 = previous; }
};
extern NiAVObject *Projectile_GetFireNode(const Projectile *);
extern float Actor_GetLooking(const Actor *);
extern bool Actor_IsOnMount(const Actor *);
extern float Actor_GetAimHeading(const Actor *);
extern void PlayerCharacter_ApplyAutoAimActor(PlayerCharacter *, Projectile *, NiAVObject *,
                          float &, float &, NiPoint3 *, float, float);
extern void NiMatrix3_FromEulerAnglesZXY(NiMatrix3 *, float, float, float);
class Projectile {
public:
  struct Methods {
    void *preceding[140];
    NiAVObject *(*get3D)(Projectile *);
  };
  Methods *methods;
  char reference[184];
  NiPoint3 angle;
  float angleAlign;
  NiPoint3 position;
  char runtime[204];
  unsigned hShooter;
  char motion[180];
  unsigned __int64 uiFlags;
  bool flag(unsigned __int64 n) const {
    return static_cast<unsigned char>(uiFlags >> n) & 1;
  }
  void AimProjectile();
};
// src: PC_PDB_2019 0x140fd2b20
void Projectile::AimProjectile() {
  HeapScope scope;
  if (flag(2) && !flag(3) && BSTSingletonSDMBase_pinstanceS_57->mode != 1 && !flag(17))
    return;
  NiAVObject *fire = Projectile_GetFireNode(this);
  if (fire) {
    if (flag(21) && hShooter == hPlayer_2) {
      float looking = Actor_GetLooking(pPlayer_2);
      float heading = Actor_IsOnMount(pPlayer_2)
                          ? Actor_GetAimHeading(pPlayer_2)
                          : pPlayer_2->methods->heading(pPlayer_2);
      PlayerCharacter_ApplyAutoAimActor(pPlayer_2, this, fire, angle.z, angle.x, &position,
                    heading, looking);
    }
    if (!flag(17)) {
      NiAVObject *obj = methods->get3D(this);
      if (obj) {
        obj->local.translate = position;
        NiMatrix3 rot;
        NiMatrix3_FromEulerAnglesZXY(&rot, angle.z, angle.x, angle.y);
        obj->local.rotate = rot;
      }
    }
  }
}
}   // namespace ns_Projectile_AimProjectile
