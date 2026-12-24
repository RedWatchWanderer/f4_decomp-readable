// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3A.h"

// @f4 0x140fcb6d0
namespace ns_Projectile_Initialize {
class IntrusiveSharedObject : public NiRefObject {};

class NiAVObject : public IntrusiveSharedObject {};

class BSFixedString {
public:
    const char* pString;
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apScene, const BSFixedString& aName, bool abTestScenegraph, bool abDefer);
};

class IntrusiveObjectPtr {
public:
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* apObject);
    IntrusiveSharedObject* pObject;
};

class BGSBodyPart {
public:
    char data[8];
    BSFixedString targetName;
};

class BGSBodyPartDefs {
public:
    enum LIMB_ENUM { LIMB_NONE = -1 };
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aType) const;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((newRefCount & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned refCount;
};

class TESForm {
public:
    virtual ~TESForm();
    char formData[0x12];
    unsigned char formType;
    char formData2[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void RefMethod1();
    virtual void RefMethod2();
    virtual void RefMethod3();
    virtual void RefMethod4();
    virtual void RefMethod5();
    virtual void RefMethod6();
    virtual void RefMethod7();
    virtual void RefMethod8();
    virtual void RefMethod9();
    virtual void RefMethod10();
    virtual void RefMethod11();
    virtual void RefMethod12();
    virtual void RefMethod13();
    virtual void RefMethod14();
    virtual void RefMethod15();
    virtual void RefMethod16();
    virtual void RefMethod17();
    virtual void RefMethod18();
    virtual void RefMethod19();
    virtual void RefMethod20();
    virtual void RefMethod21();
    virtual void RefMethod22();
    virtual void RefMethod23();
    virtual void RefMethod24();
    virtual void RefMethod25();
    virtual void RefMethod26();
    virtual void RefMethod27();
    virtual void RefMethod28();
    virtual void RefMethod29();
    virtual void RefMethod30();
    virtual void RefMethod31();
    virtual void RefMethod32();
    virtual void RefMethod33();
    virtual void RefMethod34();
    virtual void RefMethod35();
    virtual void RefMethod36();
    virtual void RefMethod37();
    virtual void RefMethod38();
    virtual void RefMethod39();
    virtual void RefMethod40();
    virtual void RefMethod41();
    virtual void RefMethod42();
    virtual void RefMethod43();
    virtual void RefMethod44();
    virtual void RefMethod45();
    virtual void RefMethod46();
    virtual void RefMethod47();
    virtual void RefMethod48();
    virtual void RefMethod49();
    virtual void RefMethod50();
    virtual void RefMethod51();
    virtual void RefMethod52();
    virtual void RefMethod53();
    virtual void RefMethod54();
    virtual void RefMethod55();
    virtual void RefMethod56();
    virtual void RefMethod57();
    virtual void RefMethod58();
    virtual void RefMethod59();
    virtual void RefMethod60();
    virtual void RefMethod61();
    virtual void RefMethod62();
    virtual void RefMethod63();
    virtual void RefMethod64();
    virtual void RefMethod65();
    virtual void RefMethod66();
    virtual void RefMethod67();
    virtual void RefMethod68();
    virtual void RefMethod69();
    virtual void RefMethod70();
    virtual void RefMethod71();
    virtual void RefMethod72();
    virtual void RefMethod73();
    virtual void RefMethod74();
    virtual void RefMethod75();
    virtual void RefMethod76();
    virtual void RefMethod77();
    virtual void RefMethod78();
    virtual void RefMethod79();
    virtual void RefMethod80();
    virtual void RefMethod81();
    virtual void RefMethod82();
    virtual void RefMethod83();
    virtual void RefMethod84();
    virtual void RefMethod85();
    virtual void RefMethod86();
    virtual void RefMethod87();
    virtual void RefMethod88();
    virtual void RefMethod89();
    virtual void RefMethod90();
    virtual void RefMethod91();
    virtual void RefMethod92();
    virtual void RefMethod93();
    virtual void RefMethod94();
    virtual void RefMethod95();
    virtual void RefMethod96();
    virtual void RefMethod97();
    virtual void RefMethod98();
    virtual void RefMethod99();
    virtual void RefMethod100();
    virtual void RefMethod101();
    virtual void RefMethod102();
    virtual void RefMethod103();
    virtual void RefMethod104();
    virtual void RefMethod105();
    virtual void RefMethod106();
    virtual void RefMethod107();
    virtual void RefMethod108();
    virtual void RefMethod109();
    virtual void RefMethod110();
    virtual void RefMethod111();
    virtual void RefMethod112();
    virtual void RefMethod113();
    virtual void RefMethod114();
    virtual void RefMethod115();
    virtual void RefMethod116();
    virtual void RefMethod117();
    virtual void RefMethod118();
    virtual void RefMethod119();
    virtual void RefMethod120();
    virtual void RefMethod121();
    virtual void RefMethod122();
    virtual void RefMethod123();
    virtual void RefMethod124();
    virtual void RefMethod125();
    virtual void RefMethod126();
    virtual void RefMethod127();
    virtual void RefMethod128();
    virtual void RefMethod129();
    virtual void RefMethod130();
    virtual void RefMethod131();
    virtual void RefMethod132();
    virtual void RefMethod133();
    virtual void RefMethod134();
    virtual void RefMethod135();
    virtual void RefMethod136();
    virtual void RefMethod137();
    virtual void RefMethod138();
    virtual void RefMethod139();
    virtual NiAVObject* Get3D() const;
    char refData[0x110 - 0x30];
};

class Actor : public TESObjectREFR {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct SmartPtr;
bool ResolveHandle(const unsigned*, SmartPtr&);
struct SmartPtr {
    TESObjectREFR* p;
    __forceinline SmartPtr(unsigned ahHandle) : p(0) { ResolveHandle(&ahHandle, *this); }
    ~SmartPtr() { if (p) p->DecRefCount(); }
    void Set(TESObjectREFR* value) {
        TESObjectREFR* old = p;
        if (old != value) {
            if (value)
                value->IncRefCount();
            p = value;
            if (old)
                old->DecRefCount();
        }
    }
};

inline bool ResolveHandle(const unsigned* ahHandle, SmartPtr& out)
{
    if (*ahHandle) {
        unsigned index = *ahHandle & 0x1fffff;
        unsigned age = *ahHandle & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out.Set(static_cast<TESObjectREFR*>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age || (out.p->refCount >> 11) != index)
            out.Set(0);
    } else
        out.Set(0);
    return out.p != 0;
}

class Projectile : public TESObjectREFR {
public:
    class Manager {
    public:
        void Add(Projectile* apProjectile);
    };
    virtual void ProjMethod141();
    virtual void ProjMethod142();
    virtual void ProjMethod143();
    virtual void ProjMethod144();
    virtual void ProjMethod145();
    virtual void ProjMethod146();
    virtual void ProjMethod147();
    virtual void ProjMethod148();
    virtual void ProjMethod149();
    virtual void ProjMethod150();
    virtual void ProjMethod151();
    virtual void ProjMethod152();
    virtual void ProjMethod153();
    virtual void ProjMethod154();
    virtual void ProjMethod155();
    virtual void ProjMethod156();
    virtual void ProjMethod157();
    virtual void ProjMethod158();
    virtual void ProjMethod159();
    virtual void ProjMethod160();
    virtual void ProjMethod161();
    virtual void ProjMethod162();
    virtual void ProjMethod163();
    virtual void ProjMethod164();
    virtual void ProjMethod165();
    virtual void ProjMethod166();
    virtual void ProjMethod167();
    virtual void ProjMethod168();
    virtual void ProjMethod169();
    virtual void ProjMethod170();
    virtual void ProjMethod171();
    virtual void ProjMethod172();
    virtual void ProjMethod173();
    virtual void ProjMethod174();
    virtual void ProjMethod175();
    virtual void ProjMethod176();
    virtual void ProjMethod177();
    virtual void ProjMethod178();
    virtual void ProjMethod179();
    virtual void ProjMethod180();
    virtual void ProjMethod181();
    virtual void ProjMethod182();
    virtual void ProjMethod183();
    virtual void ProjMethod184();
    virtual void ProjMethod185();
    virtual void ProjMethod186();
    virtual void ProjMethod187();
    virtual void ProjMethod188();
    virtual void ProjMethod189();
    virtual void ProjMethod190();
    virtual void ProjMethod191();
    virtual void ProjMethod192();
    virtual void ProjMethod193();
    virtual void ProjMethod194();
    virtual void ProjMethod195();
    virtual void ProjMethod196();
    virtual void ProjMethod197();
    virtual void ProjMethod198();
    virtual void ProjMethod199();
    virtual void ProjMethod200();
    virtual void ProjMethod201();
    virtual void ProjMethod202();
    virtual void ProjMethod203();
    virtual void ProjMethod204();
    virtual void ProjMethod205();
    virtual void ProjMethod206();
    virtual void ProjMethod207();
    virtual void ProjMethod208();
    virtual void ProjMethod209();
    virtual void ProjMethod210();
    virtual void ProjMethod211();
    virtual void ProjMethod212();
    virtual void ProjMethod213();
    virtual void ProjMethod214();
    virtual void ProjMethod215();
    virtual void ProjMethod216();
    virtual void ProjMethod217();
    virtual void ProjMethod218();
    virtual void ProjMethod219();
    virtual void ProjMethod220();
    virtual void ProjMethod221();
    virtual void ProjMethod222();
    virtual void ProjMethod223();
    virtual void ProjMethod224();
    virtual void ProjMethod225();
    virtual void ProjMethod226();
    char projData1[0x1ac - 0x110];
    unsigned hDesiredTarget;
    char projData2[0x200 - 0x1b0];
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;
    char projData3[4];
    IntrusiveObjectPtr spTargetLimbObj;
    char projData4[0x260 - 0x210];
    unsigned long long uiFlags;
    bool flag(unsigned n) const { return static_cast<unsigned char>(uiFlags >> n) & 1; }
    void Initialize();
private:
    void RequestArt();
protected:
    bool Check3DLoaded();
};

extern Projectile::Manager* BSTSingletonSDMBase_pinstanceS_42;

// src: PC_PDB_2019 0x140fcb6d0
void Projectile::Initialize()
{
    SmartPtr sptarget(hDesiredTarget);
    if (sptarget.p && eTargetLimb != BGSBodyPartDefs::LIMB_NONE) {
        Actor* pActor = sptarget.p->formType == 0x41 ? static_cast<Actor*>(sptarget.p) : 0;
        BGSBodyPartData* pData = pActor ? pActor->GetBodyPartData() : 0;
        NiAVObject* sp3D = sptarget.p->Get3D();
        if (sp3D)
            sp3D->IncRefCount();
        if (pActor && pData && sp3D) {
            BGSBodyPart* pPart = pData->GetBodyPart(eTargetLimb);
            if (pPart)
                spTargetLimbObj = BSUtilities::GetObjectByName(sp3D, pPart->targetName, true, true);
        }
        if (sp3D)
            sp3D->DecRefCount();
    }
    ProjMethod226();
    if (!flag(16)) {
        RequestArt();
        if (flag(0))
            Check3DLoaded();
        BSTSingletonSDMBase_pinstanceS_42->Add(this);
        uiFlags |= 0x10000;
    }
}
}   // namespace ns_Projectile_Initialize

// @f4 0x140fcba30
namespace ns_Projectile_InitHavok {
extern __declspec(thread) unsigned etMemContextS_2; // thread memory context

struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned current) : previous(etMemContextS_2) {
    etMemContextS_2 = current;
  }
  ~MemoryContextScope() { etMemContextS_2 = previous; }
};

class hknpShape : public hkReferencedObject {
public:
  enum ScaleMode { SCALE_SURFACE, SCALE_VERTICES };
};
struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId
    : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> {
  hknpBodyQualityId() {}
  explicit hknpBodyQualityId(int value)
      : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>(value) {}
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> {
  hknpMaterialId() {}
  explicit hknpMaterialId(int value)
      : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(value) {}
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {
  hknpMotionId() {}
  explicit hknpMotionId(int value)
      : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
  static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags { PROJECTILE_BODY_FLAG = 0x100 };

struct hknpBodyCinfo {
  hknpBodyCinfo();

  const hknpShape *m_shape;
  hkUint32 m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  hkUint32 m_collisionFilterInfo;
  hkFlags<hknpBodyFlags, hkUint32> m_flags;
  hkReal m_collisionLookAheadDistance;
  const char *m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkVector4f m_orientation;
  hkUlong m_spuFlags;
  hkReferencedObject *m_localFrame;
};

struct hknpMaterial {
  hknpMaterial();
  void synchronizeFlags();

  const char *m_name;
  hkUint32 m_isExclusive;
  hkInt32 m_flags;
  hkUint8 m_triggerType;
  char materialState[0x3f];
};

class hknpMotionCinfo {
public:
  unsigned short m_motionPropertiesId;
  hkBool m_enableDeactivation;
  float m_inverseMass, m_massFactor, m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity, m_angularVelocity;
  hknpMotionCinfo();
  void initializeAsKeyFramed(const hknpBodyCinfo *, int);
};
extern void *operator_new(size_t) throw();
class hknpPhysicsSystemData : public hkReferencedObject {
public:
  hknpPhysicsSystemData();

  hkArray<hknpMaterial> m_materials;
  hkArray<char> m_motionProperties;
  hkArray<hknpMotionCinfo> m_motionCinfos;
  hkArray<hknpBodyCinfo> m_bodyCinfos;
  hkArray<char> m_constraintCinfos;
  hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
  const char *m_name;
};

class bhkPhysicsSystem {
public:
  void *operator new(size_t size) throw() { return operator_new(size); }
  bhkPhysicsSystem(hknpPhysicsSystemData &data);
  char systemState[0x28];
};

class bhkWorld;
class NiAVObject;
class TESObjectCELL;
class BGSProjectile;
class bhkNPCollisionObject {
public:
  struct Methods {
    void *destroy;
    void (*DeleteThis)(bhkNPCollisionObject *);
    void *objectMethods[38];
    void (*SetSceneObject)(bhkNPCollisionObject *, NiAVObject *);
    void *bodyMethods[4];
    void (*CreateInstance)(bhkNPCollisionObject *, bhkWorld *);
    void (*SetWorld)(bhkNPCollisionObject *, bhkWorld *);
  } *methods;
  long refCount;
  NiAVObject *sceneObject;
  char collisionState[0x30 - 0x18];
};
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {
public:
  static void *operator new(size_t n) throw() { return operator_new(n); }
  bhkNPCollisionObjectUnlinked(unsigned, bhkPhysicsSystem &);
};
class Projectile;
struct ProjectileMethods {
  void *baseMethods[140];
  NiAVObject *(*Get3D)(Projectile *);
  void *referenceMethods[60];
  bool (*IsBeamProjectile)(Projectile *);
  void *projectileMethods[22];
  unsigned (*GetCollisionGroup)(Projectile *);
  hknpShape *(*GetCollisionShape)(Projectile *);
};
struct Projectile3DState {
  char data[0x20];
  unsigned short flags;
};
class Projectile {
public:
  ProjectileMethods *methods;
  char referenceState[0xb8 - 8];
  TESObjectCELL *parentCell;
  char transform[0x10];
  NiPoint3 location;
  BGSProjectile *objectReference;
  void *extraData;
  Projectile3DState *loadedData;
  char runtimeState[0x170 - 0xf8];
  bhkNPCollisionObject *spCollisionObject;
  bool PhysicsInitialized() const {
    if (!loadedData)
      return false;
    return (loadedData->flags & 1) != 0;
  }
  void InitHavok();
};
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *);
extern void bhkUtilFunctions_RemoveHavokFromSceneGraph(NiAVObject *);
extern int BGSProjectile_GetCollisionLayer(const BGSProjectile *);
extern void hkReferencedObject_removeReference(const hkReferencedObject *);
extern void *NiPointer_bhkNPCollisionObject_operator_assign_bhkNPCollisionObject(void *, bhkNPCollisionObject *);
extern void Projectile_HandleNew3D(Projectile *, NiAVObject *);
struct bhkIAddToWorld;
extern bool bhkWorld_AddObjects(bhkWorld *, NiAVObject *, bool, bool, unsigned, bool,
                          const bhkIAddToWorld *);
extern bool bhkNPCollisionObject_HasInstance(const bhkNPCollisionObject *);
extern void Projectile_Kill(Projectile *);
extern void Projectile_SetPosition(Projectile *, const NiPoint3 &);
// src: PC_PDB_2019 0x140fcba30
void Projectile::InitHavok() {
  if (PhysicsInitialized() || !parentCell)
    return;
  bhkWorld *world = TESObjectCELL_GetbhkWorld(parentCell);
  if (!world || methods->IsBeamProjectile(this))
    return;
  NiAVObject *object = methods->Get3D(this);
  unsigned group = methods->GetCollisionGroup(this);
  if (!spCollisionObject) {
    bhkUtilFunctions_RemoveHavokFromSceneGraph(object);
    hknpShape *shape = methods->GetCollisionShape(this);
    hknpPhysicsSystemData *data = new hknpPhysicsSystemData;
    hknpBodyCinfo &body = data->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = BGSProjectile_GetCollisionLayer(objectReference) | (group << 16);
    body.m_shape = shape;
    body.m_motionId = hknpMotionId(data->m_motionCinfos.getSize());
    body.m_flags.orWith(PROJECTILE_BODY_FLAG);
    hknpMotionCinfo &motion = data->m_motionCinfos.expandOne();
    motion.initializeAsKeyFramed(&body, 1);
    motion.m_motionPropertiesId = 0xffff;
    body.m_materialId = hknpMaterialId(data->m_materials.getSize());
    data->m_materials.expandOne();
    data->m_referencedObjects.pushBack(shape);
    bhkPhysicsSystem *system = new bhkPhysicsSystem(*data);
    hkReferencedObject_removeReference(data);
    {
      MemoryContextScope context(65);
      NiPointer_bhkNPCollisionObject_operator_assign_bhkNPCollisionObject(&spCollisionObject,
                    new bhkNPCollisionObjectUnlinked(0, *system));
      spCollisionObject->methods->SetSceneObject(spCollisionObject, object);
      spCollisionObject->methods->CreateInstance(spCollisionObject, world);
      spCollisionObject->methods->SetWorld(spCollisionObject, world);
    }
    Projectile_HandleNew3D(this, object);
  }
  if (object != spCollisionObject->sceneObject) {
    Projectile_HandleNew3D(this, object);
    bhkWorld_AddObjects(world, object, true, false, group, false, 0);
  }
  if (!bhkNPCollisionObject_HasInstance(spCollisionObject)) {
    bhkNPCollisionObject *old = spCollisionObject;
    if (old) {
      spCollisionObject = 0;
      if (!_InterlockedDecrement(&old->refCount))
        old->methods->DeleteThis(old);
    }
    Projectile_Kill(this);
  }
  Projectile_SetPosition(this, location);
  if (loadedData)
    loadedData->flags |= 1;
}
}   // namespace ns_Projectile_InitHavok

// @f4 0x140fcbf00
#pragma push_macro("VSLOT")
namespace ns_Projectile_Load3D {
class NiAVObject;

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;                // 00
    void* pCamera;              // 08 NiCamera*
    uint32_t uiFlags;           // 10
    uint32_t uiRenderObjects;   // 14
    uint32_t uiFadeNodeDepth;   // 18
};

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);   // NiAVObject::Update
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC,
        KEYFRAMED,
        FROZEN,
        DEBRIS,
        NUM_PRESETS
    };
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abAllowActivate);

    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dc7b90 / 0x141dcb240)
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

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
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

