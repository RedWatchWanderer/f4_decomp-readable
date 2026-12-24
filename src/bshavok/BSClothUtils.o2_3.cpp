// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include "BSSpinLock.h"

// @f4 0x141daae30
namespace ns_BSClothUtils_CreateClothFor3d {
extern __declspec(thread) int32_t etMemContextS_2; // current allocation context of this thread

extern BSFixedString BSClothExtraData_ExtraDataStr; // cloth extra-data name

class NiObject {
public:
    NiObject* Clone();
};

class NiExtraData : public NiObject {};

class NiTransform;

class NiAVObject;

class BSClothExtraData : public NiExtraData {
public:
    bool CreateInstance(NiAVObject& arCloth3d, const NiTransform& arRootTransf, NiAVObject* apModelRoot);
};

class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
    bool RemoveExtraData(const BSFixedString& arKey);
    bool AddExtraData(NiExtraData* apExtra);
};

class NiAVObject : public NiObjectNET {};

// Visitor state handed to the cloth bone-update walk.
struct ClothUpdateFunctor {
    bool bFound;
};

void BSVisit_TraverseScenegraphGeometries_lambda_43578cf2(NiAVObject* apObject, ClothUpdateFunctor* apFunctor);

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
};

namespace BSClothUtils {

// src: PC_PDB_2019 0x141daae30
BSClothExtraData* CreateClothFor3d(NiAVObject& arCloth3d, const char* apModelPath, const NiTransform& arRootTransf, NiAVObject* apModelRoot) {
    AllocationContextScope scope;
    scope.Enter(50);
    BSClothExtraData* pClothData = static_cast<BSClothExtraData*>(arCloth3d.GetExtraData(BSClothExtraData_ExtraDataStr));
    if (pClothData) {
        pClothData = static_cast<BSClothExtraData*>(pClothData->Clone());
        arCloth3d.RemoveExtraData(BSClothExtraData_ExtraDataStr);
        arCloth3d.AddExtraData(pClothData);
        pClothData->CreateInstance(arCloth3d, arRootTransf, apModelRoot);
        ClothUpdateFunctor functor = {};
        BSVisit_TraverseScenegraphGeometries_lambda_43578cf2(&arCloth3d, &functor);
    }
    scope.Leave();
    return pClothData;
}

}
}   // namespace ns_BSClothUtils_CreateClothFor3d

// @f4 0x141daaf00
namespace ns_BSClothUtils_CacheCurrentAVObjectName {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CachedNameExtraDataNameSC[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 NiStringExtraData_ctor_BSFixedString(unsigned __int64, void*);
void NiExtraData_SetName(unsigned __int64, void*);
void NiObjectNET_AddExtraData_NiExtraData(Object*, unsigned __int64);

void BSClothUtils_CacheCurrentAVObjectName(Object* apThis)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = NiStringExtraData_ctor_BSFixedString(r1, &apThis->k10);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	NiExtraData_SetName(v0, CachedNameExtraDataNameSC);
	NiObjectNET_AddExtraData_NiExtraData(apThis, v0);
}
}   // namespace ns_BSClothUtils_CacheCurrentAVObjectName

// @f4 0x141daaf90
namespace ns_BSClothUtils_RemoveClothFromWorld {
void BSVisit_TraverseScenegraphAVObjects_lambda_a1d1e4a7(void* apThis, bool** appResult);

bool BSClothUtils_RemoveClothFromWorld(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	BSVisit_TraverseScenegraphAVObjects_lambda_a1d1e4a7(apThis, &pResult);
	return bResult;
}
}   // namespace ns_BSClothUtils_RemoveClothFromWorld

