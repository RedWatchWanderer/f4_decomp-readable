// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <cmath>
#include "BSFixedString.h"
#include <math.h>
#include <intrin.h>

// @f4 0x1402af2d0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BGSDismembermentManager_AddDismembermentVelocityToLimb {
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern float fCombatDismemberedLimbVelocity_uValue_str;

class NiAVObject {
public:
    char pad00[0xa0];
    NiPoint3 m_kWorldTranslate;
    char padac[4];
    NiPoint3 m_kWorldBoundCenter;
};

namespace BGSBodyPartDefs {
enum LIMB_ENUM {
    LIMB_NONE = 0
};
}

class Actor {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
};

namespace ActorUtils {
NiAVObject* GetBodyPart3D(Actor const& arActor, BGSBodyPartDefs::LIMB_ENUM const& aeLimb, bool ab1, bool ab2);
}

namespace bhkUtilFunctions {
void AddVelocity(NiAVObject* apObject, NiPoint3 const& arVelocity, bool abFlag);
}

class BGSDismembermentManager {
public:
    void AddDismembermentVelocityToLimb(Actor const& arActor, NiAVObject& arLimb3d);
};

// src: PC_PDB_2019 0x1402af2d0
void BGSDismembermentManager::AddDismembermentVelocityToLimb(Actor const& arActor, NiAVObject& arLimb3d)
{
    NiAVObject* root = arActor.Get3D(false);
    if (!root) {
        return;
    }

    BGSBodyPartDefs::LIMB_ENUM limb = BGSBodyPartDefs::LIMB_NONE;
    NiAVObject* head = ActorUtils::GetBodyPart3D(arActor, limb, false, false);
    const NiPoint3& origin = head ? head->m_kWorldTranslate : root->m_kWorldBoundCenter;

    NiPoint3 velocity = arLimb3d.m_kWorldTranslate - origin;
    float len = sqrtf(velocity.y * velocity.y + velocity.x * velocity.x + velocity.z * velocity.z);
    if (len > 1e-6f) {
        float inv = 1.0f / len;
        velocity.x *= inv;
        velocity.y *= inv;
        velocity.z *= inv;
    } else {
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
    }

    bhkUtilFunctions::AddVelocity(&arLimb3d, velocity * fCombatDismemberedLimbVelocity_uValue_str, false);
}
}   // namespace ns_BGSDismembermentManager_AddDismembermentVelocityToLimb
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1402b20e0
namespace ns_BSDismember_CloneBone {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();

class NiCloningProcess {};
class BSCloningProcess : public NiCloningProcess {};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};
class NiObject : public NiRefObject {
public:
    NiObject* Clone(NiCloningProcess& kCloning) throw();
};
class NiObjectNET;
extern void NiObjectNET_SetName(NiObjectNET* self, const BSFixedString& amName) throw();
class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    char pad18[0x30 - 0x18];
    void SetName(const BSFixedString& amName) throw() { NiObjectNET_SetName(this, amName); }
};
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer& operator=(T* apObject) throw() {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld) {
                unsigned int newRefCount = _InterlockedDecrement(&pOld->m_uiRefCount);
                if (newRefCount == 0)
                    pOld->DeleteThis();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};
class NiPoint4 {
public:
    float x, y, z, w;
    NiPoint4& operator=(const NiPoint4& p) throw() { float fw = p.w, fz = p.z, fy = p.y, fx = p.x; x = fx; y = fy; z = fz; w = fw; return *this; }
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiAVObject;
class NiCollisionObject : public NiObject {
public:
    NiAVObject* m_pSceneObject;
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void SetSceneObject(NiAVObject* apSceneObject) throw();
};
class NiAVObject : public NiObjectNET {
public:
    NiTransform m_kLocal;
    char pad70[0x100 - 0x70];
    NiPointer<NiCollisionObject> m_spCollisionObject;
    void SetCollisionObject(NiCollisionObject* apCollisionObject) throw() {
        m_spCollisionObject = apCollisionObject;
        if (m_spCollisionObject && m_spCollisionObject->m_pSceneObject != this)
            m_spCollisionObject->SetSceneObject(this);
    }
};
class NiNode : public NiAVObject {
public:
    NiNode(unsigned int uiChildArraySize) throw();
    char pad108[0x140 - 0x108];
    static void* operator new(unsigned __int64 aSize) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), aSize, 0x10, true);
    }
    static void operator delete(void*) throw();
};

namespace BSDismember {
// src: PC_PDB_2019 0x1402b20e0
NiNode* CloneBone(NiNode* apBone, BSCloningProcess& arCProc, bool abCollisionNeeded)
{
    NiNode* pClone = new NiNode(0);
    pClone->SetName(apBone->m_kName);
    pClone->m_kLocal.m_Translate = apBone->m_kLocal.m_Translate;
    pClone->m_kLocal.m_Rotate = apBone->m_kLocal.m_Rotate;
    pClone->m_kLocal.m_fScale = fabsf(apBone->m_kLocal.m_fScale);
    if (abCollisionNeeded && apBone->m_spCollisionObject)
        pClone->SetCollisionObject(static_cast<NiCollisionObject*>(apBone->m_spCollisionObject->Clone(arCProc)));
    return pClone;
}
}
}   // namespace ns_BSDismember_CloneBone

