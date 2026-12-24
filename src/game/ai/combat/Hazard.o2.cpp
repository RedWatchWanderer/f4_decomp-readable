// Functions of game/ai/combat/Hazard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x140fbc000
namespace ns_Hazard_DetachLight {
extern "C" void* BSShaderManager_St;
extern "C" void ShadowSceneNode_RemoveLight_NiLight(void* a, void* b);

struct Cls {
    uint8_t unk00[0x138];
    void* ptr138;
};

struct Vtable {
    void* slot0;
    void (*dtor)(void*);
};

struct RefCounted {
    Vtable* vtable;
    volatile long refCount;
};

extern "C" void Hazard_DetachLight(Cls* self)
{
    void* p = self->ptr138;
    if (p != nullptr) {
        ShadowSceneNode_RemoveLight_NiLight(BSShaderManager_St, p);
        RefCounted* q = static_cast<RefCounted*>(self->ptr138);
        if (q != nullptr) {
            self->ptr138 = nullptr;
            if (_InterlockedDecrement(&q->refCount) == 0) {
                q->vtable->dtor(q);
            }
        }
    }
}
}   // namespace ns_Hazard_DetachLight

// @f4 0x140fbc060
namespace ns_Hazard_IsEditorCreated {
extern uint64_t BSTSingletonSDMBase_pinstanceS_17;

bool TESDataHandler_IsFormIDCreated(void* registry, int index);

bool Hazard_IsEditorCreated(void* object)
{
    return !TESDataHandler_IsFormIDCreated((void*)BSTSingletonSDMBase_pinstanceS_17, *(int*)((uint8_t*)object + 0x14));
}
}   // namespace ns_Hazard_IsEditorCreated

// @f4 0x140fbc090
namespace ns_Hazard_IsPermanent {
extern uint64_t BSTSingletonSDMBase_pinstanceS_17;

bool TESDataHandler_IsFormIDCreated(void* registry, int index);

bool Hazard_IsPermanent(void* object)
{
    return !TESDataHandler_IsFormIDCreated((void*)BSTSingletonSDMBase_pinstanceS_17, *(int*)((uint8_t*)object + 0x14));
}
}   // namespace ns_Hazard_IsPermanent

// @f4 0x140fbc120
namespace ns_Hazard_HandleInitializeHazard3D {

struct Object;
struct Object2;
struct Object3;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb0];
    Object* mb8; // +0xb8
    uint8_t padc0[0x10];
    float md0; // +0xd0
    float md4; // +0xd4
    float md8; // +0xd8
    uint8_t paddc[0x54];
    Object2* m130; // +0x130
    uint8_t pad138[0x10];
    unsigned int m148; // +0x148
};

struct Object2
{
    uint8_t pad0[0x14];
    unsigned int m14; // +0x14
};

struct Object3
{
    uint8_t pad0[0x60];
    float m60; // +0x60
    float m64; // +0x64
    float m68; // +0x68
};

struct Object5
{
    uint8_t pad0[0x360];
    unsigned int m360; // +0x360
};

struct Point
{
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
};