// @f4 0x141daafc0
namespace ns_BSClothUtils_Teleport {
__declspec(align(16)) struct Bounds {
    uint8_t data[0x30];
};

struct Child;

struct Node {
    uint8_t pad0[0x40];
    Child** children;
    int32_t count;
};

void hclCharacterUtils_teleport_hclCharacterUtils(Node* node, void* a, void* b, Bounds* out, uint8_t flag);
void BSClothUtils_BSTransformSet_Teleport(Child* child, Bounds* bounds, void* arg);

void BSClothUtils_Teleport(Node* node, void* a, void* b, void* arg, Bounds* result)
{
    Bounds bounds;
    hclCharacterUtils_teleport_hclCharacterUtils(node, a, b, &bounds, 1);
    Child** it = node->children;
    Child** end = it + node->count;
    for (; it != end; ++it) {
        BSClothUtils_BSTransformSet_Teleport(*it, &bounds, arg);
    }
    if (result) {
        *result = bounds;
    }
}
}   // namespace ns_BSClothUtils_Teleport

// @f4 0x141dab2e0
namespace ns_BSClothUtils_BSInstantiationInput_ctor {
struct BSClothUtils_BSInstantiationInput_ctor_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20[0x30];
    uint8_t unk50[0x0c];
    uint32_t unk5c;
};

extern "C" BSClothUtils_BSInstantiationInput_ctor_Struct* BSClothUtils_BSInstantiationInput_ctor(BSClothUtils_BSInstantiationInput_ctor_Struct* self, uint64_t a2, uint64_t a3, uint64_t a4, const uint8_t* src)
{
    self->unk00 = 0;
    self->unk08 = a2;
    self->unk10 = a3;
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(src));
    _mm_store_ps(reinterpret_cast<float*>(self->unk20), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(self->unk20 + 0x10), v1);
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(self->unk20 + 0x20), v2);
    self->unk5c = 0x3F800000U;
    __m128 v3 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x30));
    self->unk00 = a4;
    _mm_store_ps(reinterpret_cast<float*>(self->unk50), v3);
    return self;
}
}   // namespace ns_BSClothUtils_BSInstantiationInput_ctor

// @f4 0x141dab330
namespace ns_BSClothUtils_BSInstantiationUtil_ctor {
class NiAVObject;
struct hclInstantiationOutput;

// src: PDB 1.10.155
// Base of the free-list arena; only its address is passed on here.
struct BSTObjectArenaScrapAllocBase
{
    unsigned int uiTotalSize;            // 0x00
    unsigned int uiUsedSize;             // 0x04
};

void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase* apArena);

namespace BSClothUtils
{

struct BSInstantiationInput;

class BSInstantiationUtil
{
public:
    // src: PC_PDB_2019 0x141dab330
    BSInstantiationUtil(NiAVObject* apCloth3d, BSInstantiationInput& arInput, hclInstantiationOutput& arOutput) throw();
    virtual ~BSInstantiationUtil() throw();

    // src: PDB 1.10.155
    unsigned int m_memSizeAndRefCount;   // 0x08
    BSInstantiationInput* m_input;       // 0x10
    hclInstantiationOutput* m_output;    // 0x18
    NiAVObject* pCloth3d;                // 0x20

    // Scrapped arena plus the mesh free list that uses it.
    struct Mesh
    {
        BSTObjectArenaScrapAllocBase allocState;  // 0x28
        void* pHead;                              // 0x30
        void** ppTail;                            // 0x38
        void* pCurr;                              // 0x40
        void* pAvail;                             // 0x48
        void* pCurrAddPos;                        // 0x50
        void* pCurrHeadPos;                       // 0x58
        unsigned int Size;                        // 0x60
    };

    Mesh MeshA;                          // 0x28
};

}

