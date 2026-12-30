#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "AIProcess.h"

namespace DirectX {
struct XMVECTORI32 {
    union {
        int32_t i[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
}

extern float fBS2HkScaleSC_Explosion;
extern __m128 vHk2BSScaleSC_Explosion, vBS2HkScaleSC_Explosion;

class NiAVObject;

class __declspec(align(16)) NiPoint3A {
public:
    float x, y, z;
    NiPoint3A() {}
    NiPoint3A(const __m128& v) { _mm_store_ps(&x, v); }
    hkVector4f ToHk() const { hkVector4f r; r.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&x), vBS2HkScaleSC_Explosion), DirectX::g_XMMask3); return r; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    __m128 get() const { return *reinterpret_cast<const __m128*>(this); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
    float SqrLength() const
    {
        __m128 v = *this;
        __m128 vDot = _mm_mul_ps(v, v);
        __m128 vTemp = _mm_shuffle_ps(vDot, vDot, 0x99);
        vDot = _mm_add_ss(vDot, vTemp);
        vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
        vDot = _mm_add_ss(vDot, vTemp);
        return _mm_cvtss_f32(vDot);
    }
};


class TESObjectCELL;
class hknpBSWorld;
class bhkWorld {
public:
    uint8_t pad00[0x60];
    hknpBSWorld* spWorldNP;
};
class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

struct hknpThreadSafetyCheck {
    uint8_t pad00[0x690];
    void acquireReadAccess() throw();
    void releaseReadAccess() throw();
    class ReadAccessor {
    public:
        hknpThreadSafetyCheck* m_check;
        ReadAccessor(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
        ~ReadAccessor() { m_check->releaseReadAccess(); }
    };
};

class hknpCollisionFilter;
struct hknpClosestPointsQuery {
    void* filter;
    uint16_t u08;
    uint32_t u0c;
    uint64_t u10;
    uint8_t u18;
    void* shape;
    float u28;   // Q14: a float field cleared with 0.0f; it keeps the 0.0f constant in a saved register
    uint64_t u30;
};

struct hknpCollisionResult {
    __m128 a;
    __m128 b;
    uint32_t m_fraction;
    uint32_t c24;
    uint32_t m_queryBodyInfo_m_bodyId;
    uint16_t m_queryBodyInfo_m_shapeMaterialId;
    uint32_t m_queryBodyInfo_m_shapeKey;
    uint32_t m_queryBodyInfo_m_shapeCollisionFilterInfo;
    uint64_t m_queryBodyInfo_m_shapeUserData;
    int m_hitBodyInfo_m_bodyId;
    uint16_t m_hitBodyInfo_m_shapeMaterialId;
    uint32_t m_hitBodyInfo_m_shapeKey;
    uint32_t m_hitBodyInfo_m_shapeCollisionFilterInfo;
    uint64_t m_hitBodyInfo_m_shapeUserData;
    uint64_t c58;
};

class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
    int m_hints;
    __m128 aabb;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionResult* hits;
    int numHits;
    int capacity;
    hknpCollisionResult storage[10];
    virtual void vc1();
    virtual void reset();
    virtual void addHit();
    virtual void hasHit();
    virtual int getNumHits();
    virtual hknpCollisionResult* getHits();
    void sortHits();
};
class hknpBSWorld;
class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector {
public:
    void registerAsLatentCollector(hknpBSWorld& world);
};
class hknpClosestUniqueBodyIdHitCollector : public hknpUniqueBodyIdHitCollector {
public:

