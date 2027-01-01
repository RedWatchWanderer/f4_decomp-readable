// Functions of game/interface/Inventory3DManager in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiPoint2.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <string.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <type_traits>
#include "MemoryManager.h"
#include "shared/BSInputEventUser.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/Counts.h"
#include "shared/DatabaseHandles.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/HashMap.h"
#include "shared/InitObject.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/NiQuaternion.h"
#include "BSTArray_inst.h"
#include "shared/QueuedFile.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiPoint4.h"
#include "shared/NiTFlags.h"
#include "shared/ScatterTableEntry.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "fields/Inventory3DManager.h"
#include "types/ExtraDataList.h"
#include "types/EaseInEaseOutInterpolator.h"
#include "types/RotationPositionInfo.h"
#include "types/NiCamera.h"
#include "types/BaseLoadedInventoryModel.h"
#include "types/BGSCreatedObjectManager.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/LoadedInventoryModel.h"
#include "types/BSFadeNode.h"
#include "types/BSTriShape.h"
#include "types/BSLightingShaderProperty.h"
#include "types/BSLines.h"
#include "types/NiRTTI.h"
#include "types/BSInputDeviceManager.h"
#include "TESObjectREFR.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "enums/INPUT_EVENT_TYPE.h"
#include "types/nsInventory3DManager_NewInventoryMenuItemLoadTask.h"
#include "enums/BS_TASK_STATE.h"
#include "types/BGSInventoryItem.h"
#include "types/ScrapHeap.h"
#include "types/TESBoundObject.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_BSShaderData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"
#include "layout/BSTArray_LoadedInventoryModel.h"
#include "layout/BSTSmartPointer_TESForm.h"
#include "layout/Inventory3DManager.h"
#include "layout/NiPointer_NewInventoryMenuItemLoadTask.h"
#include "layout/NiPointer_NiAVObject.h"

// @f4 0x141289b70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Inventory3DManager_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool Inventory3DManager_lambda_3917b636_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_Inventory3DManager_lambda_3917b636_operator_call

// @f4 0x141289c00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Inventory3DManager_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Inventory3DManager_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_Inventory3DManager_lambda_4b841932_operator_call

// @f4 0x141289c70  game/interface/Inventory3DManager.cpp:1483
namespace ns_BaseLoadedInventoryModel_ctor_TESForm {
struct BaseLoadedInventoryModel;
struct NiPointer_NiAVObject;

class TESBoundObject;
struct BaseLoadedInventoryModel
{
    TESForm* spItemBase; // +0x0
    void* pModelObj; // +0x8
    void* spModel; // +0x10
    void* PanMinima; // +0x18
    void* PanMaxima; // +0x20
    int fInitialDistance; // +0x28
    float fBoundRadius; // +0x2c
    void* m30; // +0x30
    int VerticalBoundOffset; // +0x38
};


struct NiPointer_NiAVObject
{
    NiAVObject* m_pObject; // +0x0
};



extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
unsigned char TESForm_IsCreated(void*, void*, void*, void*);
void BGSCreatedObjectManager_IncrementRef(void*, void*);

void* BaseLoadedInventoryModel_ctor_TESForm(BaseLoadedInventoryModel* apArg1, TESForm* apItemBase, TESBoundObject* apModelObj, NiPointer_NiAVObject* aspModel, float afBoundRadius)
{
    apArg1->spItemBase = apItemBase;
    if ((apItemBase != 0 && (TESForm_IsCreated(apItemBase, apItemBase, apModelObj, aspModel)) != 0) && apItemBase->cFormType == ALCH_ID)
    {
        BGSCreatedObjectManager_IncrementRef(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, apItemBase);
    }
    apArg1->pModelObj = apModelObj;
    apArg1->spModel = aspModel->m_pObject;
    void* value2 = aspModel->m_pObject;
    if (aspModel->m_pObject != 0)
    {
        void* value = aspModel->m_pObject;
        _InterlockedIncrement((long*)&aspModel->m_pObject->m_uiRefCount);
        value2 = value;
    }
    apArg1->spModel = value2;
    apArg1->PanMinima = 0;
    apArg1->PanMaxima = 0;
    apArg1->m30 = 0;
    (&apArg1->fBoundRadius)[0] = afBoundRadius;
    apArg1->VerticalBoundOffset = 0;
    apArg1->fInitialDistance = 0x7f7fffff;
    return apArg1;
}
}   // namespace ns_BaseLoadedInventoryModel_ctor_TESForm

// @f4 0x141289d20  game/interface/Inventory3DManager.cpp:1490
namespace ns_BaseLoadedInventoryModel_dtor {
struct BaseLoadedInventoryModel;
class TESBoundObject;
class NiAVObject;

struct BaseLoadedInventoryModel
{
	TESForm* spItemBase;
	TESBoundObject* pModelObj;
	NiAVObject* spModel;
};

class TESBoundObject
{

public:
	virtual ~TESBoundObject();
	char pad08[0x8];
	unsigned int iFormFlags;
};

class NiAVObject
{

public:
	virtual void V0();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};


extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
unsigned char TESForm_IsCreated(TESForm*);
void BGSCreatedObjectManager_DecrementRef(unsigned __int64, TESForm*);

void BaseLoadedInventoryModel_dtor(BaseLoadedInventoryModel* apThis)
{
	TESBoundObject* v0 = apThis->pModelObj;
	if (v0)
	{
	if (((unsigned char)(v0->iFormFlags >> 0xe) & 1))
	{
	delete v0;
	}
	}
	NiAVObject* p102 = apThis->spModel;
	if (p102)
	{
	if (!_InterlockedDecrement(&p102->m_uiRefCount))
	{
	p102->DeleteThis();
	}
	}
	TESForm* v2 = apThis->spItemBase;
	if (v2)
	{
	unsigned char created = TESForm_IsCreated(v2);
	if ((unsigned char)created)
	{
	if (v2->cFormType == ALCH_ID)
	{
	BGSCreatedObjectManager_DecrementRef(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, v2);
	return;
	}
	}
	}
}
}   // namespace ns_BaseLoadedInventoryModel_dtor

// @f4 0x141289dc0  game/interface/Inventory3DManager.cpp:1468
namespace ns_LoadedInventoryModel_ctor {
class NiNode;
class MemoryManager
{
    friend class NiNode;
protected:
    static void UpdateInitState(char* manager, uint32_t* fence) throw();
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

class TESBoundObject;


// src: RTTI (class name)
class NiNode
{
public:
    NiNode(unsigned int capacity) throw();
    virtual ~NiNode();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0x10, true);
    }

    char pad08[0x140 - 0x8];
};

class BaseLoadedInventoryModel
{
public:
    BaseLoadedInventoryModel(TESForm* apItemBase, TESBoundObject* apModelObj, NiPointer<NiAVObject>& aspModel, float afBoundRadius) throw();

    char pad00[0x40];
};

struct Interpolator
{
    Interpolator() throw()
    {
        elapsed = 0;
        duration = 0;
        finished = true;
    }

    char pad00[0x3c];
    uint32_t elapsed;   // 0x7c
    uint32_t duration;  // 0x80
    bool finished;      // 0x84
    char pad45[3];
};

class LoadedInventoryModel : public BaseLoadedInventoryModel
{
public:
    LoadedInventoryModel(TESForm* apItemBase, TESBoundObject* apModelObj, NiPointer<NiAVObject>& aspModel, float afBoundRadius, unsigned __int64 hash, NiCamera* apRenderCamera);

    Interpolator LocationRotationInterp;  // 0x40
    NiNode* pLightOffsetNode;                       // 0x88
    unsigned __int64 ItemHash;                      // 0x90
    NiCamera* pRenderCamera;                        // 0x98
};

// src: PC_PDB_2019 0x141289dc0
LoadedInventoryModel::LoadedInventoryModel(TESForm* apItemBase, TESBoundObject* apModelObj, NiPointer<NiAVObject>& aspModel, float afBoundRadius, unsigned __int64 hash, NiCamera* apRenderCamera)
    : BaseLoadedInventoryModel(apItemBase, apModelObj, aspModel, afBoundRadius)
    , ItemHash(hash)
    , pRenderCamera(apRenderCamera)
{
    pLightOffsetNode = new NiNode(0);
}
}   // namespace ns_LoadedInventoryModel_ctor

// @f4 0x141289e70  game/interface/Inventory3DManager.cpp:1432
namespace ns_LoadedInventoryModel_Update {
struct NiTransform
{
    NiMatrix3 m_Rotate;       // 0x00
    NiPoint3 m_Translate;     // 0x30
    float m_fScale;
};
class NiUpdateData
{
public:
    NiUpdateData(NiCamera* cam) { Flags = 0; RenderObjects = 0; FadeNodeDepth = 0; pCamera = cam; fTime = 0.0f; }
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};
class NiAVObject
{
public:
    char pad[0x30];
    NiTransform m_kLocal;       // 0x30
    char pad2[0x108 - 0x30 - sizeof(NiTransform)];
    unsigned __int64 m_uFlags;  // 0x108
    void Update(NiUpdateData& data);
};
typedef NiAVObject NiNode;

struct RotationPositionInfo
{
    NiPoint3 Position;
    NiQuaternion Rotation;
};

class GetCurrentRotationPositionFunctor {};
template <class T, class I, class F>
struct BSTInterpolator
{
    char data[0x44];
    void GetCurrent(T& out);
};


class TESBoundObject;
struct LoadedInventoryModel
{
    TESForm* pad00;
    TESBoundObject* pad08;
    NiNode* spModel;                 // 0x10 (via base)
    char pad18[0x40 - 0x18];
    BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor> LocationRotationInterp; // 0x40
    bool LocationRotationInterp_bFinished;                    // 0x84
    char pad85[3];
    NiNode* pLightOffsetNode;       // 0x88
    unsigned __int64 ItemHash;      // 0x90
    NiCamera* pRenderCamera;        // 0x98
    void Update();
};

// src: PC_PDB_2019 0x141289e70
void LoadedInventoryModel::Update()
{
    RotationPositionInfo currPos;
    if (!LocationRotationInterp_bFinished)
    {
        LocationRotationInterp.GetCurrent(currPos);
        float x = currPos.Position.x;
        float y = currPos.Position.y;
        NiNode* model = spModel;
        float z = currPos.Position.z;
        model->m_kLocal.m_Translate.x = x;
        model->m_kLocal.m_Translate.y = y;
        model->m_kLocal.m_Translate.z = z;
        NiNode* light = pLightOffsetNode;
        light->m_kLocal.m_Translate.x = x;
        light->m_kLocal.m_Translate.y = y;
        light->m_kLocal.m_Translate.z = z;
        currPos.Rotation.ToRotation(spModel->m_kLocal.m_Rotate);
    }
    else if (!(spModel->m_uFlags & 1))
    {
        LocationRotationInterp.GetCurrent(currPos);
    }
    NiUpdateData update(pRenderCamera);
    spModel->Update(update);
}
}   // namespace ns_LoadedInventoryModel_Update

// @f4 0x14128a280  game/interface/Inventory3DManager.cpp:227
namespace ns_Inventory3DManager_dtor {
class MemoryManager;
struct Record;
void ClearEmbeddedList(Record *);
namespace BSCRC32 { void GenerateCRC(unsigned int &, unsigned __int64, unsigned int); }
void Inventory3DManager_dtor(uint8_t *self);
class MemoryManager {
    friend void Inventory3DManager_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t BSInputEventUser_vftable;
extern uint8_t Inventory3DManager_vftable;
extern int nsInventory3DManager_Active3DManagers_uiSize;
extern int nsInventory3DManager_Active3DManagers_uiFree;
extern uint8_t * nsInventory3DManager_Active3DManagers_pTerminator;
extern int64_t nsInventory3DManager_Active3DManagers_pTable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern int64_t * BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern int64_t * BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern int64_t * BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BGSInventoryItem_dtor(uint8_t *);
void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(uint8_t *);
void BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_DestructItems(uint8_t *, uint32_t, uint32_t);

void BSTArrayBase_dtor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);
void BSFixedString_dtor(uint8_t *);

void Inventory3DManager_dtor(uint8_t *self)
{
    int *v2;
    uint8_t *_Src;
    uint8_t *v3;
    uint64_t *v4;
    int64_t *v5;
    int64_t *_Dst;
    uint32_t home_8 [2];

    *(uint8_t ***)self = (uint8_t **)(&Inventory3DManager_vftable);
    BSCRC32::GenerateCRC(*(unsigned int *)(home_8), (uint64_t)self, 0);
    if (nsInventory3DManager_Active3DManagers_pTable != 0) {
        _Dst = (int64_t *)((uint64_t)(nsInventory3DManager_Active3DManagers_uiSize - 1U & home_8[0]) * 0x10 + nsInventory3DManager_Active3DManagers_pTable);
        if (_Dst[1] != 0) {
            v5 = (int64_t *)0x0;
            do {
                if ((uint8_t *)*_Dst == self) {
                    _Src = (uint8_t *)_Dst[1];
                    if (_Src == nsInventory3DManager_Active3DManagers_pTerminator) {
                        if (v5 != (int64_t *)0x0) {
                            v5[1] = (int64_t)nsInventory3DManager_Active3DManagers_pTerminator;
                        }
                        _Dst[1] = 0;
                    }
                    else {
                        _Dst[1] = 0;
                        memcpy_s(_Dst,0x10,_Src,0x10);
                        *(uint64_t *)(_Src + 8) = 0;
                    }
                    nsInventory3DManager_Active3DManagers_uiFree = nsInventory3DManager_Active3DManagers_uiFree + 1;
                    break;
                }
                v5 = _Dst;
                _Dst = (int64_t *)_Dst[1];
            } while (_Dst != (int64_t *)nsInventory3DManager_Active3DManagers_pTerminator);
        }
    }
    (*(void (**)(int64_t *))(*BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x10))(BSTSingletonSDMBase_pinstanceS_BSMaterialDB);
    (*(void (**)(int64_t *))(*BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x10))(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    (*(void (**)(int64_t *))(*BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x10))(BSTSingletonSDMBase_pinstanceS_BSTextureDB);
    BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy ((uint8_t *)(self + 0xf8));
    BGSInventoryItem_dtor((uint8_t *)(self + 200));
    BSFixedString_dtor((uint8_t *)(self + 0xc0));
    v3 = *(uint8_t * *)&((fields::Inventory3DManager *)self)->spOriginalExtra_pPtr;
    if (v3 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*v3) == 0) {
            ClearEmbeddedList((Record *)(v3));
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v3), false);
        }
    }
    v4 = *(uint64_t * *)&((fields::Inventory3DManager *)self)->spLoadTask_m_pObject;
    if (v4 != (uint64_t *)0x0) {
        v2 = (int *)(v4 + 6);
        if (_InterlockedDecrement((long *)&*v2) == 0) {
            delete (nsInventory3DManager::NewInventoryMenuItemLoadTask *)v4;
        }
    }
    if (*(int64_t *)&((fields::Inventory3DManager *)self)->LoadedModelsA_pBuffer != 0) {
        BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_DestructItems((uint8_t *)(self + 0x30),0, ((fields::Inventory3DManager *)self)->LoadedModelsA_iSize);
        BSTArrayHeapAllocator_Deallocate((uint8_t *)(self + 0x30));
        ((fields::Inventory3DManager *)self)->LoadedModelsA_iSize = 0;
    }
    BSTArrayBase_dtor((uint8_t *)(self + 0x40));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0x30));
    *(uint8_t ***)self = (uint8_t **)(&BSInputEventUser_vftable);
    return;
}
}   // namespace ns_Inventory3DManager_dtor

// @f4 0x14128a440  game/interface/Inventory3DManager.cpp:237
namespace ns_Inventory3DManager_Begin3D {
// src: PC_PDB_2019 0x14128a440 (declaration types; members are read and written at byte offsets)

extern float fInventory3DItemScreenPosX_uValue_str;
extern float fInventory3DItemScreenPosY_uValue_str;
extern uint64_t pPlayer_2;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler_2(uint8_t*, uint8_t*);
uint8_t* TESObjectREFR_ctor(uint8_t*);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void TESForm_SetTemporary(uint8_t*);
void TESObjectREFR_SetOwner(uint8_t*, uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void Inventory3DManager_Begin3D(uint8_t* self)
{
    uint8_t* v0;
    float t0;
    float t1;
    uint8_t* allocate;
    uint8_t* r3;
    t0 = fInventory3DItemScreenPosY_uValue_str;
    t1 = fInventory3DItemScreenPosX_uValue_str;
    *(uint32_t *)&((fields::Inventory3DManager *)self)->ModelPosition_z = 0x3f800000;
    ((fields::Inventory3DManager *)self)->ModelPosition_x = t1;
    ((fields::Inventory3DManager *)self)->ModelPosition_y = t0;
    *(uint8_t*)(self + 0x10) = (uint8_t)(((uint8_t*)(self + 0x10))[0] | (uint8_t)0x10);
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    allocate = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)0x110, 0x10, true);
    if (((uint64_t)allocate != (uint64_t)0)) {
        r3 = TESObjectREFR_ctor(allocate);
        v0 = r3;
    } else {
        v0 = 0;
    }
    *(uint64_t *)&((fields::Inventory3DManager *)self)->pTempRef = (uint64_t)v0;
    TESForm_SetTemporary(v0);
    TESObjectREFR_SetOwner((uint8_t*)*(uint64_t *)&((fields::Inventory3DManager *)self)->pTempRef, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)pPlayer_2 + 0xe0));
    BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler_2((self + 0xb8), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::Inventory3DManager *)self)->pTempRef + 0x100));
    *(uint64_t*)(self + 0x124) = (uint64_t)0;
    *(uint8_t *)&((fields::Inventory3DManager *)self)->bMouseRotation = (uint8_t)0x0;
}
}   // namespace ns_Inventory3DManager_Begin3D

// @f4 0x14128a520  game/interface/Inventory3DManager.cpp:965
#pragma push_macro("real_3a83126f")
#pragma push_macro("real_5f800000")
#pragma push_macro("appTimer_uiLastTime")
#pragma push_macro("BSShaderManager_St_uiTextureTransformFlipMode")
namespace ns_Inventory3DManager_Display {
struct BGSInventoryItem
{
    void* pObject;
    void* spStackData;
};

struct Stack
{
    char pad[0x20];
    unsigned int uiCount;
};

struct TESForm;

struct LoadedInventoryModel
{
    char pad[0x10];
    NiAVObject* spModel;
    char remaining[0x88];
};

struct LoadedModelsArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

namespace nsInventory3DManager
{

    struct NewInventoryMenuItemLoadTask
    {
        char pad[0x34];
        int eState;
    };
}

struct NiUpdateData
{
    float fTime;
    char pad[4];
    void* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

struct Inventory3DManager
{
    char base[0x10];
    signed char bUseBoundForScale : 1;
    signed char bStartedZoomThisFrame : 1;
    signed char bUseStoredModelPosition : 1;
    signed char bRotating : 1;
    signed char bModelPositionInScreenCoords : 1;
    signed char bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    __declspec(align(16)) LoadedModelsArray LoadedModelsA;
    char pad48[0x60];
    nsInventory3DManager::NewInventoryMenuItemLoadTask* spLoadTask;
    char padB0[0x18];
    BGSInventoryItem QueuedDisplayItem;
    unsigned int uiItemExtraIndex;
    char padDC[4];
    TESForm* pItemBase;
    char padE8[0x50];
    bool bQueueShowItem;

    void Display();
};

extern "C" void BGSInventoryItem_dtor(BGSInventoryItem* item);
extern "C" void BGSInventoryItem_operator_assign_2(BGSInventoryItem* item, const BGSInventoryItem* source);
extern "C" ExtraDataList* BGSInventoryItem_GetExtraDataAt(BGSInventoryItem* item, unsigned int extraIndex);
extern "C" Stack* BGSInventoryItem_GetStackAt(BGSInventoryItem* item, unsigned int extraIndex);
extern "C" void LoadedInventoryModel_Update(LoadedInventoryModel* model);
extern "C" void Inventory3DManager_LoadInventoryItem_TESForm(Inventory3DManager* manager, TESForm* item, const ExtraDataList* extraData, unsigned int count);
extern "C" void Inventory3DManager_ClearModel(Inventory3DManager* manager);
extern "C" void Inventory3DManager_FinishItemLoadTask(Inventory3DManager* manager);
extern "C" void NiAVObject_Update(NiAVObject* object, NiUpdateData* update);
extern "C" bool QueuedFile_GetAllChildrenFinished(nsInventory3DManager::NewInventoryMenuItemLoadTask* task);
static LoadedInventoryModel* lastModel(LoadedModelsArray& a)
{
    return static_cast<LoadedInventoryModel*>(a.data) + (a.size - 1);
}

extern "C" uint8_t BSShaderManager_St_AmbientSpecular_b[];
#define BSShaderManager_St_uiTextureTransformFlipMode (*(unsigned int*)(BSShaderManager_St_AmbientSpecular_b + 0x10))
extern "C" uint8_t appTimer_fClamp[];
#define appTimer_uiLastTime (*(unsigned __int64*)(appTimer_fClamp + 0x10))
extern "C" uint8_t real_44000000[];
#define real_5f800000 (*(const float*)(real_44000000 + 0x10))
extern "C" uint8_t str_finding[];
#define real_3a83126f (*(const float*)(str_finding + 0x10))

// src: PC_PDB_2019 0x14128a520
void Inventory3DManager::Display()
{
    unsigned int zero = 0;
    if (bQueueShowItem)
    {
        Inventory3DManager_ClearModel(this);
        unsigned int uiCount = BGSInventoryItem_GetStackAt(&QueuedDisplayItem, uiItemExtraIndex)->uiCount;
        const ExtraDataList* ExtraDataAt = BGSInventoryItem_GetExtraDataAt(&QueuedDisplayItem, uiItemExtraIndex);
        Inventory3DManager_LoadInventoryItem_TESForm(this, pItemBase, ExtraDataAt, uiCount);
        BGSInventoryItem clearedItem = { reinterpret_cast<void*>(static_cast<unsigned __int64>(zero)),
                                         reinterpret_cast<void*>(static_cast<unsigned __int64>(zero)) };
        BGSInventoryItem_operator_assign_2(&QueuedDisplayItem, &clearedItem);
        BGSInventoryItem_dtor(&clearedItem);
        uiItemExtraIndex = zero;
        pItemBase = reinterpret_cast<TESForm*>(static_cast<unsigned __int64>(zero));
        bQueueShowItem = false;
    }

    nsInventory3DManager::NewInventoryMenuItemLoadTask* m_pObject = spLoadTask;
    if (m_pObject != nullptr && m_pObject->eState == BS_TASK_STATE_COMPLETED && QueuedFile_GetAllChildrenFinished(m_pObject))
        Inventory3DManager_FinishItemLoadTask(this);

    for (unsigned int i = zero; i < LoadedModelsA.size; ++i)
        LoadedInventoryModel_Update(static_cast<LoadedInventoryModel*>(LoadedModelsA.data) + i);

    BSShaderManager_St_uiTextureTransformFlipMode = zero;
    if (spLoadTask == nullptr && LoadedModelsA.size != zero)
    {
        if (!bQueueShowItem)
        {
            NiUpdateData update;
            __int64 iLastTime = static_cast<__int64>(appTimer_uiLastTime);
            update.fTime = static_cast<float>(iLastTime);
            if (iLastTime < 0)
                update.fTime += real_5f800000;
            update.fTime *= real_3a83126f;
            LoadedInventoryModel* pBuffer = static_cast<LoadedInventoryModel*>(LoadedModelsA.data);
            update.pCamera = reinterpret_cast<void*>(static_cast<unsigned __int64>(zero));
            update.Flags = zero;
            update.RenderObjects = zero;
            update.FadeNodeDepth = zero;
            NiAVObject_Update(lastModel(LoadedModelsA)->spModel, &update);
        }
    }
    BSShaderManager_St_uiTextureTransformFlipMode = 1;
}
}   // namespace ns_Inventory3DManager_Display
#pragma pop_macro("real_3a83126f")
#pragma pop_macro("real_5f800000")
#pragma pop_macro("appTimer_uiLastTime")
#pragma pop_macro("BSShaderManager_St_uiTextureTransformFlipMode")

// @f4 0x14128a6a0  game/interface/Inventory3DManager.cpp:254
namespace ns_Inventory3DManager_End3D {
class TESObjectREFR;

template <class T, class Untyped> class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle &r) : iBits(r.iBits) {}
    unsigned int iBits;
};
template <int A, int B> class BSUntypedPointerHandle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectREFR : public TESForm {
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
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
    virtual void unresolved_vfunc_136(void *apNew3D, bool abFlag);
    RefHandle GetHandle();
};

namespace DeferredDeleter {
void Add(const RefHandle &ahRef);
}

extern BGSCreatedObjectManager *BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern bool TESForm_IsCreated(const TESForm *self);

namespace Interface3D {
class Renderer {
public:
    static Renderer *GetByName(const BSFixedString &astrName);
    void Offscreen_Clear3D();
    void Offscreen_ClearLights();
};
}


struct LoadedInventoryModel {
    TESForm *spItemBase;      // 0x0
    TESForm *pModelObj;      // 0x8
    NiRefObject *spModel;    // 0x10
    unsigned char pad[0x88];

    static bool IsTemporary(const TESForm *f) { return (f->iFormFlags >> 14) & 1; }
    __forceinline void Destroy() {
        if (pModelObj && IsTemporary(pModelObj))
            delete pModelObj;
        if (spModel)
            spModel->DecRefCount();
        TESForm *item = spItemBase;
        if (item && TESForm_IsCreated(item) && item->cFormType == ALCH_ID)
            BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager->DecrementRef(reinterpret_cast<AlchemyItem *>(item));
    }
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T *begin() const {
        T *first;
        if (!size)
            first = 0;
        else
            first = static_cast<T *>(data);
        return first;
    }
    T *end() const {
        T *last;
        if (!size)
            last = 0;
        else
            last = static_cast<T *>(data) + size;
        return last;
    }
    __forceinline void Clear() {
        T *items = static_cast<T *>(data);
        if (items) {
            unsigned int n = size;
            for (unsigned int i = 0; i < n; ++i, ++items)
                items->Destroy();
            size = 0;
        }
    }
};

