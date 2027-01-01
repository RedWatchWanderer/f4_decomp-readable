// Functions of shared/regions/TESRegionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "fields/TESRegionObject.h"
#include "types/TESRegionObjectBase.h"
#include "types/TESRegionObjectList.h"
#include "enums/REGION_OBJECT_ID.h"
#include "layout/TESRegionObject.h"
#include "layout/TESRegionObject_REGION_OBJECT_DATA.h"

// @f4 0x1402945a0  shared/regions/TESRegionObject.cpp:203
namespace ns_TESRegionObject_AddToSaveArray {
// src: PC_PDB_2019 0x1402945a0 (declaration types; members are read and written at byte offsets)

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void TESRegionObject_AddToSaveArray(uint8_t*, uint8_t*, int32_t);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void memcpy_2(uint8_t*, uint64_t, int64_t);

struct Slot52 {
    uint8_t b[52];
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
};

void TESRegionObject_AddToSaveArray(uint8_t* self, uint8_t* apData, int32_t aiParentIndex)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint32_t t0;
    uint64_t pTemp;
    uint8_t* r2;
    uint32_t t3;
    int32_t islot;
    uint64_t t5;
    if (((uint64_t)apData != (uint64_t)0)) {
        if ((*(uint32_t*)(apData + 0x8) == *(uint32_t*)(apData + 0xc))) {
            *(uint32_t*)(apData + 0x10) = (*(uint32_t*)(apData + 0x10) + 1);
            t0 = *(uint32_t*)(apData + 0x10);
            pTemp = *(uint64_t*)(apData);
            *(uint32_t*)(apData + 0x8) = ((t0 + 1) << (uint8_t)0x8);
            r2 = (uint8_t*)new Slot52[((t0 + 1) << (uint8_t)0x8)];
            t3 = *(uint32_t*)(apData + 0xc);
            *(uint64_t*)(apData) = (uint64_t)r2;
            memcpy_2(r2, pTemp, ((int64_t)t3 * (int64_t)0x34));
            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)pTemp, false);
        }
        islot = *(int32_t*)(apData + 0xc);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x4) = (uint16_t)aiParentIndex;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData))) = *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::TESRegionObject *)self)->pForm + 0x14);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x8) = *(uint32_t *)&((fields::TESRegionObject *)self)->Data_fDensity;
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0xc) = (uint8_t)((fields::TESRegionObject *)self)->Data_cCluster;
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0xd) = (uint8_t)((fields::TESRegionObject *)self)->Data_cMinSlopeDegrees;
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0xe) = (uint8_t)((fields::TESRegionObject *)self)->Data_cMaxSlopeDegrees;
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0xf) = (uint8_t)((fields::TESRegionObject *)self)->Data_cObjectFlags;
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x10) = (uint16_t)((fields::TESRegionObject *)self)->Data_sParentRadius;
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x12) = (uint16_t)((fields::TESRegionObject *)self)->Data_sGenerateNearRadius;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x14) = *(uint32_t *)&((fields::TESRegionObject *)self)->Data_fMinimumZ;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x18) = *(uint32_t *)&((fields::TESRegionObject *)self)->Data_fMaximumZ;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x1c) = *(uint32_t *)&((fields::TESRegionObject *)self)->Data_fSinkBase;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x20) = *(uint32_t *)&((fields::TESRegionObject *)self)->Data_fSinkVariance;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x24) = *(uint32_t *)&((fields::TESRegionObject *)self)->Data_fScaleVariance;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x30) = ((fields::TESRegionObject *)self)->Data_dVertexColor;
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x28) = (uint16_t)*(uint16_t *)&((fields::TESRegionObject *)self)->Data_sXAngleVariance;
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x2a) = (uint16_t)*(uint16_t *)&((fields::TESRegionObject *)self)->Data_sYAngleVariance;
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)islot * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x2c) = (uint16_t)*(uint16_t *)&((fields::TESRegionObject *)self)->Data_sZAngleVariance;
        *(uint32_t*)(apData + 0xc) = (*(uint32_t*)(apData + 0xc) + 1);
        t5 = *(uint64_t *)&((fields::TESRegionObject *)self)->pChildren;
        if ((t5 != (uint64_t)0)) {
            if (((t5 + (uint64_t)8) != (uint64_t)0)) {
                v0 = (t5 + (uint64_t)8);
                do {
                    if ((*(uint64_t*)((uint8_t*)(uint8_t*)v0) != (uint64_t)0)) {
                        TESRegionObject_AddToSaveArray((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v0), apData, (int32_t)islot);
                    }
                    v0 = *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x8);
                } while ((v0 != (uint64_t)0));
                v1 = v0;
            } else {
                v1 = (t5 + (uint64_t)8);
            }
            v2 = v1;
        } else {
            v2 = (uint64_t)0;
        }
    }
}
}   // namespace ns_TESRegionObject_AddToSaveArray

