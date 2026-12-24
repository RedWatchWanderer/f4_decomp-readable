// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <float.h>
#include "MemoryManager.h"
#include <new>
#include "Actor.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"

// @f4 0x140fc8800
namespace ns_Projectile_ImpactData_FinishLoadGame {
class NiAVObject;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() { if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0) DeleteThis(); }
};

class TESObjectREFR
{
public:
    virtual void Vf000();
    virtual void Vf001();
    virtual void Vf002();
    virtual void Vf003();
    virtual void Vf004();
    virtual void Vf005();
    virtual void Vf006();
    virtual void Vf007();
    virtual void Vf008();
    virtual void Vf009();
    virtual void Vf010();
    virtual void Vf011();
    virtual void Vf012();
    virtual void Vf013();
    virtual void Vf014();
    virtual void Vf015();
    virtual void Vf016();
    virtual void Vf017();
    virtual void Vf018();
    virtual void Vf019();
    virtual void Vf020();
    virtual void Vf021();
    virtual void Vf022();
    virtual void Vf023();
    virtual void Vf024();
    virtual void Vf025();
    virtual void Vf026();
    virtual void Vf027();
    virtual void Vf028();
    virtual void Vf029();
    virtual void Vf030();
    virtual void Vf031();
    virtual void Vf032();
    virtual void Vf033();
    virtual void Vf034();
    virtual void Vf035();
    virtual void Vf036();
    virtual void Vf037();
    virtual void Vf038();
    virtual void Vf039();
    virtual void Vf040();
    virtual void Vf041();
    virtual void Vf042();
    virtual void Vf043();
    virtual void Vf044();
    virtual void Vf045();
    virtual void Vf046();
    virtual void Vf047();
    virtual void Vf048();
    virtual void Vf049();
    virtual void Vf050();
    virtual void Vf051();
    virtual void Vf052();
    virtual void Vf053();
    virtual void Vf054();
    virtual void Vf055();
    virtual void Vf056();
    virtual void Vf057();
    virtual const char* GetFormEditorID() const;
    virtual void Vf059();
    virtual void Vf060();
    virtual void Vf061();
    virtual void Vf062();
    virtual void Vf063();
    virtual void Vf064();
    virtual void Vf065();
    virtual void Vf066();
    virtual void Vf067();
    virtual void Vf068();
    virtual void Vf069();
    virtual void Vf070();
    virtual void Vf071();
    virtual void Vf072();
    virtual void Vf073();
    virtual void Vf074();
    virtual void Vf075();
    virtual void Vf076();
    virtual void Vf077();
    virtual void Vf078();
    virtual void Vf079();
    virtual void Vf080();
    virtual void Vf081();
    virtual void Vf082();
    virtual void Vf083();
    virtual void Vf084();
    virtual void Vf085();
    virtual void Vf086();
    virtual void Vf087();
    virtual void Vf088();
    virtual void Vf089();
    virtual void Vf090();
    virtual void Vf091();
    virtual void Vf092();
    virtual void Vf093();
    virtual void Vf094();
    virtual void Vf095();
    virtual void Vf096();
    virtual void Vf097();
    virtual void Vf098();
    virtual void Vf099();
    virtual void Vf100();
    virtual void Vf101();
    virtual void Vf102();
    virtual void Vf103();
    virtual void Vf104();
    virtual void Vf105();
    virtual void Vf106();
    virtual void Vf107();
    virtual void Vf108();
    virtual void Vf109();
    virtual void Vf110();
    virtual void Vf111();
    virtual void Vf112();
    virtual void Vf113();
    virtual void Vf114();
    virtual void Vf115();
    virtual void Vf116();
    virtual void Vf117();
    virtual void Vf118();
    virtual void Vf119();
    virtual void Vf120();
    virtual void Vf121();
    virtual void Vf122();
    virtual void Vf123();
    virtual void Vf124();
    virtual void Vf125();
    virtual void Vf126();
    virtual void Vf127();
    virtual void Vf128();
    virtual void Vf129();
    virtual void Vf130();
    virtual void Vf131();
    virtual void Vf132();
    virtual void Vf133();
    virtual void Vf134();
    virtual void Vf135();
    virtual void Vf136();
    virtual void Vf137();
    virtual void Vf138();
    virtual void Vf139();
    virtual NiAVObject* GetCurrent3D() const;
    uint8_t pad08[0xc];
    uint32_t formID;
    uint8_t pad18[0x8];
    BSHandleRefObject kHandle;
    void IncRefCount() { kHandle.IncRefCount(); }
    void DecRefCount() { kHandle.DecRefCount(); }
};

class bhkNPCollisionObject : public NiRefObject {};
class NiNode : public NiRefObject {};
class BGSMaterialType;
class BGSLoadFormBuffer;

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& o)
    {
        T* pOld = m_pObject;
        if (pOld != o.m_pObject)
        {
            T* pNew = o.m_pObject;
            if (pNew) pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle { public: uint32_t iHandle; };
template <class T, class U> class BSPointerHandle { public: U hHandle; };
class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& ahHandle, NiPointer<T>& aspSmartPointerOut);
};

struct bhkCollisionQueryResultHandle { uint64_t h; };

struct TraverseLambda
{
    void* pThis;
    short* pCount;
    NiPointer<bhkNPCollisionObject>* pFound;
};
void BSVisit_TraverseScenegraphNPCollision_lambda_198dabe5(NiAVObject* apObj, TraverseLambda& arFunctor);
void SaveGameWarning(const char* apFormat, ...);
extern const char string_862[];

class Projectile
{
public:
    class ImpactData
    {
    public:
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        bhkCollisionQueryResultHandle hImpactDecalQuery;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hCollidee;
        uint32_t pad24;
        NiPointer<bhkNPCollisionObject> spColObj;
        BGSMaterialType* pMaterialType;
        int eDamageLimb;
        int eCollisionLayer;
        NiPointer<NiNode> spClosestBone;
        int eResultOverride;
        float fDecalSize;
        unsigned int iCollisionShapeKey;
        short sTargetWorldObjectCount;
        short sTargetWorldObjectIndex;
        bool bProcessed;
        bool bSpellCast;
        bool bEffectSpawned;
        bool bBackface;
        void FinishLoadGame(BGSLoadFormBuffer* __formal);
    };
};

// src: PC_PDB_2019 0x140fc8800
void Projectile::ImpactData::FinishLoadGame(BGSLoadFormBuffer* __formal)
{
    if (sTargetWorldObjectCount != 0 && sTargetWorldObjectIndex != -1)
    {
        NiPointer<TESObjectREFR> spcollidee;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollidee, spcollidee);
        if (spcollidee)
        {
            short scurrentWorldObjectCount = 0;
            NiPointer<bhkNPCollisionObject> spcolObjFound;
            TraverseLambda kFn = { this, &scurrentWorldObjectCount, &spcolObjFound };
            BSVisit_TraverseScenegraphNPCollision_lambda_198dabe5(spcollidee->GetCurrent3D(), kFn);
            if (sTargetWorldObjectCount != scurrentWorldObjectCount)
            {
            {
                uint32_t uiFormID = spcollidee->formID;
                SaveGameWarning(string_862, spcollidee->GetFormEditorID(), uiFormID, sTargetWorldObjectCount, scurrentWorldObjectCount);
            }
            }
            else
            {
                spColObj = spcolObjFound;
            }
        }
    }
}
}   // namespace ns_Projectile_ImpactData_FinishLoadGame

// @f4 0x140fc8980
namespace ns_Projectile_ImpactData_FindClosestBone {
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

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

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
    NiPointer& operator=(T* const& apObject)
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

class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};
class TESFile;
struct TESFileContainer { TESFile** files; };

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class NiPoint3
{
public:
    float x, y, z;

    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR
{
public:
    NiNode* GetClosestBone(NiPoint3& location, const NiPoint3& direction);
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.uiHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(arspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

struct bhkCollisionQueryResultHandle
{
    uint64_t uiHandle;  // name is a guess
};

class bhkNPCollisionObject;
class BGSMaterialType;
namespace BGSBodyPartDefs { enum LIMB_ENUM : int; }
enum COL_LAYER : int;

class Projectile
{
public:
    class ImpactData
    {
    public:
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        bhkCollisionQueryResultHandle hImpactDecalQuery;
        BSPointerHandle<TESObjectREFR> hCollidee;
        NiPointer<bhkNPCollisionObject> spColObj;
        BGSMaterialType* pMaterialType;
        BGSBodyPartDefs::LIMB_ENUM eDamageLimb;
        COL_LAYER eCollisionLayer;
        NiPointer<NiNode> spClosestBone;

        void FindClosestBone();
    };
};

// src: PC_PDB_2019 0x140fc8980
void Projectile::ImpactData::FindClosestBone()
{
    NiPointer<TESObjectREFR> spcollidee;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollidee, spcollidee);
    if (spcollidee)
    {
        Actor* actor = spcollidee->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spcollidee)) : 0;
        if (actor && actor->TESObjectREFR::Get3D())
            spClosestBone = actor->GetClosestBone(kLocation, -kNormal);
    }
}
}   // namespace ns_Projectile_ImpactData_FindClosestBone

// @f4 0x140fc8aa0
namespace ns_Projectile_FindMatchingProjectileFunctor_operator_call {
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

template <class T_INTERFACE>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> >
{
public:
    T* get() const { return m_pObject; }

    T* m_pObject;
};

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // data.objectReference (offset 0xe0) is not in the shared headers yet.
    TESBoundObject* QBaseObject() const { return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const char*>(this) + 0xe0); }
};

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class ProjectileLaunchData
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    TESBoundObject* pProjectileBase;
    TESObjectREFR* pShooter;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    int eCastingSource;
};

class Projectile : public TESObjectREFR
{
public:
    class FindMatchingProjectileFunctor
    {
    public:
        bool operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& aspProjectile,
                        const ProjectileLaunchData& arLaunchData) const;
    };

    // The shooter's handle (offset 0x1a8) and the casting source (offset 0x1d0) are not in the shared headers yet.
    BSPointerHandle<TESObjectREFR> QShooter() const { return *reinterpret_cast<const BSPointerHandle<TESObjectREFR>*>(reinterpret_cast<const char*>(this) + 0x1a8); }
    int QCastingSource() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x1d0); }
};

// src: PC_PDB_2019 0x140fc8aa0
bool Projectile::FindMatchingProjectileFunctor::operator()(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& aspProjectile,
    const ProjectileLaunchData& arLaunchData) const
{
    bool bMatch = false;
    if (aspProjectile.get())
    {
        NiPointer<TESObjectREFR> spshooter = GetReference(aspProjectile.get()->QShooter());
        bMatch = aspProjectile.get()->QBaseObject() == arLaunchData.pProjectileBase && spshooter == arLaunchData.pShooter &&
                 (arLaunchData.eCastingSource == 4 || aspProjectile.get()->QCastingSource() == arLaunchData.eCastingSource);
    }
    return bMatch;
}
}   // namespace ns_Projectile_FindMatchingProjectileFunctor_operator_call

// @f4 0x140fc8fa0
namespace ns_Projectile_Manager_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase*, void*, unsigned int, unsigned int, unsigned int);
extern void Projectile_PreCacheCollisionShapes();
class BSClonePools;
extern BSClonePools* BSClonePools_ctor(BSClonePools*);
extern BSClonePools BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer;
extern BSClonePools* BSTSingletonSDMBase_pinstanceS_51;
extern unsigned iProjectileMaxRefCount_uValue_str;
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

template<class T>
struct BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    void SetAllocSize(unsigned count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_SetAllocSize(&base, &functor, allocator.capacity, count, sizeof(T));
    }
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};
class Projectile {
public:
    struct WobbleControl;
    class Manager;
};
extern Projectile::Manager* BSTSingletonSDMBase_pinstanceS_42;
struct ManagerSingleton {
    ManagerSingleton(Projectile::Manager* manager) { BSTSingletonSDMBase_pinstanceS_42 = manager; }
};
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface;
template<class Interface> struct BSPointerHandleSmartPointer {
    void* value;
};
struct ProjectileBeginUpdateEvent;
struct ProjectileSpinLock : BSSpinLock {
    ProjectileSpinLock() { owningThread = 0; lockCount = 0; }
};
template<class Event>
struct BSTEventSource {
    ProjectileSpinLock lock;
    BSTArray<void*> sinks, pendingRegisters, pendingUnregisters;
    bool notifying;
    BSTEventSource() : lock(), notifying(false) {}
};
class Projectile::Manager {
    ManagerSingleton singleton;
    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > Handle;
    BSTArray<Handle> UnlimitedA, LimitedA, PendingA;
    ProjectileSpinLock ProjectileLock;
    BSTArray<WobbleControl> WobbleA;
    BSTEventSource<ProjectileBeginUpdateEvent> ProjectileCreatedSource;
public:
    Manager();
};
// src: PC_PDB_2019 0x140fc8fa0
Projectile::Manager::Manager() : singleton(this), ProjectileLock() {
    MemoryContext context(106);
    if (!BSTSingletonSDMBase_pinstanceS_51)
        BSTSingletonSDMBase_pinstanceS_51 = BSClonePools_ctor(&BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer);
    Projectile_PreCacheCollisionShapes();
    LimitedA.SetAllocSize(iProjectileMaxRefCount_uValue_str);
}
}   // namespace ns_Projectile_Manager_ctor