struct UpdateData
{
    float m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct PickData
{
    uint8_t pad0[0xc0];
    hkReferencedObject* mc0; // +0xc0
    uint64_t mc8; // +0xc8
    uint8_t pad[0x10];
};

extern Object5* pSaveLoadGame_2;
extern __m128 hkVector4fComparison_maskToComparison_4_Hazard;
extern __m128 hkVector4fComparison_maskToComparison_8_Hazard;
extern __m128 hkVector4fComparison_maskToComparison_16_Hazard;
extern float fHazardDropMaxDistance_uValue_str;
extern float fHk2BSScaleSC_Hazard;
extern void* tes_2;
extern void* TaskQueueInterface_pInstance;

void* TES_AttachModel(void*, Object*, Object*, int, bool, void*);
void* TES_Pick_bhkPickData(void*, void*);
void* bhkPickData_ctor_CFilter_NiPoint3_NiPoint3(void*, int, void*, void*);
Object2* BGSHazard_GetData(void*);
void* TESObjectREFR_SetLocationOnReference(void*, void*);
void* TaskQueueInterface_QueueAttachHazardLight(void*, Object*);
void Hazard_StartSounds(Object*);
void* NiAVObject_Update(void*, void*);
bool bhkPickData_HasHit(void*);

static inline float Reduce(__m128 v, __m128 mask)
{
    __m128 a = _mm_and_ps(v, mask);
    a = _mm_or_ps(_mm_shuffle_ps(a, a, 0x4e), a);
    a = _mm_or_ps(_mm_shuffle_ps(a, a, 0xb1), a);
    return _mm_cvtss_f32(a);
}

static inline void ReleaseRef(hkReferencedObject* obj)
{
    if (obj->getMemorySizeAndFlags() != 0)
    {
        hkUint32* addr = (hkUint32*)((uint8_t*)obj + 8);
        hkUint32 oldVal, newVal;
        do
        {
            oldVal = *addr;
            newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
        } while (!hkAtomic::compareAndSwap<hkUint32>(addr, oldVal, newVal));
        if ((newVal & 0xFFFF) == 0)
        {
            void** vt = *(void***)obj;
            ((void (*)(hkReferencedObject*))vt[3])(obj);
        }
    }
}

typedef Object3* (*Get3DFn)(Object*);

void Hazard_HandleInitializeHazard3D(Object* apThis)
{
    apThis->m148 |= 4;
    Object* cell = apThis->mb8;
    Object3* p3D = ((Get3DFn)(*(void***)apThis)[0x8c])(apThis);
    if (cell == 0 || p3D == 0)
    {
        return;
    }
    Object2* pData = BGSHazard_GetData(apThis->m130);
    if (((uint8_t)(pData->m14 >> 4) & 1) != 0)
    {
        Point location;
        location.x = apThis->md0;
        location.y = apThis->md4;
        location.z = apThis->md8;
        Point from;
        from.x = location.x;
        from.y = location.y;
        from.z = location.z + 32.0f;
        Point to;
        to.x = location.x;
        to.y = location.y;
        to.z = location.z - fHazardDropMaxDistance_uValue_str;
        PickData pd;
        bhkPickData_ctor_CFilter_NiPoint3_NiPoint3(&pd, 0x60000, &from, &to);
        pd.mc8 = 0x22802;
        TES_Pick_bhkPickData(tes_2, &pd);
        if (bhkPickData_HasHit(&pd))
        {
            __m128 hit = *(const __m128*)((const uint8_t*)&pd + 0x60);
            location.x = Reduce(hit, hkVector4fComparison_maskToComparison_4_Hazard) * fHk2BSScaleSC_Hazard;
            location.y = Reduce(hit, hkVector4fComparison_maskToComparison_8_Hazard) * fHk2BSScaleSC_Hazard;
            location.z = Reduce(hit, hkVector4fComparison_maskToComparison_16_Hazard) * fHk2BSScaleSC_Hazard;
            TESObjectREFR_SetLocationOnReference(apThis, &location);
            p3D->m60 = location.x;
            p3D->m64 = location.y;
            (&p3D->m68)[0] = location.z;
            UpdateData update;
            update.m0 = 0.0f;
            update.m8 = 0;
            update.m10 = 0;
            update.m18 = 0;
            NiAVObject_Update(p3D, &update);
        }
        if (pd.mc0 != 0)
        {
            ReleaseRef(pd.mc0);
        }
    }
    TES_AttachModel(tes_2, apThis, cell, 0, false, 0);
    TaskQueueInterface_QueueAttachHazardLight(TaskQueueInterface_pInstance, apThis);
    if (((uint8_t)(pSaveLoadGame_2->m360 >> 1) & 1) == 0)
    {
        Hazard_StartSounds(apThis);
    }
}
}   // namespace ns_Hazard_HandleInitializeHazard3D

// @f4 0x140fbc430
namespace ns_Hazard_OnAddCellPerformQueueReference {
class Hazard;

bool Hazard_OnAddCellPerformQueueReference(const Hazard*)
{
    return false;
}
}   // namespace ns_Hazard_OnAddCellPerformQueueReference