BSClothUtils::BSInstantiationUtil::BSInstantiationUtil(NiAVObject* apCloth3d, BSClothUtils::BSInstantiationInput& arInput, hclInstantiationOutput& arOutput) throw()
{
    Mesh* mesh = &MeshA;

    m_memSizeAndRefCount = 0xFFFF0001;
    m_input = &arInput;
    m_output = &arOutput;
    pCloth3d = apCloth3d;
    BSTObjectArenaScrapAllocBase_ctor(&mesh->allocState);
    mesh->pCurr = nullptr;
    mesh->pAvail = nullptr;
    mesh->pHead = nullptr;
    mesh->ppTail = &mesh->pHead;
    mesh->pCurrAddPos = nullptr;
    mesh->pCurrHeadPos = nullptr;
    mesh->Size = 0;
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_ctor

// @f4 0x141dab3a0
namespace ns_BSClothUtils_BSInstantiationUtil_getUserDisplayBuffer {
void BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer();

void BSClothUtils_BSInstantiationUtil_getUserDisplayBuffer(void)
{
    BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer();
    return;
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_getUserDisplayBuffer

// @f4 0x141dab3b0
namespace ns_BSClothUtils_BSInstantiationUtil_getUserStaticBuffer {
void BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer();

void BSClothUtils_BSInstantiationUtil_getUserStaticBuffer(void)
{
    BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer();
    return;
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_getUserStaticBuffer

// @f4 0x141dab3c0
namespace ns_BSClothUtils_BSInstantiationUtil_instantiate {
void BSClothUtils_BSInstantiationUtil_instantiateTransformSet(void*);
void hclInstantiationUtil_instantiateBuffers(void*);

void BSClothUtils_BSInstantiationUtil_instantiate(void* apArg1)
{
    hclInstantiationUtil_instantiateBuffers(apArg1);
    BSClothUtils_BSInstantiationUtil_instantiateTransformSet(apArg1);
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_instantiate

// @f4 0x141dab720
namespace ns_BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer {
struct vc0 {
    virtual void s0();
    virtual __int64 s1(int);
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned char hkMemoryRouter_s_memoryRouter[];
void BSTArrayBase_ctor(__int64);
void BSTObjectArena_ForEach_lambda_0e919126(__int64, __int64);
void BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5(__int64, __int64);
void BSVisit_TraverseScenegraphGeometries_lambda_ce4fe95d(__int64, __int64);
__int64 BSClothUtils_BSTriShapeBuffer_ctor(__int64, __int64, __int64);
__int64 BSTObjectArena_Reserve_BSClothUtils(__int64);

__int64 BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer(__int64 a0, __int64 a1)
{
    struct { __int64 q[4]; } lframe;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v_lh0;
    __int64 v1025;
    __int64 v1026;
    __int64 v_lh1;
    __int64 v1027;
    __int64 v_lh2;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1045;
    __int64 v1046;
    __int64 v1051;
    __int64 v1060;
    __int64 v1061;
    __int64 v1075;
    __int64 v1076;
    unsigned int v1090;
    __int64 v1095;
    __int64 v1096;
    __int64 v1097;
    unsigned int v1098;
    void* v1103;
    unsigned int v1112;
    __int64 v1113;
    __int64 v1114;
    __int64 v1119;
    __int64 v1128;
    __int64 v1129;
    __int64 v1130;
    __int64 v1135;
    __int64 v1144;
    v1005 = (__int64)((__int64)(a0) + (__int64)40);
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)&v_lh0);
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)&lframe);
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)(v1005);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1007);
    (&lframe.q[1])[0] = (__int64)((__int64)(a1));
    v_lh0 = (__int64)(v1010);
    BSTObjectArena_ForEach_lambda_0e919126((__int64)(v1011), (__int64)(v1009));
    v1025 = (__int64)(v_lh0);
    if (v1025 == (__int64)0) {
        v1026 = (__int64)(*(__int64*)((char*)(v1006) + 16));
        v_lh1 = (__int64)(v1010);
        v1027 = (__int64)(v1026 & (__int64)(-2));
        v_lh2 = (__int64)(v1027);
        if (v1027 != (__int64)0) {
            v1028 = (__int64)(*(__int64*)((char*)(v1008) + 32));
            v1029 = (__int64)((__int64)&v_lh2);
            v1030 = (__int64)((__int64)&lframe);
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1029);
            v1031 = (__int64)((__int64)&v_lh1);
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1031);
            BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5((__int64)(v1028), (__int64)(v1030));
            v1045 = (__int64)(v_lh1);
            if (v1045 != (__int64)0) {
                v1046 = (__int64)(v1005);
                v1051 = (__int64)BSTObjectArena_Reserve_BSClothUtils((__int64)(v1046));
                v1060 = (__int64)(v1051);
                if (v1051 != (__int64)0) {
                    v1061 = (__int64)(v1051 + (__int64)32);
                    *(__int64*)((char*)(v1051) + 8) = (__int64)(v1010);
                    *(__int64*)((char*)(v1051) + 16) = (__int64)(v1010);
                    *(int*)((char*)(v1051) + 24) = (int)((unsigned int)(v1010));
                    BSTArrayBase_ctor((__int64)(v1061));
                } else {
                    v1060 = (__int64)(v1010);
                }
                v1075 = (__int64)((__int64)&lframe + (__int64)16);
                v1076 = (__int64)(v1045);
                v_lh0 = (__int64)(v1060);
                *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1060);
                *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1006);
                BSVisit_TraverseScenegraphGeometries_lambda_ce4fe95d((__int64)(v1076), (__int64)(v1075));
            }
            v1025 = (__int64)(v_lh0);
            if (v1025 != (__int64)0) goto L141dab805;
        }
        v1090 = (unsigned int)((unsigned int)0);
        return (__int64)((int)(v1090));
    }
    L141dab805:;
    v1095 = (unsigned int)(*(int*)((char*)(v1006) + 28));
    v1096 = (__int64)(*(__int64*)((char*)(v1025) + 16));
    v1097 = (__int64)(*(__int64*)((char*)(v1096) + (v1095)*8));
    v1098 = (unsigned int)((int)(*(int*)hkMemoryRouter_s_memoryRouter));
    v1103 = TlsGetValue(v1098);
    v1112 = (unsigned int)((int)320);
    v1113 = (__int64)(*(__int64*)((char*)v1103 + 88));
    v1114 = (__int64)(*(__int64*)(v1113));
    v1119 = (__int64)((vc0*)(v1113))->s1((int)((int)(v1112)));
    if (v1119 != (__int64)0) {
        v1128 = (__int64)(v1006);
        v1129 = (__int64)(v1097);
        v1130 = (__int64)(v1119);
        v1135 = (__int64)BSClothUtils_BSTriShapeBuffer_ctor((__int64)(v1130), (__int64)(v1129), (__int64)(v1128));
        v1010 = (__int64)(v1135);
    }
    v1144 = (__int64)(v1010);
    return (__int64)(v1144);
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer

// @f4 0x142c00120
namespace ns_atexit_CachedNameExtraDataNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CachedNameExtraDataNameSC;
void BSFixedString_dtor(void *object);

void atexit_CachedNameExtraDataNameSC() { BSFixedString_dtor(&CachedNameExtraDataNameSC); }
}   // namespace ns_atexit_CachedNameExtraDataNameSC

// @f4 0x142c00130
namespace ns_atexit_BSClothUtils_bAnimClothLOD {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_bAnimClothLOD;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAnimClothLOD:Cloth" (the key of the setting at BSClothUtils_bAnimClothLOD)
void DestroyINISetting_bAnimClothLOD_Cloth()
{
	BSClothUtils_bAnimClothLOD = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bAnimClothLOD));
	Setting_dtor(&BSClothUtils_bAnimClothLOD);
}
}   // namespace ns_atexit_BSClothUtils_bAnimClothLOD

// @f4 0x142c00170
namespace ns_atexit_BSClothUtils_bDrawClothDeformedBones {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_bDrawClothDeformedBones;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawClothDeformedBones:Cloth" (the key of the setting at BSClothUtils_bDrawClothDeformedBones)
void DestroyINISetting_bDrawClothDeformedBones_Cloth()
{
	BSClothUtils_bDrawClothDeformedBones = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bDrawClothDeformedBones));
	Setting_dtor(&BSClothUtils_bDrawClothDeformedBones);
}
}   // namespace ns_atexit_BSClothUtils_bDrawClothDeformedBones

