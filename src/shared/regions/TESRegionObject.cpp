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

// @f4 0x1402945a0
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
    uint64_t t1;
    uint8_t* r2;
    uint32_t t3;
    int32_t t4;
    uint64_t t5;
    if (((uint64_t)apData != (uint64_t)0)) {
        if ((*(uint32_t*)(apData + 0x8) == *(uint32_t*)(apData + 0xc))) {
            *(uint32_t*)(apData + 0x10) = (*(uint32_t*)(apData + 0x10) + 1);
            t0 = *(uint32_t*)(apData + 0x10);
            t1 = *(uint64_t*)(apData);
            *(uint32_t*)(apData + 0x8) = ((t0 + 1) << (uint8_t)0x8);
            r2 = (uint8_t*)new Slot52[((t0 + 1) << (uint8_t)0x8)];
            t3 = *(uint32_t*)(apData + 0xc);
            *(uint64_t*)(apData) = (uint64_t)r2;
            memcpy_2(r2, t1, ((int64_t)t3 * (int64_t)0x34));
            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t1, false);
        }
        t4 = *(int32_t*)(apData + 0xc);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x4) = (uint16_t)aiParentIndex;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData))) = *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::TESRegionObject *)self)->pForm + 0x14);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x8) = *(uint32_t *)&((fields::TESRegionObject *)self)->Data_fDensity;
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0xc) = (uint8_t)((fields::TESRegionObject *)self)->Data_cCluster;
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0xd) = (uint8_t)((fields::TESRegionObject *)self)->Data_cMinSlopeDegrees;
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0xe) = (uint8_t)((fields::TESRegionObject *)self)->Data_cMaxSlopeDegrees;
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0xf) = (uint8_t)((fields::TESRegionObject *)self)->Data_cObjectFlags;
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x10) = (uint16_t)((fields::TESRegionObject *)self)->Data_sParentRadius;
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x12) = (uint16_t)((fields::TESRegionObject *)self)->Data_sGenerateNearRadius;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x14) = *(uint32_t *)&((fields::TESRegionObject *)self)->Data_fMinimumZ;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x18) = *(uint32_t *)&((fields::TESRegionObject *)self)->Data_fMaximumZ;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x1c) = *(uint32_t *)&((fields::TESRegionObject *)self)->Data_fSinkBase;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x20) = *(uint32_t *)&((fields::TESRegionObject *)self)->Data_fSinkVariance;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x24) = *(uint32_t *)&((fields::TESRegionObject *)self)->Data_fScaleVariance;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x30) = ((fields::TESRegionObject *)self)->Data_dVertexColor;
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x28) = (uint16_t)*(uint16_t *)&((fields::TESRegionObject *)self)->Data_sXAngleVariance;
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x2a) = (uint16_t)*(uint16_t *)&((fields::TESRegionObject *)self)->Data_sYAngleVariance;
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(apData)) + 0x2c) = (uint16_t)*(uint16_t *)&((fields::TESRegionObject *)self)->Data_sZAngleVariance;
        *(uint32_t*)(apData + 0xc) = (*(uint32_t*)(apData + 0xc) + 1);
        t5 = *(uint64_t *)&((fields::TESRegionObject *)self)->pChildren;
        if ((t5 != (uint64_t)0)) {
            if (((t5 + (uint64_t)8) != (uint64_t)0)) {
                v0 = (t5 + (uint64_t)8);
                do {
                    if ((*(uint64_t*)((uint8_t*)(uint8_t*)v0) != (uint64_t)0)) {
                        TESRegionObject_AddToSaveArray((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v0), apData, (int32_t)t4);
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

// @f4 0x140294c00
namespace ns_TESRegionObject_ctor {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
	unsigned short u18;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned short u30;
	unsigned short u32;
	unsigned short u34;
	char pad36[0x2];
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
	unsigned short u18;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned short u30;
	unsigned short u32;
	unsigned short u34;
	char pad36[0x2];
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

extern void* TESRegionObject_vftable[];
unsigned __int64 TESRegionObjectList_Copy(unsigned __int64, unsigned int);

Object* TESRegionObject_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->pVtable = TESRegionObject_vftable;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u14 = (unsigned char)apArg1->u14;
	apThis->u15 = (unsigned char)apArg1->u15;
	apThis->u16 = (unsigned char)apArg1->u16;
	apThis->u18 = (unsigned short)apArg1->u18;
	apThis->u1a = (unsigned short)apArg1->u1a;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	apThis->u2c = apArg1->u2c;
	apThis->u17 = (unsigned char)apArg1->u17;
	apThis->u38 = apArg1->u38;
	apThis->u30 = (unsigned short)apArg1->u30;
	apThis->u32 = (unsigned short)apArg1->u32;
	apThis->u34 = (unsigned short)apArg1->u34;
	unsigned short u342 = apArg1->u34;
	unsigned __int64 copy = TESRegionObjectList_Copy(apArg1->u40, 0);
	apThis->u40 = copy;
	apThis->u48 = apArg1->u48;
	return apThis;
}
}   // namespace ns_TESRegionObject_ctor

// @f4 0x140294cc0
namespace ns_TESRegionObject_dtor {
extern "C" void* TESRegionObject_vftable;
extern "C" void* TESRegionObjectBase_vftable;

struct TESRegionObject {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" void TESRegionObject_dtor(TESRegionObject* self)
{
    self->vtable = &TESRegionObject_vftable;
    void* p = self->unk40;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
    }
    self->vtable = &TESRegionObjectBase_vftable;
}
}   // namespace ns_TESRegionObject_dtor

// @f4 0x140294d40
namespace ns_TESRegionObject_SetCluster {
uint64_t TESRegionObject_ConstrainData();

uint8_t TESRegionObject_SetCluster(uint64_t self, uint64_t acCluster)
{
    if (!(static_cast<uint8_t>(acCluster) > 0x64)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x14);
        if (!(static_cast<uint8_t>(acCluster) == value1)) {
            *reinterpret_cast<uint8_t*>(self + 0x14) = static_cast<uint8_t>(acCluster);
            TESRegionObject_ConstrainData();
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_TESRegionObject_SetCluster

// @f4 0x140294d70
namespace ns_TESRegionObject_SetMinSlopeDegrees {
// src: PC_PDB_2019 0x140294d70
// Shared/Regions/TESRegionObject.cpp

class TESForm;
class TESRegionObject;
class TESRegionObjectList;

class TESRegionObjectBase
{
public:
    virtual ~TESRegionObjectBase();
};

class TESRegionObjectList
{
public:
    virtual ~TESRegionObjectList();

    BSSimpleList<TESRegionObject*> m_list; // 0x08
    bool m_bCopyObjects;                   // 0x18
    uint32_t m_uiUnk1C;                    // 0x1C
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

// @f4 0x140294e10
namespace ns_TESRegionObject_SetMaxSlopeDegrees {
struct RangeNode;

struct RangeLink
{
    RangeNode* child;
    RangeLink* next;
};

struct RangeChildren
{
    void* owner;
    RangeLink first;
};

struct RangeNode
{
    const void* vtable;
    void* owner;
    uint32_t flags;
    uint8_t value;
    uint8_t lowerLimit;
    uint8_t upperLimit;
    void* payload;
    void* metadata;
    RangeNode* previous;
    RangeNode* next;
    void* context;
    RangeChildren* children;
    RangeNode* parent;
};

void TESRegionObject_ConstrainData(RangeNode* node);

bool TESRegionObject_SetMaxSlopeDegrees(RangeNode* node, uint8_t upperLimit)
{
    const RangeNode* parent = node->parent;
    if (parent)
    {
        upperLimit = parent->upperLimit < upperLimit ? parent->upperLimit : upperLimit;
    }
    if (upperLimit > 90 || upperLimit < node->lowerLimit || upperLimit == node->upperLimit)
    {
        return false;
    }

    node->upperLimit = upperLimit;
    RangeLink* link = node->children ? &node->children->first : nullptr;
    if (parent)
    {
        if (node->lowerLimit < parent->lowerLimit)
        {
            node->lowerLimit = parent->lowerLimit;
        }
        if (node->upperLimit > parent->upperLimit)
        {
            node->upperLimit = parent->upperLimit;
        }
    }
    while (link && link->child)
    {
        TESRegionObject_ConstrainData(link->child);
        link = link->next;
    }
    return true;
}
}   // namespace ns_TESRegionObject_SetMaxSlopeDegrees

// @f4 0x140294eb0
namespace ns_TESRegionObject_SetParentRadius {
uint64_t TESRegionObject_ConstrainData();

uint8_t TESRegionObject_SetParentRadius(uint64_t self, uint64_t asParentRadius)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(self + 0x1a);
    if (!(static_cast<uint16_t>(asParentRadius) < value1)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(self + 0x18);
        if (!(static_cast<uint16_t>(asParentRadius) == value2)) {
            *reinterpret_cast<uint16_t*>(self + 0x18) = static_cast<uint16_t>(asParentRadius);
            TESRegionObject_ConstrainData();
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_TESRegionObject_SetParentRadius

// @f4 0x140294ee0
namespace ns_TESRegionObject_SetGenerateNearRadius {
uint64_t TESRegionObject_ConstrainData();

uint8_t TESRegionObject_SetGenerateNearRadius(uint64_t self, uint64_t asGenerateNearRadius)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(self + 0x1a);
    if (!(static_cast<uint16_t>(asGenerateNearRadius) == value1)) {
        *reinterpret_cast<uint16_t*>(self + 0x1a) = static_cast<uint16_t>(asGenerateNearRadius);
        TESRegionObject_ConstrainData();
        return 1;
    }
    return 0;
}
}   // namespace ns_TESRegionObject_SetGenerateNearRadius

// @f4 0x140295140
namespace ns_TESRegionObject_ConstrainData {
struct Unk295140;

struct Unk295140Node {
    Unk295140* child;
    Unk295140Node* next;
};

struct Unk295140 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint32_t unk18;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    Unk295140* unk48;
};

void TESRegionObject_ConstrainData(Unk295140* self)
{
    Unk295140Node* node = (Unk295140Node*)self->unk40;
    if (node) {
        node = (Unk295140Node*)((char*)node + 8);
    }

    Unk295140* source = self->unk48;
    if (source) {
        if (self->unk15 < source->unk15) {
            self->unk15 = source->unk15;
        }
        if (self->unk16 > source->unk16) {
            self->unk16 = source->unk16;
        }
    }

    if (node) {
        do {
            Unk295140* child = node->child;
            if (!child) {
                break;
            }
            TESRegionObject_ConstrainData(child);
            node = node->next;
        } while (node);
    }
}
}   // namespace ns_TESRegionObject_ConstrainData

// @f4 0x140295550
namespace ns_TESRegionObject_ValidObject {

class TESModel : public BaseFormComponent
{
public:
    BSFixedString path;     // 0x08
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
        VALID = 0,
        NULL_FORM = 1,
        DELETED = 2,
        NOT_BOUND_OBJECT = 5,
        NO_MODEL = 6,
        EMPTY_MODEL = 7
    };

    static REGION_OBJECT_VALID ValidObject(TESForm* apForm);
};

// src: PC_PDB_2019 0x140295550
TESRegionObject::REGION_OBJECT_VALID TESRegionObject::ValidObject(TESForm* apForm)
{
    if (!apForm)
        return NULL_FORM;
    if (apForm->IsDeleted())
        return DELETED;
    if (apForm->cFormType != 0x17) {
        if (!dynamic_cast<TESBoundObject*>(apForm))
            return NOT_BOUND_OBJECT;
        TESModel* model = dynamic_cast<TESModel*>(apForm);
        if (!model) {
            if (apForm->cFormType != 0x12)
                return NO_MODEL;
        } else if (apForm->cFormType != 0x12) {
            if (!model->path.QLength())
                return EMPTY_MODEL;
        }
    }
    return VALID;
}
}   // namespace ns_TESRegionObject_ValidObject

// @f4 0x140295690
namespace ns_TESRegionObject_GetTextForWaterState {

template <class CharT, int MaxSize, class Alloc>
class BSStringT {
public:
    bool Set(const CharT* str, size_t maxLen);
};

extern const char str_empty[];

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
        return out.Set(str_empty, 0);
    }
}
}   // namespace ns_TESRegionObject_GetTextForWaterState

// @f4 0x140295780
namespace ns_TESRegionObject_lambda_336fdb56_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESRegionObject_lambda_336fdb56_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_TESRegionObject_lambda_336fdb56_ctor

// @f4 0x140295790
namespace ns_TESRegionObject_lambda_336fdb56_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegionObject_lambda_336fdb56_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESRegionObject_lambda_336fdb56_operator_call

// @f4 0x140295820
namespace ns_TESRegionObject_lambda_b9dde23c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESRegionObject_lambda_b9dde23c_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESRegionObject_lambda_b9dde23c_operator_call

// @f4 0x140295840
namespace ns_TESRegionObject_lambda_b9dde23c_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESRegionObject_lambda_b9dde23c_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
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
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" TESRegionObject* TESRegionObject_scalar_deleting_dtor(TESRegionObject* self, int flags)
{
    self->vtable = &TESRegionObject_vftable;
    void* p = self->unk40;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Dtor)(void*, int);
        reinterpret_cast<Dtor>(vt[0])(p, 1);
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

// @f4 0x140295940
namespace ns_TESRegionObject_GetID {
class TESRegionObject {
public:
    uint32_t GetID() const;
};

uint32_t TESRegionObject::GetID() const
{
    return 0;
}
}   // namespace ns_TESRegionObject_GetID

// @f4 0x140295950
namespace ns_BSSimpleList_TESRegionObject_GetItem {
// Returns the object it is given, unchanged.
void* BSSimpleList_TESRegionObject_GetItem(void* object)
{
    return object;
}
}   // namespace ns_BSSimpleList_TESRegionObject_GetItem

// @f4 0x140295960
namespace ns_TESRegionObject_GetMaxSlopeDegrees {
struct ByteField {
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    uint32_t unk10;   // 0x10
    uint16_t unk14;   // 0x14
    uint8_t byte16;   // 0x16
};

uint8_t TESRegionObject_GetMaxSlopeDegrees(ByteField* self)
{
    return self->byte16;
}
}   // namespace ns_TESRegionObject_GetMaxSlopeDegrees

// @f4 0x140295970
namespace ns_TESRegionObject_GetMaximumZ {
// The object this getter reads: a float at +0x20.
struct FloatValueAt20
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    float value;    // 20
};

float TESRegionObject_GetMaximumZ(FloatValueAt20* object)
{
    return object->value;
}
}   // namespace ns_TESRegionObject_GetMaximumZ

// @f4 0x140295980
namespace ns_TESRegionObject_GetMinSlopeDegrees {
struct Object
{
    uint8_t unk00[0x15];
    uint8_t value; // 0x15
};

// Returns the 8-bit field at offset 0x15.
uint32_t TESRegionObject_GetMinSlopeDegrees(const Object* object)
{
    return object->value;
}
}   // namespace ns_TESRegionObject_GetMinSlopeDegrees

// @f4 0x140295990
namespace ns_TESRegionObject_GetMinimumZ {
// The object this getter reads: a float at +0x1c.
struct FloatValueAt1C
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint32_t unk18; // 18
    float value;    // 1c
};

float TESRegionObject_GetMinimumZ(FloatValueAt1C* object)
{
    return object->value;
}
}   // namespace ns_TESRegionObject_GetMinimumZ

// @f4 0x1402959a0
namespace ns_BSSimpleList_TESRegionObject_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_TESRegionObject_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_TESRegionObject_GetNext

// @f4 0x1402959b0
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

// @f4 0x1402959c0
namespace ns_TESRegionObject_GetParentRadius {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
};

unsigned int TESRegionObject_GetParentRadius(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_TESRegionObject_GetParentRadius

// @f4 0x1402959d0
namespace ns_TESRegionObject_GetSink {
// The object this getter reads: a float at +0x24.
struct FloatValueAt24
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint32_t unk20; // 20
    float value;    // 24
};

float TESRegionObject_GetSink(FloatValueAt24* object)
{
    return object->value;
}
}   // namespace ns_TESRegionObject_GetSink

// @f4 0x1402959e0
namespace ns_TESRegionObject_GetSinkVariance {
// The object this getter reads: a float at +0x28.
struct FloatValueAt28
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    float value;    // 28
};

float TESRegionObject_GetSinkVariance(FloatValueAt28* object)
{
    return object->value;
}
}   // namespace ns_TESRegionObject_GetSinkVariance

// @f4 0x1402959f0
namespace ns_TESRegionObject_GetSizeVariance {
// The object this getter reads: a float at +0x2c.
struct FloatValueAt2C
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint32_t unk28; // 28
    float value;    // 2c
};

float TESRegionObject_GetSizeVariance(FloatValueAt2C* object)
{
    return object->value;
}
}   // namespace ns_TESRegionObject_GetSizeVariance

// @f4 0x140295a00
namespace ns_TESRegionObject_GetVertColor {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt38ByFFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[14]) & 0xffffff;
}
}   // namespace ns_TESRegionObject_GetVertColor