// @f4 0x140fbc440
namespace ns_Hazard_StartSounds {
struct Object {
    uint8_t unk00[0x10];
};

struct SubObject {
    uint8_t unk00[0x20];
    void* unk20;
};

struct Result {
    uint8_t unk00[0xa0];
    void* unkA0;
};

struct Source {
    uint8_t unk00[0xf0];
    SubObject* sub;
};

struct Context {
    uint8_t unk00[0x130];
    Source* source;
    uint8_t unk138[8];
    Object buffer;
};
void BSSoundHandle_Stop(void**);
Result* TESObjectREFR_Get3D_void(Context* context);
void* BSAudioManager_QInstance();
float BSAudioManager_GetListenerDistance(void* context, void* value);
void BSAudioManager_GetSoundHandle(void* context, Object* buffer, void* field, float value, int count, uint64_t flags);
void BSSoundHandle_SetObjectToFollow(Object* buffer, Result* result);
void BSSoundHandle_Play(Object* buffer);

void Hazard_StartSounds(Context* context)
{
    BSSoundHandle_Stop((void**)&context->buffer);

    Source* source = context->source;
    if (!source)
        return;

    SubObject* sub = source->sub;
    if (!sub)
        return;

    Result* result = TESObjectREFR_Get3D_void(context);

    float value;
    if (result) {
        value = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), &result->unkA0);
    } else {
        value = 0.0f;
    }

    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), &context->buffer, &sub->unk20, value, 0x10, 0);

    if (result)
        BSSoundHandle_SetObjectToFollow(&context->buffer, result);

    BSSoundHandle_Play(&context->buffer);
}
}   // namespace ns_Hazard_StartSounds

// @f4 0x140fbc540
namespace ns_Hazard_FindTargets {
struct ReferenceCount
{
    virtual ~ReferenceCount();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference
{
    uint8_t formHeader[0x20];
    ReferenceCount count;
};

struct QueryTemplate;
struct QueryManager;
struct QuerySink;

struct QueryFlags
{
    uint8_t formHeader[0x14];
    uint8_t flags;
};

struct SearchOrigin
{
    uint8_t objectHeader[0x118];
    uint32_t referenceHandle;
    uint8_t referenceState[0xc];
    float scale;
    QueryTemplate* queryTemplate;
};

extern float fBSUnitsPerFoot_uValue_str;
extern QueryManager* BSTSingletonSDMBase_pinstanceS_15;
extern QuerySink hPlayer_2;

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t& handle, Reference** reference) throw();
QueryFlags* BGSHazard_GetData(QueryTemplate* queryTemplate);

struct ResolvedReference
{
    Reference* pointer;

    ResolvedReference() : pointer(0) {}
    ~ResolvedReference()
    {
        if (pointer)
            pointer->count.Release();
    }
};

struct SearchQuery
{
    Reference* reference;
    SearchOrigin* origin;
    float radius;
    float radiusSquared;

    explicit SearchQuery(SearchOrigin* source) : reference(0), origin(source), radiusSquared(0.0f)
    {
        if (source)
        {
            radius = fBSUnitsPerFoot_uValue_str * source->scale;
            radiusSquared = radius * radius;

            uint32_t handle = source->referenceHandle;
            ResolvedReference resolved;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, &resolved.pointer);
            reference = resolved.pointer;
        }
    }
};

void ProcessLists_ForHighProcessArray_FindTargetsHighProcessVisitor(QueryManager* manager, SearchQuery& query);
void FindTargetsHighProcessVisitor_operator_call(SearchQuery& query, QuerySink* sink);

void Hazard_FindTargets(SearchOrigin* origin)
{
    SearchQuery query(origin);
    if ((BGSHazard_GetData(origin->queryTemplate)->flags & 1) == 0)
        ProcessLists_ForHighProcessArray_FindTargetsHighProcessVisitor(BSTSingletonSDMBase_pinstanceS_15, query);
    FindTargetsHighProcessVisitor_operator_call(query, &hPlayer_2);
}
}   // namespace ns_Hazard_FindTargets