class TESObjectCELL
{
public:
    bhkWorld* TESObjectCELL_GetbhkWorld();   // TESObjectCELL::GetbhkWorld
};

#define VSLOT(n) virtual void VirtualSlot##n();

class TESObjectREFR
{
public:
    VSLOT(000) VSLOT(001) VSLOT(002) VSLOT(003) VSLOT(004) VSLOT(005) VSLOT(006) VSLOT(007) VSLOT(008) VSLOT(009)
    VSLOT(010) VSLOT(011) VSLOT(012) VSLOT(013) VSLOT(014) VSLOT(015) VSLOT(016) VSLOT(017) VSLOT(018) VSLOT(019)
    VSLOT(020) VSLOT(021) VSLOT(022) VSLOT(023) VSLOT(024) VSLOT(025) VSLOT(026) VSLOT(027) VSLOT(028) VSLOT(029)
    VSLOT(030) VSLOT(031) VSLOT(032) VSLOT(033) VSLOT(034) VSLOT(035) VSLOT(036) VSLOT(037) VSLOT(038) VSLOT(039)
    VSLOT(040) VSLOT(041) VSLOT(042) VSLOT(043) VSLOT(044) VSLOT(045) VSLOT(046) VSLOT(047) VSLOT(048) VSLOT(049)
    VSLOT(050) VSLOT(051) VSLOT(052) VSLOT(053) VSLOT(054) VSLOT(055) VSLOT(056) VSLOT(057) VSLOT(058) VSLOT(059)
    VSLOT(060) VSLOT(061) VSLOT(062) VSLOT(063) VSLOT(064) VSLOT(065) VSLOT(066) VSLOT(067) VSLOT(068) VSLOT(069)
    VSLOT(070) VSLOT(071) VSLOT(072) VSLOT(073) VSLOT(074) VSLOT(075) VSLOT(076) VSLOT(077) VSLOT(078) VSLOT(079)
    VSLOT(080) VSLOT(081) VSLOT(082) VSLOT(083) VSLOT(084) VSLOT(085) VSLOT(086) VSLOT(087) VSLOT(088) VSLOT(089)
    VSLOT(090) VSLOT(091) VSLOT(092) VSLOT(093) VSLOT(094) VSLOT(095) VSLOT(096) VSLOT(097) VSLOT(098) VSLOT(099)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159)
    VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169)
    VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189)
    VSLOT(190) VSLOT(191) VSLOT(192) VSLOT(193) VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199)
    VSLOT(200) VSLOT(201) VSLOT(202) VSLOT(203) VSLOT(204) VSLOT(205)
    virtual void VirtualSlot206(NiAVObject* apObject3D);   // slot 206 (+0x670)
    virtual NiAVObject* Load3D(bool abBackgroundLoading);

    uint8_t pad008[0xb8 - 0x8];
    TESObjectCELL* parentCell;   // B8
};

