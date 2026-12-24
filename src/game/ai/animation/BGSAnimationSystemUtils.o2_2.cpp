// Functions of game/ai/animation/BGSAnimationSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"

// @f4 0x140f92190
namespace ns_BGSAnimationSystemUtils_RunActionOnActor_Actor_TESActionData_bool {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

void BSFixedString_ctor_void(FixedString* string, const char* text) throw();
void BSFixedString_dtor(FixedString* string) throw();

// Owns an interned string for the lifetime of a scope.
struct ScopedFixedString : FixedString
{
    explicit ScopedFixedString(const char* text) { BSFixedString_ctor_void(this, text); }
    ~ScopedFixedString() { BSFixedString_dtor(this); }
};

struct NamedLookup
{
    bool BGSAnimationSystemUtils_RunActionOnActor_Actor_TESActionData_bool(const char* name, bool flag);
};

bool BGSAnimationSystemUtils_RunActionOnActorGetFile(NamedLookup* lookup, const char* name, const FixedString& internedName, bool flag) throw();

// Interns the name, then looks it up with both forms.
bool NamedLookup::BGSAnimationSystemUtils_RunActionOnActor_Actor_TESActionData_bool(const char* name, bool flag)
{
    ScopedFixedString internedName(name);
    return BGSAnimationSystemUtils_RunActionOnActorGetFile(this, name, internedName, flag);
}
}   // namespace ns_BGSAnimationSystemUtils_RunActionOnActor_Actor_TESActionData_bool

// @f4 0x140f92450
namespace ns_BGSAnimationSystemUtils_RunActionOnActor_Actor_TESActionData_BSFixedString {
extern "C" bool RunActionOnActorHelper_BGSAnimationSystemUtils(void* out, void* a, void* b);

struct Cls {
    uint8_t unk00[0x48];
    void* vtable;
};

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

extern "C" bool BGSAnimationSystemUtils_RunActionOnActor_Actor_TESActionData_BSFixedString(Cls* self, void* a, void* b)
{
    void* vtbl = self->vtable;
    void** slot = &self->vtable;
    void* result;
    bool ok = false;
    typedef bool (*Fn)(void*, void**);
    result = nullptr;
    if (reinterpret_cast<Fn>(reinterpret_cast<void**>(vtbl)[4])(slot, &result)) {
        ok = RunActionOnActorHelper_BGSAnimationSystemUtils(&result, a, b);
    }
    void* ptr = result;
    if (ptr != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** v = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }
    return ok;
}
}   // namespace ns_BGSAnimationSystemUtils_RunActionOnActor_Actor_TESActionData_BSFixedString

// @f4 0x140f924d0
namespace ns_BGSAnimationSystemUtils_IsIdleLoading {
extern "C" int BSFixedString_QLength(void* self);
extern "C" bool AnimationFileManagerSingleton_IsLoading(void* self, void* a, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_89;

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct Obj {
    uint64_t unk00[9];
    void* vtable48;
};

extern "C" bool BGSAnimationSystemUtils_IsIdleLoading(Obj* self, void* arg)
{
    bool result = false;
    void* local = nullptr;
    if (BSFixedString_QLength(arg)) {
        void* vtbl = self->vtable48;
        typedef bool (*Func)(void*, void**);
        if (reinterpret_cast<Func>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x20))(reinterpret_cast<uint8_t*>(self) + 0x48, &local)) {
            result = AnimationFileManagerSingleton_IsLoading(BSTSingletonSDMBase_pinstanceS_89, arg, &local);
        }
    }
    RefCounted* rc = static_cast<RefCounted*>(local);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            typedef void (*Dtor)(void*, int);
            reinterpret_cast<Dtor>(*reinterpret_cast<void**>(rc->vtable))(rc, 1);
        }
    }
    return result;
}
}   // namespace ns_BGSAnimationSystemUtils_IsIdleLoading