// @f4 0x140fbc610
namespace ns_Hazard_GetHazardArtReady {
// addr: 0x140fbc610
// src: public PC_PDB_2019 0x140fbc610

struct HazardArtEntry {
    char pad00[0xc];
    uint32_t uiFlags;
};

struct Hazard {
    virtual void vf000(); virtual void vf001(); virtual void vf002(); virtual void vf003();
    virtual void vf004(); virtual void vf005(); virtual void vf006(); virtual void vf007();
    virtual void vf008(); virtual void vf009(); virtual void vf010(); virtual void vf011();
    virtual void vf012(); virtual void vf013(); virtual void vf014(); virtual void vf015();
    virtual void vf016(); virtual void vf017(); virtual void vf018(); virtual void vf019();
    virtual void vf020(); virtual void vf021(); virtual void vf022(); virtual void vf023();
    virtual void vf024(); virtual void vf025(); virtual void vf026(); virtual void vf027();
    virtual void vf028(); virtual void vf029(); virtual void vf030(); virtual void vf031();
    virtual void vf032(); virtual void vf033(); virtual void vf034(); virtual void vf035();
    virtual void vf036(); virtual void vf037(); virtual void vf038(); virtual void vf039();
    virtual void vf040(); virtual void vf041(); virtual void vf042(); virtual void vf043();
    virtual void vf044(); virtual void vf045(); virtual void vf046(); virtual void vf047();
    virtual void vf048(); virtual void vf049(); virtual void vf050(); virtual void vf051();
    virtual void vf052(); virtual void vf053(); virtual void vf054(); virtual void vf055();
    virtual void vf056(); virtual void vf057(); virtual void vf058(); virtual void vf059();
    virtual void vf060(); virtual void vf061(); virtual void vf062(); virtual void vf063();
    virtual void vf064(); virtual void vf065(); virtual void vf066(); virtual void vf067();
    virtual void vf068(); virtual void vf069(); virtual void vf070(); virtual void vf071();
    virtual void vf072(); virtual void vf073(); virtual void vf074(); virtual void vf075();
    virtual void vf076(); virtual void vf077(); virtual void vf078(); virtual void vf079();
    virtual void vf080(); virtual void vf081(); virtual void vf082(); virtual void vf083();
    virtual void vf084(); virtual void vf085(); virtual void vf086(); virtual void vf087();
    virtual void vf088(); virtual void vf089(); virtual void vf090(); virtual void vf091();
    virtual void vf092(); virtual void vf093(); virtual void vf094(); virtual void vf095();
    virtual void vf096(); virtual void vf097(); virtual void vf098(); virtual void vf099();
    virtual void vf100(); virtual void vf101(); virtual void vf102(); virtual void vf103();
    virtual void vf104(); virtual void vf105(); virtual void vf106(); virtual void vf107();
    virtual void vf108(); virtual void vf109(); virtual void vf110(); virtual void vf111();
    virtual void vf112(); virtual void vf113(); virtual void vf114(); virtual void vf115();
    virtual void vf116(); virtual void vf117(); virtual void vf118(); virtual void vf119();
    virtual void vf120(); virtual void vf121(); virtual void vf122(); virtual void vf123();
    virtual void vf124(); virtual void vf125(); virtual void vf126(); virtual void vf127();
    virtual void vf128(); virtual void vf129(); virtual void vf130(); virtual void vf131();
    virtual void vf132(); virtual void vf133();
    virtual void Load3D(bool bBackgroundLoading);
    virtual void vf135(); virtual void vf136(); virtual void vf137(); virtual void vf138();
    virtual void vf139();
    virtual void* Get3D();

    char pad008[0x110 - 0x8];
    HazardArtEntry* spArt;

    bool IsArtLoaded()
    {
        HazardArtEntry* pEntry = spArt;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            return state == 0x30000000u || state == 0x40000000u;
        }
        return false;
    }

    bool GetHazardArtReady();
};

bool Hazard::GetHazardArtReady()
{
    if (spArt && !Get3D()) {
        if (!IsArtLoaded()) {
            return false;
        }
        Load3D(false);
    }
    return true;
}

extern "C" bool Hazard_GetHazardArtReady(Hazard* self) { return self->GetHazardArtReady(); }
}   // namespace ns_Hazard_GetHazardArtReady

// @f4 0x140fbc680
namespace ns_Hazard_KillNow {
extern char FixedStrings_strStopEffect;
extern float fHazardMaxWaitTime_uValue_str;

struct Provider {
	virtual void Dummy0();
	virtual bool Query(const void* key);
};

struct Sub {
	void BSSoundHandle_Stop();
};

struct Object {
	char pad0[0x48];
	Provider provider;
	char pad1[0x11c - 0x50];
	float f11c;
	float f120;
	char pad2[0x140 - 0x124];
	Sub sub;
	char pad3[0x148 - 0x141];
	uint32_t flags;

	bool IsFirst() const { return (flags & 1) != 0; }
	bool IsSecond() const { return (flags >> 1) & 1; }
	void Hazard_KillNow();
};

void Object::Hazard_KillNow()
{
	if (!IsFirst() && !IsSecond()) {
		sub.BSSoundHandle_Stop();
		if (provider.Query(&FixedStrings_strStopEffect)) {
			flags |= 1;
			float value = fHazardMaxWaitTime_uValue_str;
			f11c = 0.0f;
			f120 = value;
		} else {
			flags |= 2;
		}
	}
}
}   // namespace ns_Hazard_KillNow

// @f4 0x140fbc700
namespace ns_Hazard_CheckInit3D {
// src: PC_PDB_2019 0x140fbc700 (Hazard::CheckInit3D, Game/AI/Combat/Hazard.cpp)

class NiAVObject;
class TESObjectCELL;
class Hazard;

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* pCell, bool bIgnoreBuffered);
};