// @f4 0x140fc91f0
namespace ns_Projectile_Manager_Add {
class HandleManager;
class bhkNPCollisionObject;
class NiLight;
class NiNode;
class ActorCause;
class QueuedFile;
class BGSExplosion;
class MagicItem;
class EffectSetting;
class BSMagicShaderParticles;
class TESObjectWEAP;
class TESObjectCELL;
class TESBoundObject;
class TESAmmo;
class TBO_InstanceData;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

class BSHandleRefObject : public NiRefObject {};
class NiAVObject;
template <class T>
class NiPointer
{
    T* m_pObject;
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct NiMatrix3
{
    NiPoint3A entry[3];  // Three rows of the rotation matrix.
};

struct NiTransform
{
    NiMatrix3 rotate;     // +00
    NiPoint3 translate;   // +30
    float scale;          // +3C
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle; // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T*);
};

template <class Interface> class BSPointerHandleSmartPointer;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U> unsigned int Add(U);
};

class TESFile;
struct TESFileContainer { TESFile** files; };  // field name is a guess

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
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
    void Notify(const Event&);
    BSSpinLock mLock;                                    // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;              // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;   // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA; // +38
    unsigned char cNotifying;                            // +50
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
    ExtraDataList* spExtraList;                  // +100 (a BSTSmartPointer in the source)
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1  // guess
    };
}

namespace MagicSystem
{
    enum CastingSource
    {
        CASTING_SOURCE_LEFT_HAND = 0  // guess
    };
}

class BSSoundHandle
{
public:
    unsigned int uiID;     // +00 guess
    bool bAssumeSuccess;   // +04 guess
    unsigned char cState;  // +05 guess
};

class TESForm;
class BGSObjectInstance
{
public:
    TESForm* pObject;                 // +00 guess
    TBO_InstanceData* pInstanceData;  // +08 guess
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class BGSEquipIndex
{
public:
    unsigned int uiIndex;  // guess
};

class Projectile : public TESObjectREFR
{
public:
    class Manager;
    struct ImpactData;
    class WobbleControl;
    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
    BSSoundHandle hSndHandle;                          // +1B0
    BSSoundHandle hSndCountdown;                       // +1B8
    BGSExplosion* pExplosion;                          // +1C0
    MagicItem* pSpell;                                 // +1C8
    MagicSystem::CastingSource eCastingSource;         // +1D0
    EffectSetting* pAVEffect;                          // +1D8
    NiPointer<QueuedFile> spProjectileDBFiles;         // +1E0
    void* hMuzzleFlashDBHandle;                        // +1E8 (a model database handle in the source)
    NiPointer<NiNode> spMuzzleFlashArt;                // +1F0
    BSMagicShaderParticles* pParticles;                // +1F8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;            // +200
    NiPointer<NiAVObject> spTargetLimbObj;             // +208
    NiAVObject* pClonePoolKey;                         // +210
    float fPower;                                      // +218
    float fSpeedMult;                                  // +21C
    float fRange;                                      // +220
    float fAge;                                        // +224
    float fDamage;                                     // +228
    float fAlpha;                                      // +22C
    float fExplosionTimer;                             // +230
    float fBlinkTimer;                                 // +234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;    // +238
    TESAmmo* pAmmoSource;                              // +248
    BGSEquipIndex EquipIndex;                          // +250
    float fDistanceMoved;                              // +254
    float fMovementDelta;                              // +258
    float fScale;                                      // +25C
    unsigned __int64 uiFlags;                          // +260
};

class ProjectileBeginUpdateEvent
{
public:
    Projectile* pProjectile; // name is a guess
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
typedef BSPointerHandleManagerInterface<Projectile, HandleManager> ProjectileHandleInterface;
typedef BSPointerHandleSmartPointer<ProjectileHandleInterface> ProjectileSmartPointer;

class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void Add(Projectile* apProjectile);

    BSTArray<ProjectileSmartPointer> UnlimitedA;
    BSTArray<ProjectileSmartPointer> LimitedA;
    BSTArray<ProjectileSmartPointer> PendingA;
    BSSpinLock ProjectileLock;
    BSTArray<WobbleControl> WobbleA;
    BSTEventSource<ProjectileBeginUpdateEvent> ProjectileCreatedSource;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};


// src: PC_PDB_2019 0x140fc91f0
void Projectile::Manager::Add(Projectile* apProjectile)
{
    MemoryContextScope kContext(0x6A);
    if (!apProjectile || !(apProjectile->m_uiRefCount & 0x3FF))
        return;

    BSPointerHandle<Projectile> created = ProjectileHandleInterface::CreateHandle(apProjectile);
    BSPointerHandle<Projectile> handle(created);
    if (handle.iHandle == BSUntypedPointerHandle_21_5_hNull)
        return;

    BSAutoLock<BSSpinLock> lock(ProjectileLock);
    if (static_cast<bool>((apProjectile->uiFlags >> 8) & 1))
    {
        UnlimitedA.Add(handle);
        ProjectileBeginUpdateEvent event = { apProjectile };
        ProjectileCreatedSource.Notify(event);
    }
    else
    {
        PendingA.Add(handle);
    }
}
}   // namespace ns_Projectile_Manager_Add

// @f4 0x140fc9740
namespace ns_Projectile_Manager_ForceCleanup {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

struct lambda_b505f105c4c5b4c01c8fd5c41f7cca49;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);       // out of line for this element type
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);   // out of line for this element type

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

    // ConditionalRemove<lambda_b505f105c4c5b4c01c8fd5c41f7cca49>, kept out of line (no spellable name in the map)
    void BSTArray_ConditionalRemove_lambda_b505f105_bool(const lambda_b505f105c4c5b4c01c8fd5c41f7cca49& aFunctor, bool abRemoveFast);
};

class TESObjectCELL;

// src: PC_PDB_2019 (TESObjectREFR; only what is used here)
class TESObjectREFR
{
public:
    char cPad000[0xb8];
    TESObjectCELL* pParentCell;     // 0xb8
    char cPad0c0[0x110 - 0xc0];
};

// src: PC_PDB_2019 (Projectile; the impacts array and the flags)
class Projectile : public TESObjectREFR
{
public:
    class Manager;

    BSTArray<unsigned char, BSTArrayHeapAllocator> ImpactsA;   // 0x110
    char cPad128[0x260 - 0x128];
    unsigned __int64 uiFlags;                                  // 0x260
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer: the object, kept alive while the handle is valid)
template <class Interface>
class BSPointerHandleSmartPointer;
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >
{
public:
    Projectile* get() const { return pObject; }

    Projectile* pObject;
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePtr;

// src: PC_PDB_2019 (BSTSingletonSDM<T, Op>: the singleton base; its byte is not read here)
template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned char unk00;
};

struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 (Projectile::Manager)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ForceCleanup();

    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> UnlimitedA;  // 0x08
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> LimitedA;    // 0x20
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> PendingA;    // 0x38
    BSSpinLock ProjectileLock;                                  // 0x50
};

// The closure of the delete-and-remove lambda: captures this.  src: PC_PDB_2019 (<lambda_b505f105c4c5b4c01c8fd5c41f7cca49>)
struct lambda_b505f105c4c5b4c01c8fd5c41f7cca49
{
    Projectile::Manager* pThis;
};