    void SetCenter(const hkVector4f& center);
};

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject {
public:
    uint32_t flags;
    float convexRadius;
    uint64_t userData;
    hkRefCountedProperties* properties;
    uint64_t unk28;
    hknpShape(float r)
    {
        properties = 0;
        flags = 0x1000111;
        userData = 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    uint32_t vertices;
    uint32_t unk34;
    uint64_t unk38;
    hkVector4f vertexBlock[4];
    hknpConvexShape(float r) : hknpShape(r)
    {
        vertices = 0x100004;
        convexRadius = r;
    }
};

class hknpSphereShape : public hknpConvexShape {
public:
    hknpSphereShape(const hkVector4f& center, float r) : hknpConvexShape(r)
    {
        vertexBlock[0] = center; vertexBlock[0].setInt24W(0);
        vertexBlock[1] = center; vertexBlock[1].setInt24W(0);
        vertexBlock[2] = center; vertexBlock[2].setInt24W(0);
        vertexBlock[3] = center; vertexBlock[3].setInt24W(0);
    }
    ~hknpSphereShape();
};

class hknpWorld {
public:
    uint8_t pad00[0x150];
    struct Holder {
        uint8_t pad00[0x5e8];
        void* shape;
    }* holder;
    uint8_t pad158[0x538];
    hknpThreadSafetyCheck check;
    void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& xf, hknpCollisionQueryCollector* c) const throw();
    void* getShape()
    {
        hknpThreadSafetyCheck::ReadAccessor accessor(check);
        return holder->shape;
    }
};
class hknpBSWorld : public hknpWorld {};

void hknpBSWorld_markForRead(hknpBSWorld* w) throw();
void hknpBSWorld_unmarkForRead(hknpBSWorld* w) throw();
void hknpBSWorld_unmarkForWrite(hknpBSWorld* w) throw();

struct hknpBodyId { unsigned value; };
class bhkNPCollisionObject {
public:
    char objectState[0x10];
    NiAVObject* sceneObject;
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* world, const hknpBodyId& id);
    bool IsTrigger() const;
    bool IsBodyStaticOrKeyframed() const;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long count;
    void Release() throw() {
        unsigned remaining = _InterlockedDecrement(&count);
        if (!(remaining & 0x3ff)) DeleteThis();
    }
    void AddRef() throw() { _InterlockedIncrement(&count); }
};

class TESObjectREFR;
class Actor;
class Explosion;
class CollisionShapeObj { public: char pad[0xa0]; NiPoint3A location; };
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf050();
    virtual void vf051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual CollisionShapeObj* GetCollisionShape();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void FindTargets();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual bool IsTargetable(Actor* target);
    virtual void vf245();
    char formHeader[0x12];
    unsigned char formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t pad30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    uint8_t padc0[0xd0 - 0xc0];
    NiPoint3A location;
    uint8_t pade0[0x110 - 0xe0];
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObj) throw();
};

class Actor : public TESObjectREFR {
public:
    uint8_t pad110[0x300 - 0x110];
    AIProcess* pCurrentProcess;
    bool GetGhost() const;
};

struct SmartPtr {
    TESObjectREFR* ptr;
    SmartPtr() : ptr(0) {}

};
bool ResolveHandle(const unsigned* handle, SmartPtr& out) throw();


extern TESObjectREFR* pPlayer_2;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;