// @f4 0x140f92560
namespace ns_BGSAnimationSystemUtils_CancelLoadingIdle {
extern "C" int BSFixedString_QLength(void* self);
extern "C" bool AnimationFileManagerSingleton_CancelIdle(void* self, void* a, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_89;

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct Obj {
    uint64_t unk00[9];
    void* vtable48;
};

extern "C" bool BGSAnimationSystemUtils_CancelLoadingIdle(Obj* self, void* arg)
{
    bool result = false;
    void* local = nullptr;
    if (BSFixedString_QLength(arg)) {
        void* vtbl = self->vtable48;
        typedef bool (*Func)(void*, void**);
        if (reinterpret_cast<Func>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x20))(reinterpret_cast<uint8_t*>(self) + 0x48, &local)) {
            result = AnimationFileManagerSingleton_CancelIdle(BSTSingletonSDMBase_pinstanceS_89, arg, &local);
        }
    }
    RefCounted* rc = static_cast<RefCounted*>(local);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            typedef void (*Dtor)(void*, int);
            reinterpret_cast<Dtor>(*reinterpret_cast<void**>(rc->vtable))(rc, 1);
        }
    }
    return result;
}
}   // namespace ns_BGSAnimationSystemUtils_CancelLoadingIdle

// @f4 0x140f92990
namespace ns_BGSAnimationSystemUtils_GetProjectForActor {
class Slot
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* Apply();           // slot 7 (+0x38)
    char pad08[0x30 - 0x8];
};

struct Data
{
    char pad00[0x2e8];
    Slot slots[1];        // 0x2e8
};

class Owner
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual Data* GetData();    // slot 145 (+0x488)

    void* BGSAnimationSystemUtils_GetProjectForActor();
};

int Actor_GetAnimationSex(Owner* self);

void* Owner::BGSAnimationSystemUtils_GetProjectForActor()
{
    Data* data = GetData();
    if (data)
        return data->slots[Actor_GetAnimationSex(this)].Apply();
    return 0;
}
}   // namespace ns_BGSAnimationSystemUtils_GetProjectForActor