// The closure of the pending-list lambda (no captures): marks projectiles that are gone or finished.
struct ShouldRemovePending
{
    BSContainer::ForEachResult operator()(ProjectilePtr& aspProjectile, bool& abShouldDelete) const
    {
        Projectile* pProjectile = aspProjectile.get();
        abShouldDelete = !pProjectile || !pProjectile->pParentCell
                         || (static_cast<bool>((pProjectile->uiFlags >> 25) & 1)
                             && (pProjectile->ImpactsA.size == 0 || static_cast<bool>((pProjectile->uiFlags >> 22) & 1)));
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140fc9740
void Projectile::Manager::ForceCleanup()
{
    BSAutoLock<BSSpinLock> kLock(ProjectileLock);
    ShouldRemovePending shouldRemove;
    PendingA.ConditionalRemove(shouldRemove, true);
    lambda_b505f105c4c5b4c01c8fd5c41f7cca49 deleteProjectileAndRemove = { this };
    LimitedA.BSTArray_ConditionalRemove_lambda_b505f105_bool(deleteProjectileAndRemove, false);
    UnlimitedA.BSTArray_ConditionalRemove_lambda_b505f105_bool(deleteProjectileAndRemove, true);
}
}   // namespace ns_Projectile_Manager_ForceCleanup

// @f4 0x140fc99a0
namespace ns_Projectile_ctor_void {
class TESForm {
public:
  virtual ~TESForm();
  char formData[24];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refCount;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
  TESObjectREFR();
  char referenceData[0xb0];
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator &);
extern void BSTArrayBase_ctor(BSTArrayBase &);
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  BSTArray() {
    BSTArrayHeapAllocator_ctor(allocator);
    BSTArrayBase_ctor(count);
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 NiPoint3_ZERO_2;
class __declspec(align(16)) NiTransform {
  float rotation[12], translation[3], scale;

public:
  NiTransform() : scale(1.0f) {}
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
struct BSSoundHandle {
  unsigned soundID;
  unsigned char assumeSuccess, state;
  BSSoundHandle() : soundID(~0u), assumeSuccess(0), state(0) {}
};
class TBO_InstanceData;
class BGSObjectInstance {
  void *object, *instanceData;

public:
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
};
class TESObjectWEAP;
template <class T> struct BGSObjectInstanceT : BGSObjectInstance {
  BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
};
class bhkNPCollisionObject;
class NiLight;
class ActorCause;
class BGSExplosion;
class MagicItem;
class EffectSetting;
class QueuedFile;
class NiNode;
class BSMagicShaderParticles;
class NiAVObject;
class TESAmmo;
struct BGSEquipIndex {
  unsigned index;
  BGSEquipIndex() : index(~0u) {}
  ~BGSEquipIndex() {}
};
class Projectile : public TESObjectREFR {
  struct ImpactData;
  BSTArray<ImpactData> ImpactsA;
  NiTransform kFollowOffset;
  NiPointer<bhkNPCollisionObject> spCollisionObject;
  NiPointer<TESObjectREFR> spDroppedRefr;
  NiPoint3 MovementDirection, Velocity;
  NiPointer<NiLight> spLight;
  NiPointer<ActorCause> spActorCause;
  unsigned hShooter, hDesiredTarget;
  BSSoundHandle hSndHandle, hSndCountdown;
  BGSExplosion *pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  EffectSetting *pAVEffect;
  NiPointer<QueuedFile> spProjectileDBFiles;
  void *hMuzzleFlashDBHandle;
  NiPointer<NiNode> spMuzzleFlashArt;
  BSMagicShaderParticles *pParticles;
  int eTargetLimb;
  NiPointer<NiAVObject> spTargetLimbObj;
  NiAVObject *pClonePoolKey;
  float fPower, fSpeedMult, fRange, fAge, fDamage, fAlpha, fExplosionTimer,
      fBlinkTimer;
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  TESAmmo *pAmmoSource;
  BGSEquipIndex EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  unsigned __int64 uiFlags;
  bool bArtRequested, bAnimationsLoaded;

public:
  Projectile();
  virtual ~Projectile();
};
extern void NiTransform_MakeIdentity(NiTransform *);
extern void Projectile_Initialize(Projectile *);

// src: PC_PDB_2019 0x140fc99a0
Projectile::Projectile()
    : MovementDirection(NiPoint3_ZERO_2), Velocity(NiPoint3_ZERO_2), hShooter(0),
      hDesiredTarget(0), pExplosion(0), pSpell(0), eCastingSource(4),
      pAVEffect(0), hMuzzleFlashDBHandle(0), pParticles(0), eTargetLimb(-1),
      pClonePoolKey(0), fPower(1.0f), fSpeedMult(1.0f), fRange(0), fAge(0),
      fDamage(0), fAlpha(1.0f), fExplosionTimer(FLT_MAX), fBlinkTimer(0),
      pAmmoSource(0), fDistanceMoved(0), fMovementDelta(0), fScale(1.0f),
      uiFlags(0), bArtRequested(false), bAnimationsLoaded(false) {
  NiTransform_MakeIdentity(&kFollowOffset);
  Projectile_Initialize(this);
}
}   // namespace ns_Projectile_ctor_void

// @f4 0x140fc9bc0
namespace ns_Projectile_ctor_ProjectileLaunchData {
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x18];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refs;
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
  char referenceState[0xb0];

public:
  TESObjectREFR();
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 NiPoint3_ZERO_2;
struct __declspec(align(16)) NiTransform {
  char rotationAndTranslation[0x3c];
  float scale;
  NiTransform() : scale(1.0f) {}
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct ImpactArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  ImpactArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};
template <class T> struct NiPointer {
  T *pointer;
  NiPointer() : pointer(0) {}
};
struct BSSoundHandle {
  unsigned id;
  unsigned short state;
  BSSoundHandle() : id(~0u), state(0) {}
};
class MagicItem;
class ProjectileLaunchData {
public:
  char trajectory[0x68];
  MagicItem *spell;
  int castingSource;
};
struct WeaponInstance;
extern void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(WeaponInstance *, void *, void *);
struct WeaponInstance {
  void *object;
  void *data;
  WeaponInstance() { BGSObjectInstance_ctor_TESForm_TBO_InstanceData(this, 0, 0); }
};
class Projectile;
extern void Projectile_InitializeFromLaunch(Projectile *, const ProjectileLaunchData &);
extern void SetDwordBitAt10Mask8(unsigned *, bool);

class Projectile : public TESObjectREFR {
public:
  Projectile(const ProjectileLaunchData &arData);
  virtual ~Projectile();
  ImpactArray ImpactsA;
  NiTransform kFollowOffset;
  NiPointer<void> spCollisionObject;
  NiPointer<TESObjectREFR> spDroppedRefr;
  NiPoint3 MovementDirection, Velocity;
  NiPointer<void> spLight, spActorCause;
  unsigned hShooter, hDesiredTarget;
  BSSoundHandle hSndHandle, hSndCountdown;
  void *pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  void *pAVEffect;
  NiPointer<void> spProjectileDBFiles;
  void *hMuzzleFlashDBHandle;
  NiPointer<void> spMuzzleFlashArt;
  void *pParticles;
  int eTargetLimb;
  void *spTargetLimbObj, *pClonePoolKey;
  float fPower, fSpeedMult, fRange, fAge, fDamage, fAlpha, fExplosionTimer,
      fBlinkTimer;
  WeaponInstance WeaponSource;
  void *pAmmoSource;
  struct BGSEquipIndex {
    unsigned index;
    BGSEquipIndex(unsigned i = ~0u) : index(i) {}
  };
  BGSEquipIndex EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  unsigned __int64 uiFlags;
  bool bArtRequested, bAnimationsLoaded;
};

// src: PC_PDB_2019 0x140fc9bc0
Projectile::Projectile(const ProjectileLaunchData &arData)
    : spCollisionObject(), spDroppedRefr(), MovementDirection(NiPoint3_ZERO_2),
      Velocity(NiPoint3_ZERO_2), spLight(), spActorCause(), hShooter(0),
      hDesiredTarget(0), pExplosion(0), pSpell(arData.spell),
      eCastingSource(arData.castingSource), pAVEffect(0),
      spProjectileDBFiles(), hMuzzleFlashDBHandle(0), spMuzzleFlashArt(),
      pParticles(0), eTargetLimb(-1), spTargetLimbObj(0), pClonePoolKey(0),
      fPower(1.0f), fSpeedMult(1.0f), fRange(0), fAge(0), fDamage(0),
      fAlpha(1.0f), fExplosionTimer(FLT_MAX), fBlinkTimer(0), pAmmoSource(0) {
  fDistanceMoved = 0;
  fMovementDelta = 0;
  fScale = 1.0f;
  uiFlags = 0;
  bArtRequested = bAnimationsLoaded = false;
  Projectile_InitializeFromLaunch(this, arData);
  SetDwordBitAt10Mask8(reinterpret_cast<unsigned *>(this), false);
}
}   // namespace ns_Projectile_ctor_ProjectileLaunchData

// @f4 0x140fcab40
namespace ns_Projectile_SpawnProjectileInInventory {
class BGSExplosion;
class TESObjectCELL;
class Actor;
class ActorCause;
class BGSLocation;
class TESTopicInfo;
class BGSAnimationSequencer;
class TESPackage;
class BGSScene;
class DialogueResponse;
class BGSDialogueBranch;
class TESObjectWEAP;

extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned context) : previous(etMemContextS_2) {
    etMemContextS_2 = context;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
template <class T> inline T *AllocateObject(size_t alignment) {
  return static_cast<T *>(MemoryManager::Instance().Allocate(
      sizeof(T), static_cast<unsigned>(alignment), alignment != 0));
}
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long uiRefCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance &operator=(const BGSObjectInstance &) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *instance = pInstanceData;
    if (instance && !_InterlockedDecrement(&instance->uiRefCount))
      delete instance;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
struct BGSProjectileData {
  unsigned iFlags;
  char projectileProperties[0x24];
  BGSExplosion *pExplosionType;
};
class BGSProjectile : public TESForm {
public:
  char modelAndComponents[0xc0 - 0x20];
  BGSProjectileData Data;
};
class BSHandleRefObject : public NiRefObject {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &a_originalLocation,
                                 NiPoint3 &a_originalAngle,
                                 TESForm *&a_locationFormOut,
                                 TESForm *a_locationForm);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *a_location);
  virtual void Update3DPosition(bool a_warp);
  virtual void UpdateSoundCallBack(bool a_endSceneAction);
  virtual bool SetDialoguewithPlayer(bool a_flag, bool a_forceGreet,
                                     TESTopicInfo *a_topicInfo);
  virtual void AddDynamicIdleCRC(unsigned a_crc);
  virtual void GetPreviousDynamicIdleCRCS(unsigned *a_crcs,
                                          unsigned a_requestSize) const;
  virtual bool GetFullLODRef() const;
  virtual void SetFullLODRef(bool a_val);
  virtual BGSAnimationSequencer *GetSequencer() const;
  virtual bool QCanUpdateSync() const;
  virtual bool GetAllowPromoteToPersistent() const;
  virtual bool DoesFloat() const;
  virtual TESPackage *CheckForCurrentAliasPackage();
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene(BGSScene *a_scene);
  virtual bool UpdateInDialogue(DialogueResponse *a_response, bool);
  virtual BGSDialogueBranch *GetExclusiveBranch() const;
  virtual void SetExclusiveBranch(BGSDialogueBranch *a_exclusiveBranch);
  virtual void StopCurrentDialogue(bool a_force);
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause(ActorCause *) throw();
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char rotation[0x10];
  NiPoint3 location;
  void SetLocationOnReference(const NiPoint3 &) throw();
};
class Actor : public TESObjectREFR {};
class ActorCause {
public:
  ActorCause(Actor *) throw();
  char causeData[0x18];
};
class TESObjectCELL {
public:
  void AddReference(TESObjectREFR *, bool) throw();
};
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle(const ObjectRefHandle &other) : value(other.value) {}
};
extern ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *) throw();
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern NiPoint3 NiPoint3_ZERO_2;
extern float fProjectileInventoryGrenadeTimer_uValue_str;
class ProjectileLaunchData {
public:
  ProjectileLaunchData() throw();
  NiPoint3 origin, contactNormal;
  BGSProjectile *projectileBase;
  TESObjectREFR *shooter;
  class CombatController *shooterCombatController;
  BGSObjectInstanceT<TESObjectWEAP> fromWeapon;
  class TESAmmo *fromAmmo;
  unsigned equipIndex;
  float zAngle, xAngle, yAngle;
  TESObjectREFR *homingTarget;
  TESObjectCELL *parentCell;
  class MagicItem *spell;
  int castingSource;
  class AlchemyItem *poison;
  int area;
  float power, scale, coneOfFireRadiusMult;
  int targetLimb;
  bool alwaysHit, noDamageOutsideCombat, autoAim, useOrigin,
      deferInitialization, tracer, forceConeOfFire, intentionalMiss, allow3D,
      penetrates, ignoreNearCollisions;
};

class Projectile : public TESObjectREFR {
public:
  char projectileState[0x1ac - 0xe0];
  ObjectRefHandle hDesiredTarget;
  char sound[0x10];
  BGSExplosion *pExplosion;
  char ballistics[0x230 - 0x1c8];
  float fExplosionTimer;
  char impactState[0x260 - 0x234];
  unsigned __int64 uiFlags;
  void Initialize() throw();
  static Projectile *
  SpawnProjectileInInventory(BGSProjectile *, TESObjectREFR *, TESObjectREFR *,
                             const BGSObjectInstanceT<TESObjectWEAP> &);
};
class GrenadeProjectile : public Projectile {
public:
  char grenadeState[0x280 - 0x268];
  GrenadeProjectile(const ProjectileLaunchData &) throw();
};

// src: PC_PDB_2019 0x140fcab40
Projectile *Projectile::SpawnProjectileInInventory(
    BGSProjectile *apProjectileBase, TESObjectREFR *apShooter,
    TESObjectREFR *apTarget,
    const BGSObjectInstanceT<TESObjectWEAP> &arFromWeapon) {
  MemoryContext context(0x6a);
  Projectile *projectile = 0;
  if (apProjectileBase &&
      (apProjectileBase->Data.iFlags & 0x7f0000) == 0x20000) {
    {
      ProjectileLaunchData data;
      data.projectileBase = apProjectileBase;
      data.shooter = apShooter;
      data.fromWeapon = arFromWeapon;
      data.origin.x = NiPoint3_ZERO_2.x;
      data.origin.y = NiPoint3_ZERO_2.y;
      data.origin.z = NiPoint3_ZERO_2.z;
      data.zAngle = data.xAngle = 0.0f;
      void *memory = AllocateObject<GrenadeProjectile>(16);
      projectile = memory ? ::new (memory) GrenadeProjectile(data) : 0;
    }
    if (projectile) {
      if (apShooter) {
        Actor *actor =
            apShooter->cFormType == 0x41 ? static_cast<Actor *>(apShooter) : 0;
        if (actor) {
          void *memory = AllocateObject<ActorCause>(0);
          projectile->SetActorCause(memory ? ::new (memory) ActorCause(actor)
                                           : 0);
        }
      }
      projectile->uiFlags |= 0x8502;
      if (apTarget && !(apTarget->m_uiRefCount & 0x3ff))
        projectile->hDesiredTarget = BSUntypedPointerHandle_21_5_hNull;
      else {
        ObjectRefHandle target = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apTarget);
        projectile->hDesiredTarget = target;
      }
      projectile->Initialize();
      projectile->pExplosion = apProjectileBase->Data.pExplosionType;
      apTarget->parentCell->AddReference(projectile, false);
      projectile->SetLocationOnReference(apTarget->location);
      projectile->fExplosionTimer = fProjectileInventoryGrenadeTimer_uValue_str;
    }
  }
  return projectile;
}
}   // namespace ns_Projectile_SpawnProjectileInInventory

// @f4 0x140fcc010
namespace ns_Projectile_Set3D {
class NiNode;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (!uiCount)
            DeleteThis();
        return uiCount;
    }

    volatile long m_uiRefCount;
    unsigned char pad_000c[0x4];
};

class NiAVObject : public NiRefObject {
public:
    NiNode* GetParent() const { return m_pkParent; }

    char pad10[0x18];
    NiNode* m_pkParent;   // 0x28
};

class NiNode : public NiAVObject {
public:
    virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28(); virtual void V30();
    virtual void V38(); virtual void V40(); virtual void V48(); virtual void V50(); virtual void V58();
    virtual void V60(); virtual void V68(); virtual void V70(); virtual void V78(); virtual void V80();
    virtual void V88(); virtual void V90(); virtual void V98(); virtual void VA0(); virtual void VA8();
    virtual void VB0(); virtual void VB8(); virtual void VC0(); virtual void VC8(); virtual void VD0();
    virtual void VD8(); virtual void VE0(); virtual void VE8(); virtual void VF0(); virtual void VF8();
    virtual void V100(); virtual void V108(); virtual void V110(); virtual void V118(); virtual void V120();
    virtual void V128(); virtual void V130(); virtual void V138(); virtual void V140(); virtual void V148();
    virtual void V150(); virtual void V158(); virtual void V160(); virtual void V168(); virtual void V170();
    virtual void V178(); virtual void V180(); virtual void V188(); virtual void V190(); virtual void V198();
    virtual void V1A0(); virtual void V1A8(); virtual void V1B0(); virtual void V1B8(); virtual void V1C0();
    virtual void V1C8(); virtual void V1D0(); virtual void V1D8(); virtual void V1E0();
    virtual void DetachChild(NiAVObject* apChild);   // 0x1e8
};

class NiLight : public NiAVObject {};