// @f4 0x142c001b0
namespace ns_atexit_BSClothUtils_bDrawParticleStepPositions {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_bDrawParticleStepPositions;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawParticleStepPositions:Cloth" (the key of the setting at BSClothUtils_bDrawParticleStepPositions)
void DestroyINISetting_bDrawParticleStepPositions_Cloth()
{
	BSClothUtils_bDrawParticleStepPositions = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bDrawParticleStepPositions));
	Setting_dtor(&BSClothUtils_bDrawParticleStepPositions);
}
}   // namespace ns_atexit_BSClothUtils_bDrawParticleStepPositions

// @f4 0x142c001f0
namespace ns_atexit_BSClothUtils_bEnablePrediction {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_bEnablePrediction;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bEnablePrediction:Cloth" (the key of the setting at BSClothUtils_bEnablePrediction)
void DestroyINISetting_bEnablePrediction_Cloth()
{
	BSClothUtils_bEnablePrediction = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bEnablePrediction));
	Setting_dtor(&BSClothUtils_bEnablePrediction);
}
}   // namespace ns_atexit_BSClothUtils_bEnablePrediction

// @f4 0x142c00230
namespace ns_atexit_BSClothUtils_bEnableScaling {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_bEnableScaling;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bEnableScaling:Cloth" (the key of the setting at BSClothUtils_bEnableScaling)
void DestroyINISetting_bEnableScaling_Cloth()
{
	BSClothUtils_bEnableScaling = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bEnableScaling));
	Setting_dtor(&BSClothUtils_bEnableScaling);
}
}   // namespace ns_atexit_BSClothUtils_bEnableScaling

// @f4 0x142c00270
namespace ns_atexit_BSClothUtils_bLoadLocalSetupData {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_bLoadLocalSetupData;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bLoadLocalSetupData:Cloth" (the key of the setting at BSClothUtils_bLoadLocalSetupData)
void DestroyINISetting_bLoadLocalSetupData_Cloth()
{
	BSClothUtils_bLoadLocalSetupData = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bLoadLocalSetupData));
	Setting_dtor(&BSClothUtils_bLoadLocalSetupData);
}
}   // namespace ns_atexit_BSClothUtils_bLoadLocalSetupData

// @f4 0x142c002b0
namespace ns_atexit_BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxBoneSpeedBeforeDefaultStiffness" (the key of the setting at BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness)
void DestroyINISetting_fMaxBoneSpeedBeforeDefaultStiffness()
{
	BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness));
	Setting_dtor(&BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness);
}
}   // namespace ns_atexit_BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness

// @f4 0x142c002f0
namespace ns_atexit_BSClothUtils_fMaxRootAngleBeforeTeleport {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_fMaxRootAngleBeforeTeleport;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxRootAngleBeforeTeleport:Cloth" (the key of the setting at BSClothUtils_fMaxRootAngleBeforeTeleport)
void DestroyINISetting_fMaxRootAngleBeforeTeleport_Cloth()
{
	BSClothUtils_fMaxRootAngleBeforeTeleport = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_fMaxRootAngleBeforeTeleport));
	Setting_dtor(&BSClothUtils_fMaxRootAngleBeforeTeleport);
}
}   // namespace ns_atexit_BSClothUtils_fMaxRootAngleBeforeTeleport

// @f4 0x142c00330
namespace ns_atexit_BSClothUtils_fMaxRootDistanceBeforeTeleport {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_fMaxRootDistanceBeforeTeleport;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxRootDistanceBeforeTeleport:Cloth" (the key of the setting at BSClothUtils_fMaxRootDistanceBeforeTeleport)
void DestroyINISetting_fMaxRootDistanceBeforeTeleport_Cloth()
{
	BSClothUtils_fMaxRootDistanceBeforeTeleport = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_fMaxRootDistanceBeforeTeleport));
	Setting_dtor(&BSClothUtils_fMaxRootDistanceBeforeTeleport);
}
}   // namespace ns_atexit_BSClothUtils_fMaxRootDistanceBeforeTeleport