class Projectile : public TESObjectREFR
{
public:
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
};

// src: PC_PDB_2019 0x140fcbf00
NiAVObject* Projectile::Load3D(bool abBackgroundLoading)
{
    NiAVObject* p3D = TESObjectREFR::Load3D(abBackgroundLoading);
    if (p3D)
    {
        VirtualSlot206(p3D);
        if (parentCell)
        {
            bhkWorldLock lock(parentCell->TESObjectCELL_GetbhkWorld(), bhkWorldLock::kWrite);
            bhkWorld::SetMotion(p3D, hknpMotionPropertiesId::KEYFRAMED, true, false, true);
        }
        NiUpdateData data;
        p3D->Update(data);
    }
    return p3D;
}
}   // namespace ns_Projectile_Load3D
#pragma pop_macro("VSLOT")

// @f4 0x140fcf690
namespace ns_Projectile_GetMineReactsToTarget {
class HandleManager;
class TESFaction;
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}
    // src: reasoned name (the same handle seen as a handle of a related class)
    template <class U>
    explicit BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : m_handle(arHandle.m_handle) {}

    template <class U>
    bool operator==(const BSPointerHandle<U, Handle>& arHandle) const
    {
        return m_handle.m_handle == arHandle.m_handle.m_handle;
    }
    template <class U>
    bool operator!=(const BSPointerHandle<U, Handle>& arHandle) const
    {
        return m_handle.m_handle != arHandle.m_handle.m_handle;
    }

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (the number of references, held in the low 10 bits of the count)
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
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
// only IsDead in slot c0 is used here, the others carry their slot numbers)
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
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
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
    virtual void Virtualbe(); virtual void Virtualbf();
    // src: PC_PDB_2019 0x14040f520 (slot c0)
    virtual bool IsDead(bool abNotEssential) const;
    virtual void Virtualc1(); virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4();
    virtual void Virtualc5();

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