template <class T>
class NiPointer {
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

class BSClonePools {
public:
    void ReleaseClone(NiAVObject* apKey, NiAVObject* apClone);
};

extern BSClonePools* BSTSingletonSDMBase_pinstanceS_51;

class TESObjectREFR {
public:
    virtual void Vf000();
    virtual void Vf001();
    virtual void Vf002();
    virtual void Vf003();
    virtual void Vf004();
    virtual void Vf005();
    virtual void Vf006();
    virtual void Vf007();
    virtual void Vf008();
    virtual void Vf009();
    virtual void Vf010();
    virtual void Vf011();
    virtual void Vf012();
    virtual void Vf013();
    virtual void Vf014();
    virtual void Vf015();
    virtual void Vf016();
    virtual void Vf017();
    virtual void Vf018();
    virtual void Vf019();
    virtual void Vf020();
    virtual void Vf021();
    virtual void Vf022();
    virtual void Vf023();
    virtual void Vf024();
    virtual void Vf025();
    virtual void Vf026();
    virtual void Vf027();
    virtual void Vf028();
    virtual void Vf029();
    virtual void Vf030();
    virtual void Vf031();
    virtual void Vf032();
    virtual void Vf033();
    virtual void Vf034();
    virtual void Vf035();
    virtual void Vf036();
    virtual void Vf037();
    virtual void Vf038();
    virtual void Vf039();
    virtual void Vf040();
    virtual void Vf041();
    virtual void Vf042();
    virtual void Vf043();
    virtual void Vf044();
    virtual void Vf045();
    virtual void Vf046();
    virtual void Vf047();
    virtual void Vf048();
    virtual void Vf049();
    virtual void Vf050();
    virtual void Vf051();
    virtual void Vf052();
    virtual void Vf053();
    virtual void Vf054();
    virtual void Vf055();
    virtual void Vf056();
    virtual void Vf057();
    virtual void Vf058();
    virtual void Vf059();
    virtual void Vf060();
    virtual void Vf061();
    virtual void Vf062();
    virtual void Vf063();
    virtual void Vf064();
    virtual void Vf065();
    virtual void Vf066();
    virtual void Vf067();
    virtual void Vf068();
    virtual void Vf069();
    virtual void Vf070();
    virtual void Vf071();
    virtual void Vf072();
    virtual void Vf073();
    virtual void Vf074();
    virtual void Vf075();
    virtual void Vf076();
    virtual void Vf077();
    virtual void Vf078();
    virtual void Vf079();
    virtual void Vf080();
    virtual void Vf081();
    virtual void Vf082();
    virtual void Vf083();
    virtual void Vf084();
    virtual void Vf085();
    virtual void Vf086();
    virtual void Vf087();
    virtual void Vf088();
    virtual void Vf089();
    virtual void Vf090();
    virtual void Vf091();
    virtual void Vf092();
    virtual void Vf093();
    virtual void Vf094();
    virtual void Vf095();
    virtual void Vf096();
    virtual void Vf097();
    virtual void Vf098();
    virtual void Vf099();
    virtual void Vf100();
    virtual void Vf101();
    virtual void Vf102();
    virtual void Vf103();
    virtual void Vf104();
    virtual void Vf105();
    virtual void Vf106();
    virtual void Vf107();
    virtual void Vf108();
    virtual void Vf109();
    virtual void Vf110();
    virtual void Vf111();
    virtual void Vf112();
    virtual void Vf113();
    virtual void Vf114();
    virtual void Vf115();
    virtual void Vf116();
    virtual void Vf117();
    virtual void Vf118();
    virtual void Vf119();
    virtual void Vf120();
    virtual void Vf121();
    virtual void Vf122();
    virtual void Vf123();
    virtual void Vf124();
    virtual void Vf125();
    virtual void Vf126();
    virtual void Vf127();
    virtual void Vf128();
    virtual void Vf129();
    virtual void Vf130();
    virtual void Vf131();
    virtual void Vf132();
    virtual void Vf133();
    virtual void Vf134();
    virtual void Vf135();
    virtual void Vf136();
    virtual void Vf137();
    virtual void Vf138();
    virtual void Vf139();
    virtual NiAVObject* Get3D() const;   // 0x460
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    void ResetAnimation();
};

class Projectile : public TESObjectREFR {
public:
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);

    char pad08[0x198 - 8];
    NiPointer<NiLight> spLight;          // 0x198
    char pad1a0[0x210 - 0x1a0];
    NiAVObject* pClonePoolKey;           // 0x210
    char pad218[0x260 - 0x218];
    uint64_t uiFlags;                    // 0x260
};

// src: PC_PDB_2019 0x140fcc010
void Projectile::Set3D(NiAVObject* apObject, bool abQueue3DTasks)
{
    NiPointer<NiAVObject> spOld3D = Get3D();
    if (pClonePoolKey && spOld3D) {
        ResetAnimation();
        NiNode* pParent = spLight ? spLight->GetParent() : 0;
        if (pParent)
            pParent->DetachChild(spLight);
    }
    if (!apObject)
        uiFlags &= ~0x100ui64;
    TESObjectREFR::Set3D(apObject, abQueue3DTasks);
    if (pClonePoolKey && spOld3D && BSTSingletonSDMBase_pinstanceS_51) {
        BSTSingletonSDMBase_pinstanceS_51->ReleaseClone(pClonePoolKey, spOld3D);
        pClonePoolKey = 0;
    }
}
}   // namespace ns_Projectile_Set3D

// @f4 0x140fcdaa0
namespace ns_Projectile_LoadGame {
class BGSLoadFormBuffer;
class NiAVObject;

class TESForm {
public:
  virtual ~TESForm();
  virtual void Reserved1();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void Reserved8();
  virtual void Reserved9();
  virtual void Reserved10();
  virtual void Reserved11();
  virtual void Reserved12();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void Reserved15();
  virtual void Reserved16();
  virtual void Reserved17();
  virtual void LoadGame(BGSLoadFormBuffer *);
  char formData[24];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
  virtual void Reserved19();
  virtual void Reserved20();
  virtual void Reserved21();
  virtual void Reserved22();
  virtual void Reserved23();
  virtual void Reserved24();
  virtual void Reserved25();
  virtual void Reserved26();
  virtual void Reserved27();
  virtual void Reserved28();
  virtual void Reserved29();
  virtual void Reserved30();
  virtual void Reserved31();
  virtual void Reserved32();
  virtual void Reserved33();
  virtual void Reserved34();
  virtual void Reserved35();
  virtual void Reserved36();
  virtual void Reserved37();
  virtual void Reserved38();
  virtual void Reserved39();
  virtual void Reserved40();
  virtual void Reserved41();
  virtual void Reserved42();
  virtual void Reserved43();
  virtual void Reserved44();
  virtual void Reserved45();
  virtual void Reserved46();
  virtual void Reserved47();
  virtual void Reserved48();
  virtual void Reserved49();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void Reserved52();
  virtual void Reserved53();
  virtual void Reserved54();
  virtual void Reserved55();
  virtual void Reserved56();
  virtual void Reserved57();
  virtual void Reserved58();
  virtual void Reserved59();
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual void Reserved68();
  virtual void Reserved69();
  virtual void Reserved70();
  virtual void Reserved71();
  virtual void Reserved72();
  virtual void Reserved73();
  virtual void Reserved74();
  virtual void Reserved75();
  virtual void Reserved76();
  virtual void Reserved77();
  virtual void Reserved78();
  virtual void Reserved79();
  virtual void Reserved80();
  virtual void Reserved81();
  virtual void Reserved82();
  virtual void Reserved83();
  virtual void Reserved84();
  virtual void Reserved85();
  virtual void Reserved86();
  virtual void Reserved87();
  virtual void Reserved88();
  virtual void Reserved89();
  virtual void Reserved90();
  virtual void Reserved91();
  virtual void Reserved92();
  virtual void Reserved93();
  virtual void Reserved94();
  virtual void Reserved95();
  virtual void Reserved96();
  virtual void Reserved97();
  virtual void Reserved98();
  virtual void Reserved99();
  virtual void Reserved100();
  virtual void Reserved101();
  virtual void Reserved102();
  virtual void Reserved103();
  virtual void Reserved104();
  virtual void Reserved105();
  virtual void Reserved106();
  virtual void Reserved107();
  virtual void Reserved108();
  virtual void Reserved109();
  virtual void Reserved110();
  virtual void Reserved111();
  virtual void Reserved112();
  virtual void Reserved113();
  virtual void Reserved114();
  virtual void Reserved115();
  virtual void Reserved116();
  virtual void Reserved117();
  virtual void Reserved118();
  virtual void Reserved119();
  virtual void Reserved120();
  virtual void Reserved121();
  virtual void Reserved122();
  virtual void Reserved123();
  virtual void Reserved124();
  virtual void Reserved125();
  virtual void Reserved126();
  virtual void Reserved127();
  virtual void Reserved128();
  virtual void Reserved129();
  virtual void Reserved130();
  virtual void Reserved131();
  virtual void Reserved132();
  virtual void Reserved133();
  virtual void Reserved134();
  virtual void Reserved135();
  virtual void Reserved136();
  virtual void Reserved137();
  virtual void Reserved138();
  virtual void Reserved139();
  virtual NiAVObject *Get3D() const;
  char referenceData[0xb0];
};
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
};
class NiMatrix3 { float row[3][4]; };
class __declspec(align(16)) NiTransform {
public:
  NiMatrix3 rotation;
  NiPoint3 translation;
  float scale;
};
template <class T> struct NiPointer {
  T *ptr;
};
struct BSSoundHandle {
  unsigned soundID;
  unsigned char assumeSuccess, state;
};
class BGSObjectInstance {
  void *object, *instanceData;
};
class TESObjectWEAP;
template <class T> struct BGSObjectInstanceT : BGSObjectInstance {
};
class bhkNPCollisionObject;
class NiLight;
class ActorCause { public: char causeData[20]; long refCount; };
class BGSExplosion : public TESForm {};
class MagicItem : public TESForm {};
class EffectSetting;
class QueuedFile;
class NiNode;
class BSMagicShaderParticles;
class NiAVObject;
class TESAmmo : public TESForm {};
struct BGSEquipIndex {
  unsigned index;
};
class Projectile : public TESObjectREFR {
  class ImpactData {
  public:
    NiPoint3 location, normal;
    void *impactDecalQuery;
    unsigned collidee;
    void *colObj, *materialType;
    int damageLimb, collisionLayer;
    void *closestBone;
    int resultOverride;
    float decalSize;
    unsigned collisionShapeKey;
    short targetWorldObjectCount, targetWorldObjectIndex;
    bool processed, spellCast, effectSpawned, backface;
  };
  BSTArray<ImpactData> ImpactsA;
  NiTransform kFollowOffset;
  NiPointer<bhkNPCollisionObject> spCollisionObject;
  NiPointer<TESObjectREFR> spDroppedRefr;
  NiPoint3 MovementDirection, Velocity;
  NiPointer<NiLight> spLight;
  NiPointer<ActorCause> spActorCause;
  unsigned hShooter, hDesiredTarget;
  BSSoundHandle hSndHandle, hSndCountdown;
  BGSExplosion *pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  EffectSetting *pAVEffect;
  NiPointer<QueuedFile> spProjectileDBFiles;
  void *hMuzzleFlashDBHandle;
  NiPointer<NiNode> spMuzzleFlashArt;
  BSMagicShaderParticles *pParticles;
  int eTargetLimb;
  NiPointer<NiAVObject> spTargetLimbObj;
  NiAVObject *pClonePoolKey;
  float fPower, fSpeedMult, fRange, fAge, fDamage, fAlpha, fExplosionTimer,
      fBlinkTimer;
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  TESAmmo *pAmmoSource;
  BGSEquipIndex EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  unsigned __int64 uiFlags;
  bool bArtRequested, bAnimationsLoaded;

public:
  virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
  virtual ~Projectile();
};
class BGSLoadGameBuffer {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
extern void TESObjectREFR_LoadGame(TESObjectREFR *self, class BGSLoadFormBuffer * apLoadGameBuffer);
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer *self, void * apData, unsigned int auiSize, unsigned int auiElementSize);
extern void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(BGSObjectInstance *self, class BGSLoadFormBuffer * apLoadGameBuffer);
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer *self, unsigned int & aiFormID);
extern class TESForm * TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern void BGSEquipIndex_LoadGame(BGSEquipIndex *self, class BGSLoadGameBuffer * apLoadGameBuffer);
extern bool BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer *self, void * arhHandle);
extern void BGSLoadGameBuffer_LoadData_NiMatrix3_u_int(BGSLoadGameBuffer *self, class NiMatrix3 * apData, unsigned int auiSize);
extern class ActorCause * ActorCause_GetActorCauseByID(int aiActorCauseID);
extern void ActorCause_DecRefCount(ActorCause *self);
extern unsigned int BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer *self);
extern bool BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_SetSize(void *self, unsigned int aiNewSize);
extern void Projectile_ImpactData_LoadGame(void *self, class BGSLoadFormBuffer * apLoadGameBuffer);

extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};
template<class T> inline void ReadScalar(BGSLoadGameBuffer *buffer, T &value) {
    BGSLoadGameBuffer_LoadDataEndian(buffer, &value, sizeof(value), sizeof(value));
}
template<class T> inline T *ReadForm(BGSLoadGameBuffer *buffer) {
    unsigned id = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, id);
    return dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
}