class Inventory3DManager : public BSInputEventUser {
public:
    void End3D();
    void UnloadInventoryItem();

protected:
    void UnloadModel(LoadedInventoryModel &aLoadedModel);

public:
    unsigned char pad_011[0x1f];
    BSTArray<LoadedInventoryModel> LoadedModelsA;  // 0x30
    unsigned char pad_048[0x68];
    TESObjectREFR *pTempRef;  // 0xb0
    unsigned char pad_0b8[0x8];
    BSFixedString str3DRendererName;  // 0xc0
    unsigned char pad_0c8[0x74];
    bool AddedLightsToScene;  // 0x13c
};

// src: PC_PDB_2019 0x14128a6a0
void Inventory3DManager::End3D() {
    UnloadInventoryItem();
    Interface3D::Renderer *pRenderer = Interface3D::Renderer::GetByName(str3DRendererName);
    if (pRenderer) {
        pRenderer->Offscreen_Clear3D();
        pRenderer->Offscreen_ClearLights();
        AddedLightsToScene = false;
        if (pTempRef)
            pTempRef->unresolved_vfunc_136(0, true);
    }
    LoadedInventoryModel *it = LoadedModelsA.begin();
    LoadedInventoryModel *last = LoadedModelsA.end();
    LoadedInventoryModel **pit = &it;
    for (; *pit != last; ++*pit)
        UnloadModel(**pit);
    LoadedModelsA.Clear();
    DeferredDeleter::Add(pTempRef->GetHandle());
    pTempRef = 0;
}
}   // namespace ns_Inventory3DManager_End3D

// @f4 0x14128a810  game/interface/Inventory3DManager.cpp:395
namespace ns_Inventory3DManager_LoadInventoryItem_InventoryUserUIInterfaceEntry {
class TESForm;
class ExtraDataList;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t uiRefCount;
        Stack* spNextStack;
        ExtraDataList* spExtra;
        uint32_t uiCount;
    };

    template <class Visitor>
    void ForEachStack(Visitor& visitor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        const Stack* stack = spStackData;
        while (result == BSContainer::kContinue && stack) {
            result = visitor(*stack);
            stack = stack->spNextStack;
        }
    }

    TESForm* pObject;
    Stack* spStackData;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};

extern "C" BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
void* GetIndexedStackNodeValue(const void* item, unsigned int index);

class InventoryUserUIInterfaceEntry {
    class StackIndexArray {
        enum { kInline = 0x80000000u };
        uint32_t capacity;
        union {
            uint16_t inlineData[4];
            const uint16_t* heapData;
        };
        BSTArrayBase items;

    public:
        const uint16_t& operator[](uint32_t index) const
        {
            return (capacity & kInline ? inlineData : heapData)[index];
        }
        uint32_t Size() const { return items.size; }
    };

    template <class Function>
    struct SelectedStackVisitor {
        const StackIndexArray& indices;
        Function& function;
        uint32_t selection;
        uint32_t stackIndex;

        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            if (indices[selection] == stackIndex) {
                function(stack);
                if (++selection == indices.Size())
                    result = BSContainer::kStop;
            }
            ++stackIndex;
            return result;
        }
    };

public:
    unsigned int hInvHandle;
    StackIndexArray usStackIndexA;

    template <class Function>
    void ForEachSelectedStack(Function& function) const
    {
        const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(hInvHandle);
        if (item) {
            SelectedStackVisitor<Function> visit = {usStackIndexA, function, 0, 0};
            item->ForEachStack(visit);
        }
    }
};

struct CollectStackData {
    const ExtraDataList*& extra;
    short& count;

    void operator()(const BGSInventoryItem::Stack& stack)
    {
        if (!extra)
            extra = stack.spExtra;
        count += static_cast<short>(stack.uiCount);
    }
};

class Inventory3DManager {
public:
    void LoadInventoryItem(const InventoryUserUIInterfaceEntry& arEntry);
    void LoadInventoryItem(TESForm* form, const ExtraDataList* extra, unsigned int count);
};

// src: PC_PDB_2019 0x14128a810
void Inventory3DManager::LoadInventoryItem(const InventoryUserUIInterfaceEntry& arEntry)
{
    const BGSInventoryItem* apItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEntry.hInvHandle);
    if (apItem) {
        short count = 0;
        const ExtraDataList* pextra = nullptr;
        CollectStackData collectStack = {pextra, count};
        arEntry.ForEachSelectedStack(collectStack);
        const unsigned int stackIndex = arEntry.usStackIndexA[0];
        TESForm* form = apItem->pObject;
        const unsigned int itemCount = count;
        const ExtraDataList* stackExtra = static_cast<const ExtraDataList*>(GetIndexedStackNodeValue(apItem, stackIndex));
        LoadInventoryItem(form, stackExtra, itemCount);
    }
}
}   // namespace ns_Inventory3DManager_LoadInventoryItem_InventoryUserUIInterfaceEntry

// @f4 0x14128b2a0  game/interface/Inventory3DManager.cpp:1376
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Inventory3DManager_Pan {
#define NIPOINT3_SPECIAL_MEMBERS


// A sphere around a node.
class NiBound
{
public:
    NiBound() {}

    NiPoint3 m_kCenter;   // 0x00
    union
    {
        float radius;             // 0x0C
        unsigned int radiusBits;  // 0x0C
    };
};

// Data the scene update carries down the node tree.  src: PC_PDB_2019 0x141ba3be0 takes it by reference
class NiUpdateData
{
public:
    NiUpdateData()
    {
        fTime = 0.0f;
        pCamera = 0;
        unk10 = 0;
        FadeNodeDepth = 0;
    }

    float fTime;                   // 0x00
    float unk04;                   // 0x04
    unsigned __int64 pCamera;        // 0x08
    unsigned __int64 unk10;        // 0x10
    unsigned int FadeNodeDepth;            // 0x18
};

// A node of the scene graph that has a transform of its own.
class NiAVObject
{
public:
    void Update(NiUpdateData& a_data);   // src: PC_PDB_2019 0x141ba3be0

    void* unk00;                   // 0x000
    void* unk08;                   // 0x008
    void* m_kName_pData;                   // 0x010
    NiTimeController* m_spControllers_m_pObject;                   // 0x018
    NiExtraDataContainer* pExtra;                   // 0x020
    NiAVObject* m_pkParent;           // 0x028
    void* unk30;                   // 0x030
    void* unk38;                   // 0x038
    float unk40;                   // 0x040
    float unk44;                   // 0x044
    float unk48;                   // 0x048
    float unk4C;                   // 0x04C
    float unk50;                   // 0x050
    float unk54;                   // 0x054
    float unk58;                   // 0x058
    float unk5C;                   // 0x05C
    NiPoint3 m_kLocal_m_Translate;    // 0x060
    float m_kLocal_m_fScale;           // 0x06C
};

// One item the inventory's 3D view has loaded.
class TESBoundObject;
class LoadedInventoryModel
{
public:
    TESForm* spItemBase_pPtr;                   // 0x000
    TESBoundObject* pModelObj;                   // 0x008
    NiAVObject* spModel;           // 0x010
    float PanMinima_x;                   // 0x018
    float PanMinima_y;                   // 0x01C
    float PanMaxima_x;                   // 0x020
    float PanMaxima_y;                   // 0x024
    float fInitialDistance;                   // 0x028
    float fBoundRadius;                   // 0x02C
    float HorizontalBound;                   // 0x030
    float VerticalBound;                   // 0x034
    float VerticalBoundOffset;                   // 0x038
    float unk3C;                   // 0x03C
    void* unk40;                   // 0x040
    void* unk48;                   // 0x048
    void* unk50;                   // 0x050
    void* unk58;                   // 0x058
    void* unk60;                   // 0x060
    void* unk68;                   // 0x068
    void* unk70;                   // 0x070
    void* unk78;                   // 0x078
    void* unk80;                   // 0x080
    NiNode* pLightOffsetNode;                   // 0x088
    void* ItemHash;                   // 0x090
    NiCamera* pRenderCamera;                   // 0x098
};

// The engine's dynamic array over the heap allocator.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef uint32_t size_type;
    size_type size() const { return (size_type)BSTArrayBase::size; }
    bool empty() const { return BSTArrayBase::size == 0; }
    T& operator[](size_type a_index) { return reinterpret_cast<T*>(Allocator::data)[a_index]; }
    T& back() { return reinterpret_cast<T*>(Allocator::data)[(BSTArrayBase::size - 1)]; }
};

// The 3D view of the item shown by the inventory.
class Inventory3DManager
{
public:
    void Pan(const NiPoint2& arDelta);   // src: PC_PDB_2019 0x14128b2a0

    void* unk00;                              // 0x000
    void* unk08;                              // 0x008
    void* unk10;                              // 0x010
    void* unk18;                              // 0x018
    void* unk20;                              // 0x020
    void* unk28;                              // 0x028
    BSTArray<LoadedInventoryModel> LoadedModelsA;   // 0x030
};

// A node's bound in world space.
namespace nsInventory3DManager
{
    void CalcWorldBound(NiAVObject* a_object, NiBound& a_bound);   // src: PC_PDB_2019 0x14128e9b0
}

extern NiPoint3 NiPoint3_ZERO;          // the origin

// The smaller and the larger of two values.
template <class T> inline T Min(T a_a, T a_b) { return a_a <= a_b ? a_a : a_b; }
template <class T> inline T Max(T a_a, T a_b) { return a_b > a_a ? a_b : a_a; }

// src: PC_PDB_2019 0x14128b2a0
void Inventory3DManager::Pan(const NiPoint2& arDelta)
{
    if (LoadedModelsA.empty())
        return;
    LoadedInventoryModel& rmodel = LoadedModelsA.back();
    NiAVObject* pObject = rmodel.spModel;
    if (!pObject)
        return;
    NiBound bound;
    bound.radiusBits = 0;
    bound.m_kCenter = NiPoint3_ZERO;
    nsInventory3DManager::CalcWorldBound(pObject, bound);

    // Move the item by the stick, scaled by its size; the height does not change.
    NiAVObject* p = rmodel.spModel;
    float fX = bound.radius * arDelta.x + p->m_kLocal_m_Translate.x;
    float fZ = bound.radius * arDelta.y + p->m_kLocal_m_Translate.z;
    NiPoint3 kPos(fX, p->m_kLocal_m_Translate.y, fZ);

    // Keep the item inside the area it may occupy.
    kPos.x = Max(kPos.x, rmodel.PanMinima_x - (bound.m_kCenter.x - rmodel.spModel->m_kLocal_m_Translate.x));
    kPos.x = Min(kPos.x, rmodel.PanMaxima_x - (bound.m_kCenter.x - rmodel.spModel->m_kLocal_m_Translate.x));
    kPos.z = Max(kPos.z, rmodel.PanMinima_y);
    kPos.z = Min(kPos.z, rmodel.PanMaxima_y);

    NiPoint3& kT = rmodel.spModel->m_kLocal_m_Translate;
    kT.z = kPos.z;
    kT.x = kPos.x;
    kT.y = kPos.y;
    rmodel.spModel->Update(NiUpdateData());
}
}   // namespace ns_Inventory3DManager_Pan
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14128b3d0  game/interface/Inventory3DManager.cpp:1405
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Inventory3DManager_Zoom {
#define NIPOINT3_SPECIAL_MEMBERS

// Data the scene update carries down the node tree.  src: PC_PDB_2019 0x141ba3be0 takes it by reference
class NiUpdateData
{
public:
    NiUpdateData()
    {
        fTime = 0.0f;
        pCamera = 0;
        unk10 = 0;
        FadeNodeDepth = 0;
    }

    float fTime;                   // 0x00
    float unk04;                   // 0x04
    unsigned __int64 pCamera;        // 0x08
    unsigned __int64 unk10;        // 0x10
    unsigned int FadeNodeDepth;            // 0x18
};

// A node of the scene graph that has a transform of its own.
class NiAVObject
{
public:
    void Update(NiUpdateData& a_data);   // src: PC_PDB_2019 0x141ba3be0

    void* unk00;                   // 0x000
    void* unk08;                   // 0x008
    void* m_kName_pData;                   // 0x010
    NiTimeController* m_spControllers_m_pObject;                   // 0x018
    NiExtraDataContainer* pExtra;                   // 0x020
    NiAVObject* m_pkParent;           // 0x028
    void* unk30;                   // 0x030
    void* unk38;                   // 0x038
    float unk40;                   // 0x040
    float unk44;                   // 0x044
    float unk48;                   // 0x048
    float unk4C;                   // 0x04C
    float unk50;                   // 0x050
    float unk54;                   // 0x054
    float unk58;                   // 0x058
    float unk5C;                   // 0x05C
    NiPoint3 m_kLocal_m_Translate;    // 0x060
    float m_kLocal_m_fScale;           // 0x06C
};

// One item the inventory's 3D view has loaded.
class TESBoundObject;
class LoadedInventoryModel
{
public:
    TESForm* spItemBase_pPtr;                   // 0x000
    TESBoundObject* pModelObj;                   // 0x008
    NiAVObject* spModel;           // 0x010
    float PanMinima_x;                   // 0x018
    float PanMinima_y;                   // 0x01C
    float PanMaxima_x;                   // 0x020
    float PanMaxima_y;                   // 0x024
    float fInitialDistance;                   // 0x028
    float fBoundRadius;                   // 0x02C
    float HorizontalBound;                   // 0x030
    float VerticalBound;                   // 0x034
    float VerticalBoundOffset;                   // 0x038
    float unk3C;                   // 0x03C
    void* unk40;                   // 0x040
    void* unk48;                   // 0x048
    void* unk50;                   // 0x050
    void* unk58;                   // 0x058
    void* unk60;                   // 0x060
    void* unk68;                   // 0x068
    void* unk70;                   // 0x070
    void* unk78;                   // 0x078
    void* unk80;                   // 0x080
    NiNode* pLightOffsetNode;                   // 0x088
    void* ItemHash;                   // 0x090
    NiCamera* pRenderCamera;                   // 0x098
};

// The engine's dynamic array over the heap allocator.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef uint32_t size_type;
    size_type size() const { return (size_type)BSTArrayBase::size; }
    bool empty() const { return BSTArrayBase::size == 0; }
    T& operator[](size_type a_index) { return reinterpret_cast<T*>(Allocator::data)[a_index]; }
    T& back() { return reinterpret_cast<T*>(Allocator::data)[(BSTArrayBase::size - 1)]; }
};

// The 3D view of the item shown by the inventory.
class Inventory3DManager
{
public:
    void Zoom(float aDelta);   // src: PC_PDB_2019 0x14128b3d0

    void* unk00;                              // 0x000
    void* unk08;                              // 0x008
    void* unk10;                              // 0x010
    void* unk18;                              // 0x018
    void* unk20;                              // 0x020
    void* unk28;                              // 0x028
    BSTArray<LoadedInventoryModel> LoadedModelsA;   // 0x030
};

// src: PC_PDB_2019 0x14128b3d0
void Inventory3DManager::Zoom(float aDelta)
{
    if (LoadedModelsA.empty())
        return;
    LoadedInventoryModel& model = LoadedModelsA.back();
    if (!model.spModel)
        return;
    NiAVObject* pObject = model.spModel;

    // Move the item up or down by the zoom amount, scaled like the item itself.
    NiPoint3& kTranslate = pObject->m_kLocal_m_Translate;
    NiPoint3 kPos = kTranslate;
    kPos.y += aDelta * pObject->m_kLocal_m_fScale;
    kTranslate = kPos;

    NiUpdateData update;
    pObject->Update(update);
}
}   // namespace ns_Inventory3DManager_Zoom
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14128b450  game/interface/Inventory3DManager.cpp:316
namespace ns_Inventory3DManager_GetModelAvailable {
struct Inventory3DManager;

struct Inventory3DManager
{
	char pad00[0x40];
	unsigned int LoadedModelsA_iSize;
	char pad44[0x64];
	unsigned __int64 spLoadTask;
	char padb0[0x88];
	unsigned char bQueueShowItem;
    unsigned char GetModelAvailable();
};

unsigned char Inventory3DManager::GetModelAvailable()
{
	if (!spLoadTask)
	{
	if (LoadedModelsA_iSize)
	{
	if (!bQueueShowItem)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_Inventory3DManager_GetModelAvailable

// @f4 0x14128b480  game/interface/Inventory3DManager.cpp:323
namespace ns_Inventory3DManager_GetModelTranslate {
extern NiPoint3 NiPoint3_ZERO;

struct NiAVObject {
    uint8_t unk00[0xa0];
    NiPoint3 m_kWorld_m_Translate;
};

struct LoadedInventoryModel {
    uint64_t spItemBase;
    uint64_t pModelObj;
    NiAVObject* spModel;
    uint8_t unk18[0x88];
};

struct BSTArray_LoadedInventoryModel {
    bool empty() const { return iSize == 0; }
    const LoadedInventoryModel& back() const { return pBuffer[iSize - 1]; }

    LoadedInventoryModel* pBuffer;
    uint64_t capacity;
    uint32_t iSize;
};

struct Inventory3DManager {
    NiPoint3 Inventory3DManager_GetModelTranslate() const;

    uint8_t unk00[0x30];
    BSTArray_LoadedInventoryModel LoadedModelsA;
    uint8_t unk48[0x60];
    void* override;
    uint8_t unkb0[0x88];
    bool bQueueShowItem;
};

// The last stage's node position, or the zero point when overridden, empty or finished.
NiPoint3 Inventory3DManager::Inventory3DManager_GetModelTranslate() const {
    const NiPoint3* position;
    if (!override && !LoadedModelsA.empty() && !bQueueShowItem) {
        position = &LoadedModelsA.back().spModel->m_kWorld_m_Translate;
    } else {
        position = &NiPoint3_ZERO;
    }
    return *position;
}
}   // namespace ns_Inventory3DManager_GetModelTranslate

// @f4 0x14128b4f0  game/interface/Inventory3DManager.cpp:330
struct Matrix3
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
};

struct CountHolder
{
    volatile int value; // +0x0
};

struct CountPlain
{
    int value; // +0x0
};

extern Matrix3 NiMatrix3_IDENTITY;

Matrix3* Inventory3DManager_GetModelRotation(layout::Inventory3DManager* self, Matrix3* result)
{
    CountPlain* plain = (CountPlain*)((uint8_t*)self + 0x40);
    CountHolder* count = (CountHolder*)((uint8_t*)self + 0x40);
    const Matrix3* matrix;
    if (self->spLoadTask.m_pObject == 0 && plain->value != 0 && self->bQueueShowItem == 0)
    {
        unsigned int index = (unsigned int)count->value - 1;
        uint8_t* data = reinterpret_cast<uint8_t*>(self->LoadedModelsA.pBuffer);
        uint8_t* element = data + (uint64_t)index * 0xa0;
        void* model = *(void**)(element + 0x10);
        matrix = (const Matrix3*)((uint8_t*)model + 0x70);
    }
    else
    {
        matrix = &NiMatrix3_IDENTITY;
    }
    _mm_store_ps((float*)result, _mm_load_ps((const float*)matrix));
    _mm_store_ps((float*)((uint8_t*)result + 0x10), _mm_load_ps((const float*)((uint8_t*)matrix + 0x10)));
    _mm_store_ps((float*)((uint8_t*)result + 0x20), _mm_load_ps((const float*)((uint8_t*)matrix + 0x20)));
    return result;
}

// @f4 0x14128b560  game/interface/Inventory3DManager.cpp:1274
namespace ns_Inventory3DManager_GetModelInitialRotation {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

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





class Inventory3DManager : public BSInputEventUser
{
public:
    void GetModelInitialRotation(NiMatrix3& arMatrix);

    bool bUseBoundForScale : 1;
    bool bStartedZoomThisFrame : 1;
    bool bUseStoredModelPosition : 1;
    bool bRotating : 1;
    bool bModelPositionInScreenCoords : 1;
    bool bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    void* unk28;
    BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> LoadedModelsA;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
};

// src: PC_PDB_2019 0x14128b560
void Inventory3DManager::GetModelInitialRotation(NiMatrix3& arMatrix)
{
    arMatrix = InitialRotation;
}
}   // namespace ns_Inventory3DManager_GetModelInitialRotation

// @f4 0x14128b5e0  game/interface/Inventory3DManager.cpp:337
namespace ns_Inventory3DManager_GetModelScale {

struct NiAVObject
{
    uint8_t unk00[0x6c];
    float   m_kLocal_m_fScale; // 0x6c
};

// A 0xa0-byte entry.
struct LoadedInventoryModel
{
    uint8_t         unk00[0x10];
    NiAVObject* spModel; // 0x10
    uint8_t         unk18[0x88];
};

struct Inventory3DManager
{
    float Inventory3DManager_GetModelScale() const;

    uint8_t          unk000[0x30];

    // A BSTArray of entries.
    struct Array
    {
        bool             empty() const { return iSize == 0; }
        LoadedInventoryModel& back() const { return pBuffer[iSize - 1]; }

        LoadedInventoryModel* pBuffer;     // 0x30
        uint32_t         iAllocSize; // 0x38
        uint32_t         pad3C;
        uint32_t         iSize;     // 0x40
    } LoadedModelsA;
    uint8_t          unk048[0x60];
    void*            spLoadTask;   // 0xa8
    uint8_t          unk0B0[0x88];
    bool             bQueueShowItem;  // 0x138
};

// The last entry's value, or 1 when there is none or the object is busy.
float Inventory3DManager::Inventory3DManager_GetModelScale() const
{
    if (spLoadTask || LoadedModelsA.empty() || bQueueShowItem)
    {
        return 1.0f;
    }
    return LoadedModelsA.back().spModel->m_kLocal_m_fScale;
}
}   // namespace ns_Inventory3DManager_GetModelScale

// @f4 0x14128b630  game/interface/Inventory3DManager.cpp:343
namespace ns_Inventory3DManager_SetModelScreenPosition {
// Inventory3DManager  // src: PDB 1.10.155
struct Inventory3DManager
{
    unsigned char pad0[0x10];
    signed char bUseBoundForScale : 1;
    signed char bStartedZoomThisFrame : 1;
    signed char bUseStoredModelPosition : 1;
    signed char bRotating : 1;
    signed char bModelPositionInScreenCoords : 1;
    signed char bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    void SetModelScreenPosition(const NiPoint3* arPosition, bool abScreenCoords);
};

// Inventory3DManager::SetModelScreenPosition  // src: PDB 1.10.155
void Inventory3DManager::SetModelScreenPosition(const NiPoint3* arPosition, bool abScreenCoords)
{
    NiPoint3* pos = &ModelPosition;
    pos->x = arPosition->x;
    pos->y = arPosition->y;
    pos->z = arPosition->z;
    bModelPositionInScreenCoords = abScreenCoords;
}
}   // namespace ns_Inventory3DManager_SetModelScreenPosition

// @f4 0x14128b660  game/interface/Inventory3DManager.cpp:351
struct Self {
    void* f000; void* f008; void* f010; void* f018;
    float ModelScale;
};

// src: reasoned - float accessor at offset 0x20
void Inventory3DManager_SetModelScale(Self* self, float aScale)
{
    self->ModelScale = aScale;
}

// @f4 0x14128b670  game/interface/Inventory3DManager.cpp:685
namespace ns_Inventory3DManager_EnableRendering {
namespace Interface3D {
    class Renderer {
    public:
        uint8_t pad0[0x4d];
        unsigned char _Offscreen3DEnabled;
    };
}

struct ScatterTable {
    uint32_t pad0;
    uint32_t size;
    uint32_t capacity;
    uint8_t padc[0x14];
    void* table;
};

class Inventory3DManager {
public:
    uint8_t pad0[0xc0];
    BSFixedString str3DRendererName;
    uint8_t padC8[0x30];
    ScatterTable scatter;
public:
    void EnableRendering(const BSFixedString& aUserID);
};

extern unsigned char Inventory3DManager_AllRenderingDisabled;

void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);
void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSTSetKeyValuePolicy(void*, void*, uint32_t, const BSFixedString*, void*);
Interface3D::Renderer* Interface3D_Renderer_GetByName(const BSFixedString*);

void Inventory3DManager::EnableRendering(const BSFixedString& aUserID) {
    uint8_t result;
    __declspec(align(16)) uint32_t uiHash;
    ScatterTable& users = scatter;
    BSCRC32_GenerateCRC_uint64(&uiHash, (uint64_t)aUserID.pData, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSTSetKeyValuePolicy(&users, users.table, uiHash, &aUserID, &result);
    Interface3D::Renderer* pRenderer = Interface3D_Renderer_GetByName(&str3DRendererName);
    if (pRenderer != 0) {
        unsigned char enabled;
        if (Inventory3DManager_AllRenderingDisabled != 0 || (users.size - users.capacity) != 0) {
            enabled = 0;
        } else {
            enabled = 1;
        }
        pRenderer->_Offscreen3DEnabled = enabled;
    }
}
}   // namespace ns_Inventory3DManager_EnableRendering

// @f4 0x14128b720  game/interface/Inventory3DManager.cpp:694
namespace ns_Inventory3DManager_DisableRendering {
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class KVP, class Hash, class Alloc, unsigned int N> struct BSTScatterTableTraits;

template <class Traits>
struct BSTScatterTableBase {
protected:
    bool SetAtIfNotPresentImpl(const BSFixedString& arKey, const BSFixedString& arValue);

public:
    uint32_t uiPad00;           // 0x00
    uint32_t uiSize;            // 0x04 (capacity)
    uint32_t uiFree;            // 0x08
};

typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTSetKeyValuePolicy> >, 8> >
    FixedStringTableBase;

struct FixedStringSet : FixedStringTableBase {
    bool Insert(const BSFixedString& arKey) { return SetAtIfNotPresentImpl(arKey, arKey); }
    bool IsEmpty() const { return uiSize - uiFree == 0; }
};

extern bool Inventory3DManager_AllRenderingDisabled;

namespace Interface3D {
class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& arName);

    void SetEnabled(bool abEnabled) { bEnabled = abEnabled; }

    uint8_t unk00[0x4d];
    bool bEnabled;              // 0x4d
};
}

class Inventory3DManager {
public:
    void DisableRendering(const BSFixedString& aUserID);

    void UpdateRendererEnabled()
    {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(str3DRendererName);
        if (renderer)
            renderer->SetEnabled(!Inventory3DManager_AllRenderingDisabled && DisableRendererUsers.IsEmpty());
    }

    uint8_t unk00[0xc0];
    BSFixedString str3DRendererName;    // 0xc0
    uint8_t unkC8[0x28];
    uint64_t unkF0;                     // 0xf0
    FixedStringSet DisableRendererUsers; // 0xf8
};

// src: PC_PDB_2019 0x14128b720
void Inventory3DManager::DisableRendering(const BSFixedString& aUserID)
{
    DisableRendererUsers.Insert(aUserID);
    UpdateRendererEnabled();
}
}   // namespace ns_Inventory3DManager_DisableRendering

// @f4 0x14128b790  game/interface/Inventory3DManager.cpp:702
namespace ns_Inventory3DManager_UpdateRenderingEnable {
struct Interface3D_Renderer
{
	char pad00[0x4d];
	uint8_t _Offscreen3DEnabled;               // 0x4d
};

struct Inventory3DManager
{
	char pad00[0xc0];
	char sub[0x3c];             // 0xc0
	uint32_t DisableRendererUsers_uiSize;                 // 0xfc
	uint32_t DisableRendererUsers_uiFree;                 // 0x100
    void UpdateRenderingEnable();
};

extern uint8_t Inventory3DManager_AllRenderingDisabled;

Interface3D_Renderer* Interface3D_Renderer_GetByName(void* sub);

void Inventory3DManager::UpdateRenderingEnable()
{
	Interface3D_Renderer* p3DRenderer = Interface3D_Renderer_GetByName(sub);
	if (p3DRenderer) {
		bool v = !Inventory3DManager_AllRenderingDisabled && DisableRendererUsers_uiSize - DisableRendererUsers_uiFree == 0;
		p3DRenderer->_Offscreen3DEnabled = v;
	}
}
}   // namespace ns_Inventory3DManager_UpdateRenderingEnable

// @f4 0x14128b7e0  game/interface/Inventory3DManager.cpp:1423
namespace ns_Inventory3DManager_SetAllRenderingDisabled {
// The global input state.  src: reasoned name
extern "C" char Inventory3DManager_AllRenderingDisabled;

// The global handler object.  src: reasoned name
extern "C" char nsInventory3DManager_Active3DManagers_at_8[];

// Notifies the handler of the new state.  src: reasoned name
extern "C" void BSTScatterTableBase_ForEachImpl_Inventory3DManager(void* aHandler, void** aFlag);

// Stores the input mode and notifies the handler.
// src: reasoned name
void Inventory3DManager_SetAllRenderingDisabled(bool aDisabled)
{
    Inventory3DManager_AllRenderingDisabled = aDisabled;
    unsigned char flag;
    memset(&flag, 0, sizeof(flag));
    void* p = &flag;
    BSTScatterTableBase_ForEachImpl_Inventory3DManager(nsInventory3DManager_Active3DManagers_at_8, &p);
}
}   // namespace ns_Inventory3DManager_SetAllRenderingDisabled

// @f4 0x14128b820  game/interface/Inventory3DManager.cpp:880
namespace ns_Inventory3DManager_StartMouseRotation {
struct Inventory3DManager
{
    unsigned char unknown[0x139];
    unsigned char bMouseRotation;
    void StartMouseRotation();
};

void Inventory3DManager::StartMouseRotation()
{
    bMouseRotation = 1;
}
}   // namespace ns_Inventory3DManager_StartMouseRotation

// @f4 0x14128b830  game/interface/Inventory3DManager.cpp:886
// src: REASONED sets the field to the observed constant.
void SetByteAt139To0(layout::Inventory3DManager* fields) {
    fields->bMouseRotation = false;
}

// @f4 0x14128b840  game/interface/Inventory3DManager.cpp:1033
namespace ns_Inventory3DManager_ShouldHandleEvent {
class BSFixedString;

// src: modding community (InputEvent: slot 2 gives the control name; the device at +0x10)
class InputEvent {
public:
    virtual void v00();
    virtual void HasIDCode();
    virtual const BSFixedString* QUserEvent();