// src: PC_PDB_2019 (FIGHT_REACTION)
enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
    FIGHT_REACTION_ENEMY = 1,
    FIGHT_REACTION_ALLY = 2,
    FIGHT_REACTION_FRIEND = 3
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140da3a30
    int GetFactionRank(const TESFaction* apFaction, bool abIsPlayer) const;
    // src: PC_PDB_2019 0x140da2fb0
    FIGHT_REACTION GetFactionFightReaction(Actor* apOther);
    // src: PC_PDB_2019 0x140da2610
    BSPointerHandle<Actor> GetCommandingActor() const;
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8)
class Projectile : public TESObjectREFR
{
public:
    bool GetMineReactsToTarget(Actor* apTarget, Actor* apShooterActor, TESFaction* apOwnerFaction);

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
    // src: PC_PDB_2019 0x1400229c0 (for Actor)
    // Makes a handle for the object, registering it with the handle manager when it has none yet.
    static BSPointerHandle<T> CreateHandle(T* apObject);
    // src: PC_PDB_2019 0x14000ac90
    // Looks the object up by handle. The pointer comes back holding one reference.
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null handle)
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (a test switch: above zero, a mine also reacts to the reference that placed it)
extern int iProjectileMineShooterCanTrigger_uValue_str;

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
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