// src: PC_PDB_2019 0x140fcdaa0
void Projectile::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    MemoryContext context(0x6a);
    TESObjectREFR_LoadGame(this, apLoadGameBuffer);
    ReadScalar(apLoadGameBuffer, uiFlags);
    ReadScalar(apLoadGameBuffer, fPower);
    ReadScalar(apLoadGameBuffer, fRange);
    ReadScalar(apLoadGameBuffer, fSpeedMult);
    ReadScalar(apLoadGameBuffer, fAge);
    ReadScalar(apLoadGameBuffer, fDamage);
    ReadScalar(apLoadGameBuffer, fAlpha);
    ReadScalar(apLoadGameBuffer, fExplosionTimer);
    ReadScalar(apLoadGameBuffer, fBlinkTimer);

    BGSObjectInstance_LoadGame_BGSLoadFormBuffer(&WeaponSource, apLoadGameBuffer);
    pAmmoSource = ReadForm<TESAmmo>(apLoadGameBuffer);
    BGSEquipIndex_LoadGame(&EquipIndex, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hShooter);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hDesiredTarget);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &MovementDirection, sizeof(MovementDirection), sizeof(float));
    ReadScalar(apLoadGameBuffer, fDistanceMoved);
    BGSLoadGameBuffer_LoadData_NiMatrix3_u_int(apLoadGameBuffer, &kFollowOffset.rotation, sizeof(NiMatrix3));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &kFollowOffset.translation, sizeof(NiPoint3), sizeof(float));
    ReadScalar(apLoadGameBuffer, kFollowOffset.scale);
    int iactorCauseID = -1;
    ReadScalar(apLoadGameBuffer, iactorCauseID);
    ActorCause *cause = ActorCause_GetActorCauseByID(iactorCauseID);
    ActorCause *previous = spActorCause.ptr;
    if (previous != cause) {
        if (cause) _InterlockedIncrement(&cause->refCount);
        spActorCause.ptr = cause;
        if (previous) ActorCause_DecRefCount(previous);
    }
    bool resetProcessed = !Get3D();
    unsigned count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_SetSize(&ImpactsA, count);
    for (unsigned i = 0; i < count; ++i) {
        ImpactData &impact = static_cast<ImpactData *>(ImpactsA.allocator.data)[i];
        Projectile_ImpactData_LoadGame(&impact, apLoadGameBuffer);
        if (resetProcessed) impact.processed = false;
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &Velocity, sizeof(Velocity), sizeof(float));
    pExplosion = ReadForm<BGSExplosion>(apLoadGameBuffer);
    ReadScalar(apLoadGameBuffer, fScale);
    pSpell = ReadForm<MagicItem>(apLoadGameBuffer);
    ReadScalar(apLoadGameBuffer, eCastingSource);
    ReadScalar(apLoadGameBuffer, eTargetLimb);
    TESObjectREFR *dropped = ReadForm<TESObjectREFR>(apLoadGameBuffer);
    TESObjectREFR *old = spDroppedRefr.ptr;
    if (old != dropped) {
        if (dropped) _InterlockedIncrement(&dropped->refCount);
        spDroppedRefr.ptr = dropped;
        if (old) {
            BSHandleRefObject *ref = old;
            unsigned remaining = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
            if (!(remaining & 0x3ff)) ref->DeleteThis();
        }
    }
}
}   // namespace ns_Projectile_LoadGame

// @f4 0x140fce030
namespace ns_Projectile_Revert {
extern "C" __declspec(thread) int etMemContextS_2;
extern const NiPoint3 NiPoint3_ZERO_2;

inline NiPoint3& Assign(NiPoint3& arDst, const NiPoint3& arSrc)
{
    arDst.x = arSrc.x;
    arDst.y = arSrc.y;
    arDst.z = arSrc.z;
    return arDst;
}

class MemoryContextScope
{
public:
    explicit MemoryContextScope(int context) : previous(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~MemoryContextScope()
    {
        etMemContextS_2 = previous;
    }

private:
    int previous;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    char referenceData[0xe0];
};

template <class T>
class NiPointer
{
public:
    void Reset()
    {
        T* object = m_pObject;
        if (object)
        {
            m_pObject = nullptr;
            object->DecRefCount();
        }
    }

private:
    T* m_pObject;
};

class NiLight : public NiRefObject {};

class ActorCause
{
public:
    void DecRefCount();
};

class NiTransform
{
public:
    void MakeIdentity();

private:
    float rotation[3][3];
    NiPoint3 translation;
    float scale;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& source);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* instance = pInstanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0)
            delete instance;
    }

private:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP;
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData)
        : BGSObjectInstance(apObject, apInstanceData) {}
};

template <class T>
struct BSPointerHandle
{
    uint32_t handle;
};

extern "C" const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

class BSMagicShaderParticles
{
public:
    ~BSMagicShaderParticles();

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class BGSExplosion;
class MagicItem;
class EffectSetting;
class NiAVObject;
class TESAmmo;

namespace MagicSystem
{
    enum CastingSource { kOther = 4 };
}

class Projectile : public TESObjectREFR
{
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
    void RemoveImpacts();

private:
    char impactData[0x20];
    NiTransform kFollowOffset;
    char followData[0x14];
    NiPointer<TESObjectREFR> spDroppedRefr;
    NiPoint3 MovementDirection;
    NiPoint3 Velocity;
    NiPointer<NiLight> spLight;
    NiPointer<ActorCause> spActorCause;
    BSPointerHandle<TESObjectREFR> hShooter;
    BSPointerHandle<TESObjectREFR> hDesiredTarget;
    char soundHandles[0x10];
    BGSExplosion* pExplosion;
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    EffectSetting* pAVEffect;
    char projectileArt[0x18];
    BSMagicShaderParticles* pParticles;
    char targetLimb[0x10];
    NiAVObject* pClonePoolKey;
    float fPower;
    float fSpeedMult;
    float fRange;
    float fAge;
    float fDamage;
    float fAlpha;
    float fExplosionTimer;
    float fBlinkTimer;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    TESAmmo* pAmmoSource;
    char equipIndex[4];
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    uint64_t uiFlags;
};

// src: PC_PDB_2019 0x140fce030
void Projectile::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    MemoryContextScope context(0x6a);

    TESObjectREFR::Revert(apLoadGameBuffer);
    RemoveImpacts();

    fPower = 1.0f;
    fSpeedMult = 1.0f;
    fRange = 0.0f;
    fAlpha = 1.0f;
    uiFlags = 0;
    fAge = 0.0f;
    fDamage = 0.0f;
    fDistanceMoved = 0.0f;
    Velocity.x = NiPoint3_ZERO_2.x;
    Velocity.y = NiPoint3_ZERO_2.y;
    Velocity.z = NiPoint3_ZERO_2.z;
    Assign(MovementDirection, Velocity);

    WeaponSource = BGSObjectInstanceT<TESObjectWEAP>(nullptr, nullptr);
    pAmmoSource = nullptr;
    hShooter = BSUntypedPointerHandle_21_5_hNull;
    hDesiredTarget = BSUntypedPointerHandle_21_5_hNull;
    spLight.Reset();
    spActorCause.Reset();

    fExplosionTimer = FLT_MAX;
    fBlinkTimer = 0.0f;
    kFollowOffset.MakeIdentity();

    pSpell = nullptr;
    eCastingSource = MagicSystem::kOther;
    pExplosion = nullptr;
    pAVEffect = nullptr;
    if (pParticles)
    {
        delete pParticles;
        pParticles = nullptr;
    }

    fScale = 1.0f;
    spDroppedRefr.Reset();
    pClonePoolKey = nullptr;
}
}   // namespace ns_Projectile_Revert

// @f4 0x140fd3be0
namespace ns_Projectile_IsValidImpact {
class TESObjectREFR;
class Actor;
class BGSProjectile;
class TESObjectCELL;
class bhkWorld;
class bhkPhysicsSystem;
struct hknpBodyId { unsigned m_value; };
class CFilter {
public:
    unsigned uiFilter;
    unsigned Layer() const { return uiFilter & 0x7f; }
};
class bhkNPCollisionObject {
public:
    char collisionObject[0x20];
    bhkPhysicsSystem* spSystem;
    unsigned uiSystemBodyIdx;
};
struct BodyCinfo { char bodyData[0x14]; CFilter collisionFilter; };
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
};
template<class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
extern const ObjectHandle BSUntypedPointerHandle_21_5_hNull;
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};
struct Explosion;
struct ReferenceMethods {
    void* beforeExplosion[0xb4];
    Explosion* (*IsExplosion)(TESObjectREFR*);
    void* beforeDead[11];
    bool (*IsDead)(const TESObjectREFR*, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    ReferenceMethods* Methods() const { return *reinterpret_cast<ReferenceMethods* const*>(this); }
    ObjectHandle GetHandle();
    char referenceData[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    char transform[0x20];
    BGSProjectile* pObjectReference;
};
class Actor : public TESObjectREFR {};
struct Explosion { char explosionData[0x590]; ObjectHandle hOwner; };
class Projectile : public TESObjectREFR {
public:
    char projectileData[0x1a8 - 0xe8];
    ObjectHandle hShooter;
    ObjectHandle hDesiredTarget;
    char flightData[0x260 - 0x1b0];
    unsigned long long uiFlags;
    bool HasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
    __forceinline bool RejectsOtherTarget(TESObjectREFR* collidee) const {
        ObjectHandle target = hDesiredTarget;
        return HasFlag(35) && target.iBits != BSUntypedPointerHandle_21_5_hNull.iBits && collidee->GetHandle().iBits != target.iBits;
    }
protected:
    static bool IsValidImpact(TESObjectREFR*, CFilter, Projectile*, hknpBodyId);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *obj) {
    T *old = ptr;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      ptr = obj;
      if (old)
        old->Release();
    }
    return *this;
  }
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() { Release(); }
  T *operator->() const { return ptr; }
  void reset() {
    if (ptr) {
      NiPointer<T> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Release() throw() {
    if (ptr)
      ptr->Release();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefHandles;
extern bhkWorld* TESObjectCELL_GetbhkWorld(const TESObjectCELL*);
extern bhkNPCollisionObject* bhkNPCollisionObject_Getbhk_bhkWorld_hknpBodyId(const bhkWorld*, const hknpBodyId&);
extern bool bhkNPCollisionObject_IsTrigger(const bhkNPCollisionObject*);
extern bool BGSProjectile_CollidesWithSmallTransparentLayer(const BGSProjectile*);
extern const BodyCinfo& bhkPhysicsSystem_GetBodyCinfo(const bhkPhysicsSystem*, unsigned);

extern bool Actor_GetGhost(const Actor*);
extern bool Actor_IsBeingRiddenBy(const Actor*, Actor*);

static inline Actor* AsActor(TESObjectREFR* ref)
{
    if (!ref) return 0;
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

// src: PC_PDB_2019 0x140fd3be0
bool Projectile::IsValidImpact(TESObjectREFR* apCollidee, CFilter aiFilter, Projectile* apProjectile, hknpBodyId aHitBodyId)
{
    bool valid = true;
    bhkNPCollisionObject* collision = 0;
    if (apProjectile) {
        if (apProjectile->pParentCell) {
            collision = bhkNPCollisionObject_Getbhk_bhkWorld_hknpBodyId(TESObjectCELL_GetbhkWorld(apProjectile->pParentCell), aHitBodyId);
            valid = !collision || !bhkNPCollisionObject_IsTrigger(collision);
        }
        const BGSProjectile* base = apProjectile->pObjectReference;
        if (valid && base && (aiFilter.Layer() == 26 || aiFilter.Layer() == 28) && !BGSProjectile_CollidesWithSmallTransparentLayer(base))
            valid = false;
    }
    if (valid) {
        Actor* actor = AsActor(apCollidee);
        if (actor) {
            if (apProjectile && apProjectile->RejectsOtherTarget(apCollidee))
                valid = false;
            else if (collision && collision->spSystem &&
                bhkPhysicsSystem_GetBodyCinfo(collision->spSystem, collision->uiSystemBodyIdx).collisionFilter.Layer() == 5 &&
                !actor->Methods()->IsDead(actor, false))
                valid = false;

            const ObjectHandle desired = apProjectile ? apProjectile->hDesiredTarget : BSUntypedPointerHandle_21_5_hNull;
            NiPointer<TESObjectREFR> spdesiredTarget;
            RefHandles::GetSmartPointer(desired, spdesiredTarget);
            if (valid) {
                if (Actor_GetGhost(actor) || (spdesiredTarget.ptr && spdesiredTarget.ptr == actor &&
                    apProjectile && apProjectile->HasFlag(34))) {
                    valid = false;
                } else if (apProjectile) {
                    const ObjectHandle shooter = apProjectile->hShooter;
                    NiPointer<TESObjectREFR> spshooter;
                    RefHandles::GetSmartPointer(shooter, spshooter);
                    Actor* rider = AsActor(spshooter.ptr);
                    if (rider == actor || Actor_IsBeingRiddenBy(actor, rider))
                        valid = false;
                }
            }
        } else if (apProjectile && apCollidee) {
            Explosion* explosion = apCollidee->Methods()->IsExplosion(apCollidee);
            if (explosion && explosion->hOwner.iBits != BSUntypedPointerHandle_21_5_hNull.iBits &&
                explosion->hOwner.iBits == apProjectile->hShooter.iBits)
                valid = false;
        }
    }
    return valid;
}
}   // namespace ns_Projectile_IsValidImpact

// @f4 0x140fd4ad0
namespace ns_Projectile_HandleSpellCollision {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
      const unsigned int iIndex = iBits & 0x1fffff;
      const unsigned int iAge = iBits & 0x3e00000;
      HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
      spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
      if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
          (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
          spSmartPointerOut = nullptr;
  } else {
      spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class TESAmmo;
class EnchantmentItem;
class MagicCaster;
struct CasterMethods {
  void *lifetime[2];
  void (*CastSpellImmediate)(MagicCaster *, EnchantmentItem *, bool, Actor *,
                             float, bool, float, TESObjectREFR *);
};
class MagicCaster {
public:
  CasterMethods *methods;
};
struct MagicMethods {
  void *formMethods[105];
  int (*GetCastingType)(const EnchantmentItem *);
  void *SetCastingType;
  int (*GetDelivery)(const EnchantmentItem *);
};
class EnchantmentItem {
public:
  MagicMethods *methods;
};
// The actor dispatch table extends the form slots through GetMagicCaster.
struct RefMethods {
  void *referenceMethods[124];
  MagicCaster *(*GetMagicCaster)(TESObjectREFR *, int);
};
inline MagicCaster *GetMagicCaster(Actor *actor, int source) {
  return (*reinterpret_cast<RefMethods **>(actor))->GetMagicCaster(actor, source);
}
inline Actor *AsActor(TESObjectREFR *obj) {
  return obj ? (obj->cFormType == 65 ? static_cast<Actor *>(obj) : 0) : 0;
}

struct ApplyEnchantment {
  Actor *const &target;
  __forceinline void operator()(EnchantmentItem *item) const {
    if (item && item->methods->GetCastingType(item) == 1 &&
        item->methods->GetDelivery(item) == 1) {
      MagicCaster *caster = GetMagicCaster(target, 3);
      caster->methods->CastSpellImmediate(caster, item, false, target,
                                          1.0f, false, 0.0f, 0);
    }
  }
};

class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *formEnchanting;
};
struct EnchantmentArray : BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> {
  struct Iterator {
    EnchantmentItem **current;
    Iterator(EnchantmentItem **first) : current(first) {}
    EnchantmentItem *operator*() const { return *current; }
    void operator++() { ++current; }
    bool operator!=(const Iterator &other) const { return current != other.current; }
  };
  bool empty() const { return size == 0; }
  Iterator begin() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data);
  }
  Iterator end() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data) + size;
  }
};
class InstanceData;
struct InstanceMethods {
  void *dataMethods[7];
  EnchantmentArray *(*GetEnchantments)(InstanceData *);
};
class InstanceData {
public:
  InstanceMethods *methods;
};
struct WeaponMethods {
  void *formMethods[87];
  InstanceData *(*GetBaseInstanceData)(TESForm *);
};
class BGSExplosion {
public:
  char formAndData[0x134];
  unsigned flags;
  bool ignoreArea() const { return ((flags >> 7) & 1) != 0; }
};
class TESObjectWEAP : public TESForm {
public:
  InstanceData *GetBaseInstanceData() {
    return (*reinterpret_cast<WeaponMethods **>(this))->GetBaseInstanceData(this);
  }
};
template<class T> class BGSObjectInstanceT {
public:
  T *pObject;
  InstanceData *spInstanceData;
};
enum COL_LAYER : int;
class Projectile : public TESObjectREFR {
public:
  class ImpactData;
  char impactsAndMovement[0x98];
  ObjectRefHandle hShooter, hDesiredTarget;
  char hSndHandle[8];
  char hSndCountdown[8];
  BGSExplosion *pExplosion;
  MagicItem *pSpell;
  char effectAndArt[0x48];
  float fPower, fSpeedMult, fRange, fAge;
  float fDamage, fAlpha, fExplosionTimer, fBlinkTimer;
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  TESAmmo *pAmmoSource;
  unsigned EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  uint64_t uiFlags;
  bool ignoreSpellCollision() const { return ((uiFlags >> 17) & 1) != 0; }

protected:
  bool HandleSpellCollision(TESObjectREFR *, const NiPoint3 &, const NiPoint3 &,
                            COL_LAYER, unsigned);
  void CastSpell(TESObjectREFR *, const NiPoint3 &, float, float);
  void SpawnCollisionEffects(TESObjectREFR *, const NiPoint3 &,
                             const NiPoint3 &, unsigned, bool, ImpactData *);
};
// src: PC_PDB_2019 0x140fd4ad0
bool Projectile::HandleSpellCollision(TESObjectREFR *apTargetRef,
                                      const NiPoint3 &arHitLocation,
                                      const NiPoint3 &arHitNormal,
                                      COL_LAYER aeCollisionLayer,
                                      unsigned auiMaterial) {
  bool handled = false;
  if (!ignoreSpellCollision()) {
    Actor *ptargetActor = AsActor(apTargetRef);

    NiPointer<TESObjectREFR> spshooter;
    ObjectRefHandle shooterHandle = hShooter;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(shooterHandle, spshooter);
    Actor *shooterActor = AsActor(spshooter);
    if (pSpell) {
      float area = -1.0f;
      if (pExplosion && pExplosion->ignoreArea())
        area = 0.0f;
      handled = true;
      CastSpell(apTargetRef, arHitLocation, -1.0f, area);
      if (aeCollisionLayer != 12 && aeCollisionLayer != 23 &&
          aeCollisionLayer != 24)
        SpawnCollisionEffects(apTargetRef, arHitLocation, arHitNormal,
                              auiMaterial, false, 0);
    } else if (WeaponSource.pObject && spshooter && !shooterActor &&
               ptargetActor) {
      InstanceData *data = WeaponSource.spInstanceData;
      if (!data)
        data = WeaponSource.pObject->GetBaseInstanceData();
      TESForm *source = WeaponSource.pObject;
      TESEnchantableForm *enchanted = dynamic_cast<TESEnchantableForm *>(source);
      if (enchanted) {
        ApplyEnchantment apply = { ptargetActor };
        EnchantmentArray *items =
            data ? data->methods->GetEnchantments(data) : 0;
        if (items) {
          for (EnchantmentItem *item : *items)
            apply(item);
        }
        apply(enchanted->formEnchanting);
      }
    }
  }
  return handled;
}
}   // namespace ns_Projectile_HandleSpellCollision