    uint32_t eDevice;
    uint32_t _DeviceID;
    uint32_t eEventType;   // 10
};

// src: RTTI (.?AVInventory3DManager@@); fields from this function
struct Inventory3DManager {
    uint8_t unk00[0xb0];
    TESObjectREFR* pTempRef;     // B0 (the shown item)
    uint8_t unkB8[0x30];
    bool DisableInputUserCount;      // E8
};

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;              // the input device manager
const BSFixedString* UserEvents_QRightStick();                    // the control the manager takes
bool BSInputDeviceManager_IsGamepadConnected(BSInputDeviceManager* manager);       // whether a gamepad is in use

// src: RTTI (slot 1 of Inventory3DManager's vtable, its input handler); the function's name is not known. Takes
// events while an item is shown: its own control, or (without a gamepad) keyboard and mouse events.
bool Inventory3DManager_ShouldHandleEvent(Inventory3DManager* manager, InputEvent* apEvent)
{
    if (!manager->pTempRef || manager->DisableInputUserCount) {
        return false;
    }
    const BSFixedString* control = UserEvents_QRightStick();
    if (*reinterpret_cast<const void* const*>(apEvent->QUserEvent()) == *reinterpret_cast<const void* const*>(control) ||
        (!BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) && apEvent->eEventType <= IET_MOUSE_MOVE)) {
        return true;
    }
    return false;
}
}   // namespace ns_Inventory3DManager_ShouldHandleEvent

// @f4 0x14128bc00  game/interface/Inventory3DManager.cpp:1172
namespace ns_Inventory3DManager_HighlightPart_uint {

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern const BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;
    extern const BSFixedString BSGeometrySegmentFlagData_SegmentBoneDefaultC;
}

class MemoryManager {
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned) throw();
    void Deallocate(void* apMemory, bool abAligned) throw();

    static MemoryManager& GetSingleton() throw() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

class BSGeometrySegmentFlagData {
public:
    void SetAllSegmentBoneNames(const BSFixedString& aBoneName) throw();
    void SetSegmentBoneName(unsigned int auiSegmentId, const BSFixedString& aBoneName) throw();

    uint8_t pad00[0x68];
};

class VatsEffectTarget {
public:
    VatsEffectTarget(NiAVObject* apObject) throw();
    ~VatsEffectTarget() throw();

    static void* operator new(size_t aSize) throw() {
        return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
    }

    static void operator delete(void* apPtr) throw() {
        MemoryManager::GetSingleton().Deallocate(apPtr, false);
    }

    volatile long uiRefCount;                  // 0x00
    uint8_t pad04[0x34];                       // 0x04
    BSGeometrySegmentFlagData segmentFlagData; // 0x38
    bool bPartiallyLit;                       // 0xA0
    uint8_t padA1[7];                          // 0xA1
};

struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(VatsEffectTarget* apPtr) throw() {
        if (apPtr) {
            _InterlockedIncrement(&apPtr->uiRefCount);
        }
    }

    static void Release(VatsEffectTarget* apPtr) throw() {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apPtr = 0) throw() : pPtr(apPtr) {
        RefCount::Acquire(pPtr);
    }

    ~BSTSmartPointer() throw() {
        RefCount::Release(pPtr);
    }

    T* operator->() const throw() { return pPtr; }

    T* pPtr;
};

class VatsEffectControl {
public:
    static void ClearTargets() throw();
    static void Enable(bool abEnable, bool abUnknown) throw();
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>& arTarget) throw();
};




class Inventory3DManager : public BSInputEventUser {
public:
    void HighlightPart(unsigned int auiIndex);
    __forceinline NiAVObject* GetLastModel() const throw() {
        uint32_t i = LoadedModelsA_iSize - 1;
        return LoadedModelsA_pBuffer[i].spModel;
    }

    uint8_t pad10[0x20];                                             // 0x10
    LoadedInventoryModel* LoadedModelsA_pBuffer;                                   // 0x30
    uint8_t pad38[8];                                                // 0x38
    uint32_t LoadedModelsA_iSize;                                                // 0x40
    uint8_t pad44[0x64];                                             // 0x44
    void* spLoadTask;                                                // 0xA8
    uint8_t padB0[0x84];                                             // 0xB0
    unsigned int uiHightlightedPart;                                 // 0x134
    bool bQueueShowItem;                                             // 0x138
};

// src: PC_PDB_2019 0x14128bc00
void Inventory3DManager::HighlightPart(unsigned int auiIndex) {
    uiHightlightedPart = auiIndex;
    if (!spLoadTask && LoadedModelsA_iSize != 0 && !bQueueShowItem) {
        VatsEffectControl::ClearTargets();
        VatsEffectControl::Enable(false, false);
        BSTSmartPointer<VatsEffectTarget> sptarget(
            new VatsEffectTarget(GetLastModel()));
        VatsEffectTarget* pTarget = sptarget.pPtr;
        if (!pTarget->bPartiallyLit) {
            pTarget->segmentFlagData.SetAllSegmentBoneNames(BSGeometrySegmentFlagData_SegmentBoneDisabledC);
        }
        pTarget->segmentFlagData.SetSegmentBoneName(
            (static_cast<uint32_t>(static_cast<uint8_t>(auiIndex)) << 16) | 0xff00,
            BSGeometrySegmentFlagData_SegmentBoneDefaultC);
        pTarget->bPartiallyLit = true;
        VatsEffectControl::AddTarget(sptarget);
    }
}
}   // namespace ns_Inventory3DManager_HighlightPart_uint

// @f4 0x14128bd60  game/interface/Inventory3DManager.cpp:1186
namespace ns_Inventory3DManager_HighlightPart_NiAVObject {
// src: PC_PDB_2019 0x14128bd60

class VatsEffectTarget;

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool zero);
    void Deallocate(void* pMemory, bool flag);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pState);

    friend class VatsEffectTarget;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class VatsEffectTarget
{
public:
    __declspec(nothrow) VatsEffectTarget(NiAVObject* pWeaponPart);
    ~VatsEffectTarget();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount() { return _InterlockedDecrement(&m_uiRefCount); }

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    static void operator delete(void* pMemory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(pMemory, false);
    }

private:
    volatile long m_uiRefCount;
    void* m_pUnk08;
    void* m_pUnk10;
    void* m_pUnk18;
    void* m_pUnk20;
    void* m_pUnk28;
    void* m_pUnk30;
    void* m_pUnk38;
    void* m_pUnk40;
    void* m_pUnk48;
    void* m_pUnk50;
    void* m_pUnk58;
    void* m_pUnk60;
    void* m_pUnk68;
    void* m_pUnk70;
    void* m_pUnk78;
    void* m_pUnk80;
    void* m_pUnk88;
    void* m_pUnk90;
    void* m_pUnk98;
    void* m_pUnkA0;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* pObject) : pPtr(pObject)
    {
        if (pPtr)
            pPtr->IncRefCount();
    }

    T* Get() const { return pPtr; }

    void Release()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRefCount() == 0)
            delete pObject;
    }

private:
    T* pPtr;
};

class VatsEffectControl
{
public:
    static void ClearTargets();
    static void Enable(bool abEnable, bool abReset);
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& spTarget);
};

class Inventory3DManager
{
public:
    void HighlightPart(NiAVObject* pWeaponPart);
};

void Inventory3DManager::HighlightPart(NiAVObject* pWeaponPart)
{
    VatsEffectControl::ClearTargets();
    VatsEffectControl::Enable(false, false);
    BSTSmartPointer<VatsEffectTarget> sptarget = new VatsEffectTarget(pWeaponPart);
    VatsEffectControl::AddTarget(sptarget);
    sptarget.Release();
}
}   // namespace ns_Inventory3DManager_HighlightPart_NiAVObject

// @f4 0x14128be30  game/interface/Inventory3DManager.cpp:1207
namespace ns_Inventory3DManager_StoreModelPosition {
class NiPoint3
{
public:
    float x;
    float y;
    float z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};



class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& rotation);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};


class NiTimeController;
class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint32_t m_uiRefCount;
    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
};

class TESForm;
class TESBoundObject;
struct LoadedInventoryModel
{
    TESForm* spItemBase;
    TESBoundObject* pModelObj;
    NiAVObject* spModel;
    uint8_t unk18[0x88];
};

struct LoadedInventoryModelArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool empty() const { return size <= 0; }
    LoadedInventoryModel& back() { return static_cast<LoadedInventoryModel*>(data)[size - 1]; }
    LoadedInventoryModel& operator[](uint32_t index) { return static_cast<LoadedInventoryModel*>(data)[index]; }
};

class Inventory3DManager : public BSInputEventUser
{
public:
    void StoreModelPosition();

    bool bUseBoundForScale : 1;
    bool bStartedZoomThisFrame : 1;
    bool bUseStoredModelPosition : 1;
    bool bRotating : 1;
    bool bModelPositionInScreenCoords : 1;
    bool bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    uint32_t unk24;
    uint64_t unk28;
    LoadedInventoryModelArray LoadedModelsA;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    NiQuaternion StoredRotation;
};

// src: PC_PDB_2019 0x14128be30
void Inventory3DManager::StoreModelPosition()
{
    if (!LoadedModelsA.empty())
    {
        bUseStoredModelPosition = true;
        LoadedInventoryModel& model = LoadedModelsA.back();
        StoredPostion = model.spModel->m_kLocal.m_Translate;
        StoredRotation.FromRotation(model.spModel->m_kLocal.m_Rotate);
    }
}
}   // namespace ns_Inventory3DManager_StoreModelPosition

// @f4 0x14128be80  game/interface/Inventory3DManager.cpp:1224
namespace ns_Inventory3DManager_StoreModelXRotation {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& back() { return ((T*)data)[size - 1]; }
    uint32_t GetSize() const { return size; }
};



__declspec(align(16)) class NiMatrix3
{
public:
    bool ToEulerAnglesZYX(float& arfZAngle, float& arfYAngle, float& arfXAngle) const;

    NiPoint4 m_pEntry[3];
};

class NiAVObject
{
public:
    char pad000[0x70];
    NiMatrix3 localRotate;              // 0x70 (local NiTransform)
};

class LoadedInventoryModel
{
public:
    char pad00[0x10];
    NiAVObject* spModel;      // 0x10
    char pad18[0xa0 - 0x18];
};

class Inventory3DManager
{
public:
    void StoreModelXRotation();

    char pad000[0x30];
    BSTArray<LoadedInventoryModel> LoadedModelsA;   // 0x30
    char pad48[0x60 - 0x48];
    NiMatrix3 InitialRotation;          // 0x60
    char pad90[0x120 - 0x90];
    float fStoredXRotation;             // 0x120
};

// src: PC_PDB_2019 0x14128be80
void Inventory3DManager::StoreModelXRotation()
{
    if (LoadedModelsA.GetSize() > 0)
    {
        NiMatrix3 rot = LoadedModelsA.back().spModel->localRotate;
        float fx, fz, fy;
        rot.ToEulerAnglesZYX(fx, fz, fy);
        float fxInitial, fyInitial, fzInitial;
        InitialRotation.ToEulerAnglesZYX(fxInitial, fyInitial, fzInitial);
        fStoredXRotation = fx - fxInitial;
    }
}
}   // namespace ns_Inventory3DManager_StoreModelXRotation

// @f4 0x14128c6e0  game/interface/Inventory3DManager.cpp:1194
namespace ns_Inventory3DManager_ClearModel {
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" void Interface3D_Renderer_Offscreen_Clear3D(void* self);
extern "C" void Interface3D_Renderer_Offscreen_ClearLights(void* self);

class TESObjectREFR;
struct Inventory3DManager {
    uint8_t unk00[0xb0];
    TESObjectREFR* pTempRef;
    uint8_t unk0b8[0x08];
    uint8_t unk0c0[0x7c];
    uint8_t AddedLightsToScene;
};

extern "C" void Inventory3DManager_ClearModel(Inventory3DManager* self)
{
    void* p3DRenderer = Interface3D_Renderer_GetByName(&self->unk0c0[0]);
    if (p3DRenderer != nullptr) {
        Interface3D_Renderer_Offscreen_Clear3D(p3DRenderer);
        Interface3D_Renderer_Offscreen_ClearLights(p3DRenderer);
        void* q = self->pTempRef;
        self->AddedLightsToScene = 0;
        if (q != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(q);
            typedef void (*Fn)(void*, int, bool);
            Fn fn = reinterpret_cast<Fn>(vtbl[0x440 / 8]);
            fn(q, 0, true);
        }
    }
}
}   // namespace ns_Inventory3DManager_ClearModel

// @f4 0x14128c750  game/interface/Inventory3DManager.cpp:1366
void BGSInventoryItem_ShareWith(BGSInventoryItem*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Inventory3DManager_QueueLoad3D(layout::Inventory3DManager* self, BGSInventoryItem* arItem, uint32_t auiItemExtraIndex, char* apItemBaseOverride)
{
    BGSInventoryItem_ShareWith(arItem, (reinterpret_cast<char*>(&self->QueuedDisplayItem)));
    self->uiItemExtraIndex = auiItemExtraIndex;
    if (apItemBaseOverride != 0) {
        self->pItemBase = reinterpret_cast<TESForm*>(apItemBaseOverride);
    } else {
        TESBoundObject* value2 = arItem->pObject;
        self->pItemBase = reinterpret_cast<TESForm*>(value2);
    }
    self->bQueueShowItem = true;
}

// @f4 0x14128c7d0  game/interface/Inventory3DManager.cpp:851
namespace ns_Inventory3DManager_GetBoundObj {
// src: PC_PDB_2019 0x14128c7d0
class BSStringT_char_1 {
 public:
  char* pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};


class TESBoundObject {
 public:
  virtual ~TESBoundObject();
};

struct TESDescription {
  void Get(BSStringT_char_1* apOut, TESForm* apParent);
};

class Inventory3DManager;

class MemoryManager {
 public:
  void Deallocate(void* apMem, bool abAligned);

 protected:
  static void UpdateInitState(char* apBuf, unsigned* apFence);
  friend class Inventory3DManager;
};

class BGSMenuDisplayObject {
 public:
  static BGSMenuDisplayObject* GetFormAsMenuDisplayObject(TESForm* apForm);
  virtual void vfunc0();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void vfunc5();
  virtual void vfunc6();
  virtual TESBoundObject* GetBoundObject();
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;


// Form subtype that carries a description and a linked bound object.
class TESFormWithDescription : public TESForm {
 public:
  void* fields_[(0xe8 - 0x20) / 8];
  TESDescription Description;
  void* more_[(0x188 - 0xe9) / 8];
  TESBoundObject* pLinkedObject;
};

class Inventory3DManager {
 public:
  TESBoundObject* GetBoundObj(TESForm* apItemBase) const;
};

TESBoundObject* Inventory3DManager::GetBoundObj(TESForm* apItemBase) const {
  unsigned etype = apItemBase->cFormType;
  if (etype == 0x19 || etype == 0x7b || etype == 0x15) {
    BGSMenuDisplayObject* pdispObj = BGSMenuDisplayObject::GetFormAsMenuDisplayObject(apItemBase);
    if (pdispObj)
      return pdispObj->GetBoundObject();
    return 0;
  }
  if (etype == 0x2b)
    return (TESBoundObject*)apItemBase;
  if (etype == 0x1e) {
    TESFormWithDescription* item = (TESFormWithDescription*)apItemBase;
    TESBoundObject* result = (TESBoundObject*)apItemBase;
    BSStringT_char_1 text = {0, 0, 0};
    item->Description.Get(&text, 0);
    char* data = text.pString;
    unsigned len = text.sLen == 0xFFFF ? (unsigned)strlen(data) : text.sLen;
    if (len == 0)
      result = item->pLinkedObject;
    if (data) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(data, false);
    }
    return result;
  }
  return (TESBoundObject*)apItemBase;
}
}   // namespace ns_Inventory3DManager_GetBoundObj

// @f4 0x14128daf0  game/interface/Inventory3DManager.cpp:1024
namespace ns_Inventory3DManager_UpdateItemTransition {
extern "C" void LoadedInventoryModel_Update(void* self);

struct Inventory3DManager {
    uint64_t unk00[6];
    void* LoadedModelsA_pBuffer;
    uint64_t unk38;
    uint32_t LoadedModelsA_iSize;
};

extern "C" void Inventory3DManager_UpdateItemTransition(Inventory3DManager* self)
{
    uint32_t uiindex = 0;
    if (self->LoadedModelsA_iSize > 0) {
        do {
            LoadedInventoryModel_Update(reinterpret_cast<uint8_t*>(self->LoadedModelsA_pBuffer) + (static_cast<uint64_t>(uiindex) * 0xA0));
            ++uiindex;
        } while (uiindex < self->LoadedModelsA_iSize);
    }
}
}   // namespace ns_Inventory3DManager_UpdateItemTransition

// @f4 0x14128e120  game/interface/Inventory3DManager.cpp:184
namespace ns_nsInventory3DManager_WorkshopMenuItemLoadTask_dtor {
class TESObjectREFR;
class NiAVObject;

namespace nsInventory3DManager {
    class WorkshopMenuItemLoadTask;
}

typedef nsInventory3DManager::WorkshopMenuItemLoadTask WorkshopLoadTask;

extern const void* const nsInventory3DManager_WorkshopMenuItemLoadTask_vftable_QueuedFile[];
extern const void* const nsInventory3DManager_WorkshopMenuItemLoadTask_vftable_BSResource[];

uint32_t* TESObjectREFR_GetHandle(TESObjectREFR* reference, uint32_t* handle);
void DeferredDeleter_Add_BSPointerHandle(const uint32_t* handle);
void nsInventory3DManager_NewInventoryMenuItemLoadTask_dtor(WorkshopLoadTask* task);

// src: RTTI (WorkshopMenuItemLoadTask) and the reference cleanup before base destruction.
void DestroyWorkshopMenuItemLoadTask(WorkshopLoadTask* task)
{
    unsigned char* storage = reinterpret_cast<unsigned char*>(task);
    *reinterpret_cast<const void* const**>(storage) = nsInventory3DManager_WorkshopMenuItemLoadTask_vftable_QueuedFile;
    *reinterpret_cast<const void* const**>(storage + 0x60) = nsInventory3DManager_WorkshopMenuItemLoadTask_vftable_BSResource;
    TESObjectREFR*& preview = *reinterpret_cast<TESObjectREFR**>(storage + 0xe0);

    if (preview) {
        ((::TESObjectREFR *)preview)->Set3D(nullptr, true);

        uint32_t handle;
        DeferredDeleter_Add_BSPointerHandle(TESObjectREFR_GetHandle(preview, &handle));
    }
    nsInventory3DManager_NewInventoryMenuItemLoadTask_dtor(task);
}
}   // namespace ns_nsInventory3DManager_WorkshopMenuItemLoadTask_dtor

// @f4 0x14128e4a0  game/interface/Inventory3DManager.cpp:1647
void BSTScatterTableBase_ForEachImpl_lambda_08ce4627(char*, uint64_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_QueueMaterialSwap(uint64_t self, char* apSwap)
{
    uint64_t l30;
    l30 = self;
    BSTScatterTableBase_ForEachImpl_lambda_08ce4627((apSwap + 0x28), &l30);
}

// @f4 0x14128ec60  game/interface/Inventory3DManager.cpp:139
namespace ns_Inventory3DManager_lambda_e8e2c18f_operator_call {
// Inventory3DManager_lambda_e8e2c18f_operator_call: 317 bytes.
// Real name (PC_PDB_2019): <lambda_e8e2c18fc34949482e59d0caae4d60e5>::operator()
// Original source file: Game/Interface/Inventory3DManager.cpp
// Tag it: // src: PC_PDB_2019 0x14128ec60
// Read it with `python3 f4check.py --disasm 0x14128ec60` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

struct NiRTTI {
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

extern const NiRTTI NiBillboardNode_ms_RTTI;

class NiNode;
class NiSwitchNode;
class NiFadeNode;
class NiGeometry;
class NiParticleSystem;
class NiParticles;
class NiLight;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() = 0;

    volatile long m_uiRefCount;
    unsigned int m_padding;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const = 0;
    virtual const NiNode* IsNode() const = 0;
    virtual NiNode* IsNode() = 0;
    virtual const NiSwitchNode* IsSwitchNode() const = 0;
    virtual NiSwitchNode* IsSwitchNode() = 0;
    virtual const NiFadeNode* IsFadeNode() const = 0;
    virtual NiFadeNode* IsFadeNode() = 0;
    virtual const BSFadeNode* IsBSFadeNode() const = 0;
    virtual BSFadeNode* IsBSFadeNode() = 0;
    virtual const BSTriShape* IsBSTriShape() const = 0;
    virtual BSTriShape* IsBSTriShape() = 0;
    virtual const BSLightingShaderProperty* IsLightingShaderProperty() const = 0;
    virtual BSLightingShaderProperty* IsLightingShaderProperty() = 0;
    virtual const NiGeometry* IsGeometry() const = 0;
    virtual NiGeometry* IsGeometry() = 0;
    virtual NiParticles* IsParticlesGeom() = 0;
    virtual NiParticleSystem* IsParticleSystem() = 0;
    virtual BSLines* IsLinesGeom() = 0;
    virtual NiLight* IsLight() = 0;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};




class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

const char* BSstristr(const char* apString1, const char* apString2);

enum BSVisitControl {
    Continue = 0,
    Stop = 1,
    SkipChildren = 2
};

struct CalcWorldBoundVisitor;
BSVisitControl Inventory3DManager_lambda_e8e2c18f_operator_call(CalcWorldBoundVisitor* visitor, NiAVObject* apObj);

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
public:
    Key key;
    Value value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    void* pHeap;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key, class Value, template <class, class> class Storage,
          class HashPolicy, class Allocator, unsigned int BucketCount>
struct BSTScatterTableTraits {
public:
    typedef Key key_type;
    typedef Value value_type;
    typedef Storage<Key, Value> storage_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value> {
public:
    BSTScatterTableEntry* pNext;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::storage_type storage_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {
    };

    template <class PreviousValueHandler>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue,
               const key_type& aKey, const value_type& aValue,
               PreviousValueHandler& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
struct BSTScatterTableBase
    : public BSTScatterTableKernel<Traits>,
      public BSTScatterTableScrapAllocator<typename Traits::entry_type> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::storage_type storage_type;
    typedef typename Traits::entry_type entry_type;

    entry_type* pTable;

private:
    friend BSVisitControl Inventory3DManager_lambda_e8e2c18f_operator_call(CalcWorldBoundVisitor* visitor, NiAVObject* apObj);
    void Rehash();
};

typedef NiPointer<NiAVObject> InventoryKey;
typedef NiNode* InventoryValue;
typedef BSTScatterTableDefaultHashPolicy<InventoryKey> InventoryHashPolicy;
typedef BSTScatterTableEntry<InventoryKey, InventoryValue, BSTScatterTableDefaultKVStorage> InventoryEntry;
typedef BSTScatterTableScrapAllocator<InventoryEntry> InventoryAllocator;
typedef BSTScatterTableTraits<InventoryKey, InventoryValue, BSTScatterTableDefaultKVStorage,
                              InventoryHashPolicy, InventoryAllocator, 8> InventoryTraits;
typedef BSTScatterTableKernel<InventoryTraits> InventoryTableKernel;
typedef BSTScatterTableBase<InventoryTraits> InventoryTable;
typedef InventoryTableKernel::NoOpPreviousValueFunctor InventoryPreviousValueHandler;

struct InventoryTableCapture {
    void* m_context;
    InventoryTable m_table;
};

struct CalcWorldBoundVisitor {
    InventoryTableCapture* objsToIgnore;
};

// src: PC_PDB_2019 0x14128ec60
BSVisitControl Inventory3DManager_lambda_e8e2c18f_operator_call(CalcWorldBoundVisitor* visitor, NiAVObject* apObj)
{
    if (!apObj->IsLight() && !apObj->IsParticleSystem()) {
        const NiRTTI* rtti = apObj->GetRTTI();
        while (rtti) {
            if (rtti == &NiBillboardNode_ms_RTTI)
                goto addToTable;
            rtti = rtti->m_pkBaseRTTI;
        }
        if (!BSstristr(apObj->m_kName.QString(), "TritiumDot") &&
            !BSstristr(apObj->m_kName.QString(), "ScreenGlowEffect"))
            return Continue;
    }

addToTable:
    NiNode* parent = apObj->m_pkParent;
    NiPointer<NiAVObject> key;
    key.m_pObject = apObj;
    _InterlockedIncrement(&apObj->m_uiRefCount);
    InventoryTable* table = &visitor->objsToIgnore->m_table;
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(apObj), 0);
    const unsigned int hash = crc;
    BSTScatterTableKernel<InventoryTraits>::NoOpPreviousValueFunctor handler;
    while (!table->SetAt(table->pTable, hash, key, parent, handler))
        table->Rehash();
    if (_InterlockedDecrement(&apObj->m_uiRefCount) == 0)
        apObj->DeleteThis();
    return Continue;
}
}   // namespace ns_Inventory3DManager_lambda_e8e2c18f_operator_call

// @f4 0x14128edb0  game/interface/Inventory3DManager.cpp:153
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t Inventory3DManager_lambda_fd0cb865_operator_call(void* self, layout::NiPointer_NiAVObject* arspObj, char* apParent)
{
    NiAVObject* v2 = arspObj->m_pObject;
    reinterpret_cast<NiNode*>(apParent)->DetachChild(reinterpret_cast<NiAVObject*>(v2));
    return 1;
}

// @f4 0x14128ede0  game/interface/Inventory3DManager.cpp:156
struct ApplyArgument;

// Object receiving the argument through virtual slot 61.
class ApplyTarget
{
public:
    virtual void Unk00();
    virtual void Unk01();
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
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void DetachChild(ApplyArgument* argument);
};

// Visitor that applies its stored argument to every target.
struct ApplyVisitor
{
    ApplyArgument* argument;

    int Inventory3DManager_lambda_fd0cb865_helper_func_cdecl(ApplyTarget* target);
};

// Applies the argument to the target and continues the visit.
int ApplyVisitor::Inventory3DManager_lambda_fd0cb865_helper_func_cdecl(ApplyTarget* target)
{
    target->DetachChild(argument);
    return 1;
}

// @f4 0x14128ee20  game/interface/Inventory3DManager.cpp:164
namespace ns_Inventory3DManager_lambda_97904d57_operator_call {
struct NiNode
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(void* value, bool flag);
};

int Inventory3DManager_lambda_97904d57_operator_call(void* context, void* const& arspObj, NiNode* apParent)
{
    apParent->AttachChild(arspObj, true);
    return BSContainer::Continue;
}
}   // namespace ns_Inventory3DManager_lambda_97904d57_operator_call

// @f4 0x14128ee50  game/interface/Inventory3DManager.cpp:167
namespace ns_Inventory3DManager_lambda_97904d57_helper_func_cdecl {
struct NiNode
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(uint64_t value, bool flag);
};

int Inventory3DManager_lambda_97904d57_helper_func_cdecl(const uint64_t& arspObj, NiNode* apParent)
{
    apParent->AttachChild(arspObj, true);
    return BSContainer::Continue;
}
}   // namespace ns_Inventory3DManager_lambda_97904d57_helper_func_cdecl