// src: reasoned name (the handle of an actor; an actor nobody holds yet gets the null handle)
inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (apActor && apActor->QRefCount() == 0)
        return BSPointerHandle<Actor>(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

// src: reasoned name (the reaction is neither ally nor friend)
inline bool IsUnfriendly(FIGHT_REACTION aeReaction)
{
    return aeReaction == FIGHT_REACTION_NEUTRAL || aeReaction == FIGHT_REACTION_ENEMY;
}

// src: PC_PDB_2019 0x140fcf690
bool Projectile::GetMineReactsToTarget(Actor* apTarget, Actor* apShooterActor, TESFaction* apOwnerFaction)
{
    // Q14: the test switch is read into a local first; reading the global where it is tested compiles to
    // different code (the read moves after the lookup and the saved registers change).
    int iDebugSetting = iProjectileMineShooterCanTrigger_uValue_str;
    bool bReacts = false;
    if (apTarget) {
        // Look the shooter up by its handle; the holder drops the reference at the end of the block.
        // Q14: the handle is handed over as a copy from the getter; passing the member itself compiles to
        // different code.
        BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
        // The mine reacts to a living target other than its shooter, that is not in the owner's faction and that
        // the shooter is not allied or friendly with.
        // Q14: the reaction is tested through a helper comparing it with neutral and enemy; a plain
        // less-than-ally compare compiles to a signed compare where the game has an unsigned one.
        if ((iDebugSetting > 0 || apTarget != spshooter) && !apTarget->IsDead(false)
            && !(apOwnerFaction && apTarget->GetFactionRank(apOwnerFaction, true) > -1)
            && (!apShooterActor || IsUnfriendly(apShooterActor->GetFactionFightReaction(apTarget))))
            bReacts = true;

        // It does not react to a target commanded by the shooter.
        // Q14: the result is assigned once and returned at the end; returning it from inside the block gives the
        // early exit an epilogue of its own.
        BSPointerHandle<Actor> htargetCommander = apTarget->GetCommandingActor();
        bReacts = bReacts && (htargetCommander == BSUntypedPointerHandle_21_5_hNull || htargetCommander != GetActorHandle(apShooterActor));
    }
    return bReacts;
}
}   // namespace ns_Projectile_GetMineReactsToTarget