// @f4 0x140fd5070
namespace ns_Projectile_CheckTriggerBox {
class HandleManager;
class TESFileArray;
class TESObjectCELL;
class bhkNPCollisionObject;
class NiLight;
class NiNode;
class NiAVObject;
class QueuedFile;
class BGSExplosion;
class EffectSetting;
class BSMagicShaderParticles;
class TESAmmo;
class TBO_InstanceData;
class Projectile;
class TESObjectREFR;
class Actor;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteObject();  // name is a guess (slot 1, called when the count reaches zero)

    unsigned int uiRefCount;    // +08 name is a guess
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteObject();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class __declspec(align(16)) NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;      // +00
    NiPoint3 m_Translate;    // +30
    float m_fScale;          // +3C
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
public:
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : Handle(arHandle) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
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

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A

    unsigned int GetFormID() const { return iFormID; }
};

class TESBoundObject : public TESForm {};

// Collision layer indices; the names are the game's own layer name strings, in their order.
enum COL_LAYER
{
    L_TRIGGER = 12,
    L_PROJECTILEZONE = 23,
    L_GASTRAP = 24
};

class TESDescription
{
public:
    virtual ~TESDescription();

    unsigned int uiFileOffset;        // +08
    unsigned int uiChunkOffset;       // +0C
    uint64_t DescriptionText;         // +10 BGSLocalizedStringDL, not used here
};

// Layout from the constructor and Load (0x1404a6c00, 0x1404a6d00).
class BGSCollisionLayer : public TESForm, public TESDescription
{
public:
    COL_LAYER eCollisionIdx;          // +38 read by BGSProjectile::GetCollisionLayer
    unsigned int uiUnknown3C;         // meaning unknown
    unsigned int uiFlags;             // +40 name is a guess
};

// Only the member this function reads. +138 is the layer that BGSProjectile::GetCollisionLayer reads.
class BGSProjectile : public TESBoundObject
{
public:
    uint64_t uiUnknown020;            // meaning unknown
    uint64_t uiUnknown028;            // meaning unknown
    uint64_t uiUnknown030;            // meaning unknown
    uint64_t uiUnknown038;            // meaning unknown
    uint64_t uiUnknown040;            // meaning unknown
    uint64_t uiUnknown048;            // meaning unknown
    uint64_t uiUnknown050;            // meaning unknown
    uint64_t uiUnknown058;            // meaning unknown
    uint64_t uiUnknown060;            // meaning unknown
    uint64_t uiUnknown068;            // meaning unknown
    uint64_t uiUnknown070;            // meaning unknown
    uint64_t uiUnknown078;            // meaning unknown
    uint64_t uiUnknown080;            // meaning unknown
    uint64_t uiUnknown088;            // meaning unknown
    uint64_t uiUnknown090;            // meaning unknown
    uint64_t uiUnknown098;            // meaning unknown
    uint64_t uiUnknown0A0;            // meaning unknown
    uint64_t uiUnknown0A8;            // meaning unknown
    uint64_t uiUnknown0B0;            // meaning unknown
    uint64_t uiUnknown0B8;            // meaning unknown
    uint64_t uiUnknown0C0;            // meaning unknown
    uint64_t uiUnknown0C8;            // meaning unknown
    uint64_t uiUnknown0D0;            // meaning unknown
    uint64_t uiUnknown0D8;            // meaning unknown
    uint64_t uiUnknown0E0;            // meaning unknown
    uint64_t uiUnknown0E8;            // meaning unknown
    uint64_t uiUnknown0F0;            // meaning unknown
    uint64_t uiUnknown0F8;            // meaning unknown
    uint64_t uiUnknown100;            // meaning unknown
    uint64_t uiUnknown108;            // meaning unknown
    uint64_t uiUnknown110;            // meaning unknown
    uint64_t uiUnknown118;            // meaning unknown
    uint64_t uiUnknown120;            // meaning unknown
    uint64_t uiUnknown128;            // meaning unknown
    uint64_t uiUnknown130;            // meaning unknown
    BGSCollisionLayer* pCollisionLayer;  // +138 name is a guess
};

class TESObjectWEAP : public TESForm {};
class MagicItem : public TESForm {};

struct OBJ_REFR
{
    NiPoint3A Angle;                  // +00 guess
    NiPoint3A Location;               // +10 guess
    TESBoundObject* pObjectReference; // +20 name is a guess (the base object)
};

class ActorCause
{
public:
    BSPointerHandle<Actor> hActor;
    NiPoint3 kOrigin;
    int iActorCauseID;
    int iRefCount;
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
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328();
    virtual ActorCause* GetActorCause() const;  // name is a guess (returns spActorCause in Projectile)
    virtual void UnknownVirtual338(), UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360();
    virtual void UnknownVirtual368(), UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390();
    virtual void UnknownVirtual398(), UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0();
    virtual void UnknownVirtual3C8(), UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0();
    virtual void UnknownVirtual3F8(), UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420();
    virtual void UnknownVirtual428(), UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    virtual void UnknownVirtual458(), UnknownVirtual460(), UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480();
    virtual void UnknownVirtual488(), UnknownVirtual490(), UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0();
    virtual void UnknownVirtual4B8(), UnknownVirtual4C0(), UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0();
    virtual void UnknownVirtual4E8(), UnknownVirtual4F0(), UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510();
    virtual void UnknownVirtual518(), UnknownVirtual520(), UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540();
    virtual void UnknownVirtual548(), UnknownVirtual550(), UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570();
    virtual void UnknownVirtual578(), UnknownVirtual580(), UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual Projectile* IsProjectile();  // name is a guess (null here, this in Projectile)
    virtual void UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8(), UnknownVirtual5E0();
    virtual void UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8(), UnknownVirtual600(), UnknownVirtual608(), UnknownVirtual610();
    virtual void UnknownVirtual618(), UnknownVirtual620(), UnknownVirtual628();

    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    uint64_t pLoadedData;             // +F0 LOADED_REF_DATA*, not used here
    uint64_t pInventoryList;          // +F8 BGSInventoryList*, not used here
    uint64_t spExtraList;             // +100 BSTSmartPointer<ExtraDataList>, not used here
    unsigned short usRefScale;        // +108
    unsigned char eModelState;        // +10A
    bool bPredestroyed;               // +10B
};

// One slot of the global reference handle table (names are guesses).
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
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the invalid reference handle

class BSFixedString
{
public:
    static const BSFixedString& QEmptyString();

    const char* pData;  // name is a guess
};

namespace TESObjectREFR_Events
{
void SendHit(const NiPointer<TESObjectREFR>& arspTarget, const NiPointer<TESObjectREFR>& arspCause,
             unsigned int auiSourceFormID, unsigned int auiProjectileFormID, const BSFixedString& arMaterialName);
}

class TESTrapListener
{
public:
    static bool CheckTargetValid(TESObjectREFR* apTarget, TESObjectREFR* apTrap);
};

class BSSoundHandle
{
public:
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

namespace MagicSystem { enum CastingSource { CS_LEFT_HAND = 0 }; }      // enumerator name is a guess
namespace BGSBodyPartDefs { enum LIMB_ENUM { LIMB_NONE = -1 }; }        // enumerator name is a guess

class BGSObjectInstance
{
public:
    TESForm* pObject;                 // +00
    uint64_t spInstanceData;          // +08 BSTSmartPointer<TBO_InstanceData>, not used here
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;

    // Placeholders for Projectile virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual630(), UnknownVirtual638(), UnknownVirtual640(), UnknownVirtual648(), UnknownVirtual650(), UnknownVirtual658();
    virtual void UnknownVirtual660(), UnknownVirtual668(), UnknownVirtual670(), UnknownVirtual678(), UnknownVirtual680(), UnknownVirtual688();
    virtual void UnknownVirtual690(), UnknownVirtual698(), UnknownVirtual6A0(), UnknownVirtual6A8(), UnknownVirtual6B0(), UnknownVirtual6B8();
    virtual void UnknownVirtual6C0(), UnknownVirtual6C8(), UnknownVirtual6D0(), UnknownVirtual6D8(), UnknownVirtual6E0(), UnknownVirtual6E8();
    virtual void UnknownVirtual6F0(), UnknownVirtual6F8(), UnknownVirtual700(), UnknownVirtual708(), UnknownVirtual710(), UnknownVirtual718();
    virtual void UnknownVirtual720(), UnknownVirtual728();
    virtual void OnEnterTrigger();  // name from the GrenadeProjectile override