// @f4 0x14128f020  game/interface/Inventory3DManager.cpp:604
namespace ns_Inventory3DManager_lambda_c6c95ac0_operator_call {


struct NiAVObject;

// A scene-graph object: reference count at 0x08, name at 0x10, parent node at 0x28.  // src: PDB 1.10.155
struct NiAVObject {
    void** m_pVtbl;                    // 0x00  ReleaseRef, DeleteThis, ...
    volatile long m_uiRefCount;        // 0x08
    int m_iPad0C;                      // 0x0C
    BSFixedString m_kName;             // 0x10
    NiTimeController* m_pkControllers; // 0x18
    NiExtraDataContainer* pExtra;                      // 0x20
    NiNode* m_pkParent;                // 0x28
};


// A map from scene-graph objects to their parent node.  // src: PDB 1.10.155
struct SceneGraphMap {
    unsigned int m_uiUnused00;         // 0x00
    unsigned int m_uiSize;             // 0x04
    unsigned int m_uiFree;             // 0x08
    unsigned int m_uiLastFree;         // 0x0C
    ScatterTableEntry* m_pkTerminator; // 0x10
    void* m_pScrapAllocator;           // 0x18
    ScatterTableEntry* m_pkTable;      // 0x20
};

// The traversal state a visitor points at: a flag, then the map it fills.  // src: reasoned
struct SceneGraphCollector {
    bool m_bFlag;         // 0x00
    char m_pad01[7];      // 0x01
    SceneGraphMap m_kMap; // 0x08
};

// The visitor handed to the scene-graph walk.  // src: reasoned
struct SceneGraphVisitor {
    SceneGraphCollector* objsToIgnore; // 0x00
};


// src: PDB 1.10.155
template <class T>
struct NiPointer {
    T* m_pObject; // 0x00
};

extern unsigned char NiBillboardNode_ms_RTTI[]; // NiBillboardNode::ms_RTTI

extern const char* BSFixedString_QString(BSFixedString* apString);                      // BSFixedString::QString
extern const char* BSstristr_BGSModelMaterialSwap(const char* apString, const char* apSubstring); // BSstristr
extern void BSCRC32_GenerateCRC_uint64(unsigned int* apuiCRC, __int64 ullData, __int64 ullCRC); // BSCRC32::GenerateCRC
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager(SceneGraphMap* apMap, ScatterTableEntry* apTable, unsigned int auiHash,
    NiPointer<NiAVObject>* apKey, NiNode** apValue,
    NoOpPreviousValueFunctor* apFunctor); // SetAt
extern void BSTScatterTableBase_Rehash_NiAVObject_NiNode(SceneGraphMap* apMap); // Rehash

// Records one walked scene-graph object in the map, under the names that mark it as a display glow.
__int64 __fastcall Inventory3DManager_lambda_c6c95ac0_operator_call(SceneGraphVisitor* apVisitor, NiAVObject* apObject)
{
    unsigned int aiCRC;
    char cPrevious;
    NiNode* aValue;
    NiPointer<NiAVObject> aKey;

    if ((void *)((::NiAVObject *)apObject)->IsLight() == nullptr
        && (void *)((::NiAVObject *)apObject)->IsParticleSystem() == nullptr) {
        const NiRTTI* pRTTI =
            (const NiRTTI *)((::NiAVObject *)apObject)->GetRTTI();
        for (; pRTTI != nullptr; pRTTI = pRTTI->m_pkBaseRTTI) {
            if (pRTTI == (const NiRTTI*)NiBillboardNode_ms_RTTI)
                goto add_entry;
        }
        if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(&apObject->m_kName), "TritiumDot") == nullptr
            && BSstristr_BGSModelMaterialSwap(BSFixedString_QString(&apObject->m_kName), "ScreenGlowEffect") == nullptr)
            return BSVisit::Continue;
    }

add_entry:
    aKey.m_pObject = apObject;
    aValue = apObject->m_pkParent;
    _InterlockedIncrement(&apObject->m_uiRefCount);

    SceneGraphMap* pMap = &apVisitor->objsToIgnore->m_kMap;
    BSCRC32_GenerateCRC_uint64(&aiCRC, (__int64)apObject, 0);
    unsigned int uiHash = aiCRC;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager(pMap, pMap->m_pkTable, uiHash, &aKey, &aValue,
        (NoOpPreviousValueFunctor*)&cPrevious))
        BSTScatterTableBase_Rehash_NiAVObject_NiNode(pMap);

    if (_InterlockedDecrement(&apObject->m_uiRefCount) == 0)
        ((void (__fastcall*)(NiAVObject*))(*(void***)apObject)[0x08 / 8])(apObject);

    return BSVisit::Continue;
}
}   // namespace ns_Inventory3DManager_lambda_c6c95ac0_operator_call

// @f4 0x14128f170  game/interface/Inventory3DManager.cpp:615
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t Inventory3DManager_lambda_e25afece_operator_call(void* self, layout::NiPointer_NiAVObject* arspObj, char* apParent)
{
    NiAVObject* v2 = arspObj->m_pObject;
    reinterpret_cast<NiNode*>(apParent)->DetachChild(reinterpret_cast<NiAVObject*>(v2));
    return 1;
}

// @f4 0x14128f1a0  game/interface/Inventory3DManager.cpp:618
namespace ns_Inventory3DManager_lambda_e25afece_helper_func_cdecl {
struct NiNode
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void unknown1e0();
    virtual void DetachChild(void* value);
};

int Inventory3DManager_lambda_e25afece_helper_func_cdecl(void* const& arspObj, NiNode* apParent)
{
    apParent->DetachChild(arspObj);
    return BSContainer::Continue;
}
}   // namespace ns_Inventory3DManager_lambda_e25afece_helper_func_cdecl

// @f4 0x14128f7f0  game/interface/Inventory3DManager.cpp:673
namespace ns_Inventory3DManager_lambda_91954997_operator_call {
struct NiNode
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(void* value, bool flag);
};

int Inventory3DManager_lambda_91954997_operator_call(void* context, void* const& arspObj, NiNode* apParent)
{
    apParent->AttachChild(arspObj, true);
    return BSContainer::Continue;
}
}   // namespace ns_Inventory3DManager_lambda_91954997_operator_call

// @f4 0x14128f820  game/interface/Inventory3DManager.cpp:676
namespace ns_Inventory3DManager_lambda_91954997_helper_func_cdecl {
struct NiNode
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(uint64_t value, bool flag);
};

int Inventory3DManager_lambda_91954997_helper_func_cdecl(const uint64_t& arspObj, NiNode* apParent)
{
    apParent->AttachChild(arspObj, true);
    return BSContainer::Continue;
}
}   // namespace ns_Inventory3DManager_lambda_91954997_helper_func_cdecl