// @f4 0x140295a10
namespace ns_TESRegionObject_SetColorFalloff {
struct S {
    char pad00[0x38];
    uint32_t f38;
};

void TESRegionObject_SetColorFalloff(S* self, uint32_t v)
{
    uint32_t cur = self->f38;
    self->f38 = ((v << 24) | 0xffffff) & (cur | 0xff000000);
}
}   // namespace ns_TESRegionObject_SetColorFalloff

// @f4 0x140295a30
namespace ns_TESRegionObject_SetFlags {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[23];
    bool value;
};

// Stores the incoming value into the object's field.
void TESRegionObject_SetFlags(Owner* p, bool value) { p->value = value; }
}   // namespace ns_TESRegionObject_SetFlags

// @f4 0x140295a40
namespace ns_TESRegionObject_SetParent {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void TESRegionObject_SetParent(UnkObject* self, void* value) {
    self->unk48 = value;
}
}   // namespace ns_TESRegionObject_SetParent

// @f4 0x140295a50
namespace ns_TESRegionObject_SetVertColor {
struct S {
    char pad00[0x38];
    uint32_t f38;
};

void TESRegionObject_SetVertColor(S* self, uint32_t v)
{
    uint32_t cur = self->f38;
    self->f38 = (v | 0xff000000) & (cur | 0xffffff);
}
}   // namespace ns_TESRegionObject_SetVertColor