// @f4 0x1402b3c70
namespace ns_BSDismember_lambda_49bfad98_operator_call {
struct VTable59
{
    uint8_t pad0[0x1d8];
    void* fn1d8;
};

struct SourceObj
{
    VTable59* vtbl;
};

struct StringHolder
{
    void* str;
};

struct CutData
{
    uint8_t pad0[0x80];
    float f80;
    uint8_t pad84[0x10];
    uint32_t i94;
};

struct ResultData
{
    CutData* data;
    StringHolder* nameHolder;
    float* best;
    float* threshold;
    uint8_t* changed;
};

extern const float real_7f7fffff;

float BSGeometrySegmentData_FindClosestValidCutOffset(void*, uint32_t, void*, float);

int BSDismember_lambda_49bfad98_operator_call(ResultData* apArg1, SourceObj** apArg2)
{
    SourceObj* source = *apArg2;
    VTable59* vtbl = source->vtbl;
    void* blade = ((void* (*)(void*))vtbl->fn1d8)(source);

    StringHolder* nameHolder = apArg1->nameHolder;
    void* name = nameHolder->str;
    CutData* data = apArg1->data;

    float result = BSGeometrySegmentData_FindClosestValidCutOffset(blade, data->i94, (uint8_t*)name + 0x10, (&data->f80)[0]);

    if (result != real_7f7fffff)
    {
        float* best = apArg1->best;
        float* threshold = apArg1->threshold;
        float diff = result - *best;
        diff = diff < 0.0f ? -diff : diff;
        if (diff < *threshold)
        {
            uint8_t* changed = apArg1->changed;
            *best = result;
            *changed = 1;
        }
    }
    return 1;
}
}   // namespace ns_BSDismember_lambda_49bfad98_operator_call

// @f4 0x1402b85f0
namespace ns_BSTArray_ForEach_lambda_49bfad98 {
// addr: 0x1402b85f0
// src: reasoned, PC_PDB_2019 0x1402b85f0 (BSTArray of BSSubIndexTriShape pointers, ForEach with a BSDismember lambda)

class BSFixedString
{
public:
    const char* data;
};

class BSGeometrySegmentData;

// BSGeometrySegmentData::FindClosestValidCutOffset
extern "C" float BSGeometrySegmentData_FindClosestValidCutOffset(const BSGeometrySegmentData* self, unsigned int auiBone, const BSFixedString* arName, float afOffset);

class LocalBSSubIndexTriShape
{
public:
    virtual void Vf00(); virtual void Vf01(); virtual void Vf02(); virtual void Vf03();
    virtual void Vf04(); virtual void Vf05(); virtual void Vf06(); virtual void Vf07();
    virtual void Vf08(); virtual void Vf09(); virtual void Vf10(); virtual void Vf11();
    virtual void Vf12(); virtual void Vf13(); virtual void Vf14(); virtual void Vf15();
    virtual void Vf16(); virtual void Vf17(); virtual void Vf18(); virtual void Vf19();
    virtual void Vf20(); virtual void Vf21(); virtual void Vf22(); virtual void Vf23();
    virtual void Vf24(); virtual void Vf25(); virtual void Vf26(); virtual void Vf27();
    virtual void Vf28(); virtual void Vf29(); virtual void Vf30(); virtual void Vf31();
    virtual void Vf32(); virtual void Vf33(); virtual void Vf34(); virtual void Vf35();
    virtual void Vf36(); virtual void Vf37(); virtual void Vf38(); virtual void Vf39();
    virtual void Vf40(); virtual void Vf41(); virtual void Vf42(); virtual void Vf43();
    virtual void Vf44(); virtual void Vf45(); virtual void Vf46(); virtual void Vf47();
    virtual void Vf48(); virtual void Vf49(); virtual void Vf50(); virtual void Vf51();
    virtual void Vf52(); virtual void Vf53(); virtual void Vf54(); virtual void Vf55();
    virtual void Vf56(); virtual void Vf57(); virtual void Vf58();
    virtual BSGeometrySegmentData* GetSegmentData();   // 0x1d8
};

struct CutData
{
    uint8_t pad[0x80];
    float fOffset;          // 0x80
    uint8_t pad2[0x10];
    unsigned int uiBone;    // 0x94
};

struct Owner
{
    uint8_t pad[0x10];
    BSFixedString name;
};

struct Functor
{
    CutData* pCut;            // 0x00
    Owner** ppNameOwner;              // 0x08
    float* pfBest;                      // 0x10
    float* pfTolerance;                 // 0x18
    bool* pbFound;                      // 0x20
};

struct Array
{
    LocalBSSubIndexTriShape** data;
    uint64_t capacity;
    unsigned int size;
};


int BSTArray_ForEach_lambda_49bfad98(Array* self, const Functor* functor)
{
    LocalBSSubIndexTriShape** it = self->size == 0 ? 0 : self->data;
    LocalBSSubIndexTriShape** end = self->size == 0 ? 0 : self->data + self->size;
    for (; it != end; ++it) {
        BSGeometrySegmentData* seg = (*it)->GetSegmentData();
        Owner* o = *functor->ppNameOwner;
        float f = BSGeometrySegmentData_FindClosestValidCutOffset(seg, functor->pCut->uiBone, &o->name, functor->pCut->fOffset);
        if (f != 3.402823466e+38F) {
            float d = f - *functor->pfBest;
            if (!((d < 0.0f ? -d : d) >= *functor->pfTolerance)) {
                *functor->pfBest = f;
                *functor->pbFound = true;
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_49bfad98