// @f4 0x140f929f0
namespace ns_BGSAnimationSystemUtils_UseSpeedContoursForMovementCalculations {
extern uint8_t bUseContoursToControlSpeedS_uValue_str;

uint8_t Actor_IsGraphSetGraphDriven();

bool BGSAnimationSystemUtils_UseSpeedContoursForMovementCalculations()
{
    if (bUseContoursToControlSpeedS_uValue_str != 0) {
        if (Actor_IsGraphSetGraphDriven() != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSAnimationSystemUtils_UseSpeedContoursForMovementCalculations

// @f4 0x140f92b90
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

namespace DirectX {
struct __declspec(align(16)) XMVECTORI32 {
  union {
    int i[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
} // namespace DirectX

class NiMatrix3 {
public:
  __m128 entry[3];
};

class NiQuaternion {
public:
  float w, x, y, z;
  void FromRotation(const NiMatrix3 &rot);
};

class NiTransform {
public:
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  NiTransform() : scale(1.0f) {}
};

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    float m_onFraction;
    char m_flags;
    char m_type;
  };
  struct TrackMasterHeader {
    int m_numBytes;
    int m_numTracks;
    char m_unused[8];
  };
  struct Tracks {
    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
  };
  Tracks *m_tracks;
  hkQsTransformf &accessWorldFromModel() {
    return *reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) +
                                               m_tracks->m_trackHeaders[0].m_dataOffset);
  }
};

class TESObjectREFR;
struct TESObjectREFRVtbl {
  void *pad[146];
  void (*GetTransform)(const TESObjectREFR *, NiTransform &);
};
class TESObjectREFR {
public:
  TESObjectREFRVtbl *vtbl;
  char pad08[0x12];
  unsigned char formType;
};
class Actor : public TESObjectREFR {
public:
  void GetActorTransform(NiTransform &arOutTransform) const;
};

class BShkbAnimationGraph {
public:
  char pad000[0x380];
  TESObjectREFR *pRefr;
};

class hkbBehaviorGraph {
public:
  char pad000[0x30];
  BShkbAnimationGraph *m_userData;
};

class hkbCharacter {
public:
  char pad00[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  char pad38[0x80 - 0x38];
  hkbBehaviorGraph *m_behaviorGraph;
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbCharacter *getCharacter() const { return m_character; }
  hkbBehaviorGraph *getRootBehavior() const;
};
inline hkbBehaviorGraph *hkbContext::getRootBehavior() const {
  return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
}

namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f92b90
void TransformTargetLocationToCharacterWorldSpaceHelper(const hkbContext &arContext, hkVector4f &arLocation) {
  hkbCharacter *pCharacter = arContext.getCharacter();
  if (!pCharacter)
    return;
  hkbBehaviorGraph *pBehavior = arContext.getRootBehavior();
  if (!pBehavior || !pBehavior->m_userData || !pBehavior->m_userData->pRefr)
    return;
  TESObjectREFR *pRefr = pBehavior->m_userData->pRefr;
  Actor *pActor = pRefr->formType == 0x41 ? static_cast<Actor *>(pRefr) : 0;
  NiTransform kTransform;
  if (pActor)
    pActor->GetActorTransform(kTransform);
  else
    pRefr->vtbl->GetTransform(pRefr, kTransform);
  NiQuaternion quat;
  quat.FromRotation(kTransform.rotate);
  hkQsTransformf characterhkTransform;
  characterhkTransform.m_rotation.m_vec(0) = quat.x;
  characterhkTransform.m_rotation.m_vec(1) = quat.y;
  characterhkTransform.m_rotation.m_vec(2) = quat.z;
  characterhkTransform.m_rotation.m_vec(3) = quat.w;
  characterhkTransform.m_rotation.normalize();
  __m128 translateAndScale = _mm_load_ps(&kTransform.translate.x);
  characterhkTransform.m_translation.m_quad = _mm_and_ps(DirectX::g_XMMask3, translateAndScale);
  characterhkTransform.m_scale.m_quad = _mm_shuffle_ps(translateAndScale, translateAndScale, 255);
  arLocation.setTransformedInversePos(characterhkTransform, arLocation);
  arLocation.setTransformedPos(arContext.getCharacter()->m_generatorOutput->accessWorldFromModel(), arLocation);
}
} // namespace BGSAnimationSystemUtils
}   // namespace ns_BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x140f92d10
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BGSAnimationSystemUtils_TransformWorldSpacePoseToCharacterWorldSpace {
// Bind the shared Havok inlines to this unit's constant tables.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatTwo
#undef g_vectorfConstants

extern const hkQuadFloat32 DirectX_g_XMMask3; // XYZ lane mask

class __declspec(align(16)) NiMatrix3
{
public:
    float rows[3][4];
};

class NiTransform
{
public:
    NiTransform() : scale(1.0f) {}

    NiMatrix3 rotate;
    float translate[3];
    float scale;
};

class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& rotation);

    float w;
    float x;
    float y;
    float z;
};

class TESObjectREFR
{
public:
    enum FormType
    {
        kActorCharacter = 0x41
    };

    struct VirtualFunctions
    {
        void* precedingSlots[0x490 / sizeof(void*)];
        void (*getPhysicsTransform)(const TESObjectREFR*, NiTransform&);
    };

    const VirtualFunctions* virtualFunctions;
    char precedingFormFields[0x12];
    unsigned char formType;
};

class Actor : public TESObjectREFR
{
public:
    void GetActorTransform(NiTransform& transform) const;
};

class BShkbAnimationGraph
{
public:
    char precedingGraphFields[0x380];
    const TESObjectREFR* holder;
};

class hkbBehaviorGraph
{
public:
    char precedingNodeFields[0x30];
    const BShkbAnimationGraph* userData;
};

class hkbGeneratorOutput
{
public:
    const hkQsTransformf& getWorldFromModel() const
    {
        const char* data = reinterpret_cast<const char*>(tracks);
        return *reinterpret_cast<const hkQsTransformf*>(data + tracks->worldFromModelOffset);
    }