// @f4 0x14128fb60  game/interface/Inventory3DManager.cpp:1425
namespace ns_Inventory3DManager_lambda_130e467d_operator_call {
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" uint8_t Inventory3DManager_AllRenderingDisabled;

struct Inventory3DManager {
    uint8_t unk00[0xc0];
    uint8_t unkC0[0x3c];
    uint32_t DisableRendererUsers_uiSize;
    uint32_t DisableRendererUsers_uiFree;
};

extern "C" int Inventory3DManager_lambda_130e467d_operator_call(void* self, Inventory3DManager* apManager)
{
    void* result = Interface3D_Renderer_GetByName(&apManager->unkC0);
    if (result != nullptr) {
        uint8_t cl;
        if (Inventory3DManager_AllRenderingDisabled != 0 || apManager->DisableRendererUsers_uiSize - apManager->DisableRendererUsers_uiFree != 0) {
            cl = 0;
        } else {
            cl = 1;
        }
        *(reinterpret_cast<uint8_t*>(result) + 0x4d) = cl;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Inventory3DManager_lambda_130e467d_operator_call

// @f4 0x14128fbc0  game/interface/Inventory3DManager.cpp:1428
namespace ns_Inventory3DManager_lambda_130e467d_helper_func_cdecl {
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" uint8_t Inventory3DManager_AllRenderingDisabled;

struct Inventory3DManager {
    uint8_t unk00[0xc0];
    uint8_t unkC0[0x3c];
    uint32_t DisableRendererUsers_uiSize;
    uint32_t DisableRendererUsers_uiFree;
};

extern "C" int Inventory3DManager_lambda_130e467d_helper_func_cdecl(Inventory3DManager* apManager)
{
    uint8_t* result = static_cast<uint8_t*>(Interface3D_Renderer_GetByName(&apManager->unkC0));
    if (result != nullptr) {
        uint8_t flag;
        if (Inventory3DManager_AllRenderingDisabled != 0 || apManager->DisableRendererUsers_uiSize - apManager->DisableRendererUsers_uiFree != 0) {
            flag = 0;
        } else {
            flag = 1;
        }
        result[0x4d] = flag;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Inventory3DManager_lambda_130e467d_helper_func_cdecl

// @f4 0x14128fc50  game/interface/Inventory3DManager.cpp:1605
namespace ns_Inventory3DManager_lambda_69226b11_operator_call {
// src: PC_PDB_2019 0x14128fc50 (a lambda's operator())
// Queues the first-person model of a form: folds the FNV-1a hash of the form's model name into the queued file's
// checksum, then requests "<model>_1.nif" (falling back to the third-person model) and adds the handle to the queue.

extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* manager, int32_t* state);              // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);  // MemoryManager::Deallocate

inline void MemoryManagerFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// std::string as laid out by VC++ 2012, released through the game's memory manager.
struct std_basic_string_char {
    union {
        char buffer[16];
        char* pointer;
    };
    size_t _Mysize;      // 10
    size_t _Myres;  // 18

    std_basic_string_char() {
        _Myres = 15;
        _Mysize = 0;
        buffer[0] = 0;
    }

    void Release() {
        if (_Myres >= 16) {
            MemoryManagerFree(pointer);
        }
    }

    const char* Data() const { return _Myres >= 16 ? pointer : buffer; }
};

std_basic_string_char* std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(std_basic_string_char* text, const char* value, size_t length);  // basic_string::assign

BSFixedString* BSFixedString_ctor(BSFixedString* text);  // BSFixedString::BSFixedString
void BSFixedString_dtor(BSFixedString* text);            // BSFixedString::~BSFixedString

struct TESModel;

struct TESModelVtbl {
    void* unknownSlots[7];
    const char* (*GetModel)(TESModel* model);  // 38
};

// Constructed and destroyed explicitly through the game's TESModel constructor and destructor.
struct TESModel {
    TESModelVtbl* vtable;      // 00
    uint8_t unknown08[0x28];
};

void TESModel_ctor(TESModel* model);                    // TESModel::TESModel
void TESModel_dtor(TESModel* model);                    // TESModel::~TESModel
void TESModel_SetModel(TESModel* model, const char* name);  // TESModel::SetModel

class TESFullName {
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual const char* GetFullName();  // 40
};

class TESForm {
public:
    uint8_t unknown00[0x20];
    TESFullName modelSource;  // 20
    uint8_t unknown28[0x20];
    TESModel model;              // 48
};

struct ModelHandle {
    void* pEntry;
};

struct ArgsType {
    uint8_t unknown00[0x8];
    uint8_t flags;  // 08
};

class QueuedModelFile {
public:
    uint8_t unknown00[0xb8];
    uint64_t nameChecksum;  // b8
};

int TESModelDB_Request(TESModel* model, ModelHandle& handle, QueuedModelFile* file, const ArgsType& args);  // TESModelDB::Request
void BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_1_Add(QueuedModelFile* collection, ModelHandle& handle, bool queued, BSFixedString& name);       // BSQueuedResourceCollection::Add
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);                                        // FormatTextBuffer
char* BSstristr_TESDataHandler(char* text, const char* search);                                                         // BSstristr

inline uint64_t HashModelName(const char* text, size_t length) {
    uint64_t hash = 0xcbf29ce484222325ull;
    for (size_t index = 0; index < length; ++index) {
        hash = (hash ^ static_cast<uint8_t>(text[index])) * 0x100000001b3ull;
    }
    return hash;
}

struct QueueFirstPersonModel {
    QueuedModelFile* file;       // 00
    void* unused08;              // 08
    ArgsType* args;      // 10
    ModelHandle* handle;         // 18

    int Inventory3DManager_lambda_69226b11_operator_call(TESForm* form);
};

int QueueFirstPersonModel::Inventory3DManager_lambda_69226b11_operator_call(TESForm* arMod) {
    {
        const char* name = arMod->modelSource.GetFullName();
        std_basic_string_char modelName;
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&modelName, name, *name == 0 ? 0 : strlen(name));
        uint64_t hash = HashModelName(modelName.Data(), modelName._Mysize);
        file->nameChecksum += (hash >> 32) ^ hash;
        modelName.Release();
    }

    TESModel firstPersonModModel;
    TESModel_ctor(&firstPersonModModel);
    char cmodelName[0x106];
    BSsprintf_char_uint64(cmodelName, sizeof(cmodelName), "%s", arMod->model.vtable->GetModel(&arMod->model));
    char* pext = BSstristr_TESDataHandler(cmodelName, ".nif");
    if (pext) {
        *pext = 0;
        strcat_s(cmodelName, sizeof(cmodelName), "_1.nif");
    }
    TESModel_SetModel(&firstPersonModModel, cmodelName);
    args->flags &= ~4;
    int ec = TESModelDB_Request(&firstPersonModModel, *handle, file, *args);
    if (ec != 0 && ec != 6) {
        args->flags |= 4;
        ec = TESModelDB_Request(&arMod->model, *handle, file, *args);
    }
    if (ec == 0 || ec == 6) {
        ModelHandle& queuedHandle = *handle;
        BSFixedString emptyName;
        BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_1_Add(file, queuedHandle, ec == 6, *BSFixedString_ctor(&emptyName));
        BSFixedString_dtor(&emptyName);
    }
    TESModel_dtor(&firstPersonModModel);
    return BSContainer::Continue;
}
}   // namespace ns_Inventory3DManager_lambda_69226b11_operator_call

// @f4 0x14128fe70  game/interface/Inventory3DManager.cpp:1648
void BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t Inventory3DManager_lambda_08ce4627_operator_call(char* self, void* p1, void* arSwap)
{
    char* v1 = *reinterpret_cast<char**>(self);
    BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile((v1 + 0xB8), arSwap);
    return 1;
}

// @f4 0x14128feb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Inventory3DManager_lambda_5e612388_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Inventory3DManager_lambda_5e612388_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_Inventory3DManager_lambda_5e612388_operator_call

// @f4 0x14128ff30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Inventory3DManager_lambda_713cfb1c_operator_call {
struct lambda_713cfb1c { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool Inventory3DManager_lambda_713cfb1c_operator_call(lambda_713cfb1c* apValue, layout::BSResource_RHandleType_Entry_NiTexture* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_Inventory3DManager_lambda_713cfb1c_operator_call

// @f4 0x14128ffb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Inventory3DManager_lambda_fc345401_operator_call {
struct lambda_fc345401 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool Inventory3DManager_lambda_fc345401_operator_call(lambda_fc345401* apValue, layout::BSResource_RHandleType_Entry_BSShaderData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_Inventory3DManager_lambda_fc345401_operator_call

// @f4 0x141290030  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Inventory3DManager_lambda_ece5f08e_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool Inventory3DManager_lambda_ece5f08e_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_Inventory3DManager_lambda_ece5f08e_operator_call

// @f4 0x1412900b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Inventory3DManager_lambda_3fbd210b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool Inventory3DManager_lambda_3fbd210b_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_Inventory3DManager_lambda_3fbd210b_operator_call

// @f4 0x141290120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Inventory3DManager_lambda_b440dda1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Inventory3DManager_lambda_b440dda1_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Inventory3DManager_lambda_b440dda1_operator_call

// @f4 0x141290170  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Inventory3DManager_lambda_b440dda1_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1412901d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Inventory3DManager_lambda_31a88824_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool Inventory3DManager_lambda_31a88824_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_Inventory3DManager_lambda_31a88824_operator_call

// @f4 0x1412901f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Inventory3DManager_lambda_31a88824_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* owner, void* entry);

bool Inventory3DManager_lambda_31a88824_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_Inventory3DManager_lambda_31a88824_helper_func_cdecl

// @f4 0x141290220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Inventory3DManager_lambda_da656769_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool Inventory3DManager_lambda_da656769_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_Inventory3DManager_lambda_da656769_operator_call

// @f4 0x141290240  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Inventory3DManager_lambda_da656769_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* owner, void* entry);

bool Inventory3DManager_lambda_da656769_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_Inventory3DManager_lambda_da656769_helper_func_cdecl

// @f4 0x141290290  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Inventory3DManager_lambda_6f19b897_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Inventory3DManager_lambda_6f19b897_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Inventory3DManager_lambda_6f19b897_operator_call

// @f4 0x1412902b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Inventory3DManager_lambda_6f19b897_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool Inventory3DManager_lambda_6f19b897_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Inventory3DManager_lambda_6f19b897_helper_func_cdecl

// @f4 0x141290300  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Inventory3DManager_lambda_c0b9a224_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Inventory3DManager_lambda_c0b9a224_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Inventory3DManager_lambda_c0b9a224_operator_call

// @f4 0x141290350  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Inventory3DManager_lambda_c0b9a224_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x141290520  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_Inventory3DManager_lambda_4a3d8279_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct BGSMod_Attachment_Mod
{
    char unknown000[0x10];
    uint32_t iFormFlags;

    bool IsFlag7() const { return (iFormFlags >> 7) & 1; }
};

BGSMod_Attachment_Mod* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct BGSMod_ObjectIndexData
{
    uint32_t uiObjectID;
    bool ucIndex;
    uint8_t ucRank;
    uint8_t bDisabled;
};

struct Target;

int32_t Inventory3DManager_lambda_925c7cc0_operator_call(Target* target, BGSMod_Attachment_Mod* form, bool option);

struct VisitContext
{
    bool* abIgnoreCollections;
    Target* arFunctor;

    int32_t Visit(BGSMod_Attachment_Mod* form, const BGSMod_ObjectIndexData* entry)
    {
        int32_t result = 1;
        if (!entry->bDisabled && (!*abIgnoreCollections || !form->IsFlag7()))
            result = Inventory3DManager_lambda_925c7cc0_operator_call(arFunctor, form, entry->ucIndex);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* arFunctor;

    int32_t Inventory3DManager_lambda_4a3d8279_operator_call(const BGSMod_ObjectIndexData* entry);
};

int32_t EntryVisitor::Inventory3DManager_lambda_4a3d8279_operator_call(const BGSMod_ObjectIndexData* arData)
{
    int32_t result = 1;
    BGSMod_Attachment_Mod* form = BGSObjectInstanceExtra_GetModFromID(arData->uiObjectID);
    if (form)
        result = arFunctor->Visit(form, arData);
    return result;
}
}   // namespace ns_Inventory3DManager_lambda_4a3d8279_operator_call

// @f4 0x1412905a0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_Inventory3DManager_lambda_1eff7c84_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct BGSMod_Attachment_Mod
{
    char unknown000[0x10];
    uint32_t iFormFlags;

    bool IsFlag7() const { return (iFormFlags >> 7) & 1; }
};

BGSMod_Attachment_Mod* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct BGSMod_ObjectIndexData
{
    uint32_t uiObjectID;
    bool ucIndex;
    uint8_t ucRank;
    uint8_t bDisabled;
};

struct Target;

int32_t Inventory3DManager_lambda_69226b11_operator_call(Target* target, BGSMod_Attachment_Mod* form, bool option);

struct VisitContext
{
    bool* abIgnoreCollections;
    Target* arFunctor;

    int32_t Visit(BGSMod_Attachment_Mod* form, const BGSMod_ObjectIndexData* entry)
    {
        int32_t result = 1;
        if (!entry->bDisabled && (!*abIgnoreCollections || !form->IsFlag7()))
            result = Inventory3DManager_lambda_69226b11_operator_call(arFunctor, form, entry->ucIndex);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* arFunctor;

    int32_t Inventory3DManager_lambda_1eff7c84_operator_call(const BGSMod_ObjectIndexData* entry);
};

int32_t EntryVisitor::Inventory3DManager_lambda_1eff7c84_operator_call(const BGSMod_ObjectIndexData* arData)
{
    int32_t eres = BSContainer::Continue;
    BGSMod_Attachment_Mod* pmod = BGSObjectInstanceExtra_GetModFromID(arData->uiObjectID);
    if (pmod)
        eres = arFunctor->Visit(pmod, arData);
    return eres;
}
}   // namespace ns_Inventory3DManager_lambda_1eff7c84_operator_call

// @f4 0x141290610  bsmenu/bstinterpolator.h:139
namespace ns_GetCurrentRotationPositionFunctor_RotationPositionInfo_operator_call {
// src: PC_PDB_2019 0x141290610
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
};


struct RotationPositionInfo
{
    NiPoint3 kPosition;
    NiQuaternion kRotation;
};

template <class T> class GetCurrentRotationPositionFunctor
{
public:
    template <class U> void operator()(U& afCurrent, U afStart, U afFinish, float afPercent) const
    {
        afCurrent.kRotation.Slerp(afPercent, afStart.kRotation, afFinish.kRotation);
        afCurrent.kPosition = afStart.kPosition + (afFinish.kPosition - afStart.kPosition) * afPercent;
    }
};

template void GetCurrentRotationPositionFunctor<RotationPositionInfo>::operator()<RotationPositionInfo>(RotationPositionInfo&, RotationPositionInfo, RotationPositionInfo, float) const;
}   // namespace ns_GetCurrentRotationPositionFunctor_RotationPositionInfo_operator_call

// @f4 0x141290d10  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_Inventory3DManager: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_Inventory3DManager(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x141290d30  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_Inventory3DManager_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_Inventory3DManager_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_Inventory3DManager_BSIntToType

// @f4 0x141290d50  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_Inventory3DManager {
struct BSTScatterTableEntry
{
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    BSTScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* pprev = 0;
            do {
                if (pentry->Item == *arKey) {
                    removed = true;
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    if (pfree == table->sentinel) {
                        if (pprev)
                            pprev->pNext = table->sentinel;
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->free;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_Inventory3DManager

// @f4 0x141290e10  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSTSetKeyValuePolicy {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
    const char* pData;
};

struct BSTScatterTableEntry
{
    BSFixedString Item;
    BSTScatterTableEntry* pNext;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    BSTScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const BSFixedString* arKey)
{
    bool bresult = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* previous = 0;
            do {
                if (pentry->Item == *arKey) {
                    bresult = true;
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    if (pfree == table->sentinel) {
                        if (previous)
                            previous->pNext = table->sentinel;
                        pentry->pNext = 0;
                        pentry->Item.~BSFixedString();
                    } else {
                        pentry->pNext = 0;
                        pentry->Item.~BSFixedString();
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->free;
                } else {
                    previous = pentry;
                    pentry = pentry->pNext;
                }
            } while (!bresult && pentry != table->sentinel);
        }
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x141290f00  bscore/BSTArray.inl:1422
namespace ns_BSTArray_ConstructItems_LoadedInventoryModel {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}



struct NiAVObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;     // 0x08
};

struct BSTArray_LoadedInventoryModel
{
    LoadedInventoryModel* pBuffer;
};

struct NiPointer_NiAVObject
{
    NiAVObject* m_pObject;
};

void LoadedInventoryModel_ctor(LoadedInventoryModel* elem, void* a, void* b, NiPointer_NiAVObject* ref, float f, void* c, void* d);

void BSTArray_ConstructItems_LoadedInventoryModel(BSTArray_LoadedInventoryModel* self, uint32_t aiStartIndex, uint32_t aiCount, void* aP0, void* aP1, NiPointer_NiAVObject* aP2, float aP3, void* aP4, void* aP5)
{
    LoadedInventoryModel* ploc = &self->pBuffer[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (ploc)
            LoadedInventoryModel_ctor(ploc, aP0, aP1, aP2, aP3, aP4, aP5);
        ++ploc;
    }
    NiAVObject* p = aP2->m_pObject;
    if (p)
    {
        if (AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
}
}   // namespace ns_BSTArray_ConstructItems_LoadedInventoryModel

// @f4 0x141290ff0  bscore/bstarrayalg.h:197
namespace ns_Find_LoadedInventoryModel {

class TESFileArray;
class TESBoundObject {
public:
    void* formComponent;
    TESFileArray* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;

    bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};

class TESForm;
class NiNode;
class NiCamera;
struct LoadedInventoryModel {
    TESForm* spItemBase;
    TESBoundObject* pModelObj;
    unsigned char modelAndInterpolation[120];
    NiNode* pLightOffsetNode;
    unsigned __int64 ItemHash;
    NiCamera* pRenderCamera;
};

namespace {
class ModelSearchFunctor {
public:
    unsigned __int64 ItemHash;

    bool operator()(const LoadedInventoryModel& model, TESBoundObject* item) const {
        if (item->cFormType == 0x2b || item->cFormType == 0x1d ||
            (item->cFormType == 0x24 && item->TestFlag(14)) ||
            item->cFormType == 0x2c)
            return model.ItemHash == ItemHash;
        return model.pModelObj == item;
    }
};
}

template<class T, class Functor, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>&, const Value&, unsigned, const Functor&);

// src: PC_PDB_2019 0x141290ff0
template<>
unsigned Find<LoadedInventoryModel, ModelSearchFunctor, BSTArrayHeapAllocator, TESBoundObject*>(
    const BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>& arArray, TESBoundObject* const& arValue,
    unsigned aiStartIndex, const ModelSearchFunctor& arFunctor) {
    unsigned found = -1;
    unsigned isize = arArray.size;
    for (unsigned i = aiStartIndex; i < isize && found == -1; ++i) {
        if (arFunctor(static_cast<const LoadedInventoryModel*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace ns_Find_LoadedInventoryModel

// @f4 0x1412910b0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_Inventory3DManager {
void BSTScatterTableBase_ForEachImpl_Inventory3DManager(void* self, void** value);

void BSTSetBase_ForEach_Inventory3DManager(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_Inventory3DManager((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_Inventory3DManager

// @f4 0x141291110  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_69226b11 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_1eff7c84(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_69226b11(void* object, void* arFunctor, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = arFunctor;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_1eff7c84(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_69226b11

// @f4 0x141291140  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_925c7cc0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_4a3d8279(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_925c7cc0(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_4a3d8279(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_925c7cc0

// @f4 0x141291170  game/interface/InventoryUserUIInterface.h:95
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_f1effe48 {

// One inventory item: the object and its list of stacks.
class TESBoundObject;
class BGSInventoryItem {
public:
    // One stack of the item: a count and the stack's extra data.
    class Stack {
    public:
        virtual ~Stack();

        uint32_t uiRefCount;     // 08
        Stack* spNextStack;       // 10
        ExtraDataList* spExtra;   // 18
        uint32_t uiCount;       // 20
        uint16_t usFlags;        // 24
    };

    TESBoundObject* pObject;       // 00
    Stack* spStackData;   // 08
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& auiHandleID) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

namespace InventoryInterface {
struct Handle {
    uint32_t uiID;
};
}

namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

// A small array: the high bit of the capacity marks the in-place buffer.
template <class T, uint32_t N>
struct BSTSmallArray {
    uint32_t uiCapacity;   // 00
    union {
        T* pHeapData;
        T localData[N];
    };                     // 08
    uint32_t iSize;       // 10

    const T* GetData() const { return (uiCapacity & 0x80000000) ? localData : pHeapData; }
    const T& operator[](uint32_t auiIndex) const { return GetData()[auiIndex]; }
    uint32_t size() const { return iSize; }
};

class InventoryUserUIInterfaceEntry {
public:
    InventoryInterface::Handle hInvHandle;           // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;  // 08

    template <class T>
    void ForEachEntryStack(const T& arFunctor) const;
};

// Keeps the first stack's extra data and sums the counts of the visited stacks.
struct StackTotals {
    ExtraDataList** ppExtra;
    uint16_t* pCount;

    void operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!*ppExtra) {
            *ppExtra = arStack.spExtra;
        }
        *pCount = static_cast<uint16_t>(*pCount + arStack.uiCount);
    }
};

// src: PC_PDB_2019 0x141291170
template <class T>
void InventoryUserUIInterfaceEntry::ForEachEntryStack(const T& arFunctor) const
{
    const BGSInventoryItem* pItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(hInvHandle.uiID);
    if (pItem) {
        uint32_t uiIndex = 0;
        uint32_t uiStackIndex = 0;
        const BGSInventoryItem::Stack* pStack = pItem->spStackData;
        BSContainer::ForEachResult eResult;
        do {
            if (!pStack) {
                break;
            }
            eResult = BSContainer::Continue;
            if (usStackIndexA[uiIndex] == uiStackIndex) {
                arFunctor(*pStack);
                ++uiIndex;
                if (uiIndex == usStackIndexA.size()) {
                    eResult = BSContainer::Stop;
                }
            }
            pStack = pStack->spNextStack;
            ++uiStackIndex;
        } while (eResult == BSContainer::Continue);
    }
}

template void InventoryUserUIInterfaceEntry::ForEachEntryStack<StackTotals>(const StackTotals& arFunctor) const;
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_f1effe48

// @f4 0x141291320  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_91954997 {
struct Obj {
    void (**vtbl)(...);
    void Call1d0(uint64_t key, bool flag) {
        reinterpret_cast<void (*)(Obj*, uint64_t, bool)>(vtbl[0x1d0 / 8])(this, key, flag);
    }
};
struct Entry {
    uint64_t key;
    Obj* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141291320
void TraverseEntries(Table* table) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call1d0(it.cur->key, true);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_91954997

// @f4 0x1412913c0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_97904d57 {
struct Obj {
    void (**vtbl)(...);
    void Call1d0(uint64_t key, bool flag) {
        reinterpret_cast<void (*)(Obj*, uint64_t, bool)>(vtbl[0x1d0 / 8])(this, key, flag);
    }
};
struct Entry {
    uint64_t key;
    Obj* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1412913c0
void TraverseEntries(Table* table) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call1d0(it.cur->key, true);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_97904d57

// @f4 0x141291460  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e25afece {
struct Obj {
    void (**vtbl)(...);
    void Call1e8(uint64_t key) {
        reinterpret_cast<void (*)(Obj*, uint64_t)>(vtbl[0x1e8 / 8])(this, key);
    }
};
struct Entry {
    uint64_t key;
    Obj* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141291460
void TraverseEntries(Table* table) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call1e8(it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e25afece

// @f4 0x141291500  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fd0cb865 {
struct Obj {
    void (**vtbl)(...);
    void Call1e8(uint64_t key) {
        reinterpret_cast<void (*)(Obj*, uint64_t)>(vtbl[0x1e8 / 8])(this, key);
    }
};
struct Entry {
    uint64_t key;
    Obj* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141291500
void TraverseEntries(Table* table) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call1e8(it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fd0cb865

// @f4 0x1412915a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_Inventory3DManager {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*rFunctor)(arKey); }
        const F* rFunctor;
    };

    template <class F>
    struct SetForEachShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) { return (*pFunctor)(arKey); }
        F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};

namespace Interface3D
{
    class Renderer
    {
    public:
        static Renderer* GetByName(const BSFixedString& arName);
        // src: reasoned names (only the flag at +0x4d is used here)
        char cRendererData[0x4d];
        bool bEnabled;
    };
}
// A global flag (unnamed in the symbol map).
extern bool Inventory3DManager_AllRenderingDisabled;

// src: reasoned names (only the renderer name at +0xc0 and the counts at +0xfc/+0x100 are used here)
class Inventory3DManager
{
public:
    char cManagerData[0xc0];
    BSFixedString sRendererName;
    char cItemData[0x34];
    unsigned int uiLoadedCount;
    unsigned int uiQueuedCount;

    // src: reasoned name
    unsigned int QPendingCount() const { return uiLoadedCount - uiQueuedCount; }
};

// The lambda passed to ForEach: enable each manager's renderer when nothing is pending.
struct UpdateRendererFunctor
{
    BSContainer::ForEachResult operator()(Inventory3DManager* apManager) const
    {
        Interface3D::Renderer* pRenderer = Interface3D::Renderer::GetByName(apManager->sRendererName);
        if (pRenderer)
        {
            bool bEnable;
            if (Inventory3DManager_AllRenderingDisabled || apManager->QPendingCount())
                bEnable = false;
            else
                bEnable = true;
            pRenderer->bEnabled = bEnable;
        }
        return BSContainer::kContinue;
    }
};

typedef BSTSetBase<BSTSetTraits<Inventory3DManager*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > ManagerSet;

// BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachConstShimFunctor<lambda> >; a lambda type cannot be
// named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1412915a0
void BSTScatterTableBase_ForEachImpl_Inventory3DManager(const ManagerSet::table_type* apTable, const ManagerSet::SetForEachConstShimFunctor<UpdateRendererFunctor>& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_Inventory3DManager

// @f4 0x141291660  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_015c529c {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_4a3d8279(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_015c529c(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_4a3d8279(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_015c529c

// @f4 0x141291680  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_42cf04e4 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_1eff7c84(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_42cf04e4(void* owner, void* arFunctor)
{
    void* saved = arFunctor;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_1eff7c84(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_42cf04e4

// @f4 0x1412916a0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_1eff7c84 {
extern "C" void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
extern "C" uint32_t Inventory3DManager_lambda_69226b11_operator_call(void* context, void* record, uint8_t kind);

struct BSTDataBuffer_1_BSDataBufferHeapAllocator {
    void* pBuffer;
    uint32_t uiSize;
};

struct BGSObjectInstanceExtra {
    uint8_t reserved[0x18];
    BSTDataBuffer_1_BSDataBufferHeapAllocator* pValues;
};

// BGSObjectInstanceExtra_ForEachModIndexData_lambda_1eff7c84
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_1eff7c84(BGSObjectInstanceExtra* owner, void** arFunctor)
{
    BSTDataBuffer_1_BSDataBufferHeapAllocator* sub = owner->pValues;
    if (!sub)
        return;

    void* base = sub->pBuffer;
    uint32_t index = 0;
    uint32_t sum;
    uint32_t passes;
    uint32_t count;
    uint8_t* items;

    if (!base)
        goto empty;
    uint8_t* cursor = (uint8_t*)base + sub->uiSize;
    if (!cursor)
        goto empty;

    sum = index;
    passes = index;
parse_loop:
    {
        uint8_t tag = cursor[3];
        if (tag == 0)
            goto parse_zero;
        if (tag == 0xff)
            goto empty;
        uint32_t word = *(uint32_t*)cursor;
        ++passes;
        cursor += 4;
        sum += word & 0xffffff;
        if (passes < 1)
            goto parse_loop;
    }

empty:
    items = (uint8_t*)index;
    count = index;

loop_check:
    {
        uint8_t* entry = items;
        for (; index < count; ++index, entry += 8) {
            uint8_t* cur = entry + 4;
            uint32_t value = *(uint32_t*)entry;
            void* resolved = BGSObjectInstanceExtra_GetModFromID(value);
            if (!resolved)
                goto next_item;
            void** node = (void**)*arFunctor;
            if (cur[2] != 0)
                goto next_item;
            if (*(uint8_t*)node[0] != 0) {
                uint32_t flags = *(uint32_t*)((uint8_t*)resolved + 0x10);
                bool check = (flags >> 7) & 1;
                if (check)
                    goto next_item;
            }
            if (!Inventory3DManager_lambda_69226b11_operator_call(node[1], resolved, cur[0]))
                return;
        next_item:
            ;
        }
    }
    return;

parse_zero:
    {
        uint32_t packed = *(uint32_t*)cursor;
        uint32_t shifted = packed >> 3;
        items = (uint8_t*)((uintptr_t)sum + (uintptr_t)base);
        count = shifted & 0x1fffff;
        goto loop_check;
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_1eff7c84

// @f4 0x141291790  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_4a3d8279 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct BSTDataBuffer_1_BSDataBufferHeapAllocator {
    uint8_t* pBuffer;
    uint32_t uiSize;
};

struct Context {
    char* abIgnoreCollections;
    void* arFunctor;
};

struct BGSMod_Attachment_Mod {
    uint8_t pad[0x10];
    uint32_t iFormFlags;
};

struct BGSObjectInstanceExtra {
    uint8_t pad[0x18];
    BSTDataBuffer_1_BSDataBufferHeapAllocator* pValues;
};

extern BGSMod_Attachment_Mod* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int Inventory3DManager_lambda_925c7cc0_operator_call(void* target, BGSMod_Attachment_Mod* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_4a3d8279(BGSObjectInstanceExtra* self, Context** arFunctor)
{
    BSTDataBuffer_1_BSDataBufferHeapAllocator* source = self->pValues;
    if (!source)
        return;
    uint8_t* data = source->pBuffer;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->uiSize);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        BGSMod_Attachment_Mod* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *arFunctor;
            if (!item->skip && (!*current->abIgnoreCollections || !(static_cast<bool>(object->iFormFlags >> 7 & 1)))) {
                if (!Inventory3DManager_lambda_925c7cc0_operator_call(current->arFunctor, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_4a3d8279

// @f4 0x141291920  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_Inventory3DManager {
struct BSTScatterTableEntry {
    void* Item;
    void* pNext;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    BSTScatterTableEntry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_Inventory3DManager(EntryTable* table, void (*aFunctor)(BSTScatterTableEntry*, BSTScatterTableEntry*), bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->entries;
    if (pentry) {
        uint32_t uisize = table->count;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext) {
                    aFunctor(pentry, pentry);
                    pentry->pNext = 0;
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Inventory3DManager

// @f4 0x1412919e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiAVObject_NiNode {
// Reference-counted payload held by an element.
struct NiAVObject;
struct PayloadVtbl {
    char pad00[0x08];
    void (*release)(NiAVObject* self);   // +0x08
};
struct NiAVObject {
    PayloadVtbl*   vtbl;      // +0x00
    volatile long  m_uiRefCount;  // +0x08
};

// One slot of the container: a refcounted pointer, a value and a payload.
struct BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr {
    NiAVObject*  Key;   // +0x00
    uint64_t  Value;    // +0x08
    void*     pNext;    // +0x10
};

// Container with a heap block of elements.  src: reasoned name
struct BSTScatterTableBase {
    char       pad00[0x04];
    uint32_t   uiSize;      // +0x04
    uint32_t   uiFree;    // +0x08
    uint32_t   uiLastFree;    // +0x0c
    char       pad10[0x08];
    void*      pThreadScrapHeap;  // +0x18
    BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr*   pTable;       // +0x20
};

void ScrapHeap_Deallocate(void* allocator, void* block);

// Destroys the container's elements, running the visitor on each, and frees
// the block when asked.  src: reasoned name
void BSTScatterTableBase_KillTable_NiAVObject_NiNode(BSTScatterTableBase* self, void (*aFunctor)(BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr*, uint64_t*),
                   bool abFreeMemory)
{
    BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* pentry = self->pTable;
    if (pentry) {
        uint32_t remaining = self->uiSize;
        while (remaining != 0) {
            --remaining;
            if (pentry->pNext) {
                aFunctor(pentry, &pentry->Value);
                NiAVObject* payload = pentry->Key;
                pentry->pNext = NULL;
                if (payload) {
                    long remaining = _InterlockedDecrement(&payload->m_uiRefCount);
                    if (remaining == 0)
                        payload->vtbl->release(payload);
                }
            }
            ++pentry;
        }

        if (abFreeMemory) {
            ScrapHeap_Deallocate(self->pThreadScrapHeap, self->pTable);
            self->uiSize = 0;
            self->pTable = NULL;
        }
    } else {
        self->uiSize = 0;
    }

    self->uiFree = self->uiSize;
    self->uiLastFree = self->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiAVObject_NiNode

// @f4 0x141291b30  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_31a88824 {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern "C" void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* db, void* handle);

struct ResourceEntry {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode {
    ResourceEntry* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode* heapData;
        uint8_t localStorage[0x20];
    };
    uint32_t headIndex;

    __forceinline QueuedNode* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode*>(localStorage) : heapData;
    }

    uint32_t DrainPending();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141291b30
uint32_t QueuedResourceList::DrainPending() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_31a88824

// @f4 0x141291c10  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_5e612388 {
struct BSResource_Entry {
    uint32_t pad00[3];
    volatile uint32_t Ctrl;
};

struct HandleEntry {
    BSResource_Entry* pEntry;
    uint64_t uiTimestamp;
    uint32_t uiNext;
    uint32_t pad14;
};

struct SmallArray {
    uint32_t uiFlags;
    uint32_t pad04;
    union {
        HandleEntry* pHeap;
        HandleEntry Local[1];
    };
    uint32_t uiSize;
    uint32_t pad24;

    HandleEntry* Data() {
        return (uiFlags & 0x80000000u) ? Local : pHeap;
    }
};

struct RescheduleFunctor {
    uint32_t uiPriority;
};

extern "C" {
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apStreamer, BSResource_Entry* apEntry, uint32_t auiPriority);
}

class BSQueuedResourceCollection {
public:
    uint8_t pad00[0x78];
    uint32_t uiBusyCount;
    uint8_t pad7C[0x0C];
    SmallArray HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles(const RescheduleFunctor& aFunctor);
};

// Processes busy resource handles, rescheduling active entries and unlinking completed ones.
// src: PC_PDB_2019 0x141291c10
uint32_t BSQueuedResourceCollection::ProcessBusyHandles(const RescheduleFunctor& aFunctor) {
    uint32_t* pCur = &BusyList;
    uint32_t curr = *pCur;
    while (curr != 0xFFFFFFFFu) {
        BSResource_Entry* pEntry = HandlesA.Data()[curr].pEntry;
        if (pEntry) {
            uint32_t state = pEntry->Ctrl & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_Entry* pResched = HandlesA.Data()[curr].pEntry;
                if (pResched) {
                    BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, pResched, aFunctor.uiPriority);
                }
                pCur = &HandlesA.Data()[curr].uiNext;
                curr = *pCur;
                continue;
            }
        }
        *pCur = HandlesA.Data()[curr].uiNext;
        --uiBusyCount;
        curr = *pCur;
    }
    return uiBusyCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_5e612388

// @f4 0x141291d30  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_713cfb1c {
struct BSResource_Entry {
    uint32_t pad00[3];
    volatile uint32_t Ctrl;
};

struct HandleEntry {
    BSResource_Entry* pEntry;
    uint64_t unk08;
    uint32_t uiNext;
    uint32_t pad14;
};

struct SmallArray {
    uint32_t uiFlags;
    uint32_t pad04;
    union {
        HandleEntry* pHeap;
        HandleEntry Local[1];
    };
    uint32_t uiSize;
    uint32_t pad24;

    HandleEntry* Data() {
        return (uiFlags & 0x80000000u) ? Local : pHeap;
    }
};

struct RescheduleFunctor {
    uint32_t aeNewPriority;
};

extern "C" {
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apStreamer, BSResource_Entry* apEntry, uint32_t auiPriority);
}

class BSQueuedResourceCollection {
public:
    uint8_t pad00[0x78];
    uint32_t uiBusyCount;
    uint8_t pad7C[0x0C];
    SmallArray HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles(const RescheduleFunctor& aFunctor);
};

// Processes busy resource handles, rescheduling active entries and unlinking completed ones.
// src: PC_PDB_2019 0x141291d30
uint32_t BSQueuedResourceCollection::ProcessBusyHandles(const RescheduleFunctor& aFunctor) {
    uint32_t* pCur = &BusyList;
    uint32_t curr = *pCur;
    while (curr != 0xFFFFFFFFu) {
        BSResource_Entry* pEntry = HandlesA.Data()[curr].pEntry;
        if (pEntry) {
            uint32_t state = pEntry->Ctrl & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_Entry* pResched = HandlesA.Data()[curr].pEntry;
                if (pResched) {
                    BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, pResched, aFunctor.aeNewPriority);
                }
                pCur = &HandlesA.Data()[curr].uiNext;
                curr = *pCur;
                continue;
            }
        }
        *pCur = HandlesA.Data()[curr].uiNext;
        --uiBusyCount;
        curr = *pCur;
    }
    return uiBusyCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_713cfb1c

// @f4 0x141291e50  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_b440dda1 {
// src: reasoned from the reference count and queued load state.
struct BSResource_Entry {
    const void* vtable;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;

    bool IsQueued() const
    {
        return IsQueued(Ctrl);
    }

    static bool IsQueued(uint32_t state)
    {
        const uint32_t loadState = state & 0x70000000;
        return loadState == 0x10000000 || loadState == 0x20000000;
    }
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollectionBase {
    std::aligned_storage<0x78, 8>::type queuedTaskState;
    volatile uint32_t busyCount;
    uint32_t bucketCount;
    void* buckets;
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollection : BSQueuedResourceCollectionBase {
    struct HandleEntry {
        BSResource_Entry* resource;
        uint64_t key;
        uint32_t next;
        uint32_t generation;
    };

    struct HandleArray {
        uint32_t capacity;
        union {
            HandleEntry* allocatedEntries;
            HandleEntry inlineEntry;
        };
        BSTArrayBase count;

        HandleEntry* Entries()
        {
            return capacity & 0x80000000 ? &inlineEntry : allocatedEntries;
        }
    } HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles();
};

// src: PC_PDB_2019 0x1402e5f40
struct CArgs {
    CArgs(void* output, bool read, bool wait, bool cache, bool write, bool track)
        : result(output)
    {
        if (read) {
            this->read = true;
        } else {
            this->read = false;
        }
        if (wait) {
            this->wait = true;
        } else {
            this->wait = false;
        }
        if (cache) {
            cachePolicy = 3;
        } else {
            cachePolicy = 0;
        }
        if (write) {
            this->write = true;
        } else {
            this->write = false;
        }
        if (track) {
            this->track = true;
        } else {
            this->track = false;
        }
    }

    void* result;
    bool read : 1;
    bool wait : 1;
    uint8_t cachePolicy : 2;
    bool write : 1;
    bool track : 1;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

// The options precede the string in the queue arguments.
struct LoadArguments : CArgs {
    LoadArguments() : CArgs(NULL, true, false, true, false, true) {}

    BSFixedString NameText;
};

struct BSResource_EntryDBBase;

extern "C" BSResource_Entry* BSResource_Streamer_PopMatchingEntry_NiNode(void* streamer, const BSResource_Entry* resource, LoadArguments& args);
extern "C" bool BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(BSResource_EntryDBBase* database, BSResource_Entry* resource, const LoadArguments& args,
                            bool background);

// src: reasoned from the database and streamer calls.
struct BSResource_EntryDBBase {
    __forceinline uint32_t LoadIfQueued(BSResource_Entry* resource)
    {
        const uint32_t state = resource->Ctrl;
        if (BSResource_Entry::IsQueued(state)) {
            {
                LoadArguments args;
                if (BSResource_Streamer_PopMatchingEntry_NiNode(&streamer, resource, args)) {
                    BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(this, resource, args, false);
                }
            }
            return resource->Ctrl;
        }
        return state;
    }

    std::aligned_storage<0x100, 8>::type queueState;
    std::aligned_storage<0x100, 8>::type streamer;
};

// src: reasoned from the database and streamer calls.
struct ModelDatabase {
    std::aligned_storage<0x100, 8>::type registry;
    BSResource_EntryDBBase entryDatabase;
};

extern "C" ModelDatabase* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// src: PC_PDB_2019 0x1402e5f40
uint32_t BSQueuedResourceCollection::ProcessBusyHandles()
{
    uint32_t index = BusyList;
    if (index != UINT32_MAX) {
        do {
            BSResource_Entry* resource = HandlesA.Entries()[index].resource;
            if (resource && resource->IsQueued()) {
                resource = HandlesA.Entries()[index].resource;
                ModelDatabase* database = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                database->entryDatabase.LoadIfQueued(resource);
            }
            index = BusyList = HandlesA.Entries()[index].next;
            --busyCount;
        } while (index != UINT32_MAX);
    }
    return busyCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_b440dda1

// @f4 0x141292060  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_da656769 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern "C" void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* db, void* handle);

struct ResourceEntry {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode {
    ResourceEntry* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode* heapData;
        uint8_t localStorage[0x20];
    };
    uint32_t headIndex;

    __forceinline QueuedNode* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode*>(localStorage) : heapData;
    }

    uint32_t DrainPending();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141292060
uint32_t QueuedResourceList::DrainPending() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_da656769

// @f4 0x1412921e0  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_fc345401 {
struct BSResource_Entry {
    uint32_t pad00[3];
    volatile uint32_t Ctrl;
};

struct HandleEntry {
    BSResource_Entry* pEntry;
    uint64_t uiTimestamp;
    uint32_t uiNext;
    uint32_t pad14;
};

struct SmallArray {
    uint32_t uiFlags;
    uint32_t pad04;
    union {
        HandleEntry* pHeap;
        HandleEntry Local[1];
    };
    uint32_t uiSize;
    uint32_t pad24;

    HandleEntry* Data() {
        return (uiFlags & 0x80000000u) ? Local : pHeap;
    }
};

struct RescheduleFunctor {
    uint32_t aeNewPriority;
};

extern "C" {
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apStreamer, BSResource_Entry* apEntry, uint32_t auiPriority);
}

class BSQueuedResourceCollection {
public:
    uint8_t pad00[0x78];
    uint32_t uiBusyCount;
    uint8_t pad7C[0x0C];
    SmallArray HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles(const RescheduleFunctor& aFunctor);
};

// Processes busy resource handles, rescheduling active entries and unlinking completed ones.
// src: PC_PDB_2019 0x1412921e0
uint32_t BSQueuedResourceCollection::ProcessBusyHandles(const RescheduleFunctor& aFunctor) {
    uint32_t* pCur = &BusyList;
    uint32_t curr = *pCur;
    while (curr != 0xFFFFFFFFu) {
        BSResource_Entry* pEntry = HandlesA.Data()[curr].pEntry;
        if (pEntry) {
            uint32_t state = pEntry->Ctrl & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_Entry* pResched = HandlesA.Data()[curr].pEntry;
                if (pResched) {
                    BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, pResched, aFunctor.aeNewPriority);
                }
                pCur = &HandlesA.Data()[curr].uiNext;
                curr = *pCur;
                continue;
            }
        }
        *pCur = HandlesA.Data()[curr].uiNext;
        --uiBusyCount;
        curr = *pCur;
    }
    return uiBusyCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_fc345401

// @f4 0x141292340  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_Inventory3DManager_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const uint64_t& newKey, BSTScatterTableEntry* nextEntry)
        : Item(newKey), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_Inventory3DManager(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(BSTScatterTableEntry* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable::InsertEntry(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint64_t* aKey) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Item == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Inventory3DManager(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Item, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Inventory3DManager_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x141292470  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager {
struct NiAVObject {
    uint64_t unk00;
    volatile long m_uiRefCount;
};

struct NiPointer_NiAVObject {
    NiAVObject* m_pObject;
    NiPointer_NiAVObject(const NiPointer_NiAVObject& other) : m_pObject(other.m_pObject) {
        NiAVObject* p = other.m_pObject;
        if (p) { _InterlockedIncrement(&p->m_uiRefCount); }
        m_pObject = p;
    }
};

struct BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr {
    NiPointer_NiAVObject Key;
    uint64_t Value;
    BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* pNext;
    BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr(const NiPointer_NiAVObject& newKey, const uint64_t& newValue, BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* BSTScatterTableKernel_GetNewEntry_NiAVObject_NiNode(ScatterTable* table, BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, NiAVObject* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* sentinel;
    bool SetAt(BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* entries, uint32_t hash, const NiPointer_NiAVObject* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x141292470
bool ScatterTable::SetAt(BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* entries, uint32_t auiHashValue, const NiPointer_NiAVObject* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* cur = phead;
            do {
                if (cur->Key.m_pObject == aKey->m_pObject) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* freeEntry = BSTScatterTableKernel_GetNewEntry_NiAVObject_NiNode(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key.m_pObject, 0);
                    BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr), phead, sizeof(BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager

// @f4 0x141292610  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_Inventory3DManager_BSTSetKeyValuePolicy_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_Inventory3DManager(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_Inventory3DManager_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_Inventory3DManager_BSTSetKeyValuePolicy_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_Inventory3DManager_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_Inventory3DManager(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Inventory3DManager_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x1412926a0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager {
void BSTScatterTableBase_Rehash_NiAVObject_NiNode(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_NiAVObject_NiNode(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager

// @f4 0x141292730  bsmain/bsnodevisitation.h:431
struct TraversalVisitor;

int Inventory3DManager_lambda_c6c95ac0_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_c6c95ac0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (node) {
        result = Inventory3DManager_lambda_c6c95ac0_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* pnode = node->GetChildren();
            if (pnode) {
                unsigned int icount = pnode->childCount;
                for (; i < icount && result != 1; ++i) {
                    TraversalNode* child = static_cast<TraversalNode*>(pnode->children[i]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_c6c95ac0(child, visitor);
                }
            }
        }
    }
    return result;
}

// @f4 0x141292800  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_e8e2c18f {
struct TraversalVisitor;

int Inventory3DManager_lambda_e8e2c18f_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_e8e2c18f(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        result = Inventory3DManager_lambda_e8e2c18f_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* pnode = apAVObject->GetChildren();
            if (pnode) {
                unsigned int icount = pnode->childCount;
                for (; i < icount && result != 1; ++i) {
                    TraversalNode* child = static_cast<TraversalNode*>(pnode->children[i]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_e8e2c18f(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_e8e2c18f

// @f4 0x1412928d0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_cf545824 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int Inventory3DManager_lambda_cf545824_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_cf545824(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = Inventory3DManager_lambda_cf545824_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_cf545824(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_cf545824

// @f4 0x1412929c0  bsmain/BSQueuedResourceCollection.h:134
namespace ns_BSQueuedResourceCollection_ctor_BSMaterialDB_1 {
struct Membera8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x20];
	unsigned int u88;
	char pad8c[0x1c];
	Membera8 ka8;
	unsigned int ub0;
};
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(Object* apThis);
extern void* BSQueuedResourceCollection_vftable_BSMaterialDB_1_QueuedFile[];
extern void* BSQueuedResourceCollection_vftable_BSMaterialDB_1_IEntryDB[];
void BSTArrayBase_ctor(void* apThis);

Object* BSQueuedResourceCollection_ctor_BSMaterialDB(Object* apThis)
{
	BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(apThis);
	apThis->pVtable = BSQueuedResourceCollection_vftable_BSMaterialDB_1_QueuedFile;
	apThis->pVtable60 = BSQueuedResourceCollection_vftable_BSMaterialDB_1_IEntryDB;
	apThis->u88 = 0x80000000;
	BSTArrayBase_ctor(&apThis->ka8);
	apThis->ub0 = 0xffffffff;
	return apThis;
}
}   // namespace ns_BSQueuedResourceCollection_ctor_BSMaterialDB_1

// @f4 0x141292a10  bsmain/BSQueuedResourceCollection.h:134
namespace ns_BSQueuedResourceCollection_ctor_BSTextureDB_1 {
// The texture collection's virtual table and the table stored in its 0x60 slot.
extern const void* const BSQueuedResourceCollection_vftable_BSTextureDB_1_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSTextureDB_1_IEntryDB[];

struct TextureEntryDatabase
{
    uint64_t unk00;
};

struct BSQueuedResourceCollection
{
    const void* const* vtable; // 0x00
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    const void* const* unk60;  // 0x60
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint32_t unk88;            // 0x88
    uint32_t unk8C;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    TextureEntryDatabase unkA8; // 0xA8
    uint32_t unkB0;            // 0xB0
};

void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(BSQueuedResourceCollection* object);
void BSTArrayBase_ctor(TextureEntryDatabase* database);

void* BSQueuedResourceCollection_ctor_BSTextureDB(BSQueuedResourceCollection* object)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(object);

    object->vtable = BSQueuedResourceCollection_vftable_BSTextureDB_1_QueuedFile;
    object->unk60 = BSQueuedResourceCollection_vftable_BSTextureDB_1_IEntryDB;
    object->unk88 = 0x80000000;
    BSTArrayBase_ctor(&object->unkA8);
    object->unkB0 = 0xffffffff;

    return object;
}
}   // namespace ns_BSQueuedResourceCollection_ctor_BSTextureDB_1

// @f4 0x141292a60  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141292a80  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSMaterialDB_24 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BSMaterialDB_1(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BSMaterialDB_24

// @f4 0x141292ab0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTextureDB_24 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BSTextureDB_1(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BSTextureDB_24

// @f4 0x141292ae0  bscore/BSTArray.inl:56
namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayForA0ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0xa0);
    return fields;
}
}   // namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_ctor

// @f4 0x141292ba0  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_NiPointer_NiAVObject_NiNode_ctor {
extern const char BSTScatterTableKernel_deadbeef_NiAVObject_NiNode[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTDefaultScrapScatterTable_NiPointer_NiAVObject_NiNode_ptr {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTDefaultScrapScatterTable_NiPointer_NiAVObject_NiNode_ptr* BSTDefaultScrapScatterTable_NiPointer_NiAVObject_NiNode_ctor(BSTDefaultScrapScatterTable_NiPointer_NiAVObject_NiNode_ptr* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_NiPointer_NiAVObject_NiNode_ctor

// @f4 0x141292c00  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_NiPointer_NiAVObject_NiNode {
// src: RTTI (the referenced global sits beside the Inventory3DManager type descriptor)
extern void* BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;
extern int MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* init, int* state);
void* MemoryManager_GetThreadScrapHeap(void* global);

// The trailing pair of words written by the constructor.
struct Tail {
    void* pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTHashMapBase {
    uint64_t unk00;
    uint32_t unk04;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    Tail tail;
};

BSTHashMapBase* BSTHashMapBase_ctor_NiPointer_NiAVObject_NiNode(BSTHashMapBase* self)
{
    uint64_t zero = 0;
    self->pTerminator = &BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;
    self->uiSize = 0;
    self->uiFree = 0;
    self->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Tail t = { MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), zero };
    self->tail = t;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_NiPointer_NiAVObject_NiNode

// @f4 0x141292cb0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_NiAVObject_NiNode {
extern const char BSTScatterTableKernel_deadbeef_NiAVObject_NiNode[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTScatterTableBase {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTScatterTableBase* BSTScatterTableBase_ctor_NiAVObject_NiNode(BSTScatterTableBase* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_NiAVObject_NiNode

// @f4 0x141292dd0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_NiPointer {
struct BSTScatterTableScrapAllocator { ScrapHeap* pThreadScrapHeap; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_NiPointer(BSTScatterTableScrapAllocator* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    apArg1->pThreadScrapHeap = reinterpret_cast<ScrapHeap*>(result);
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_NiPointer

// @f4 0x141292e10  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_NiPointer_NiAVObject_NiNode_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_NiPointer_NiAVObject_NiNode_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_NiPointer_NiAVObject_NiNode_ctor

// @f4 0x141292ec0  bscore/BSTSmallArray.inl:129
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_BSMaterialDB_1(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}

// @f4 0x141292ef0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSTextureDB_1 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_BSTextureDB_1(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_ctor_BSTextureDB_1

// @f4 0x141292f20  bssystem/BSTSmartPointer.h:116
namespace ns_BSTSmartPointer_ctor_Inventory3DManager {
extern "C" bool TESForm_IsCreated(void* obj);
extern "C" void BGSCreatedObjectManager_IncrementRef(void* mgr, void* obj);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

extern "C" void** BSTSmartPointer_ctor_Inventory3DManager(layout::BSTSmartPointer_TESForm* self, TESForm* apRhs)
{
    self->pPtr = apRhs;
    if (apRhs != nullptr) {
        if (TESForm_IsCreated(apRhs)) {
            if (apRhs->cFormType == 0x30) {
                BGSCreatedObjectManager_IncrementRef(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, apRhs);
            }
        }
    }
    return reinterpret_cast<void**>(self);
}
}   // namespace ns_BSTSmartPointer_ctor_Inventory3DManager

// @f4 0x141293010  bsmain/BSQueuedResourceCollection.h:109
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSMaterialDB_1 {
struct BSQueuedResourceCollection_HandleEntry
{
    uint64_t Handle;
    uint8_t unknown008[0x8];
    uint32_t NextBusy;
};

void BSFixedString_ctor_3(uint8_t* destination, uint8_t* source);

BSQueuedResourceCollection_HandleEntry* BSQueuedResourceCollection_HandleEntry_ctor_BSMaterialDB_1(BSQueuedResourceCollection_HandleEntry* destination, BSQueuedResourceCollection_HandleEntry* aRhs)
{
    destination->Handle = aRhs->Handle;
    aRhs->Handle = 0;
    BSFixedString_ctor_3(destination->unknown008, aRhs->unknown008);
    destination->NextBusy = aRhs->NextBusy;
    aRhs->NextBusy = 0xffffffff;
    return destination;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSMaterialDB_1

// @f4 0x141293060  bsmain/BSQueuedResourceCollection.h:104
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSMaterialDB_1_BSShaderData {
class Entry_BSShaderData;
struct RHandleType { Entry_BSShaderData* pEntry; };   // the members used here
struct HandleEntry { RHandleType Handle; BSFixedString Name; unsigned int NextBusy; };   // the members used here

void BSFixedString_ctor_3(void* apThis, void* apArg);

void** BSQueuedResourceCollection_HandleEntry_ctor_BSMaterialDB_1_BSShaderData(HandleEntry* apThis, void** amHandle, void* amName)
{
	apThis->Handle.pEntry = reinterpret_cast<Entry_BSShaderData*>(*amHandle);
	*amHandle = 0;
	BSFixedString_ctor_3(&apThis->Name, amName);
	apThis->NextBusy = -1;
	return reinterpret_cast<void**>(apThis);
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSMaterialDB_1_BSShaderData

// @f4 0x1412930a0  bsmain/BSQueuedResourceCollection.h:109
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSTextureDB_1 {
struct BSQueuedResourceCollection_HandleEntry
{
    uint64_t Handle;
    uint8_t unknown008[0x8];
    uint32_t NextBusy;
};

void BSFixedString_ctor_3(uint8_t* destination, uint8_t* source);

BSQueuedResourceCollection_HandleEntry* BSQueuedResourceCollection_HandleEntry_ctor_BSTextureDB_1(BSQueuedResourceCollection_HandleEntry* destination, BSQueuedResourceCollection_HandleEntry* aRhs)
{
    destination->Handle = aRhs->Handle;
    aRhs->Handle = 0;
    BSFixedString_ctor_3(destination->unknown008, aRhs->unknown008);
    destination->NextBusy = aRhs->NextBusy;
    aRhs->NextBusy = 0xffffffff;
    return destination;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSTextureDB_1

// @f4 0x1412930f0  bsmain/BSQueuedResourceCollection.h:104
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSTextureDB_1_NiPointer_NiTexture {
class Entry;
struct RHandleType { Entry* pEntry; };   // the members used here
struct HandleEntry { RHandleType Handle; BSFixedString Name; unsigned int NextBusy; };   // the members used here

void BSFixedString_ctor_3(void* apThis, void* apArg);

void** BSQueuedResourceCollection_HandleEntry_ctor_BSTextureDB_1_NiPointer_NiTexture(HandleEntry* apThis, void** amHandle, void* amName)
{
	apThis->Handle.pEntry = reinterpret_cast<Entry*>(*amHandle);
	*amHandle = 0;
	BSFixedString_ctor_3(&apThis->Name, amName);
	apThis->NextBusy = -1;
	return reinterpret_cast<void**>(apThis);
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSTextureDB_1_NiPointer_NiTexture

// @f4 0x141293140  game/interface/Inventory3DManager.h:336
namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_ctor {
extern "C" void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);

enum IO_TASK_PRIORITY {
    kPriority_3 = 3
};


namespace BSResource {
class IEntryDB {
public:
    class PostFlushNotify {
    public:
        virtual void vfn0();
    };
};

template <class T>
class EntryDB {};
}

namespace BSMaterialDB {
struct DBTraits {};
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);

    uint64_t unk68;
    uint64_t pNext;
    uint64_t unk78;
    uint64_t unk80;
};

struct SmallArrayStandin {
    uint32_t capacityAndFlags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSTArrayBase base;
    uint32_t unk24;

    SmallArrayStandin() : capacityAndFlags(0x80000000) {
        BSTArrayBase_ctor(&base);
    }
};

struct HeapArrayStandin {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArrayStandin() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

template <class T, int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag)
        : BSQueuedResourceCollectionBase(aePriority, apParent, abFlag),
          unkb0(0xffffffff) {}

    SmallArrayStandin entries;
    uint32_t unkb0;
    uint32_t unkb4;
};

namespace nsInventory3DManager {
class NewInventoryMenuItemMaterialSwapTextureLoadTask : public QueuedFile {};

class NewInventoryMenuItemMaterialSwapMaterialLoadTask
    : public BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1> {
public:
    NewInventoryMenuItemMaterialSwapMaterialLoadTask(NewInventoryMenuItemMaterialSwapTextureLoadTask* apParent);

    HeapArrayStandin MaterialsToLoadA;
};

// src: PC_PDB_2019 0x141293140
NewInventoryMenuItemMaterialSwapMaterialLoadTask::NewInventoryMenuItemMaterialSwapMaterialLoadTask(
    NewInventoryMenuItemMaterialSwapTextureLoadTask* apParent)
    : BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>(kPriority_3, apParent, true) {}
}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_ctor

// @f4 0x1412932b0
namespace ns_BSQueuedResourceCollection_dtor_BSMaterialDB_1 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void BSTArray_Clear_BSMaterialDB_1(Member88* member, bool freeBlock) throw();
void BSTArrayBase_dtor(ArrayCount* count) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(Member60* member) throw();
void QueuedFile_dtor(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t iSize;
    ~ArrayCount() { BSTArrayBase_dtor(this); }
};

// A block owner whose array count sits at +0x20.  src: reasoned name
struct Member88 {
    char unknown000[0x20];
    ArrayCount count;
    ~Member88() { BSTArray_Clear_BSMaterialDB_1(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { QueuedFile_dtor(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner();
};

// The members and the base are torn down.
Owner::~Owner()
{
}
}   // namespace ns_BSQueuedResourceCollection_dtor_BSMaterialDB_1

// @f4 0x141293300
namespace ns_BSQueuedResourceCollection_dtor_BSTextureDB_1 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void BSTArray_Clear_BSTextureDB_1(Member88* member, bool freeBlock) throw();
void BSTArrayBase_dtor(ArrayCount* count) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(Member60* member) throw();
void QueuedFile_dtor(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t iSize;
    ~ArrayCount() { BSTArrayBase_dtor(this); }
};

// A block owner whose array count sits at +0x20.  src: reasoned name
struct Member88 {
    char unknown000[0x20];
    ArrayCount count;
    ~Member88() { BSTArray_Clear_BSTextureDB_1(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { QueuedFile_dtor(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner();
};

// The members and the base are torn down.
Owner::~Owner()
{
}
}   // namespace ns_BSQueuedResourceCollection_dtor_BSTextureDB_1

// @f4 0x141293350  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_dtor {
extern void BSFixedString_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_dtor

// @f4 0x1412933c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSMaterialDB_1 {
void BSTArray_Clear_BSMaterialDB_1(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BSMaterialDB_1(void* apArg1)
{
    BSTArray_Clear_BSMaterialDB_1(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20));
}
}   // namespace ns_BSTArray_dtor_BSMaterialDB_1

// @f4 0x1412933e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTextureDB_1 {
void BSTArray_Clear_BSTextureDB_1(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BSTextureDB_1(void* apArg1)
{
    BSTArray_Clear_BSTextureDB_1(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20));
}
}   // namespace ns_BSTArray_dtor_BSTextureDB_1

// @f4 0x141293400  bscore/BSTArray.inl:155
namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_DestructItems(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_dtor(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_DestructItems(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_dtor

// @f4 0x1412934d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_Inventory3DManager {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    Counts counts;
    uint32_t uiLastFree;
    uint8_t field_10[16];
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_Inventory3DManager(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_Inventory3DManager(BSTScatterTableBase* container)
{
    Entry* entries = container->pTable;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_Inventory3DManager(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->pTable = 0;
        container->uiLastFree = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_Inventory3DManager

// @f4 0x141293590  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiAVObject_NiNode {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct NiAVObject {
    virtual void Slot0();
    virtual void Destroy();
    volatile long refCount;
};

struct Entry {
    NiAVObject* object;
    uint64_t key;
    Entry* next;
};

struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint32_t pad8;
    uint32_t uiLastFree;
    uint32_t pad10[2];
    void* pThreadScrapHeap;
    Entry* pTable;

    void BSTScatterTableBase_dtor_NiAVObject_NiNode();
};

void BSTScatterTableKernel_NoOpFunctor_NiAVObject_NiNode(Entry* e, void* key);
void ScrapHeap_Deallocate(void* heap, void* block);

void BSTScatterTableBase::BSTScatterTableBase_dtor_NiAVObject_NiNode()
{
    Entry* e = pTable;
    if (e) {
        uint32_t n = uiSize;
        while (n) {
            --n;
            if (e->next) {
                BSTScatterTableKernel_NoOpFunctor_NiAVObject_NiNode(e, &e->key);
                NiAVObject* o = e->object;
                e->next = 0;
                if (o) {
                    if (AtomicDecrement(&o->refCount) == 0)
                        o->Destroy();
                }
            }
            ++e;
        }
        ScrapHeap_Deallocate(pThreadScrapHeap, pTable);
        uiSize = 0;
        pad8 = 0;
        pTable = 0;
        uiLastFree = 0;
    } else {
        uiSize = 0;
        pad8 = 0;
        uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_NiAVObject_NiNode

// @f4 0x141293720
void BSTArray_Clear_BSMaterialDB_1(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor_BSMaterialDB_1(void* apArg1)
{
    BSTArray_Clear_BSMaterialDB_1(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20));
}

// @f4 0x141293740
namespace ns_BSTSmallArray_dtor_BSTextureDB_1 {
void BSTArray_Clear_BSTextureDB_1(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor_BSTextureDB_1(void* apArg1)
{
    BSTArray_Clear_BSTextureDB_1(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20));
}
}   // namespace ns_BSTSmallArray_dtor_BSTextureDB_1

// @f4 0x141293850
namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_dtor {
// Fixed string element stored in the array.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Heap array of fixed strings.  src: reasoned name
struct FixedStringArray {
    BSTArrayHeapAllocator allocator;   // +0
    uint32_t size;                     // +0x10
    uint32_t pad014;
};

// Resets the string array's size field.  src: reasoned name
void BSTArrayBase_dtor(uint32_t* size);

// Destroys the array allocator.  src: reasoned name
void BSTArrayHeapAllocator_dtor(void* array);

// Destroys the object at +0x88.  src: reasoned name
void BSTArray_Clear_BSMaterialDB_1(void* object, uint8_t mode);

// Destroys the object at +0x60.  src: reasoned name
void BSResource_IEntryDB_PostFlushNotify_dtor(void* object);

// Base destructor.  src: reasoned name
void QueuedFile_dtor(void* self);

// Object teardown.  src: reasoned name
struct NewInventoryMenuItemMaterialSwapMaterialLoadTask {
    char pad000[0x60];
    char member060[0x28];   // +0x60
    char member088[0x20];   // +0x88
    char member0a8[0x10];   // +0xa8
    FixedStringArray MaterialsToLoadA;   // +0xb8
};

// Destroys the object and its string array.  src: reasoned name
void nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_dtor(NewInventoryMenuItemMaterialSwapMaterialLoadTask* self)
{
    FixedStringArray* strings = &self->MaterialsToLoadA;
    if (strings->allocator.data) {
        uint32_t count = strings->size;
        if (count) {
            BSFixedString* element = (BSFixedString*)strings->allocator.data;
            for (uint32_t i = 0; i < count; ++i)
                element[i].~BSFixedString();
        }
        strings->allocator.Deallocate();
        strings->size = 0;
    }

    BSTArrayBase_dtor(&strings->size);
    BSTArrayHeapAllocator_dtor(strings);
    BSTArray_Clear_BSMaterialDB_1(self->member088, 1);
    BSTArrayBase_dtor((uint32_t*)self->member0a8);
    BSResource_IEntryDB_PostFlushNotify_dtor(self->member060);
    QueuedFile_dtor(self);
}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_dtor

// @f4 0x1412938f0
namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_dtor {
struct NewInventoryMenuItemMaterialSwapTextureLoadTask;
struct IOTask;
struct Object3;

struct NewInventoryMenuItemMaterialSwapTextureLoadTask
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x27];
    unsigned char m88; // +0x88
    uint8_t pad89[0x1f];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0xf];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x17];
    IOTask* spMaterialTask; // +0xd0
};

struct IOTask
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};

struct Object3
{
    void* pBuffer; // +0x0
    uint8_t pad8[0x8];
    int iSize; // +0x10
};


void BSTArray_Clear_BSTextureDB_1(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object3*);
void BSTArrayHeapAllocator_dtor(Object3*);
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_PostFlushNotify_dtor(void*);
void QueuedFile_dtor(void*);

void nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_dtor(NewInventoryMenuItemMaterialSwapTextureLoadTask* apArg1)
{
    if (apArg1->spMaterialTask != 0)
    {
        IOTask* value = apArg1->spMaterialTask;
        long count0 = _InterlockedDecrement((long*)&apArg1->spMaterialTask->iRefCount);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    Object3* sub = (Object3*)&apArg1->mb8;
    void* value8 = sub->pBuffer;
    if (sub->pBuffer != 0)
    {
        void* value7 = sub->pBuffer;
        if (sub->iSize != 0)
        {
            void* value3 = sub->pBuffer;
            int value4 = sub->iSize;
            void* cur = value3;
            unsigned __int64 cur2 = (unsigned int)value4;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x10;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->iSize = 0;
        value8 = value7;
    }
    BSTArrayBase_dtor(&sub->iSize);
    BSTArrayHeapAllocator_dtor(sub);
    BSTArray_Clear_BSTextureDB_1(&apArg1->m88, 1);
    BSTArrayBase_dtor(&apArg1->ma8);
    BSResource_IEntryDB_PostFlushNotify_dtor(&apArg1->m60);
    QueuedFile_dtor(apArg1);
}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_dtor

// @f4 0x1412939b0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapMaterialLoadTask {
struct IOTask
{
	virtual ~IOTask();
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapMaterialLoadTask(IOTask** apThis, IOTask* apObject)
{
	IOTask* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			delete pOld;
	}
	return apThis;
}
}   // namespace ns_NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapMaterialLoadTask

// @f4 0x1412939f0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapTextureLoadTask {
struct IOTask
{
	virtual ~IOTask();
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapTextureLoadTask(IOTask** apThis, IOTask* apObject)
{
	IOTask* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			delete pOld;
	}
	return apThis;
}
}   // namespace ns_NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapTextureLoadTask

// @f4 0x141293c70  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_130e467d_operator_call {
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" uint8_t Inventory3DManager_AllRenderingDisabled;

struct Cls {
    uint8_t unk00[0xc0];
    uint8_t unkC0[0x3c];
    uint32_t f0fc;
    uint32_t f100;
};

extern "C" int BSTSetBase_SetForEachConstShimFunctor_lambda_130e467d_operator_call(void* self, void** akKey)
{
    Cls* obj = static_cast<Cls*>(*akKey);
    uint8_t* result = static_cast<uint8_t*>(Interface3D_Renderer_GetByName(&obj->unkC0));
    if (result != nullptr) {
        uint8_t cl;
        if (Inventory3DManager_AllRenderingDisabled != 0 || obj->f0fc - obj->f100 != 0) {
            cl = 0;
        } else {
            cl = 1;
        }
        result[0x4d] = cl;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_130e467d_operator_call

// @f4 0x141293d90  bsmenu/bstinterpolator.h:67
float sinf_2(float);

float EaseInEaseOutInterpolator_operator_call(uint8_t *self,float afPercent)
{
    float v1;
    float v2;

    v1 = sinf_2(afPercent * 3.1415927f + 1.5707964f);
    v1 = (1.0f - v1) * 0.5f;
    if (v1 > 1.0f) {
        return 1.0f;
    }
    v2 = 0.0f;
    if (v1 >= 0.0f) {
        v2 = v1;
    }
    return v2;
}

// @f4 0x141293e60
namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSMaterialDB_1 {
// src: PC_PDB_2019 0x141293e60
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,1>::`scalar deleting destructor'

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear_BSMaterialDB_1(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent_m_pObject;
    uint64_t pChildren;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t pNext;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct BSTArray {
    ~BSTArray() throw() {
        BSTArray_Clear_BSMaterialDB_1(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t HandleA_pBuffer;
    uint64_t slot10;
    uint64_t slot18;
    uint32_t count;
};

// // src: PC_PDB_2019 0x141293e60
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    BSTArray HandlesA;
    uint32_t BusyList;
};

static inline void HeapFree(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* BSQueuedResourceCollection_scalar_deleting_dtor_BSMaterialDB_1(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSMaterialDB_1

// @f4 0x141293ef0
namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSTextureDB_1 {
// src: PC_PDB_2019 0x141293ef0
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1>::`scalar deleting destructor'

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear_BSTextureDB_1(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent_m_pObject;
    uint64_t pChildren;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t pNext;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct BSTArray {
    ~BSTArray() throw() {
        BSTArray_Clear_BSTextureDB_1(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t HandleA_pBuffer;
    uint64_t slot10;
    uint64_t slot18;
    uint32_t count;
};

// // src: PC_PDB_2019 0x141293ef0
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    BSTArray HandlesA;
    uint32_t BusyList;
};

static inline void HeapFree(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* BSQueuedResourceCollection_scalar_deleting_dtor_BSTextureDB_1(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSTextureDB_1

// @f4 0x141293f80
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Inventory3DManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_Inventory3DManager(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Inventory3DManager

// @f4 0x141293fd0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiAVObject_NiNode {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr
{
	NiRefObject* Key;
	char pad08[0x8];
	unsigned __int64 pNext;
};


BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* BSTScatterTableEntry_scalar_deleting_dtor_NiAVObject_NiNode(BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* apThis, unsigned int auiFlags)
{
	apThis->pNext = 0;
	if (NiRefObject* p0 = apThis->Key)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiAVObject_NiNode

// @f4 0x141294040
namespace ns_BSTTuple_BSFixedString_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_BSFixedString_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_bool_scalar_deleting_dtor

// @f4 0x1412940a0
namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSMaterialDB_1 {
// Handles queued resource entries of the material database.
struct Entry;                  // src: PDB 1.10.155
struct EntryQueue;             // src: PDB 1.10.155
struct EntryDBBase;            // src: PDB 1.10.155

extern void BSFixedString_dtor(BSFixedString* str);           // BSFixedString::~BSFixedString  src: PDB 1.10.155
extern void BSResource_EntryQueue_Push_BSShaderData(EntryQueue* queue, Entry* item); // EntryQueue::Push             src: PDB 1.10.155
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry* item);                  // ReleaseEntryAction           src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* initialized, unsigned int* initFence); // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(void* buffer, void* block, bool aligned);    // MemoryManager::Deallocate

extern unsigned char MemoryManager_Instance_cbuffer[];   // MemoryManager instance buffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // MemoryManager init fence
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSMaterialDB;  // material entry database singleton


struct Entry {
    char pad[0xC];
};

// One bucket of the release queue: a lock, its head and its tail link.
struct EntryQueue {
    char lock[8];
    Entry* pHead;
    Entry** ppTail;
};

// The rotating queue of entries waiting to be released: 32 buckets and the step counter.
struct EntryBucketQueue {
    EntryQueue Buckets[32];
    volatile unsigned int uiStep;
};

// Queued resource collection entry: the handle plus the resource name.
struct HandleEntry {
    Entry* pEntry;
    BSFixedString Name;
};

struct EntryDBBase {
    char pad[0x100700];
    EntryBucketQueue ReleaseQueue;
};

// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,1>::HandleEntry::`scalar deleting destructor'
// src: PDB 1.10.155
HandleEntry* BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSMaterialDB_1(HandleEntry* this_, int deleteFlag)
{
    BSFixedString_dtor(&this_->Name);
    Entry* pEntry = this_->pEntry;
    if (pEntry)
    {
        EntryDBBase* db = (EntryDBBase*)BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
        {
            unsigned int bucket = db->ReleaseQueue.uiStep + 31;
            bucket &= 0x1F;
            BSResource_EntryQueue_Push_BSShaderData(&db->ReleaseQueue.Buckets[bucket], pEntry);
        }
    }
    if (deleteFlag & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this_, false);
    }
    return this_;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSMaterialDB_1

// @f4 0x141294150
namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSTextureDB_1 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Bucket {
    uint64_t unk00;
    uint64_t pHead;
    uint64_t ppTail;
};

struct Registry {
    uint8_t unk00[0x22700];
    Bucket buckets[64];
    volatile uint32_t nextIndex;
};

extern Registry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

extern "C" void BSFixedString_dtor(void* apString);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apObject);
extern "C" void BSResource_EntryQueue_Push_NiTexture(void* apBucket, void* apObject);
extern "C" void MemoryManager_UpdateInitState(uint64_t* apBuffer, int* apFence);
extern "C" void MemoryManager_Deallocate(uint64_t* apBuffer, void* apObject, bool abFlag);

struct BSQueuedResourceCollection_HandleEntry {
    void* Handle;
    uint64_t Name;

    void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSTextureDB_1(uint32_t flags);
};

// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1>::HandleEntry::`scalar deleting destructor' in the 2019 PC symbols; placeholder name kept (deleting destructor with 1 parameters)
void* BSQueuedResourceCollection_HandleEntry::BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSTextureDB_1(uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(this) + 8);

    void* object = Handle;
    if (object != 0) {
        Registry* registry = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(object)) {
            uint32_t index = registry->nextIndex + 0x3f;
            index &= 0x3f;
            BSResource_EntryQueue_Push_NiTexture(&registry->buckets[index], object);
        }
    }

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }

    return this;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSTextureDB_1

// @f4 0x141294200
namespace ns_Inventory3DManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Inventory3DManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Inventory3DManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Inventory3DManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Inventory3DManager_scalar_deleting_dtor

// @f4 0x141294260
namespace ns_LoadedInventoryModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BaseLoadedInventoryModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadedInventoryModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BaseLoadedInventoryModel_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_LoadedInventoryModel_scalar_deleting_dtor

// @f4 0x1412942c0
namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_scalar_deleting_dtor

// @f4 0x141294320
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1412945a0  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_Add {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString move constructor)
class BSFixedString {
public:
    BSFixedString(BSFixedString&& other) throw();

    const char* data;
};

// A string and a flag.  src: PC_PDB_2019 BSTTuple<BSFixedString,bool>
struct Unknown_Tuple {
    Unknown_Tuple(Unknown_Tuple&& other) : first(static_cast<BSFixedString&&>(other.first)), second(other.second) {}

    BSFixedString first;
    bool second;
};

// A BSTArray of string/flag pairs on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Moves amValue into a new entry at the end and returns its index.
    // src: PC_PDB_2019 0x1412945a0 (BSTArray<BSTTuple<BSFixedString,bool>,BSTArrayHeapAllocator>::Add)
    uint32_t BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_Add(Unknown_Tuple&& amValue);
};

uint32_t Unknown_Array::BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_Add(Unknown_Tuple&& amValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t iindex = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Tuple));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<Unknown_Tuple*>(data) + iindex) Unknown_Tuple(static_cast<Unknown_Tuple&&>(amValue));
    return iindex;
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_Add

// @f4 0x141294630  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSMaterialDB_24 {
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[];  // BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24>> vftable  // src: PDB 1.10.155

// BSFixedString's copy constructor holds a reference to the pool entry.  // src: PDB 1.10.155
void BSFixedString_ctor_3(BSFixedString* aDestination, const BSFixedString* aSource);

// A queued resource handle together with its name and busy state.  // src: PDB 1.10.155
struct HandleEntry {
    void* pEntry;             // Handle.pEntry
    BSFixedString Name;
    uint32_t NextBusy;
};

// The small-array buffer: 24 in-object bytes, or a pointer to the heap block.  // src: PDB 1.10.155
struct SmallArrayHeap24Core {
    uint32_t Core;            // bit 31: inline buffer in use; bits 0..30: capacity
    uint32_t pad;
    union {
        HandleEntry* pExternal;
        HandleEntry internalBuffer[1];
    } Buffer;
};

// BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<24>>  // src: PDB 1.10.155
struct BSTArray {
    SmallArrayHeap24Core ExtendedBuffer;  // +0x00
    BSTArrayBase Base;                    // +0x20
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24>>  // src: PDB 1.10.155
struct SmallArray24Functor {
    const unsigned char* vftable;
    BSTArray* allocator;

    SmallArray24Functor(BSTArray* a)
        : vftable(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable), allocator(a) {}
};

// BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<24>>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_BSMaterialDB_24(BSTArray* aArray, HandleEntry* amValue)
{
    uint32_t core = aArray->ExtendedBuffer.Core;
    SmallArray24Functor functor(aArray);
    uint32_t iindex = aArray->Base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        core & 0x7FFFFFFF, 24);
    functor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

    HandleEntry* buffer;
    if ((aArray->ExtendedBuffer.Core & 0x80000000u) != 0)
        buffer = aArray->ExtendedBuffer.Buffer.internalBuffer;
    else
        buffer = aArray->ExtendedBuffer.Buffer.pExternal;

    HandleEntry* ploc = buffer + iindex;
    if (ploc != nullptr) {
        ploc->pEntry = amValue->pEntry;
        amValue->pEntry = nullptr;
        BSFixedString_ctor_3(&ploc->Name, &amValue->Name);
        ploc->NextBusy = amValue->NextBusy;
        amValue->NextBusy = 0xFFFFFFFF;
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSMaterialDB_24

// @f4 0x141294850  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSFixedString_bool {
struct BSTTupleBSFixedStringBool;  // BSTTuple<BSFixedString,bool>

// BSTArray<BSTTuple<BSFixedString,bool>, BSTArrayHeapAllocator>
struct BSTTupleBSFixedStringBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSFixedStringBoolArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSFixedString,bool>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSFixedString_bool

// @f4 0x141294890  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSMaterialDB_1 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSMaterialDB_1();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSMaterialDB_1()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_BSMaterialDB_1

// @f4 0x1412948d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTextureDB_1 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSTextureDB_1();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSTextureDB_1()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTextureDB_1

// @f4 0x141294910  bscore/BSTArray.inl:731
namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_AddUninitialized {
struct LoadedInventoryModel;  // LoadedInventoryModel

// BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>
struct LoadedInventoryModelArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LoadedInventoryModelArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 160  /* sizeof(LoadedInventoryModel) */);
}
}   // namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141294950  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_Inventory3DManager {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_Inventory3DManager(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_Inventory3DManager

// @f4 0x141294a40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_Clear {
struct FixedStringEntry
{
    const char* text;
    const char* translatedText;
};

struct StringArray
{
    FixedStringEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

void BSFixedString_dtor(FixedStringEntry* entry);
void BSTArrayHeapAllocator_Deallocate(StringArray* array);

void BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_Clear(StringArray* array, bool abFreeMemory)
{
    FixedStringEntry* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSFixedString_dtor(entry);
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_Clear

// @f4 0x141294c50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_Clear {
struct BSTArray_LoadedInventoryModel
{
    void* pBuffer;
    void* allocator;
    uint32_t iSize;
};

void BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_DestructItems(BSTArray_LoadedInventoryModel* array, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(BSTArray_LoadedInventoryModel* array);

void BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_Clear(BSTArray_LoadedInventoryModel* array, bool abFreeMemory)
{
    if (array->pBuffer)
    {
        BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_DestructItems(array, 0, array->iSize);
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(array);
        array->iSize = 0;
    }
}
}   // namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_Clear

// @f4 0x141294ce0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_Inventory3DManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_Inventory3DManager(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_Inventory3DManager

// @f4 0x141294d60  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_DestructItems {
void BSFixedString_dtor(void* entry);

struct Entry
{
    void* First;
    void* unk08;
};

struct BSTArray_BSTTuple_BSFixedString_bool
{
    Entry* pBuffer;
};

void BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_DestructItems(BSTArray_BSTTuple_BSFixedString_bool* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* ploc = &owner->pBuffer[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSFixedString_dtor(ploc);
        ++ploc;
    }
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_bool_BSTArrayHeapAllocator_DestructItems

// @f4 0x141294f90  bsmain/BSQueuedResourceCollection.h:237
namespace ns_BSQueuedResourceCollection_DoClearHandles_BSMaterialDB_1 {
void BSTArray_Clear_BSMaterialDB_1(void*, bool);

void BSQueuedResourceCollection_DoClearHandles_BSMaterialDB_1(void* apArg1)
{
    BSTArray_Clear_BSMaterialDB_1((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace ns_BSQueuedResourceCollection_DoClearHandles_BSMaterialDB_1

// @f4 0x141294fa0  bsmain/BSQueuedResourceCollection.h:237
namespace ns_BSQueuedResourceCollection_DoClearHandles_BSTextureDB_1 {
void BSTArray_Clear_BSTextureDB_1(void*, bool);

void BSQueuedResourceCollection_DoClearHandles_BSTextureDB_1(void* apArg1)
{
    BSTArray_Clear_BSTextureDB_1((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace ns_BSQueuedResourceCollection_DoClearHandles_BSTextureDB_1

// @f4 0x141294fb0  bsmain/BSQueuedResourceCollection.h:260
namespace ns_BSQueuedResourceCollection_DoForceLoad_BSMaterialDB_1 {
struct BSQueuedResourceCollection { char pad00[0x78]; unsigned int uiBusyCount; };   // the members used here

void BSQueuedResourceCollection_ProcessBusyHandles_lambda_da656769(void* apThis, void* apOut);

void BSQueuedResourceCollection_DoForceLoad_BSMaterialDB_1(BSQueuedResourceCollection* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_da656769(apThis, acBuffer);
	apThis->uiBusyCount = 0;
}
}   // namespace ns_BSQueuedResourceCollection_DoForceLoad_BSMaterialDB_1

// @f4 0x141294fd0  bsmain/BSQueuedResourceCollection.h:260
namespace ns_BSQueuedResourceCollection_DoForceLoad_BSTextureDB_1 {
struct BSQueuedResourceCollection { char pad00[0x78]; unsigned int uiBusyCount; };   // the members used here

void BSQueuedResourceCollection_ProcessBusyHandles_lambda_31a88824(void* apThis, void* apOut);

void BSQueuedResourceCollection_DoForceLoad_BSTextureDB_1(BSQueuedResourceCollection* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_31a88824(apThis, acBuffer);
	apThis->uiBusyCount = 0;
}
}   // namespace ns_BSQueuedResourceCollection_DoForceLoad_BSTextureDB_1

// @f4 0x141294ff0  bsmain/BSQueuedResourceCollection.h:234
namespace ns_BSQueuedResourceCollection_DoGetBusyHandleCount_BSMaterialDB_1 {
// addr: 0x1402e6b20
// src: public symbol PC_PDB_2019 0x1402e6b20
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::DoGetBusyHandleCount()

struct QueuedEntry {
    char pad00[0xC];
    volatile uint32_t uiFlags;
};

struct QueuedElement {
    QueuedEntry* pEntry;
    void* pData;
    uint32_t uiNext;
    uint32_t pad14;
};

struct QueuedElementArray {
    uint32_t uiCapacity;
    uint32_t pad04;
    union {
        QueuedElement* pHeap;
        char kLocal[sizeof(QueuedElement)];
    };
};

struct BSQueuedResourceCollection {
    void* vtable;
    char pad08[0x70];
    uint32_t uiBusyCount;
    char pad7C[0xC];
    QueuedElementArray HandlesA_ExtendedBuffer;
    char padA8[0x8];
    uint32_t BusyList;
};

unsigned int BSQueuedResourceCollection_DoGetBusyHandleCount_BSMaterialDB_1(BSQueuedResourceCollection* self)
{
    uint32_t* pLink = &self->BusyList;
    uint32_t index;
    while ((index = *pLink) != 0xFFFFFFFFu) {
        QueuedElement* pData = (self->HandlesA_ExtendedBuffer.uiCapacity & 0x80000000u) ? (QueuedElement*)self->HandlesA_ExtendedBuffer.kLocal : self->HandlesA_ExtendedBuffer.pHeap;
        QueuedEntry* pEntry = pData[index].pEntry;
        bool bBusy = false;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            bBusy = state == 0x10000000u || state == 0x20000000u;
        }
        if (bBusy) {
            pData = (self->HandlesA_ExtendedBuffer.uiCapacity & 0x80000000u) ? (QueuedElement*)self->HandlesA_ExtendedBuffer.kLocal : self->HandlesA_ExtendedBuffer.pHeap;
            pLink = &pData[index].uiNext;
        } else {
            pData = (self->HandlesA_ExtendedBuffer.uiCapacity & 0x80000000u) ? (QueuedElement*)self->HandlesA_ExtendedBuffer.kLocal : self->HandlesA_ExtendedBuffer.pHeap;
            *pLink = pData[index].uiNext;
            --self->uiBusyCount;
        }
    }
    return self->uiBusyCount;
}
}   // namespace ns_BSQueuedResourceCollection_DoGetBusyHandleCount_BSMaterialDB_1

// @f4 0x141295090  bsmain/BSQueuedResourceCollection.h:234
namespace ns_BSQueuedResourceCollection_DoGetBusyHandleCount_BSTextureDB_1 {
// addr: 0x1402e6b20
// src: public symbol PC_PDB_2019 0x1402e6b20
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::DoGetBusyHandleCount()

struct QueuedEntry {
    char pad00[0xC];
    volatile uint32_t uiFlags;
};

struct QueuedElement {
    QueuedEntry* pEntry;
    void* pData;
    uint32_t uiNext;
    uint32_t pad14;
};

struct QueuedElementArray {
    uint32_t uiCapacity;
    uint32_t pad04;
    union {
        QueuedElement* pHeap;
        char kLocal[sizeof(QueuedElement)];
    };
};

struct BSQueuedResourceCollection {
    void* vtable;
    char pad08[0x70];
    uint32_t uiBusyCount;
    char pad7C[0xC];
    QueuedElementArray HandlesA_ExtendedBuffer;
    char padA8[0x8];
    uint32_t BusyList;
};

unsigned int BSQueuedResourceCollection_DoGetBusyHandleCount_BSTextureDB_1(BSQueuedResourceCollection* self)
{
    uint32_t* pLink = &self->BusyList;
    uint32_t index;
    while ((index = *pLink) != 0xFFFFFFFFu) {
        QueuedElement* pData = (self->HandlesA_ExtendedBuffer.uiCapacity & 0x80000000u) ? (QueuedElement*)self->HandlesA_ExtendedBuffer.kLocal : self->HandlesA_ExtendedBuffer.pHeap;
        QueuedEntry* pEntry = pData[index].pEntry;
        bool bBusy = false;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            bBusy = state == 0x10000000u || state == 0x20000000u;
        }
        if (bBusy) {
            pData = (self->HandlesA_ExtendedBuffer.uiCapacity & 0x80000000u) ? (QueuedElement*)self->HandlesA_ExtendedBuffer.kLocal : self->HandlesA_ExtendedBuffer.pHeap;
            pLink = &pData[index].uiNext;
        } else {
            pData = (self->HandlesA_ExtendedBuffer.uiCapacity & 0x80000000u) ? (QueuedElement*)self->HandlesA_ExtendedBuffer.kLocal : self->HandlesA_ExtendedBuffer.pHeap;
            *pLink = pData[index].uiNext;
            --self->uiBusyCount;
        }
    }
    return self->uiBusyCount;
}
}   // namespace ns_BSQueuedResourceCollection_DoGetBusyHandleCount_BSTextureDB_1

// @f4 0x141295130  bsmain/BSQueuedResourceCollection.h:213
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_fc345401(void* apThis, int* apValue);

void BSQueuedResourceCollection_DoOnRequeue_BSMaterialDB_1(void* apThis, void* aeOldPriority, int aeNewPriority)
{
	int iValue = aeNewPriority;
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_fc345401(apThis, &iValue);
}

// @f4 0x141295150  bsmain/BSQueuedResourceCollection.h:213
namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSTextureDB_1 {
struct Value
{
    Value(uint32_t v) : value(v) {}
    Value(const Value& o) : value(o.value) {}
    uint32_t value;
};

void BSQueuedResourceCollection_ProcessBusyHandles_lambda_713cfb1c(void* self, Value value);

void BSQueuedResourceCollection_DoOnRequeue_BSTextureDB_1(void* self, void* aeOldPriority, uint32_t aeNewPriority)
{
    BSQueuedResourceCollection_ProcessBusyHandles_lambda_713cfb1c(self, Value(aeNewPriority));
}
}   // namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSTextureDB_1

// @f4 0x141295170  bsmain/BSQueuedResourceCollection.h:230
namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSMaterialDB_1 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_IEntryDB_RegisterPostFlushNotify(void* manager, void* field, uint8_t flag);

void BSQueuedResourceCollection_DoRegisterPostFlush_BSMaterialDB_1(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    BSResource_IEntryDB_RegisterPostFlushNotify(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, field, object->unknown00f);
}
}   // namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSMaterialDB_1

// @f4 0x141295190  bsmain/BSQueuedResourceCollection.h:230
namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSTextureDB_1 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_IEntryDB_RegisterPostFlushNotify(void* manager, void* field, uint8_t flag);

void BSQueuedResourceCollection_DoRegisterPostFlush_BSTextureDB_1(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    BSResource_IEntryDB_RegisterPostFlushNotify(BSTSingletonSDMBase_pinstanceS_BSTextureDB, field, object->unknown00f);
}
}   // namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSTextureDB_1

// @f4 0x1412951b0  bscore/BSTScatterTable.h:1340
struct SourceContainer
{
    uint8_t unk00[0x20];
    uint64_t pTable;
};

struct ResultStruct
{
    uint64_t pCurr;
    uint64_t pEnd;
};

extern "C" ResultStruct* BSTScatterTableBase_EndImpl_Inventory3DManager(SourceContainer* self, ResultStruct* out_result)
{
    uint64_t base_ptr = self->pTable;

    if (base_ptr != 0)
    {
        uint32_t count = *(uint32_t*)&self->unk00[0x04];
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        uint64_t element_ptr = base_ptr + offset;

        out_result->pCurr = element_ptr;
        out_result->pEnd = element_ptr;
        return out_result;
    }

    out_result->pCurr = 0;
    out_result->pEnd = 0;
    return out_result;
}

// @f4 0x1412951e0  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_NiAVObject {
struct ScatterIterator
{
    ScatterEntry* entry;
    ScatterEntry* end;

    ScatterIterator(ScatterEntry* first, ScatterEntry* last) : entry(first), end(last) {}
};

struct BSTScatterTableBase
{
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
    void* pThreadScrapHeap;
    ScatterEntry* pTable;

    ScatterIterator BSTScatterTableBase_EndImpl_NiAVObject();
};

// end(): an iterator positioned one past the last bucket.
ScatterIterator BSTScatterTableBase::BSTScatterTableBase_EndImpl_NiAVObject()
{
    ScatterEntry* pend = pTable ? pTable + uiSize : 0;
    return ScatterIterator(pend, pend);
}
}   // namespace ns_BSTScatterTableBase_EndImpl_NiAVObject

// @f4 0x141295210  bsmain/BSQueuedResourceCollection.h:249
struct ClearVisitor {
};

struct PendingQueue {
    uint64_t unk00;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent;
    uint64_t pChildren;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t pNext;
    uint32_t uiBusyCount;
    uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_da656769(ClearVisitor& visitor);
    void BSQueuedResourceCollection_ForceLoad_BSMaterialDB_1();
};

// Drains every pending entry, then resets the pending count.
void PendingQueue::BSQueuedResourceCollection_ForceLoad_BSMaterialDB_1()
{
    ClearVisitor visitor;
    BSQueuedResourceCollection_ProcessBusyHandles_lambda_da656769(visitor);
    uiBusyCount = 0;
}

// @f4 0x141295230  bsmain/BSQueuedResourceCollection.h:249
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_31a88824(void* apThis, void* apOut);

void BSQueuedResourceCollection_ForceLoad_BSTextureDB_1(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_31a88824(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}

// @f4 0x141295250  bsmain/BSQueuedResourceCollection.h:182
namespace ns_BSQueuedResourceCollection_GenerateKey_BSMaterialDB_1 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct {
        uint16_t sequence;
        uint16_t serialLow;
        uint16_t serialHigh;
        uint8_t type;
        uint8_t priority;
    } parts;
};

class QueuedFile {
protected:
    virtual void GenerateKey();
    QueueKey key;
};

class BSQueuedResourceCollectionBase : public QueuedFile {};
namespace BSResource { template <class Traits> class EntryDB; }
namespace BSMaterialDB { struct DBTraits; }

template <class Database, unsigned Capacity>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    virtual void GenerateKey();
};

// src: PC_PDB_2019 0x141295250
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::GenerateKey()
{
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) +
                ((uint64_t(1) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_BSQueuedResourceCollection_GenerateKey_BSMaterialDB_1

// @f4 0x1412952a0  bsmain/BSQueuedResourceCollection.h:182
namespace ns_BSQueuedResourceCollection_GenerateKey_BSTextureDB_1 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey iKey;
};

// src: PC_PDB_2019 0x1412952a0
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = iKey.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    iKey.value = static_cast<unsigned short>(sequence) + ((uint64_t(1) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_BSQueuedResourceCollection_GenerateKey_BSTextureDB_1

// @f4 0x1412952f0  bsmenu/bstinterpolator.inl:49
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSTInterpolator_GetCurrent_RotationPositionInfo {
#define NIPOINT3_SPECIAL_MEMBERS


// src: PC_PDB_2019 0x1412952f0
struct RotationPositionInfo {
    RotationPositionInfo(const RotationPositionInfo& other)
        : Position(other.Position.x, other.Position.y, other.Position.z),
          Rotation(other.Rotation)
    {}

    NiPoint3 Position;
    NiQuaternion Rotation;
};


// src: PC_PDB_2019 0x141290610
template <class T>
class GetCurrentRotationPositionFunctor {
public:
    template <class U>
    void operator()(U& aCurrent, U aStart, U aFinish, float aInterpolation) const;
};

// src: PC_PDB_2019 0x1412952f0
template <class T, class Interpolator, template <class> class CurrentFunctor>
class BSTInterpolator {
public:
    void GetCurrent(T& aCurrent);

protected:
    float GetInterpolationValue(); // src: PC_PDB_2019 0x1412953e0

private:
    Interpolator Interpolate;
    CurrentFunctor<T> GetCurr;
    T Start;
    T Finish;
    float fDuration;
    float fStartTime;
    bool bFinished;
};

// src: PC_PDB_2019 0x1412952f0
template <>
void BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator,
    GetCurrentRotationPositionFunctor>::GetCurrent(RotationPositionInfo& aCurrent)
{
    GetCurr(aCurrent, Start, Finish, GetInterpolationValue());
}
}   // namespace ns_BSTInterpolator_GetCurrent_RotationPositionInfo
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1412953e0  bsmenu/bstinterpolator.inl:81
namespace ns_BSTInterpolator_GetInterpolationValue_RotationPositionInfo {
extern uint64_t appTimer_uiLastTime;

class GetCurrentRotationPositionFunctor {};
class EaseInEaseOutInterpolator {
public:
    float operator()(float fraction) const {
        const float pi = 3.14159265358979323846f;
        return (1.0f - sinf(fraction * pi + pi / 2)) * 0.5f;
    }
};

template<class T, class Ease, class ReadCurrent>
class BSTInterpolator {
protected:
    float GetInterpolationValue();
    Ease Interpolate;
    ReadCurrent GetCurr;
    T Start, Finish;
    float fDuration, fStartTime;
    bool bFinished;
};

// src: PC_PDB_2019 0x1412953e0
template<>
float BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor>::GetInterpolationValue()
{
    if (bFinished)
        return 1.0f;
    float fraction = 1.0f;
    float current = static_cast<float>(appTimer_uiLastTime);
    float end = fStartTime + fDuration;
    if (!(current >= end))
        fraction = (current - fStartTime) / (end - fStartTime);
    bFinished = current >= end;
    float value = Interpolate(fraction);
    if (value > 1.0f)
        value = 1.0f;
    else if (!(value >= 0.0f))
        value = 0.0f;
    return value;
}
}   // namespace ns_BSTInterpolator_GetInterpolationValue_RotationPositionInfo

// @f4 0x1412954c0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_Inventory3DManager {
struct BSTScatterTableEntry
{
    uint64_t Item;     // 00
    BSTScatterTableEntry* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_Inventory3DManager(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Inventory3DManager

// @f4 0x141295510  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode*>: one slot of the hash table.
struct NiPointerNiAVObjectNiNodeEntry {
    void* Key;
    void* Value;
    NiPointerNiAVObjectNiNodeEntry* pNext;
};

// BSTScatterTableKernel for keys NiPointer<NiAVObject> and values NiNode*: the counts of a hash table.
struct NiPointerNiAVObjectNiNodeEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiPointerNiAVObjectNiNodeEntry* GetNewEntry(NiPointerNiAVObjectNiNodeEntry* apTable);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiPointerNiAVObjectNiNodeEntry* NiPointerNiAVObjectNiNodeEntryKernel::GetNewEntry(NiPointerNiAVObjectNiNodeEntry* apTable)
{
    NiPointerNiAVObjectNiNodeEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}

// @f4 0x141295620  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_Inventory3DManager_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Inventory3DManager_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Inventory3DManager_Hash

// @f4 0x1412956a0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 160);
}
}   // namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_InitialReserve

// @f4 0x141295740  bscore/BSTArray.inl:1478
namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_MoveItems {
struct LoadedInventoryModel;  // LoadedInventoryModel

// BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>
struct LoadedInventoryModelArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LoadedInventoryModelArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 160  /* sizeof(LoadedInventoryModel) */);
}
}   // namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_MoveItems

// @f4 0x141295770  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_Inventory3DManager {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Inventory3DManager()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Inventory3DManager

// @f4 0x141295780  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiAVObject_NiNode {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_NiNode()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiAVObject_NiNode

// @f4 0x141295790  game/interface/Interface3DRenderer.h:167
struct UnknownRecord
{
    int unk00;
    int unk04;
    int ColorFXInfosA_iAllocSize;
    int unk0c;
    int ColorFXInfosA_iSize;
    int unk14;
    int unk18;
    int unk1c;
    int BackgroundFXInfosA_iAllocSize;
    int unk24;
    int BackgroundFXInfosA_iSize;
    int unk2c;
    int CachedQuadsLock_uiWriterThread;
    int CachedQuadsLock_uiLock;
    float ClearColor_r;
    float ClearColor_g;
    float ClearColor_b;
    float ClearColor_a;
    float OpacityAlpha;
    unsigned char bEnabled;
    unsigned char _Offscreen3DEnabled;
};
void Interface3D_Renderer_Offscreen_Enable3D(UnknownRecord* record, unsigned char aFlag)
{
    record->_Offscreen3DEnabled = aFlag;
}

// @f4 0x1412957a0  bsmain/BSQueuedResourceCollection.h:244
// Does nothing (an empty override or callback).
void BSQueuedResourceCollection_OnErrorImpl_BSMaterialDB_1_BSShaderData()
{
}

// @f4 0x1412957b0  bsmain/BSQueuedResourceCollection.h:244
// Does nothing (an empty override or callback).
void BSQueuedResourceCollection_OnErrorImpl_BSTextureDB_1_NiTexture()
{
}

// @f4 0x1412957c0  game/interface/Inventory3DManager.h:94
namespace ns_Inventory3DManager_QActive {
class TESObjectREFR;
struct Inventory3DManager {
    char m_pad_0x0[0xb0];
    TESObjectREFR* pTempRef;
    bool QActive();
};

bool Inventory3DManager::QActive() { return pTempRef != 0; }
}   // namespace ns_Inventory3DManager_QActive

// @f4 0x1412957d0  game/interface/Inventory3DManager.h:266
namespace ns_nsInventory3DManager_NewInventoryMenuItemLoadTask_QBound {
class TESBoundObject;
struct NewInventoryMenuItemLoadTask {
    uint8_t pad0[0xd8];
    void* pBound;
    void* QBound();
};

void* NewInventoryMenuItemLoadTask::QBound()
{
    return pBound;
}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemLoadTask_QBound

// @f4 0x1412957e0  shared/tesforms/gameplay/BGSTransform.h:72
struct BGSTransform {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
    void* QData();
};

void* BGSTransform::QData() {
    return &unk20;
}

// @f4 0x1412957f0  bsmenu/bstinterpolator.h:40
namespace ns_BSTInterpolator_QFinished {
struct BSTInterpolator {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    float fStartTime;
    uint8_t bFinished;
};

unsigned int BSTInterpolator_QFinished(BSTInterpolator* self) {
    return self->bFinished;
}
}   // namespace ns_BSTInterpolator_QFinished

// @f4 0x141295800  game/interface/Inventory3DManager.h:122
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Inventory3DManager_QInputEnabled(layout::Inventory3DManager* self)
{
    uint8_t value1 = self->DisableInputUserCount;
    bool value2 = value1 == 0;
    return value2;
}

// @f4 0x141295810  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_NiPointer_NiAVObject_NiNode_QKey(void* value)
{
    return value;
}

// @f4 0x141295820  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_Inventory3DManager(void* value)
{
    return value;
}

// @f4 0x141295830  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_NiAVObject_NiNode(void* value)
{
    return value;
}

// @f4 0x141295840  bscore/bstset.h:32
// Returns the pointer it is given (an identity accessor).
void* BSTSetKeyValuePolicy_Inventory3DManager_Inventory3DManager_QKey(void* object)
{
    return object;
}

// @f4 0x141295850  game/interface/Inventory3DManager.h:268
namespace ns_nsInventory3DManager_NewInventoryMenuItemLoadTask_QModelHandles {
    struct NewInventoryMenuItemLoadTask { char m_pad[1];
    NewInventoryMenuItemLoadTask* QModelHandles();
};
NewInventoryMenuItemLoadTask* NewInventoryMenuItemLoadTask::QModelHandles() { return (NewInventoryMenuItemLoadTask*)(this + 0x88); }
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemLoadTask_QModelHandles

// @f4 0x141295860  bsmain/BSQueuedResourceCollection.h:227
namespace ns_BSQueuedResourceCollection_QRequestedHandles_BSMaterialDB {
struct Obj { char m_pad[1]; };
Obj* BSQueuedResourceCollection_QRequestedHandles_BSMaterialDB(Obj* self) { return (Obj*)(self + 0x88); }
}   // namespace ns_BSQueuedResourceCollection_QRequestedHandles_BSMaterialDB

// @f4 0x141295870  bsmain/BSQueuedResourceCollection.h:224
namespace ns_BSQueuedResourceCollection_QRequestedHandles_Inventory3DManager {
struct Obj { char m_pad[1]; };
Obj* BSQueuedResourceCollection_QRequestedHandles_Inventory3DManager(Obj* self) { return (Obj*)(self + 0x88); }
}   // namespace ns_BSQueuedResourceCollection_QRequestedHandles_Inventory3DManager

// @f4 0x141295880  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_NiNode {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_NiNode(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_NiNode

// @f4 0x141295890  bscore/bstset.h:91
namespace ns_BSTSetBase_QSize_BSFixedString {
struct BSTSetBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTSetBase_QSize_BSFixedString(BSTSetBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTSetBase_QSize_BSFixedString

// @f4 0x1412958a0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_NiNode {
struct BSTScatterTableBase {
    int unk00;
    int uiSize;
    int uiFree;
};

// Difference between the two counters held by the object.
int BSTScatterTableBase_QSizeImpl_NiNode(BSTScatterTableBase* obj)
{
    return obj->uiSize - obj->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_NiNode

// @f4 0x1412958b0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BSFixedString_BSTSetKeyValuePolicy {
struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_BSFixedString_BSTSetKeyValuePolicy(const BSTScatterTableBase* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x1412958c0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_Inventory3DManager {
extern char BSTScatterTableKernel_deadbeef_Inventory3DManager;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_Inventory3DManager() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_Inventory3DManager() const
{
    return &BSTScatterTableKernel_deadbeef_Inventory3DManager;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_Inventory3DManager

// @f4 0x1412958d0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_NiAVObject_NiNode {
extern char BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_NiAVObject_NiNode() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_NiAVObject_NiNode() const
{
    return &BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_NiAVObject_NiNode

// @f4 0x1412958e0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_NiPointer_NiAVObject_NiNode_QValue {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_NiPointer_NiAVObject_NiNode_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_NiPointer_NiAVObject_NiNode_QValue

// @f4 0x1412958f0  bscore/BSTScatterTable.h:78
void* BSTScatterTableEntry_QValue_Inventory3DManager(void* value)
{
    return value;
}

// @f4 0x141295900  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_NiAVObject_NiNode {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_NiAVObject_NiNode(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_NiAVObject_NiNode

// @f4 0x141295910  bscore/bstset.h:33
void* BSTSetKeyValuePolicy_Inventory3DManager_Inventory3DManager_QValue(void* value)
{
    return value;
}

// @f4 0x141295920  bscore/BSTArray.inl:328
namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_RBegin {
struct BSTArray_LoadedInventoryModel;
struct Arg1;

struct BSTArray_LoadedInventoryModel
{
	unsigned __int64 pBuffer;
	char pad08[0x8];
	unsigned int iSize;
};

struct Arg1
{
	unsigned __int64 pCurrent;
};

Arg1* BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_RBegin(BSTArray_LoadedInventoryModel* apThis, Arg1* apArg1)
{
	if (!apThis->iSize)
	{
	apArg1->pCurrent = 0;
	return apArg1;
	}
	apArg1->pCurrent = (((unsigned __int64)(apThis->iSize - 1) * 5) << 5) + apThis->pBuffer;
	return apArg1;
}
}   // namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_RBegin

// @f4 0x141295950  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Inventory3DManager {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned __int64 Item;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_Inventory3DManager
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_Inventory3DManager_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_Inventory3DManager* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_Inventory3DManager(Table_BSTScatterTableBase_Rehash_Inventory3DManager* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->Item, 0);
                BSTScatterTableKernel_SetAt_Inventory3DManager_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Inventory3DManager

// @f4 0x141295a60  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiAVObject_NiNode {
// Element of the hashed array (0x18 bytes).
struct BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr {
    void* Key;
    void* Value;
    void* pNext;
};

// Stand-in (Q5 flagged until include/ has the class).
class BSTScatterTableBase {
public:
    uint32_t unk00;         // +0x00
    uint32_t uiSize;           // +0x04 count
    uint32_t uiFree;           // +0x08
    uint32_t uiLastFree;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* pThreadScrapHeap;              // +0x18 allocator context
    BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* pTable;     // +0x20 data

    void BSTScatterTableBase_Rehash_NiAVObject_NiNode();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager_2(BSTScatterTableBase*, BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr*, int, BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr*);
extern void ScrapHeap_Deallocate(void*, void*);

void BSTScatterTableBase::BSTScatterTableBase_Rehash_NiAVObject_NiNode()
{
    uint32_t count = uiSize;
    BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* poldTable = pTable;
    uint32_t uinewsize = count ? count * 2 : 8;
    BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* data = (BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr*)ScrapHeap_Allocate(pThreadScrapHeap, (uint64_t)uinewsize * sizeof(BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr), 16);
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = data;
    uiLastFree = uinewsize;
    if (data) {
        BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* q = data;
        for (uint32_t i = uinewsize; i != 0; --i) {
            q->pNext = 0;
            ++q;
        }
    }
    if (poldTable) {
        BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr* pentry = poldTable;
        uint32_t uioldsize = count;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->pNext) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager_2(this, pTable, h, pentry);
            }
            ++pentry;
        }
        ScrapHeap_Deallocate(pThreadScrapHeap, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiAVObject_NiNode

// @f4 0x141295b30  bscore/BSTArray.inl:1040
namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_Remove {
extern void BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_DestructItems(uint8_t*, uint32_t, uint32_t);

// src: REASONED destroys the selected elements before moving the survivors and updating the count.
void DestroyAndEraseRangeOfItemSizeA0(uint8_t* fields, uint32_t aiIndex, uint32_t aiHowMany) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    if (aiHowMany == entries->size) {
        if (heap->data) {
            BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_DestructItems(fields, 0, entries->size);
            entries->size = 0;
        }
        return;
    }
    BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_DestructItems(fields, aiIndex, aiHowMany);
    uint32_t remaining = entries->size - aiIndex - aiHowMany;
    entries->MoveItems(heap->data, aiIndex, aiIndex + aiHowMany, remaining, 0xa0);
    entries->size -= aiHowMany;
}
}   // namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_Remove

// @f4 0x141295bc0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_Inventory3DManager {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_Inventory3DManager(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_Inventory3DManager(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_Inventory3DManager(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_Inventory3DManager

// @f4 0x141295be0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSFixedString_BSTSetKeyValuePolicy {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSTSetKeyValuePolicy(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BSFixedString_BSTSetKeyValuePolicy(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSTSetKeyValuePolicy(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x141295c00  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_Inventory3DManager {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_Inventory3DManager(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement_Inventory3DManager(UnkOwner* owner, uint64_t* arElem)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *arElem, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_Inventory3DManager(table, table->pTable, hash, arElem, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_Inventory3DManager

// @f4 0x141295c50  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_BSFixedString {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSTSetKeyValuePolicy(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement_BSFixedString(UnkOwner* owner, uint64_t* arElem)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *arElem, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSTSetKeyValuePolicy(table, table->unk20, hash, arElem, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_BSFixedString

// @f4 0x141295ca0  bscore/BSTScatterTable.h:1159
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_Inventory3DManager(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_Inventory3DManager(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_Inventory3DManager(a_map, a_map->entries, hash, a_key, &result);
}

// @f4 0x141295cf0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSFixedString_BSTSetKeyValuePolicy {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSTSetKeyValuePolicy(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSFixedString_BSTSetKeyValuePolicy(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSTSetKeyValuePolicy(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x141295d50  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_Inventory3DManager_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry
{
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline BSTScatterTableEntry* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry* entries)
{
    BSTScatterTableEntry* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_Inventory3DManager_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry)
{
    if (entries) {
    BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Item, 0);
    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Inventory3DManager_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x141295ef0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager_2 {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiAVObject_NiNode(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager_2(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_NiAVObject_NiNode(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager_2

// @f4 0x141296040  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_Inventory3DManager_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_Inventory3DManager_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_Inventory3DManager(HashMap* map);

void BSTScatterTableBase_SetAtImpl_Inventory3DManager_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_Inventory3DManager_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_Inventory3DManager(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Inventory3DManager_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1412960d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiAVObject_NiNode(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_NiAVObject_NiNode(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiAVObject_Inventory3DManager_2

// @f4 0x1412963e0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_Swap {
// A 0xA0-byte record kept by value in an array.
struct Entry
{
    char bytes[0xA0];
};

struct BSTArray_LoadedInventoryModel
{
    Entry* pBuffer;

    void BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_Swap(uint32_t first, uint32_t second);
};

void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, uint32_t size);

// Swaps two entries through a stack buffer.
void BSTArray_LoadedInventoryModel::BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_Swap(uint32_t aiIndex1, uint32_t aiIndex2)
{
    Entry scratch;
    BSTArrayInternal_SwapElements(&pBuffer[aiIndex1], &pBuffer[aiIndex2], &scratch, sizeof(Entry));
}
}   // namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_Swap

// @f4 0x141296420  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_LoadedInventoryModel_160_Swap {
void BSTArrayInternal_SwapElements(void* a, void* b, void* buffer, uint32_t size);

void BSTArrayInternal_SwapItems_LoadedInventoryModel_160_Swap(void* apItem1, void* apItem2)
{
    uint8_t tempBuffer[0xa0];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, sizeof(tempBuffer));
}
}   // namespace ns_BSTArrayInternal_SwapItems_LoadedInventoryModel_160_Swap

// @f4 0x142ac9e00  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Inventory3DManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Inventory3DManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Inventory3DManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Inventory3DManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Inventory3DManager

// @f4 0x142ac9e30  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Inventory3DManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac9e40  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142ac9e90  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Inventory3DManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Inventory3DManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Inventory3DManager);
}

// @f4 0x142ac9ea0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Inventory3DManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Inventory3DManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Inventory3DManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Inventory3DManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Inventory3DManager

// @f4 0x142ac9eb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Inventory3DManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Inventory3DManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Inventory3DManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Inventory3DManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Inventory3DManager

// @f4 0x142ac9ec0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Inventory3DManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Inventory3DManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Inventory3DManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Inventory3DManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Inventory3DManager

// @f4 0x142ac9ed0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Inventory3DManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Inventory3DManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Inventory3DManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Inventory3DManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Inventory3DManager

// @f4 0x142ac9ee0  game/interface/Inventory3DManager.cpp:127
namespace ns_init_nsInventory3DManager_Active3DManagers {
void atexit_nsInventory3DManager_Active3DManagers();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_nsInventory3DManager_Active3DManagers()
{
    atexit_atonexit(atexit_nsInventory3DManager_Active3DManagers);
}
}   // namespace ns_init_nsInventory3DManager_Active3DManagers

// @f4 0x142ac9ef0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_Inventory3DManager {
extern float DEG_1_Inventory3DManager;
extern float DEG_15_Inventory3DManager;

void init_DEG_15_Inventory3DManager()
{
	DEG_15_Inventory3DManager = 15.0f * DEG_1_Inventory3DManager;
}
}   // namespace ns_init_DEG_15_Inventory3DManager

// @f4 0x142ac9f10  bscore/bscoremath.h:44
namespace ns_init_DEG_1_Inventory3DManager {
extern float DEG_TO_RAD_Inventory3DManager;
extern float DEG_1_Inventory3DManager;

void init_DEG_1_Inventory3DManager()
{
    DEG_1_Inventory3DManager = DEG_TO_RAD_Inventory3DManager;
}
}   // namespace ns_init_DEG_1_Inventory3DManager

// @f4 0x142ac9f30  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Inventory3DManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Inventory3DManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Inventory3DManager, 0);
}

// @f4 0x142ac9fa0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Inventory3DManager {
extern float fHk2BSScaleSC_Inventory3DManager;
extern float fBS2HkScaleSC_Inventory3DManager;

float init_bhkConvert_fBS2HkScaleSC_Inventory3DManager()
{
    fBS2HkScaleSC_Inventory3DManager = 1.0f / fHk2BSScaleSC_Inventory3DManager;
    return 1.0f / fHk2BSScaleSC_Inventory3DManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Inventory3DManager

// @f4 0x142acb4c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Inventory3DManager {
extern float DEG_15_Inventory3DManager;
extern float fMaxAngleToConsiderForwardC_Inventory3DManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Inventory3DManager()
{
    fMaxAngleToConsiderForwardC_Inventory3DManager = DEG_15_Inventory3DManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Inventory3DManager

// @f4 0x142acb5c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_Inventory3DManager {
extern float DEG_1_Inventory3DManager;
extern float fSmallAngleS_Inventory3DManager;

void init_Movement_Constants_fSmallAngleS_Inventory3DManager()
{
    fSmallAngleS_Inventory3DManager = DEG_1_Inventory3DManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Inventory3DManager

// @f4 0x142acb5e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Inventory3DManager {
extern float DEG_1_Inventory3DManager;
extern float fSmallAngleSpeedS_Inventory3DManager;

void init_Movement_Constants_fSmallAngleSpeedS_Inventory3DManager()
{
    fSmallAngleSpeedS_Inventory3DManager = DEG_1_Inventory3DManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Inventory3DManager

// @f4 0x142acb600  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Inventory3DManager {
extern float fBS2HkScaleSC_Inventory3DManager;
extern float vBS2HkScaleSC_Inventory3DManager;
extern float vBS2HkScaleSC_m128_f32_1_Inventory3DManager;
extern float vBS2HkScaleSC_m128_f32_2_Inventory3DManager;

void init_bhkConvert_vBS2HkScaleSC_Inventory3DManager()
{
	vBS2HkScaleSC_Inventory3DManager = fBS2HkScaleSC_Inventory3DManager;
	vBS2HkScaleSC_m128_f32_1_Inventory3DManager = fBS2HkScaleSC_Inventory3DManager;
	vBS2HkScaleSC_m128_f32_2_Inventory3DManager = fBS2HkScaleSC_Inventory3DManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Inventory3DManager

// @f4 0x142acb630  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_Inventory3DManager {
extern float fHk2BSScaleSC_Inventory3DManager;
extern float vHk2BSScaleSC_Inventory3DManager;
extern float vHk2BSScaleSC_m128_f32_1_Inventory3DManager;
extern float vHk2BSScaleSC_m128_f32_2_Inventory3DManager;

void init_bhkConvert_vHk2BSScaleSC_Inventory3DManager()
{
	vHk2BSScaleSC_Inventory3DManager = fHk2BSScaleSC_Inventory3DManager;
	vHk2BSScaleSC_m128_f32_1_Inventory3DManager = fHk2BSScaleSC_Inventory3DManager;
	vHk2BSScaleSC_m128_f32_2_Inventory3DManager = fHk2BSScaleSC_Inventory3DManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Inventory3DManager

// @f4 0x142bf2590
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bf25f0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Inventory3DManager()
{
}

// @f4 0x142bf2600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Inventory3DManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Inventory3DManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Inventory3DManager

// @f4 0x142bf2610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Inventory3DManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Inventory3DManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Inventory3DManager

// @f4 0x142bf2620
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Inventory3DManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Inventory3DManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Inventory3DManager

// @f4 0x142bf2630
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Inventory3DManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Inventory3DManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Inventory3DManager

// @f4 0x142bf2640
namespace ns_atexit_nsInventory3DManager_Active3DManagers {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsInventory3DManager_Active3DManagers_at_8;
void BSTScatterTableBase_dtor_Inventory3DManager(void *object);

void atexit_nsInventory3DManager_Active3DManagers() { BSTScatterTableBase_dtor_Inventory3DManager(&nsInventory3DManager_Active3DManagers_at_8); }
}   // namespace ns_atexit_nsInventory3DManager_Active3DManagers