// @f4 0x140294c00  shared/regions/TESRegionObject.cpp:165
namespace ns_TESRegionObject_ctor {
struct TESRegionObject;
struct Arg1;

struct TESRegionObject
{
	void** pVtable;
	unsigned __int64 pForm;
	float Data_fDensity;
	unsigned char Data_cCluster;
	unsigned char Data_cMinSlopeDegrees;
	unsigned char Data_cMaxSlopeDegrees;
	unsigned char Data_cObjectFlags;
	unsigned short Data_sParentRadius;
	unsigned short Data_sGenerateNearRadius;
	float Data_fMinimumZ;
	float Data_fMaximumZ;
	float Data_fSinkBase;
	float Data_fSinkVariance;
	float Data_fScaleVariance;
	unsigned short Data_sXAngleVariance;
	unsigned short Data_sYAngleVariance;
	unsigned short Data_sZAngleVariance;
	char pad36[0x2];
	unsigned int Data_dVertexColor;
	char pad3c[0x4];
	unsigned __int64 pChildren;
	unsigned __int64 pParent;
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 pForm;
	float Data_fDensity;
	unsigned char Data_cCluster;
	unsigned char Data_cMinSlopeDegrees;
	unsigned char Data_cMaxSlopeDegrees;
	unsigned char Data_cObjectFlags;
	unsigned short Data_sParentRadius;
	unsigned short Data_sGenerateNearRadius;
	float Data_fMinimumZ;
	float Data_fMaximumZ;
	float Data_fSinkBase;
	float Data_fSinkVariance;
	float Data_fScaleVariance;
	unsigned short Data_sXAngleVariance;
	unsigned short Data_sYAngleVariance;
	unsigned short Data_sZAngleVariance;
	char pad36[0x2];
	unsigned int Data_dVertexColor;
	char pad3c[0x4];
	unsigned __int64 pChildren;
	unsigned __int64 pParent;
};

extern void* TESRegionObject_vftable[];
unsigned __int64 TESRegionObjectList_Copy(unsigned __int64, unsigned int);

TESRegionObject* TESRegionObject_ctor(TESRegionObject* apThis, Arg1* aObject)
{
	apThis->pVtable = TESRegionObject_vftable;
	apThis->pForm = aObject->pForm;
	apThis->Data_fDensity = aObject->Data_fDensity;
	apThis->Data_cCluster = (unsigned char)aObject->Data_cCluster;
	apThis->Data_cMinSlopeDegrees = (unsigned char)aObject->Data_cMinSlopeDegrees;
	apThis->Data_cMaxSlopeDegrees = (unsigned char)aObject->Data_cMaxSlopeDegrees;
	apThis->Data_sParentRadius = (unsigned short)aObject->Data_sParentRadius;
	apThis->Data_sGenerateNearRadius = (unsigned short)aObject->Data_sGenerateNearRadius;
	apThis->Data_fMinimumZ = aObject->Data_fMinimumZ;
	apThis->Data_fMaximumZ = aObject->Data_fMaximumZ;
	apThis->Data_fSinkBase = aObject->Data_fSinkBase;
	apThis->Data_fSinkVariance = aObject->Data_fSinkVariance;
	apThis->Data_fScaleVariance = aObject->Data_fScaleVariance;
	apThis->Data_cObjectFlags = (unsigned char)aObject->Data_cObjectFlags;
	apThis->Data_dVertexColor = aObject->Data_dVertexColor;
	apThis->Data_sXAngleVariance = (unsigned short)aObject->Data_sXAngleVariance;
	apThis->Data_sYAngleVariance = (unsigned short)aObject->Data_sYAngleVariance;
	apThis->Data_sZAngleVariance = (unsigned short)aObject->Data_sZAngleVariance;
	unsigned short u342 = aObject->Data_sZAngleVariance;
	unsigned __int64 copy = TESRegionObjectList_Copy(aObject->pChildren, 0);
	apThis->pChildren = copy;
	apThis->pParent = aObject->pParent;
	return apThis;
}
}   // namespace ns_TESRegionObject_ctor