    BGSProjectile* GetProjectileBase() const { return static_cast<BGSProjectile*>(data.pObjectReference); }

protected:
    bool CheckTriggerBox(TESObjectREFR* apTarget, COL_LAYER aeCollisionLayer);

public:
    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
    BSSoundHandle hSndHandle;                          // +1B0
    BSSoundHandle hSndCountdown;                       // +1B8
    BGSExplosion* pExplosion;                          // +1C0
    MagicItem* pSpell;                                 // +1C8
    MagicSystem::CastingSource eCastingSource;         // +1D0
    EffectSetting* pAVEffect;                          // +1D8
    NiPointer<QueuedFile> spProjectileDBFiles;         // +1E0
    uint64_t hMuzzleFlashDBHandle;                     // +1E8 BSResource::RHandleType<...>, not used here
    NiPointer<NiNode> spMuzzleFlashArt;                // +1F0
    BSMagicShaderParticles* pParticles;                // +1F8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;            // +200
    NiPointer<NiAVObject> spTargetLimbObj;             // +208
    NiAVObject* pClonePoolKey;                         // +210
    float fPower;                                      // +218
    float fSpeedMult;                                  // +21C
    float fRange;                                      // +220
    float fAge;                                        // +224
    float fDamage;                                     // +228
    float fAlpha;                                      // +22C
    float fExplosionTimer;                             // +230
    float fBlinkTimer;                                 // +234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;    // +238
};

// src: PC_PDB_2019 0x140fd5070
bool Projectile::CheckTriggerBox(TESObjectREFR* apTarget, COL_LAYER aeCollisionLayer)
{
    bool bHit = false;
    if (apTarget)
    {
        // A projectile whose collision layer has flag bit 0 set always counts; other references only on
        // the trigger, projectile zone and gas trap layers.
        bool bCheck = false;
        Projectile* pProjectile = apTarget->IsProjectile();
        if (pProjectile && pProjectile->GetProjectileBase()->pCollisionLayer
            && (pProjectile->GetProjectileBase()->pCollisionLayer->uiFlags & 1))
        {
            pProjectile->OnEnterTrigger();
            bCheck = true;
        }
        else if (aeCollisionLayer == L_TRIGGER || aeCollisionLayer == L_PROJECTILEZONE || aeCollisionLayer == L_GASTRAP)
        {
            bCheck = true;
        }

        if (bCheck)
        {
            unsigned int uiSourceFormID = 0;
            if (TESTrapListener::CheckTargetValid(apTarget, this))
            {
                TESForm* pSource = WeaponSource.pObject ? WeaponSource.pObject : pSpell;
                if (pSource)
                    uiSourceFormID = pSource->GetFormID();

                ActorCause* pCause = GetActorCause();
                BSPointerHandle<TESObjectREFR> hrefrCause = pCause ? pCause->hActor : BSUntypedPointerHandle_21_5_hNull;
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hrefrCause, spref);
                TESObjectREFR_Events::SendHit(apTarget, spref, uiSourceFormID, GetProjectileBase()->GetFormID(),
                                              BSFixedString::QEmptyString());
                bHit = true;
            }
        }
    }
    return bHit;
}
}   // namespace ns_Projectile_CheckTriggerBox

// @f4 0x140fd7470
namespace ns_Projectile_StartCountdownSound {
class BGSProjectile;
class HandleManager;
class TESObjectCELL;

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
class NiAVObject
{
public:
    virtual ~NiAVObject();
    long m_uiRefCount;          // 08
    void* m_pParent;            // 10
    void* m_spCollisionObject;  // 18
    void* m_pBound;             // 20
    void* m_pUserData;          // 28
    NiTransform m_kLocal;       // 30
    NiTransform m_kWorld;       // 70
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
    BGSProjectile* data_objectReference;    // e0  the base object
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (BSISoundDescriptor)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// src: RTTI (BGSSoundDescriptorForm: TESForm at 0, BSISoundDescriptor at 20)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

// src: RTTI (BGSProjectile: TESForm at 0 through its TESBoundObject base)
// src: modding-community layout (the base sub-objects and the projectile data up to the countdown sound at 108;
// only the sound is used here)
class BGSProjectile : public TESForm
{
public:
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    uint64_t unk68;                 // 68
    uint64_t unk70;                 // 70
    uint64_t unk78;                 // 78
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t unk90;                 // 90
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t unkc0;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t unkd0;                 // d0
    uint64_t unkd8;                 // d8
    uint64_t unke0;                 // e0
    uint64_t unke8;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t unkf8;                 // f8
    uint64_t unk100;                // 100
    BGSSoundDescriptorForm* pCountdownSound;    // 108
};

// src: PC_PDB_2019 (BSSoundHandle)
// src: modding-community layout (the sound id, then two flags)
class BSSoundHandle
{
public:
    void SetObjectToFollow(NiAVObject* apObject);   // src: PC_PDB_2019 0x141ac8720
    bool Play();                                    // src: PC_PDB_2019 0x141ac8040

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

// src: PC_PDB_2019 (BSAudioManager; no members are used here)
class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& arPoint) const;   // src: PC_PDB_2019 0x141accf10
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance,
        uint32_t auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra);         // src: PC_PDB_2019 0x141aca5d0
};

// src: PC_PDB_2019 0x141ac9a70 (BSAudioManager::QPlatformInstance)
BSAudioManager* BSAudioManager_QInstance();

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the target handle at 1ac, the countdown sound handle at 1b8, the flags at 260)
class Projectile : public TESObjectREFR
{
protected:
    // src: PC_PDB_2019 0x140fd7470
    void StartCountdownSound();

public:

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
    BSSoundHandle hSndHandle;               // 1b0
    BSSoundHandle hSndCountdown;            // 1b8
    void* pExplosion;                       // 1c0
    void* pSpell;                           // 1c8
    uint32_t eCastingSource;                // 1d0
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
    void* pWeaponObject;                    // 238
    void* spWeaponInstanceData;             // 240
    void* pAmmoSource;                      // 248
    uint32_t EquipIndex;                    // 250
    float fDistanceMoved;                   // 254
    float fMovementDelta;                   // 258
    float fScale;                           // 25c
    uint64_t uiFlags;                       // 260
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

// src: PC_PDB_2019 0x140fd7470
void Projectile::StartCountdownSound()
{
    // Nothing to play when the projectile's base object has no countdown sound.
    BGSSoundDescriptorForm* pSound = data_objectReference->pCountdownSound;
    if (!pSound)
        return;

    // The sound follows the projectile's own 3D; a projectile without 3D that is flagged to follow its desired
    // target uses the target's 3D instead.
    NiAVObject* p3D = TESObjectREFR::Get3D();
    // Q14: the flag bit is tested on the byte of the shifted flags; testing it on the full 64-bit value
    // compiles to a bit test and turns the registers of this and the 3D round.
    if (!p3D && ((uint8_t)(uiFlags >> 10) & 1)) {
        // Q14: the handle is looked up through a local copy, and the looked-up pointer is copied into a second
        // holder that owns the release; passing the member itself, or a single holder with a destructor handed
        // straight to the lookup, compiles to different code.
        BSPointerHandle<TESObjectREFR> hTarget = hDesiredTarget;
        BSScopedHandleRef<TESObjectREFR> sptarget(LookupRefByHandle(hTarget));
        p3D = sptarget ? sptarget->Get3D() : 0;
    }

    // Start the countdown sound at the listener's distance from the 3D and attach it to the 3D.
    float fDistance = p3D ? BSAudioManager_QInstance()->GetListenerDistance(p3D->m_kWorld.m_Translate) : 0.0f;
    // Q14: the sound is read from the base object again; using the pointer tested above compiles to different
    // code (18 bytes shorter).
    BSISoundDescriptor* pDescriptor = data_objectReference->pCountdownSound;
    if (BSAudioManager_QInstance()->GetSoundHandle(hSndCountdown, *pDescriptor, fDistance, 0x10, 0)) {
        hSndCountdown.SetObjectToFollow(p3D);
        hSndCountdown.Play();
    }
}
}   // namespace ns_Projectile_StartCountdownSound

// @f4 0x140fd7850
namespace ns_Projectile_RequestArt {
extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

class BSFixedString
{
public:
    uint32_t QLength() const;
    void* pData;
};

class TESModel
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual const char* GetModel();
    BSFixedString cModel;
};

struct TESBoundObject_140fd7850
{
    uint8_t unk00[0x78];
    TESModel model;
    uint8_t unk88[0x38];
    uint32_t uiFlags;
    uint8_t unkc4[0x8c];
    TESModel muzzleFlashModel;
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_CRITICAL };

class QueuedFile
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    void QueueMe();
    virtual void DeleteThis(uint32_t auiFlags);
    uint8_t unk08[0x28];
    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&iRefCount);
        if (count == 0)
            DeleteThis(1);
        return count;
    }
    volatile long iRefCount;
    uint8_t unk34[0x2c];
};

template<class T> class NiPointer
{
public:
    NiPointer& operator=(T* apObject);
    T* pObject;
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType() : uiUnk(0)
            {
                b0 = 1;
                b1 = 0;
                b2 = 1;
                b3 = 1;
                b4 = 1;
                b5 = 1;
            }
            uint64_t uiUnk;
            uint8_t b0 : 1;
            uint8_t b1 : 1;
            uint8_t b2 : 1;
            uint8_t b3 : 1;
            uint8_t b4 : 1;
            uint8_t b5 : 1;
            uint8_t b6 : 1;
            uint8_t b7 : 1;
        };
    };
    struct ModelHandle
    {
        void* pEntry;
    };
    int BSModelDB_Request(const char* apFilename, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, uint32_t auiFlags);
    inline int Request(const char* apFilename, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, uint32_t auiFlags)
    {
        return BSModelDB_Request(apFilename, arHandle, arArgs, auiFlags);
    }
}

class BSMagicShaderParticles
{
public:
    void Load(const char* apName, bool abFlag);
};

namespace TESModelDB
{
    class TESQueuedHandles
    {
    public:
        void AddRequest(TESModel* apModel, const BSModelDB::DBTraits::ArgsType& arArgs);
    };
}

namespace AnimationSystemUtils
{
    class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles
    {
    public:
        uint8_t unk00[0xd0];
        void SetCallback(void* apCallback, void* apData) { pCallback = apCallback; pCallbackData = apData; }
        void* pCallbackData;
        void* pCallback;
    };
}

struct BSTSmartPointerGamebryoRefCount;

template<class T, class RC = BSTSmartPointerGamebryoRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template<class T> class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(QueuedFile* apParent) : pItem(0), pParent(apParent), uiUnk(0) {}
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (pItem)
        {
            pItem->QueueMe();
            QueuedFile* p = pItem;
            if (p)
                p->DecRefCount();
        }
    }
    const BSTSmartPointer<T>& operator->();
    QueuedFile* pItem;
    QueuedFile* pParent;
    uint32_t uiUnk;
};

extern uint8_t Projectile_AnimationsLoadedCallback;

inline bool Bit_140fd7850(uint64_t f, int n) { return (f >> n) & 1; }

class Projectile
{
private:
    void RequestArt();
public:
    virtual void Unk000();
    uint8_t unk008[0xb0];
    void* pLoadedData;
    uint8_t unkc0[0x20];
    TESBoundObject_140fd7850* pObjectReference;
    uint8_t unke8[0x38];
    uint32_t uiImpactCount;
    uint8_t unk124[0xbc];
    NiPointer<QueuedFile> spProjectileDBFiles;
    BSModelDB::ModelHandle hMuzzleFlashDBHandle;
    uint8_t unk1f0[8];
    BSMagicShaderParticles* pParticles;
    uint8_t unk200[0x60];
    uint64_t uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;
};

typedef TESModel* (*GetModelFn_140fd7850)(Projectile*);

// src: PC_PDB_2019 0x140fd7850 (Game/Ai/Combat/Projectile.cpp)
void Projectile::RequestArt()
{
    if (bArtRequested)
        return;
    if (!pObjectReference)
        return;
    if (!pLoadedData)
        return;
    if (Bit_140fd7850(uiFlags, 25))
    {
        if (!uiImpactCount)
            return;
        if (Bit_140fd7850(uiFlags, 22))
            return;
    }
    MemoryContextScope scope(0x6a);
    if (pObjectReference->model.cModel.QLength() && !Bit_140fd7850(uiFlags, 1))
    {
        bAnimationsLoaded = false;
        spProjectileDBFiles = new QueuedFile(IO_TASK_PRIORITY_CRITICAL, 0, true);
        BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> queuedWithAnim(spProjectileDBFiles.pObject);
        queuedWithAnim->SetCallback(&Projectile_AnimationsLoadedCallback, this);
        BSModelDB::DBTraits::ArgsType args;
        queuedWithAnim->AddRequest(
            reinterpret_cast<GetModelFn_140fd7850>((*reinterpret_cast<void***>(this))[0x480 / 8])(this), args);
        if (pParticles)
            pParticles->Load(pObjectReference->model.GetModel(), false);
    }
    if (Bit_140fd7850(pObjectReference->uiFlags, 3) && pObjectReference->muzzleFlashModel.cModel.QLength())
    {
        BSModelDB::DBTraits::ArgsType argstype;
        BSModelDB::BSModelDB_Request(pObjectReference->muzzleFlashModel.GetModel(), hMuzzleFlashDBHandle, argstype, 0);
    }
    bArtRequested = true;
}
}   // namespace ns_Projectile_RequestArt