    struct TrackData
    {
        char precedingHeaderFields[0x14];
        short worldFromModelOffset;
    };

    const TrackData* tracks;
};

class hkbCharacter
{
public:
    char precedingCharacterFields[0x30];
    const hkbGeneratorOutput* generatorOutput;
    char interveningCharacterFields[0x48];
    const hkbBehaviorGraph* behaviorGraph;
};

class hkbContext
{
public:
    const hkbCharacter* character;
    const hkbBehaviorGraph* behavior;
};

namespace BGSAnimationSystemUtils
{
// src: PC_PDB_2019 0x140f92d10
void TransformWorldSpacePoseToCharacterWorldSpace(const hkbContext& context, hkQsTransformf* pose,
                                                 unsigned int numTransforms)
{
    if (!context.character) {
        return;
    }

    const hkbBehaviorGraph* behavior = context.behavior;
    if (!behavior) {
        behavior = context.character->behaviorGraph;
        if (!behavior) {
            return;
        }
    }

    const BShkbAnimationGraph* graph = behavior->userData;
    if (!graph) {
        return;
    }

    const TESObjectREFR* holder = graph->holder;
    if (!holder) {
        return;
    }

    const Actor* actor = holder->formType == TESObjectREFR::kActorCharacter ? static_cast<const Actor*>(holder) : nullptr;
    hkQsTransformf referenceWorldFromModel;
    {
        NiTransform referenceTransform;
        if (actor) {
            actor->GetActorTransform(referenceTransform);
        } else {
            holder->virtualFunctions->getPhysicsTransform(holder, referenceTransform);
        }

        NiQuaternion rotation;
        rotation.FromRotation(referenceTransform.rotate);
        hkVector4f& components = referenceWorldFromModel.m_rotation.m_vec;
        components(0) = rotation.x;
        components(1) = rotation.y;
        components(2) = rotation.z;
        components(3) = rotation.w;
        referenceWorldFromModel.m_rotation.normalize();

        const hkQuadFloat32 translationAndScale = _mm_load_ps(referenceTransform.translate);
        referenceWorldFromModel.m_translation.m_quad = _mm_and_ps(DirectX_g_XMMask3, translationAndScale);
        referenceWorldFromModel.m_scale.m_quad =
            _mm_shuffle_ps(translationAndScale, translationAndScale, _MM_SHUFFLE(3, 3, 3, 3));
    }

    const hkQsTransformf& characterWorldFromModel = context.character->generatorOutput->getWorldFromModel();
    for (unsigned int bone = 0; bone < numTransforms; ++bone) {
        hkQsTransformf inverseReferenceWorldFromModel;
        inverseReferenceWorldFromModel.m_translation.setRotatedInverseDir(referenceWorldFromModel.m_rotation,
                                                                         referenceWorldFromModel.m_translation);
        inverseReferenceWorldFromModel.m_translation.setNeg<4>(inverseReferenceWorldFromModel.m_translation);
        inverseReferenceWorldFromModel.m_rotation.setInverse(referenceWorldFromModel.m_rotation);
        hkVector4f referenceScale;
        referenceScale.load4a(&referenceWorldFromModel.m_scale(0));
        inverseReferenceWorldFromModel.m_scale.setReciprocal(referenceScale);
        inverseReferenceWorldFromModel.m_scale.zeroComponent<3>();
        pose[bone].setMul(inverseReferenceWorldFromModel, pose[bone]);
        pose[bone].setMul(characterWorldFromModel, pose[bone]);
        pose[bone].fastRenormalize();
    }
}
}
}   // namespace ns_BGSAnimationSystemUtils_TransformWorldSpacePoseToCharacterWorldSpace
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