class Explosion : public TESObjectREFR {
public:
    hknpClosestUniqueBodyIdHitCollector collector;
    uint8_t pad53c[0x53c - 0x110 - sizeof(hknpClosestUniqueBodyIdHitCollector)];
    float radius;
    uint8_t pad540[0x590 - 0x540];
    unsigned hExplodedRef;
    uint8_t pad594[0x5f8 - 0x594];
    unsigned flags;
    class ExplosionTarget { public:
        uint32_t unk00;
        uint32_t bFlag0 : 1;
        uint32_t bFlag1 : 1;
        uint32_t bFlag2 : 1;
        uint32_t bProcessed : 1;
        bool IsProcessed() const { return bProcessed; }
    };
    virtual void FindTargets();
    ExplosionTarget* AddTarget(TESObjectREFR* apRef, bool abFirst, bool abBodyFlag, float afDistance);
    float GetDamage();
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;


class WorldReadLocker {
public:
    hknpBSWorld* pWorld;
    int iMode;
    WorldReadLocker(bhkWorld* apWorld)
    {
        iMode = 0;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? apWorld->spWorldNP : 0;
            if (pWorld)
                hknpBSWorld_markForRead(pWorld);
        }
        else
        {
            iMode = 2;
            pWorld = 0;
        }
    }
    ~WorldReadLocker()
    {
        if (pWorld)
        {
            if (iMode == 0)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }
};

struct FindTargetsVisitor {
    Actor** ppactor;
    hknpSphereShape** ppquerySphere;
    hknpClosestPointsQuery* pquery;
    hknpBSWorld** ppphysicsWorld;
    hkTransformf* pqueryTransf;
    Explosion* pexplosion;
    Explosion::ExplosionTarget** pptargetEntry;
};
void BSVisit_TraverseScenegraphNPCollision_lambda_306420c5(NiAVObject* apNode, FindTargetsVisitor& arVisitor);

// src: PC_PDB_2019 0x140fad200
void Explosion::FindTargets()
{
    hkTransformf queryTransf;
    hknpClosestPointsQuery query;
    __declspec(align(16)) char shapeBuffer[0x100];
    hknpBSWorld* pphysicsWorld;
    NiPoint3A locationNi;
    hknpSphereShape* pquerySphere;
    hkVector4f location;

    Explosion::ExplosionTarget* pplayerEntry = AddTarget(pPlayer_2, false, true, (pPlayer_2->location - this->location).SqrLength());

    Actor* powner;
    {
        SmartPtr spexp;
        ResolveHandle(&hExplodedRef, spexp);
        powner = 0;
        if (spexp.ptr)
        {
            if (spexp.ptr->formType == 0x41)
                powner = static_cast<Actor*>(spexp.ptr);
            spexp.ptr->Release();
        }
    }

    CollisionShapeObj* pcol = GetCollisionShape();
    const NiPoint3A* ploc = pcol ? &pcol->location : &this->location;
    locationNi.x = ploc->x;
    locationNi.y = ploc->y;
    locationNi.z = ploc->z;
    location = locationNi.ToHk();
    collector.SetCenter(location);

    hknpSphereShape* psphere = new (shapeBuffer) hknpSphereShape(hkVector4f::getZero(), fBS2HkScaleSC_Explosion * radius);
    psphere->setMemorySizeAndFlags(0);
    pquerySphere = psphere;

    // Q14: query fields are filled in this order to give the original store order
    query.u08 = 0xffff;
    query.u0c = 0;
    query.u10 = 0;
    query.filter = 0;
    query.u18 = 0;
    query.u28 = 0.0f;
    query.shape = psphere;
    query.u30 = 0;

    bhkWorld* phavokWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
    if (phavokWorld)
        pphysicsWorld = phavokWorld->spWorldNP;
    else
        pphysicsWorld = 0;

    queryTransf.setIdentity();

    if (pphysicsWorld)
    {
        query.u0c = 0x6002d;
        query.filter = pphysicsWorld->getShape();
        queryTransf.getTranslation() = location;
        {
            WorldReadLocker locker(pParentCell->GetHavokWorld());
            pphysicsWorld->getClosestPoints(query, queryTransf, &collector);
        }
        collector.sortHits();
        collector.registerAsLatentCollector(*phavokWorld->spWorldNP);
    }

    for (int i = 0; i < collector.getNumHits(); ++i)
    {
        const hknpCollisionResult& hit = collector.getHits()[i];
        hknpBodyId bodyId;
        bodyId.value = hit.m_hitBodyInfo_m_bodyId;
        bhkNPCollisionObject* pcolObj = bhkNPCollisionObject::Getbhk(pphysicsWorld, bodyId);
        NiAVObject* pnode = pcolObj ? pcolObj->sceneObject : 0;
        TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(pnode);
        if (pref)
        {
            pref->AddRef();
            Actor* pactor = pref->formType == 0x41 ? static_cast<Actor*>(pref) : 0;
            if (!pactor || (!pactor->GetGhost() && (!powner || powner->IsTargetable(pactor))))
            {
                bool bbodyFlag = (pcolObj && !pcolObj->IsTrigger()) ? !pcolObj->IsBodyStaticOrKeyframed() : false;
                Explosion::ExplosionTarget* ptargetEntry = 0;
                bool bvalid = true;
                if (pref != pPlayer_2 && pref != powner)
                {
                    NiPoint3A hitLocation(_mm_mul_ps(_mm_load_ps(reinterpret_cast<const float*>(&hit)), vHk2BSScaleSC_Explosion));
                    ptargetEntry = AddTarget(pref, false, bbodyFlag, (hitLocation - this->location).SqrLength());
                }
                else if (pref == TESObjectREFR_pPlayerRefr)
                    ptargetEntry = pplayerEntry;
                else
                    bvalid = false;
                if (bvalid && ptargetEntry && !ptargetEntry->IsProcessed() && pactor && pactor->pCurrentProcess && GetDamage() > 0.0f)
                {
                    FindTargetsVisitor visitor = { &pactor, &pquerySphere, &query, &pphysicsWorld, &queryTransf, this, &ptargetEntry };
                    BSVisit_TraverseScenegraphNPCollision_lambda_306420c5(pnode, visitor);
                    ptargetEntry->bProcessed = 1;
                }
            }
            pref->Release();
        }
    }
    flags |= 2;
}