// @f4 0x140fdb250
namespace ns_BSTArray_ConditionalRemove_lambda_5c3f1ea4_bool {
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
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// Projectile: only the fields read here (a cell pointer at 0xb8, a count at 0x120, flags at 0x260; names assumed)
class Projectile
{
public:
    char cData[0xb8];
    void* pParentCell;          // 0xb8
    char cData2[0x60];
    unsigned int uiCount120;    // 0x120
    char cData3[0x13c];
    unsigned __int64 uiFlags;   // 0x260

    bool IsFlagSet(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer: the object it keeps alive)
template <class Interface>
class BSPointerHandleSmartPointer
{
public:
    Projectile* get() const { return pObject; }

    Projectile* pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectileHandle;

// The lambda that marks projectiles to drop: gone, without a cell, or finished.
class lambda_5c3f1ea466157aee1d324f1da157560e
{
public:
    BSContainer::ForEachResult operator()(const ProjectileHandle& arspProjectile, bool& rbRemove) const
    {
        Projectile* pProjectile = arspProjectile.get();
        if (!pProjectile || !pProjectile->pParentCell)
            rbRemove = true;
        else if (pProjectile->IsFlagSet(25) && (pProjectile->uiCount120 == 0 || pProjectile->IsFlagSet(22)))
            rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140fdb250
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<ProjectileHandle>::ConditionalRemove<lambda_5c3f1ea466157aee1d324f1da157560e>(
    const lambda_5c3f1ea466157aee1d324f1da157560e& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_5c3f1ea4_bool

// @f4 0x140fdb340
namespace ns_BSTArray_ConditionalRemove_lambda_8640bcf2_bool {
// src: PC_PDB_2019 0x1403cd810
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >,BSTArrayHeapAllocator>::ConditionalRemove<lambda> (Shared/TESForms/World/TESObjectCELL.cpp):
// walks the references, asks the functor about each one and takes out every one it marks for deletion.

class TESObjectREFR;

template <class A, class B> class BSPointerHandleManagerInterface;
class Projectile;
class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<T>, reduced)
template <class T>
class BSPointerHandleSmartPointer
{
public:
    T* m_pObject;
};

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct CellReferenceRemoveFunctor;

// src: PC_PDB_2019 (<lambda_0a52b60d259b96c7ed2f6c50156a8cdb>::operator(), TESObjectCELL.cpp)
BSContainer::ForEachResult lambda_8640bcf2_operator_call(const CellReferenceRemoveFunctor* apFunctor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arRef,
                                         bool& abShouldDelete);

// The lambda of TESObjectCELL.cpp handed to ConditionalRemove.
struct CellReferenceRemoveFunctor
{
    BSContainer::ForEachResult operator()(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arRef, bool& abShouldDelete) const
    {
        return lambda_8640bcf2_operator_call(this, arRef, abShouldDelete);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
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

    iterator begin() { return iterator(this->size == 0 ? 0 : (T*)this->data); }
    iterator end() { return iterator(this->size == 0 ? 0 : (T*)this->data + this->size); }
    iterator at(unsigned int auiIndex) { return iterator(this->size == 0 ? 0 : (T*)this->data + auiIndex); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != end() && result == BSContainer::kContinue) {
            bool bshouldDelete = false;
            result = aFunctor(*it, bshouldDelete);
            if (bshouldDelete) {
                unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                if (abRemoveFast) {
                    RemoveFast(index, 1);
                    it = at(index);
                } else {
                    Remove(index, 1);
                    it = at(index);
                }
            } else {
                ++it;
            }
        }
    }
};

template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >, BSTArrayHeapAllocator>::ConditionalRemove<CellReferenceRemoveFunctor>(
    const CellReferenceRemoveFunctor& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_8640bcf2_bool

// @f4 0x140fdb440
namespace ns_BSTArray_ConditionalRemove_lambda_b505f105_bool {
// src: PC_PDB_2019 0x140fdb440
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,
// BSTArrayHeapAllocator>::ConditionalRemove<lambda> (Game/Ai/Combat/Projectile.cpp): drops the handles of projectiles
// that are gone or finished; a finished projectile that still exists is taken out of its cell, its 3D is released and
// it is queued for deferred deletion. Its lambda's type name cannot be written in source, so it is a FUN_ member here.

class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21, 5>, BSPointerHandle<T>)
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// src: PC_PDB_2019 (TESForm, TESObjectREFR, Projectile: only the fields read here)
class TESObjectCELL {
public:
    void RemoveReference(TESObjectREFR* apRef);
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    char unk000[0x14];
    uint32_t formID;                // 014
    char unk018[0xb8 - 0x18];
    TESObjectCELL* parentCell;      // 0b8
};

bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);  // TESObjectREFR::GetPersistFlagValue

class Projectile : public TESObjectREFR {
public:
    char unk0c0[0x120 - 0xc0];
    uint32_t uiImpacts;             // 120 (reasoned name)
    char unk124[0x260 - 0x124];
    uint64_t uiFlags;               // 260

    bool GetFlag22() const { return ((uiFlags >> 22) & 1) != 0; }
    bool GetFlag25() const { return ((uiFlags >> 25) & 1) != 0; }
};

class TESDataHandler {
public:
    bool IsFormIDCreated(uint32_t auiFormID);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;   // TESDataHandler::pinstanceS

class TaskQueueInterface {
public:
    void QueueSet3DNull(TESObjectREFR* apRef);
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface singleton

namespace DeferredDeleter {
    void Add(const BSPointerHandle<TESObjectREFR>& arHandle);
}

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
};

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<Interface>, reduced)
template <class Interface>
class BSPointerHandleSmartPointer {
public:
    Projectile* pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectileHandle;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda of Projectile.cpp handed to ConditionalRemove.
struct ProjectileCleanupFunctor {
    BSContainer::ForEachResult operator()(ProjectileHandle& arHandle, bool& abShouldDelete) const
    {
        Projectile* pProjectile = arHandle.pObject;
        if (!pProjectile) {
            abShouldDelete = true;
        } else if (!pProjectile->parentCell ||
                   (pProjectile->GetFlag25() && (!pProjectile->uiImpacts || pProjectile->GetFlag22()))) {
            if (BSTSingletonSDMBase_pinstanceS_17->IsFormIDCreated(pProjectile->formID) && !TESObjectREFR_GetRefPersists(pProjectile)) {
                if (pProjectile->parentCell)
                    pProjectile->parentCell->RemoveReference(pProjectile);
                TaskQueueInterface_pInstance->QueueSet3DNull(pProjectile);
                DeferredDeleter::Add(pProjectile->GetHandle());
            }
            abShouldDelete = true;
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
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

    __forceinline iterator begin() { return iterator(this->size == 0 ? 0 : (T*)this->data); }
    __forceinline iterator end() { return iterator(this->size == 0 ? 0 : (T*)this->data + this->size); }
    __forceinline iterator at(unsigned int auiIndex) { return iterator(this->size == 0 ? 0 : (T*)this->data + auiIndex); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    // ConditionalRemove<lambda>
    void ConditionalRemove(ProjectileCleanupFunctor& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != end() && result == BSContainer::kContinue) {
            bool bShouldDelete = false;
            result = aFunctor(*it, bShouldDelete);
            if (bShouldDelete) {
                unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                if (abRemoveFast) {
                    RemoveFast(index, 1);
                    it = at(index);
                } else {
                    Remove(index, 1);
                    it = at(index);
                }
            } else {
                ++it;
            }
        }
    }
};

template void BSTArray<ProjectileHandle, BSTArrayHeapAllocator>::ConditionalRemove(ProjectileCleanupFunctor& aFunctor,
                                                                                bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_b505f105_bool

// @f4 0x140fdb900
namespace ns_BSTArray_ConstructItems_u_int_u_int_Projectile {
struct __declspec(align(16)) NiRow {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};
struct NiMatrix3 {
    NiRow row[3];
    NiMatrix3& operator=(const NiMatrix3& other) {
        for (int i = 0; i < 3; ++i) {
            const NiRow& source = other.row[i];
            row[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
};

class NiAVObject {
public:
    unsigned char objectState[0x30];
    NiMatrix3 localRotation;
};

class Projectile;
struct ProjectileVTable {
    void* precedingMethods[0x8c];
    NiAVObject* (*Get3D)(const Projectile*);
};
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { value = 0; }
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21,5> > ProjectileHandle;
extern ProjectileHandle BSUntypedPointerHandle_21_5_hNull;
extern ProjectileHandle BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(Projectile* apPtr);

class HandleManager;
template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21,5> > GetHandle(T* ptr) {
        if (ptr && !(ptr->refCount & 0x3ff))
            return BSUntypedPointerHandle_21_5_hNull;
        return BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(ptr);
    }
};

class Projectile {
public:
    const ProjectileVTable* methods;
    unsigned char referenceState[0x20];
    long refCount;
    class WobbleControl {
        NiMatrix3 OriginalRotation;
        ProjectileHandle hProjectile;
        float fElapsedTime;
    public:
        WobbleControl(Projectile* projectile) : fElapsedTime(0.0f) {
            hProjectile = BSPointerHandleManagerInterface<Projectile, HandleManager>::GetHandle(projectile);
            NiAVObject* object = projectile->methods->Get3D(projectile);
            if (object)
                OriginalRotation = object->localRotation;
        }
    };
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140fdb900
void BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::ConstructItems<Projectile*>(
    unsigned aiStartIndex, unsigned aiCount, Projectile* aP0)
{
    Projectile::WobbleControl* next = static_cast<Projectile::WobbleControl*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Projectile::WobbleControl(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_Projectile

// @f4 0x142ab5e80
namespace ns_init_bProjectileDebug {
// src: PC_PDB_2019 0x142ab5e80: bProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5e80 and its atexit
// destructor 0x142be8ed0.
SettingT<INISettingCollection> bProjectileDebug("bProjectileDebug:Combat", false);
}   // namespace ns_init_bProjectileDebug

// @f4 0x142ab5ee0
namespace ns_init_bVATSProjectileDebug {
// src: PC_PDB_2019 0x142ab5ee0: bVATSProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5ee0 and its atexit
// destructor 0x142be8f10.
SettingT<INISettingCollection> bVATSProjectileDebug("bVATSProjectileDebug:Combat", false);
}   // namespace ns_init_bVATSProjectileDebug

// @f4 0x142be8ed0
namespace ns_atexit_bProjectileDebug {
// src: PC_PDB_2019 0x142ab5e80: bProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5e80 and its atexit
// destructor 0x142be8ed0.
SettingT<INISettingCollection> bProjectileDebug("bProjectileDebug:Combat", false);
}   // namespace ns_atexit_bProjectileDebug

// @f4 0x142be8f10
namespace ns_atexit_bVATSProjectileDebug {
// src: PC_PDB_2019 0x142ab5ee0: bVATSProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5ee0 and its atexit
// destructor 0x142be8f10.
SettingT<INISettingCollection> bVATSProjectileDebug("bVATSProjectileDebug:Combat", false);
}   // namespace ns_atexit_bVATSProjectileDebug

// @f4 0x142be9080
namespace ns_atexit_fProjectileDebugDuration {
// src: PC_PDB_2019 0x142ab6000: fProjectileDebugDuration. One definition, two functions: its dynamic initializer 0x142ab6000 and its atexit
// destructor 0x142be9080.
SettingT<INISettingCollection> fProjectileDebugDuration("fProjectileDebugDuration:Combat", 5.0f);
}   // namespace ns_atexit_fProjectileDebugDuration

// @f4 0x142be90c0
namespace ns_atexit_fProjectileDefaultWaterSplashSize {
// src: PC_PDB_2019 0x142ab6070: fProjectileDefaultWaterSplashSize. One definition, two functions: its dynamic initializer 0x142ab6070 and its atexit
// destructor 0x142be90c0.
SettingT<INISettingCollection> fProjectileDefaultWaterSplashSize("fProjectileDefaultWaterSplashSize:Combat", 10.0f);
}   // namespace ns_atexit_fProjectileDefaultWaterSplashSize

// @f4 0x142be9100
namespace ns_atexit_fProjectileMaxPenetration {
// src: PC_PDB_2019 0x142ab60e0: fProjectileMaxPenetration. One definition, two functions: its dynamic initializer 0x142ab60e0 and its atexit
// destructor 0x142be9100.
SettingT<INISettingCollection> fProjectileMaxPenetration("fProjectileMaxPenetration:Combat", 120.0f);
}   // namespace ns_atexit_fProjectileMaxPenetration

// @f4 0x142be9140
namespace ns_atexit_fProjectileNearMissDist {
// src: PC_PDB_2019 0x142ab6150: fProjectileNearMissDist. One definition, two functions: its dynamic initializer 0x142ab6150 and its atexit
// destructor 0x142be9140.
SettingT<INISettingCollection> fProjectileNearMissDist("fProjectileNearMissDist:Combat", 400.0f);
}   // namespace ns_atexit_fProjectileNearMissDist