// @f4 0x140294cc0  shared/regions/TESRegionObject.cpp:193
namespace ns_TESRegionObject_dtor {
extern "C" void* TESRegionObject_vftable;
extern "C" void* TESRegionObjectBase_vftable;

struct TESRegionObject {
    void* vtable;
    uint64_t pForm;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    TESRegionObjectList* pChildren;
};

extern "C" void TESRegionObject_dtor(TESRegionObject* self)
{
    self->vtable = &TESRegionObject_vftable;
    void* p = self->pChildren;
    if (p != nullptr) {
        delete reinterpret_cast<TESRegionObjectList*>(p);
    }
    self->vtable = &TESRegionObjectBase_vftable;
}
}   // namespace ns_TESRegionObject_dtor

// @f4 0x140294d40  shared/regions/TESRegionObject.cpp:276
namespace ns_TESRegionObject_SetCluster {
uint64_t TESRegionObject_ConstrainData();

uint8_t TESRegionObject_SetCluster(layout::TESRegionObject* self, uint64_t acCluster)
{
    if (!(static_cast<uint8_t>(acCluster) > 0x64)) {
        const uint8_t value1 = self->Data.cCluster;
        if (!(static_cast<uint8_t>(acCluster) == value1)) {
            self->Data.cCluster = static_cast<uint8_t>(acCluster);
            TESRegionObject_ConstrainData();
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_TESRegionObject_SetCluster

// @f4 0x140294d70  shared/regions/TESRegionObject.cpp:291
namespace ns_TESRegionObject_SetMinSlopeDegrees {
// src: PC_PDB_2019 0x140294d70
// Shared/Regions/TESRegionObject.cpp

class TESRegionObject;
class TESRegionObjectList;


class TESRegionObjectList
{
public:
    virtual ~TESRegionObjectList();

    BSSimpleList<TESRegionObject*> m_list; // 0x08
    bool bOwnsTESRegionObjectMemory;                   // 0x18
    uint32_t iCount;                    // 0x1C
};

class TESRegionObject : public TESRegionObjectBase
{
public:
    struct REGION_OBJECT_DATA
    {
        uint32_t unk10;     // 0x10
        uint8_t unk14;      // 0x14
        uint8_t ucMinSlope; // 0x15
        uint8_t ucMaxSlope; // 0x16
        uint8_t unk17;      // 0x17
        uint32_t unk18;     // 0x18
        uint32_t unk1C;     // 0x1C
        uint64_t unk20;     // 0x20
        uint64_t unk28;     // 0x28
        uint64_t unk30;     // 0x30
        uint64_t unk38;     // 0x38
    };

    bool SetMinSlopeDegrees(unsigned char acMinSlopeDegrees);
    void ConstrainData();

    TESForm* pForm;                  // 0x08
    REGION_OBJECT_DATA Data;         // 0x10
    TESRegionObjectList* pChildren;  // 0x40
    TESRegionObject* pParent;        // 0x48
};

bool TESRegionObject::SetMinSlopeDegrees(unsigned char acMinSlopeDegrees)
{
    TESRegionObject* pParentObject = pParent;

    if (pParentObject)
        acMinSlopeDegrees = pParentObject->Data.ucMinSlope > acMinSlopeDegrees
                                ? pParentObject->Data.ucMinSlope
                                : acMinSlopeDegrees;

    if (acMinSlopeDegrees > 90 ||
        acMinSlopeDegrees > Data.ucMaxSlope ||
        acMinSlopeDegrees == Data.ucMinSlope)
    {
        return false;
    }

    Data.ucMinSlope = acMinSlopeDegrees;

    TESRegionObjectList* pList = pChildren;
    BSSimpleList<TESRegionObject*>* pNode = pList ? &pList->m_list : 0;

    if (pParentObject)
    {
        if (Data.ucMinSlope < pParentObject->Data.ucMinSlope)
            Data.ucMinSlope = pParentObject->Data.ucMinSlope;
        if (Data.ucMaxSlope > pParentObject->Data.ucMaxSlope)
            Data.ucMaxSlope = pParentObject->Data.ucMaxSlope;
    }

    for (; pNode && pNode->m_item; pNode = pNode->m_pkNext)
    {
        pNode->m_item->ConstrainData();
    }

    return true;
}
}   // namespace ns_TESRegionObject_SetMinSlopeDegrees

// @f4 0x140294e10  shared/regions/TESRegionObject.cpp:312
namespace ns_TESRegionObject_SetMaxSlopeDegrees {
struct TESRegionObject;

struct BSSimpleList_TESRegionObject_ptr
{
    TESRegionObject* m_item;
    BSSimpleList_TESRegionObject_ptr* m_pkNext;
};

struct TESRegionObjectList
{
    void* owner;
    BSSimpleList_TESRegionObject_ptr first;
};

struct TESRegionObject
{
    const void* vtable;
    void* pForm;
    float Data_fDensity;
    uint8_t Data_cCluster;
    uint8_t Data_cMinSlopeDegrees;
    uint8_t Data_cMaxSlopeDegrees;
    void* payload;
    void* metadata;
    TESRegionObject* previous;
    TESRegionObject* next;
    void* context;
    TESRegionObjectList* pChildren;
    TESRegionObject* pParent;
    bool SetMaxSlopeDegrees(uint8_t upperLimit);
};

void TESRegionObject_ConstrainData(TESRegionObject* node);

bool TESRegionObject::SetMaxSlopeDegrees(uint8_t acMaxSlopeDegrees)
{
    const TESRegionObject* parent = this->pParent;
    if (parent)
    {
        acMaxSlopeDegrees = parent->Data_cMaxSlopeDegrees < acMaxSlopeDegrees ? parent->Data_cMaxSlopeDegrees : acMaxSlopeDegrees;
    }
    if (acMaxSlopeDegrees > 90 || acMaxSlopeDegrees < Data_cMinSlopeDegrees || acMaxSlopeDegrees == this->Data_cMaxSlopeDegrees)
    {
        return false;
    }

    this->Data_cMaxSlopeDegrees = acMaxSlopeDegrees;
    BSSimpleList_TESRegionObject_ptr* link = pChildren ? &pChildren->first : nullptr;
    if (parent)
    {
        if (Data_cMinSlopeDegrees < parent->Data_cMinSlopeDegrees)
        {
            Data_cMinSlopeDegrees = parent->Data_cMinSlopeDegrees;
        }
        if (this->Data_cMaxSlopeDegrees > parent->Data_cMaxSlopeDegrees)
        {
            this->Data_cMaxSlopeDegrees = parent->Data_cMaxSlopeDegrees;
        }
    }
    while (link && link->m_item)
    {
        TESRegionObject_ConstrainData(link->m_item);
        link = link->m_pkNext;
    }
    return true;
}
}   // namespace ns_TESRegionObject_SetMaxSlopeDegrees

// @f4 0x140294eb0  shared/regions/TESRegionObject.cpp:333
uint64_t TESRegionObject_ConstrainData();

uint8_t TESRegionObject_SetParentRadius(layout::TESRegionObject* self, uint64_t asParentRadius)
{
    const uint16_t value1 = self->Data.sGenerateNearRadius;
    if (!(static_cast<uint16_t>(asParentRadius) < value1)) {
        const uint16_t value2 = self->Data.sParentRadius;
        if (!(static_cast<uint16_t>(asParentRadius) == value2)) {
            self->Data.sParentRadius = static_cast<uint16_t>(asParentRadius);
            TESRegionObject_ConstrainData();
            return 1;
        }
        return 0;
    }
    return 0;
}

// @f4 0x140294ee0  shared/regions/TESRegionObject.cpp:348
namespace ns_TESRegionObject_SetGenerateNearRadius {
uint64_t TESRegionObject_ConstrainData();

uint8_t TESRegionObject_SetGenerateNearRadius(layout::TESRegionObject* self, uint64_t asGenerateNearRadius)
{
    const uint16_t value1 = self->Data.sGenerateNearRadius;
    if (!(static_cast<uint16_t>(asGenerateNearRadius) == value1)) {
        self->Data.sGenerateNearRadius = static_cast<uint16_t>(asGenerateNearRadius);
        TESRegionObject_ConstrainData();
        return 1;
    }
    return 0;
}
}   // namespace ns_TESRegionObject_SetGenerateNearRadius

// @f4 0x140295140  shared/regions/TESRegionObject.cpp:492
namespace ns_TESRegionObject_ConstrainData {
struct TESRegionObject;

struct Unk295140Node {
    TESRegionObject* child;
    Unk295140Node* next;
};

struct TESRegionObject {
    uint64_t unk00;
    uint64_t pForm;
    float Data_fDensity;
    uint8_t Data_cCluster;
    uint8_t Data_cMinSlopeDegrees;
    uint8_t Data_cMaxSlopeDegrees;
    uint8_t Data_cObjectFlags;
    uint32_t unk18;
    float Data_fMinimumZ;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* pChildren;
    TESRegionObject* pParent;
    void ConstrainData();
};

void TESRegionObject::ConstrainData()
{
    Unk295140Node* node = (Unk295140Node*)pChildren;
    if (node) {
        node = (Unk295140Node*)((char*)node + 8);
    }

    TESRegionObject* source = pParent;
    if (source) {
        if (Data_cMinSlopeDegrees < source->Data_cMinSlopeDegrees) {
            Data_cMinSlopeDegrees = source->Data_cMinSlopeDegrees;
        }
        if (Data_cMaxSlopeDegrees > source->Data_cMaxSlopeDegrees) {
            Data_cMaxSlopeDegrees = source->Data_cMaxSlopeDegrees;
        }
    }

    if (node) {
        do {
            TESRegionObject* child = node->child;
            if (!child) {
                break;
            }
            child->ConstrainData();
            node = node->next;
        } while (node);
    }
}
}   // namespace ns_TESRegionObject_ConstrainData

// @f4 0x140295550  shared/regions/TESRegionObject.cpp:679
namespace ns_TESRegionObject_ValidObject {

class TESModel : public BaseFormComponent
{
public:
    BSFixedString cModel;     // 0x08
    char pad10[0x30 - 0x10];
};

class TESForm : public BaseFormComponent
{
public:
    char pad08[8];
    uint32_t iFormFlags;    // 0x10
    uint32_t iFormID;       // 0x14
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    uint16_t sInGameFormFlags;
    uint8_t cFormType;      // 0x1a
};

class TESBoundObject : public TESForm
{
public:
    char pad20[0x10];
};

class TESRegionObject
{
public:
    enum REGION_OBJECT_VALID
    {
        ROV_VALID = 0,
        ROV_INVALID_GENERAL = 1,
        ROV_INVALID_DELETED = 2,
        ROV_INVALID_NOT_OBJECT = 5,
        ROV_INVALID_NOT_MODEL = 6,
        ROV_INVALID_MODEL_LENGTH = 7
    };

    static REGION_OBJECT_VALID ValidObject(TESForm* apForm);
};

// src: PC_PDB_2019 0x140295550
TESRegionObject::REGION_OBJECT_VALID TESRegionObject::ValidObject(TESForm* apForm)
{
    if (!apForm)
        return ROV_INVALID_GENERAL;
    if (apForm->IsDeleted())
        return ROV_INVALID_DELETED;
    if (apForm->cFormType != LTEX_ID) {
        if (!dynamic_cast<TESBoundObject*>(apForm))
            return ROV_INVALID_NOT_OBJECT;
        TESModel* pmodel = dynamic_cast<TESModel*>(apForm);
        if (!pmodel) {
            if (apForm->cFormType != SOUN_ID)
                return ROV_INVALID_NOT_MODEL;
        } else if (apForm->cFormType != SOUN_ID) {
            if (!pmodel->cModel.QLength())
                return ROV_INVALID_MODEL_LENGTH;
        }
    }
    return ROV_VALID;
}
}   // namespace ns_TESRegionObject_ValidObject

// @f4 0x140295690  shared/regions/TESRegionObject.cpp:724

template <class CharT, int MaxSize, class Alloc>
class BSStringT {
public:
    bool Set(const CharT* str, size_t maxLen);
};


bool TESRegionObject_GetTextForWaterState(int mode, BSStringT<char, -1, DynamicMemoryManagementPol>& out) {
    switch (mode) {
    case 0:
        return out.Set("Above - At Least", 0);
    case 1:
        return out.Set("Above - At Most", 0);
    case 2:
        return out.Set("Below - At Least", 0);
    case 3:
        return out.Set("Below - At Most", 0);
    case 4:
        return out.Set("Either - At Least", 0);
    case 5:
        return out.Set("Either - At Most", 0);
    case 6:
        return out.Set("Either - At Most Above", 0);
    case 7:
        return out.Set("Either - At Most Below", 0);
    default:
        return out.Set("", 0);
    }
}

// @f4 0x140295780  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESRegionObject_lambda_336fdb56_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140295790  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRegionObject_lambda_336fdb56_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegionObject_lambda_336fdb56_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESRegionObject_lambda_336fdb56_operator_call

// @f4 0x140295820  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESRegionObject_lambda_b9dde23c_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140295840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionObject_lambda_b9dde23c_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESRegionObject_lambda_b9dde23c_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRegionObject_lambda_b9dde23c_helper_func_cdecl

// @f4 0x140295870
namespace ns_TESRegionObject_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* TESRegionObject_vftable;
extern "C" void* TESRegionObjectBase_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct TESRegionObject {
    void* vtable;
    uint64_t pForm;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    TESRegionObjectList* pChildren;
};

extern "C" TESRegionObject* TESRegionObject_scalar_deleting_dtor(TESRegionObject* self, int flags)
{
    self->vtable = &TESRegionObject_vftable;
    void* p = self->pChildren;
    if (p != nullptr) {
        typedef void (*Dtor)(void*, int);
        delete reinterpret_cast<TESRegionObjectList*>(p);
    }
    self->vtable = &TESRegionObjectBase_vftable;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_TESRegionObject_scalar_deleting_dtor

// @f4 0x140295940  shared/regions/TESRegionObject.h:173
class TESRegionObject {
public:
    uint32_t GetID() const;
};

uint32_t TESRegionObject::GetID() const
{
    return REGION_OBJECT_OBJECT_ID;
}

// @f4 0x140295950  bscore/BSSimpleList.inl:80
// Returns the object it is given, unchanged.
void* BSSimpleList_TESRegionObject_GetItem(void* object)
{
    return object;
}

// @f4 0x140295960  shared/regions/TESRegionObject.h:186
struct ByteField {
    void* unk00;      // 0x00
    void* pForm;      // 0x08
    float Data_fDensity;   // 0x10
    uint16_t unk14;   // 0x14
    uint8_t Data_cMaxSlopeDegrees;   // 0x16
};

uint8_t TESRegionObject_GetMaxSlopeDegrees(ByteField* self)
{
    return self->Data_cMaxSlopeDegrees;
}

// @f4 0x140295970  shared/regions/TESRegionObject.h:196
namespace ns_TESRegionObject_GetMaximumZ {
// The object this getter reads: a float at +0x20.
struct TESRegionObject
{
    uint64_t unk00; // 00
    uint64_t pForm; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    float Data_fMaximumZ;    // 20
    float GetMaximumZ();
};

float TESRegionObject::GetMaximumZ()
{
    return Data_fMaximumZ;
}
}   // namespace ns_TESRegionObject_GetMaximumZ

// @f4 0x140295980  shared/regions/TESRegionObject.h:184
namespace ns_TESRegionObject_GetMinSlopeDegrees {
struct TESRegionObject
{
    uint8_t unk00[0x15];
    uint8_t Data_cMinSlopeDegrees; // 0x15
    uint32_t GetMinSlopeDegrees() const;
};

// Returns the 8-bit field at offset 0x15.
uint32_t TESRegionObject::GetMinSlopeDegrees() const
{
    return Data_cMinSlopeDegrees;
}
}   // namespace ns_TESRegionObject_GetMinSlopeDegrees

// @f4 0x140295990  shared/regions/TESRegionObject.h:194
// The object this getter reads: a float at +0x1c.
struct FloatValueAt1C
{
    uint64_t unk00; // 00
    uint64_t pForm; // 08
    uint64_t unk10; // 10
    uint32_t unk18; // 18
    float Data_fMinimumZ;    // 1c
};

float TESRegionObject_GetMinimumZ(FloatValueAt1C* object)
{
    return object->Data_fMinimumZ;
}

// @f4 0x1402959a0  bscore/BSSimpleList.inl:86
struct UnkObject {
    uint64_t m_item;
    void* m_pkNext;
};

void* BSSimpleList_TESRegionObject_GetNext(UnkObject* self) {
    return self->m_pkNext;
}

// @f4 0x1402959b0  shared/regions/TESRegionObject.h:176
namespace ns_TESRegionObject_GetObjectA {
class TESRegionObject {
public:
    uint64_t GetObjectA() const;
};

uint64_t TESRegionObject::GetObjectA() const
{
    return *reinterpret_cast<const uint64_t*>(reinterpret_cast<const unsigned char*>(this) + 0x8);
}
}   // namespace ns_TESRegionObject_GetObjectA

// @f4 0x1402959c0  shared/regions/TESRegionObject.h:190
namespace ns_TESRegionObject_GetParentRadius {
struct TESRegionObject {
    uint64_t unk00;
    uint64_t pForm;
    uint64_t unk10;
    uint16_t Data_sParentRadius;
    unsigned int GetParentRadius();
};

unsigned int TESRegionObject::GetParentRadius() {
    return Data_sParentRadius;
}
}   // namespace ns_TESRegionObject_GetParentRadius

// @f4 0x1402959d0  shared/regions/TESRegionObject.h:202
namespace ns_TESRegionObject_GetSink {
// The object this getter reads: a float at +0x24.
struct TESRegionObject
{
    uint64_t unk00; // 00
    uint64_t pForm; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint32_t Data_fMaximumZ; // 20
    float Data_fSinkBase;    // 24
    float GetSink();
};

float TESRegionObject::GetSink()
{
    return Data_fSinkBase;
}
}   // namespace ns_TESRegionObject_GetSink

// @f4 0x1402959e0  shared/regions/TESRegionObject.h:198
// The object this getter reads: a float at +0x28.
struct FloatValueAt28
{
    uint64_t unk00; // 00
    uint64_t pForm; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    float Data_fSinkVariance;    // 28
};

float TESRegionObject_GetSinkVariance(FloatValueAt28* object)
{
    return object->Data_fSinkVariance;
}

// @f4 0x1402959f0  shared/regions/TESRegionObject.h:200
namespace ns_TESRegionObject_GetSizeVariance {
// The object this getter reads: a float at +0x2c.
struct TESRegionObject
{
    uint64_t unk00; // 00
    uint64_t pForm; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint32_t Data_fSinkVariance; // 28
    float Data_fScaleVariance;    // 2c
    float GetSizeVariance();
};

float TESRegionObject::GetSizeVariance()
{
    return Data_fScaleVariance;
}
}   // namespace ns_TESRegionObject_GetSizeVariance

// @f4 0x140295a00  shared/regions/TESRegionObject.h:244
// src: PDB 1.10.155 name TESRegionObject::GetVertColor; description (ours): returns the field with the observed unsigned shift or mask applied.
uint32_t TESRegionObject_GetVertColor(const layout::TESRegionObject* fields) {
    return static_cast<uint32_t>(fields->Data.dVertexColor) & 0xffffff;
}

// @f4 0x140295a10  shared/regions/TESRegionObject.h:239
namespace ns_TESRegionObject_SetColorFalloff {
struct TESRegionObject {
    char pad00[0x38];
    uint32_t Data_dVertexColor;
    void SetColorFalloff(uint32_t v);
};

void TESRegionObject::SetColorFalloff(uint32_t aiIn)
{
    uint32_t cur = Data_dVertexColor;
    Data_dVertexColor = ((aiIn << 24) | 0xffffff) & (cur | 0xff000000);
}
}   // namespace ns_TESRegionObject_SetColorFalloff

// @f4 0x140295a30  shared/regions/TESRegionObject.h:205
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[23];
    bool Data_cObjectFlags;
};

// Stores the incoming value into the object's field.
void TESRegionObject_SetFlags(Owner* p, bool acFlags) { p->Data_cObjectFlags = acFlags; }

// @f4 0x140295a40  shared/regions/TESRegionObject.h:179
namespace ns_TESRegionObject_SetParent {
struct TESRegionObject {
    uint64_t unk00;
    uint64_t pForm;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pChildren;
    void* pParent;
    void SetParent(TESRegionObject* value);
};

void TESRegionObject::SetParent(TESRegionObject* apNewParent) {
    pParent = apNewParent;
}
}   // namespace ns_TESRegionObject_SetParent

// @f4 0x140295a50  shared/regions/TESRegionObject.h:246
namespace ns_TESRegionObject_SetVertColor {
struct TESRegionObject {
    char pad00[0x38];
    uint32_t Data_dVertexColor;
    void SetVertColor(uint32_t v);
};

void TESRegionObject::SetVertColor(uint32_t adIN)
{
    uint32_t cur = Data_dVertexColor;
    Data_dVertexColor = (adIN | 0xff000000) & (cur | 0xffffff);
}
}   // namespace ns_TESRegionObject_SetVertColor