class TaskQueueInterface
{
public:
    void QueueInitializeHazard3D(Hazard* pHazard);
};

extern TES* tes_2;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

namespace BSModelDB
{
    struct Entry
    {
        unsigned char pad[0xc];
        unsigned int uiCtrl;

        bool IsLoaded() const
        {
            unsigned int uiState = uiCtrl & 0x70000000;
            return uiState == 0x30000000 || uiState == 0x40000000;
        }
    };
}

class TESObjectREFR
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual NiAVObject* Load3D(bool bBackgroundLoading);
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;

    unsigned char unk08[0xb8 - 0x8];
    TESObjectCELL* parentCell;
};

class Hazard : public TESObjectREFR
{
public:
    bool CheckInit3D();
    bool IsFlagSet(unsigned int uiBit) const { return (uiFlags >> uiBit) & 1; }

    unsigned char unkC0[0x110 - 0xc0];
    BSModelDB::Entry* hHazardDBHandle;
    unsigned char unk118[0x148 - 0x118];
    unsigned int uiFlags;
};

bool Hazard::CheckInit3D()
{
    TESObjectCELL* pCell = parentCell;
    if (hHazardDBHandle && !Get3D())
    {
        if (!hHazardDBHandle || !hHazardDBHandle->IsLoaded())
            return false;
        Load3D(false);
    }
    if (!pCell || !tes_2->IsCellLoaded(pCell, false))
        return false;

    bool bInited = IsFlagSet(2);
    NiAVObject* p3D = Get3D();
    if (!bInited && p3D && !IsFlagSet(4))
    {
        TaskQueueInterface_pInstance->QueueInitializeHazard3D(this);
        uiFlags |= 0x10;
    }
    return bInited;
}
}   // namespace ns_Hazard_CheckInit3D

// @f4 0x140fbc7e0
namespace ns_GetTimeSinceLastSpawn {
extern "C" {
    float ProcessLists_GetSystemTimeClock(void* param);
}

extern "C" void* BSTSingletonSDMBase_pinstanceS_15;
extern "C" float fLastSpawnTime;

float GetTimeSinceLastSpawn()
{
    float res = ProcessLists_GetSystemTimeClock(BSTSingletonSDMBase_pinstanceS_15);
    res -= fLastSpawnTime;
    return res;
}
}   // namespace ns_GetTimeSinceLastSpawn

// @f4 0x140fbc810
namespace ns_SetLastSpawnTime {
float ProcessLists_GetSystemTimeClock(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_15;
extern float fLastSpawnTime;

float SetLastSpawnTime(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_15;
    const float value2 = ProcessLists_GetSystemTimeClock(value1, arg2, arg3, arg4);
    fLastSpawnTime = value2;
    return value2;
}
}   // namespace ns_SetLastSpawnTime

// @f4 0x140fbc840
namespace ns_PerformRadiusCheck {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class ActorCause;
class BGSHazard;
class TESObjectCELL;

// src: PC_PDB_2019 (Hazard::Manager by name; its layout here is only what this function reads: the handles of the
// placed hazards at 0x08)
class Hazard
{
public:
    class Manager
    {
    public:
        void* unknown_0000;
        BSTArray<BSPointerHandle<Hazard> > Hazards;   // 0x08
    };
};

// Hazard::Manager's instance pointer (pinstanceS).
// Q14: __restrict lets the array's size load move above the store of the visitor's result, as in the game
extern Hazard::Manager* __restrict BSTSingletonSDMBase_pinstanceS_264;

// src: PC_PDB_2019 (SpawnData, 80 bytes)
struct SpawnData
{
    BGSHazard* pHazard;         // 0x00
    TESObjectCELL* pCell;       // 0x08
    NiPoint3 Location;          // 0x10
    NiPoint3 ImpactNormal;      // 0x1c
    NiPoint3 ForwardVector;     // 0x28
    ActorCause* pActorCause;    // 0x38
    float fDuration;            // 0x40
    float fRadius;              // 0x44
    float fMagnitude;           // 0x48
    bool bMustSpawn;            // 0x4c
    bool bPersistent;           // 0x4d
    bool bIgnoreRadiusCheck;    // 0x4e
};

namespace
{
    // src: PC_PDB_2019 (RadiusCheckVisitor: notes whether a placed hazard of the same kind is within its radius)
    class RadiusCheckVisitor
    {
    public:
        RadiusCheckVisitor(const SpawnData& arSpawnData) : rSpawnData(arSpawnData), bFound(false) {}
        BSContainer::ForEachResult operator()(BSPointerHandle<Hazard> aHazard);