// @f4 0x140fcf860
namespace ns_Projectile_RunTargetPick {
extern const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;
struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
  }
};

class CFilter {
public:
  unsigned value;
  CFilter() : value(0) {}
};
class bhkPickData {
public:
  hkVector4f npCastQuery[6];
  hknpCollisionResult npResult;
  hkRefPtr<hkReferencedObject> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  bhkPickData(CFilter filter, const NiPoint3 &origin, const NiPoint3 &dir, float length);
};
class TESObjectCELL;
class bhkWorld;
class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  char referenceState[176];
  TESObjectCELL *parentCell;
  TESObjectCELL *GetParentCell() const { return parentCell; }
};
class Projectile : public TESObjectREFR {
public:
  virtual bool RunTargetPick();
};
extern TESObjectREFR *pPlayer_2;
extern const __m128 DirectX_g_XMInfinity;
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *);
extern void Projectile_ComputeCastInfo(const Projectile *, const bhkWorld &, NiPoint3A &, NiPoint3A &, CFilter &);
extern bool bhkWorld_PickObject(bhkWorld *, bhkPickData &);
extern bool Projectile_ProcessTargetPick(bhkPickData &, Projectile *);
extern void Projectile_Kill(Projectile *);

// DirectXMath-style 3-component normalize that also returns the length
static __forceinline float UnitizeWithLength(NiPoint3A &arResult, const NiPoint3A &arVector) {
  __m128 v = _mm_load_ps(&arVector.x);
  __m128 vLengthSq = _mm_mul_ps(v, v);
  __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x99);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
  __m128 vLength = _mm_sqrt_ps(vLengthSq);
  __m128 vZeroMask = _mm_setzero_ps();
  vZeroMask = _mm_cmpneq_ps(vZeroMask, vLength);
  vLengthSq = DirectX_g_XMInfinity;
  vLengthSq = _mm_cmpneq_ps(vLengthSq, vLength);
  __m128 vResult = _mm_div_ps(v, vLength);
  vResult = _mm_and_ps(vResult, vZeroMask);
  vLength = _mm_and_ps(vLength, vLengthSq);
  vResult = _mm_and_ps(vResult, vLengthSq);
  _mm_store_ps(&arResult.x, vResult);
  return _mm_cvtss_f32(vLength);
}

// src: PC_PDB_2019 0x140fcf860
bool Projectile::RunTargetPick() {
  bool hit = false;
  if (parentCell) {
    bhkWorld *world = TESObjectCELL_GetbhkWorld(parentCell);
    if (world) {
      // NiPoint3A is 16-byte aligned; the kit header does not declare it yet
      __declspec(align(16)) NiPoint3A origin, dir;
      CFilter filter;
      Projectile_ComputeCastInfo(this, *world, origin, dir, filter);
      __declspec(align(16)) NiPoint3A direction;
      float klength = UnitizeWithLength(direction, dir);
      bhkPickData pd(filter, origin, direction, klength);
      hknpAllHitsCollector collector;
      pd.pnpCollector = &collector;
      pd.eCollectorType = 0;
      hit = bhkWorld_PickObject(TESObjectCELL_GetbhkWorld(pPlayer_2->GetParentCell()), pd);
      if (hit)
        hit = Projectile_ProcessTargetPick(pd, this);
      if (pd.bPickFailed)
        Projectile_Kill(this);
    }
  }
  return hit;
}
}   // namespace ns_Projectile_RunTargetPick