        const SpawnData& rSpawnData;   // 0x00
        bool bFound;                   // 0x08
    };

    // src: PC_PDB_2019 0x140fbc840
    bool PerformRadiusCheck(const SpawnData& arSpawnData)
    {
        if (arSpawnData.pActorCause && !arSpawnData.bIgnoreRadiusCheck)
        {
            RadiusCheckVisitor visitor(arSpawnData);
            BSTSingletonSDMBase_pinstanceS_264->Hazards.ForEach(visitor);
            return visitor.bFound;
        }
        return false;
    }
}
}   // namespace ns_PerformRadiusCheck

// @f4 0x140fbc8f0
namespace ns_lambda_775c0392_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_775c0392_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_775c0392_operator_call

// @f4 0x140fbc970
namespace ns_lambda_d5b7ebda_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d5b7ebda_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_d5b7ebda_operator_call

// @f4 0x140fbc9f0
namespace ns_lambda_eaf2eac6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_eaf2eac6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_eaf2eac6_operator_call

// @f4 0x140fbca80
namespace ns_lambda_cf73f06b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_cf73f06b_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_cf73f06b_operator_call

// @f4 0x140fbcad0
namespace ns_lambda_cf73f06b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cf73f06b_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_cf73f06b_helper_func_cdecl

// @f4 0x140fbcb50
namespace ns_lambda_c159825e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_c159825e_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_c159825e_operator_call

// @f4 0x140fbcb70
namespace ns_lambda_c159825e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_c159825e_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_c159825e_helper_func_cdecl

// @f4 0x140fbcbc0
namespace ns_lambda_f83d6735_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f83d6735_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_f83d6735_operator_call

// @f4 0x140fbcc10
namespace ns_lambda_f83d6735_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f83d6735_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_f83d6735_helper_func_cdecl

// @f4 0x140fbcce0
namespace ns_Find_Hazard {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class Hazard : public TESObjectREFR {};
template<unsigned IndexBits, unsigned AgeBits>
struct BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle>
struct BSPointerHandle : Handle {
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21,5> > HazardHandle;
extern HazardHandle BSUntypedPointerHandle_21_5_hNull;
extern HazardHandle BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(Hazard* apPtr);

template<class T, class A> struct BSTArray : A, BSTArrayBase {};
static inline HazardHandle GetHandle(Hazard* ptr) {
    if (!(ptr->m_uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(ptr);
}
template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(T handle, U ptr) const {
        return (ptr && GetHandle(ptr).value == handle.value) ||
               (!ptr && handle.value == BSUntypedPointerHandle_21_5_hNull.value);
    }
};
template<class T, class F, class A, class U>
unsigned Find(const BSTArray<T,A>&, const U&, unsigned, const F&);
typedef ArrayEqualFunctor<HazardHandle, Hazard*> HazardEqual;
template<>
// src: PC_PDB_2019 0x140fbcce0
unsigned Find<HazardHandle, HazardEqual, BSTArrayHeapAllocator, Hazard*>(
    const BSTArray<HazardHandle,BSTArrayHeapAllocator>& arArray, Hazard* const& arValue,
    unsigned aiStartIndex, const HazardEqual& arFunctor)
{
    unsigned found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i)
        if (arFunctor(static_cast<const HazardHandle*>(arArray.data)[i], arValue))
            found = i;
    return found;
}
}   // namespace ns_Find_Hazard

// @f4 0x140fbcda0
namespace ns_Find_Hazard_2 {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {};

int Find_Hazard(const Arr* self, const uint32_t* key, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < self->size && index == -1; ++i) {
        if (((const uint32_t*)self->data)[i] == *key)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_Hazard_2

// @f4 0x140fbce00
namespace ns_BSTArray_ForEach_CheckHazardLimitVisitor {
class Visitor
{
public:
    uint32_t CheckHazardLimitVisitor_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_CheckHazardLimitVisitor(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_CheckHazardLimitVisitor(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->CheckHazardLimitVisitor_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CheckHazardLimitVisitor

// @f4 0x140fbce90
namespace ns_BSTArray_ForEach_RadiusCheckVisitor {
class Visitor
{
public:
    uint32_t RadiusCheckVisitor_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_RadiusCheckVisitor(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_RadiusCheckVisitor(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->RadiusCheckVisitor_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_RadiusCheckVisitor
