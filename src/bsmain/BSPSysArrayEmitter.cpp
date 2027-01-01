// Functions of bsmain/BSPSysArrayEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>
#include <cstdint>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/NiTArray.h"
#include "NiExtraData.h"
#include "shared/NiTMallocInterface.h"
#include "types/NiCloningProcess.h"
#include "types/NiPSysVolumeEmitter.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/BSPSysArrayEmitter.h"

// @f4 0x141cc1620  bsmain/BSPSysArrayEmitter.cpp:44
namespace ns_PArrayPoint_CreateClone {
class PArrayPoint;

PArrayPoint* PArrayPoint_CreateClone(PArrayPoint* self)
{
    return self;
}
}   // namespace ns_PArrayPoint_CreateClone

// @f4 0x141cc1630  bsmain/BSPSysArrayEmitter.cpp:54
void NiExtraData_CopyMembers();

void PArrayPoint_CopyMembers(void)
{
    NiExtraData_CopyMembers();
    return;
}

// @f4 0x141cc1640  bsmain/BSPSysArrayEmitter.cpp:66
namespace ns_PArrayPoint_CreateObject {
struct NiObject;

struct NiObject
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char PArrayPoint_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned char PArrayPoint_TagS[];
NiObject* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor_char(void*, void*);
void* NiExtraData_ctor_BSFixedString(NiObject*, void*);
void* NiExtraData_SetName(NiObject*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

NiObject* PArrayPoint_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NiObject* result2 = (NiObject*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x18, 0, 0));
    NiObject* value5;
    if (result2 != 0)
    {
        NiExtraData_ctor_BSFixedString(result2, PArrayPoint_TagS);
        result2->m0 = PArrayPoint_vftable;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    NiExtraData_SetName(value5, BSFixedString_QEmptyString_empty);
    return value5;
}
}   // namespace ns_PArrayPoint_CreateObject

// @f4 0x141cc16f0  bsmain/BSPSysArrayEmitter.cpp:145
namespace ns_BSPSysArrayEmitter_CreateClone {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();


template <class T> class NiTArray
{
public:
    NiTArray() throw()
    {
        m_usESize = 0;
        m_usGrowBy = 1;
        m_usMaxSize = 0;
        m_usSize = 0;
        m_pBase = 0;
    }
    virtual ~NiTArray() throw();
    T* m_pBase;                 // 0x08
    uint16_t m_usMaxSize;       // 0x10
    uint16_t m_usSize;          // 0x12
    uint16_t m_usESize;         // 0x14
    uint16_t m_usGrowBy;        // 0x16
};

template <class T> class NiTPrimitiveArray : public NiTArray<T>
{
public:
    NiTPrimitiveArray() throw() {}
    virtual ~NiTPrimitiveArray() throw();
};

class NiPSysVolumeEmitter : public NiObject
{
public:
    virtual void Update();
    virtual void Initialize();
    virtual void HandleReset();
    virtual void SetActive();
    virtual void SetSystemPointer();
    virtual void EmitParticles();
    virtual void ComputeInitialPositionAndVelocity();
    virtual void QEmitRateMultiplier();
    virtual void QRadiusMultiplier();
    virtual void SetEmitterObj();
    virtual void ComputeVolumeInitialPositionAndVelocity();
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
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

protected:
    NiPSysVolumeEmitter() throw();

    char pad10[0x78 - 0x10];
};

// src: RTTI
class BSPSysArrayEmitter : public NiPSysVolumeEmitter
{
public:
    BSPSysArrayEmitter() throw() : eType(2) {}
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    void CopyMembers(BSPSysArrayEmitter* kDest, NiCloningProcess& kCloning) throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    int eType;                                          // 0x78
    NiTPrimitiveArray<NiPointer<NiAVObject> > aObjects;  // 0x80
};

// src: PC_PDB_2019 0x141cc16f0
NiObject* BSPSysArrayEmitter::CreateClone(NiCloningProcess& arCloneData)
{
    BSPSysArrayEmitter* pclone = new BSPSysArrayEmitter;
    CopyMembers(pclone, arCloneData);
    return pclone;
}
}   // namespace ns_BSPSysArrayEmitter_CreateClone

// @f4 0x141cc17b0  bsmain/BSPSysArrayEmitter.cpp:157
namespace ns_BSPSysArrayEmitter_CopyMembers {


class BSPSysArrayEmitter : public NiPSysVolumeEmitter {
public:
    uint8_t unk78[0x10];
    NiPointer<NiAVObject>* aObjects_m_pBase;
    uint8_t unk90[2];
    uint16_t aObjects_m_usSize;
    NiTArray<NiPointer<NiAVObject>, int> array;

    void CopyMembers(BSPSysArrayEmitter* apDest, NiCloningProcess& arCloneData);
};

void NiPSysVolumeEmitter_CopyMembers(NiPSysVolumeEmitter* source, NiPSysVolumeEmitter* dest, NiCloningProcess& cloneData);
void NiTArray_SetSize_NiAVObject_NiTMallocInterface(void* array, uint32_t size);
void NiTArray_SetAt_NiPointer_NiAVObject(void* array, uint32_t index, const NiPointer<NiAVObject>& value);

// src: PC_PDB_2019 0x141cc17b0
void BSPSysArrayEmitter::CopyMembers(BSPSysArrayEmitter* apDest, NiCloningProcess& arCloneData)
{
    NiPSysVolumeEmitter_CopyMembers(this, apDest, arCloneData);

    uint32_t index = aObjects_m_usSize;
    if (index != 0) {
        NiTArray_SetSize_NiAVObject_NiTMallocInterface((uint8_t*)apDest + 0x80, index);
        do {
            --index;
            NiTArray_SetAt_NiPointer_NiAVObject((uint8_t*)apDest + 0x80, index, aObjects_m_pBase[index]);
        } while (index != 0);
    }
}
}   // namespace ns_BSPSysArrayEmitter_CopyMembers

// @f4 0x141cc1830  bsmain/BSPSysArrayEmitter.cpp:240
void NiPSysVolumeEmitter_LoadBinary();

void BSPSysArrayEmitter_LoadBinary(void)
{
    NiPSysVolumeEmitter_LoadBinary();
    return;
}

// @f4 0x141cc1840  bsmain/BSPSysArrayEmitter.cpp:252
void NiPSysVolumeEmitter_LinkObject();

void BSPSysArrayEmitter_LinkObject(void)
{
    NiPSysVolumeEmitter_LinkObject();
    return;
}

// @f4 0x141cc1850  bsmain/BSPSysArrayEmitter.cpp:276
void NiPSysVolumeEmitter_RegisterStreamables();

void BSPSysArrayEmitter_RegisterStreamables(void)
{
    NiPSysVolumeEmitter_RegisterStreamables();
    return;
}

// @f4 0x141cc1860  bsmain/BSPSysArrayEmitter.cpp:285
void NiPSysVolumeEmitter_SaveBinary();

void BSPSysArrayEmitter_SaveBinary(void)
{
    NiPSysVolumeEmitter_SaveBinary();
    return;
}

// @f4 0x141cc1870  bsmain/BSPSysArrayEmitter.cpp:297
void NiPSysVolumeEmitter_IsEqual();

void BSPSysArrayEmitter_IsEqual(void)
{
    NiPSysVolumeEmitter_IsEqual();
    return;
}

// @f4 0x141cc1880  bsmain/BSPSysArrayEmitter.cpp:230
namespace ns_BSPSysArrayEmitter_CreateObject {
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern const void* const BSPSysArrayEmitter_vftable[];
extern const void* const NiTPrimitiveArray_NiPointer_NiAVObject_vftable[];

void MemoryManager_UpdateInitState(void* manager, unsigned* initState);
void* MemoryManager_Allocate(void* manager, size_t size, unsigned alignment, bool aligned);

struct NiObject;

// src: PDB 1.10.155 -- layout of BSPSysArrayEmitter
struct BSPSysArrayEmitter {
    const void* const* vtable;
    unsigned char reserved[0x70];
    unsigned eType;
    unsigned reserved2;
    const void* const* arrayVtable;
    void* aObjects_m_pBase;
    unsigned field90;
    unsigned field94;

    void NiPSysVolumeEmitter_ctor();
    static NiObject* CreateObject();
};

// src: PC_PDB_2019 0x141cc1880
NiObject* BSPSysArrayEmitter::CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSPSysArrayEmitter* result = static_cast<BSPSysArrayEmitter*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x98, 0, false));
    if (result) {
        result->NiPSysVolumeEmitter_ctor();
        result->eType = ::BSPSysArrayEmitter::PAT_NODES;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->vtable = BSPSysArrayEmitter_vftable;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->field94 = 0x10000;
        result->field90 = 0;
        result->aObjects_m_pBase = 0;
        result->arrayVtable = NiTPrimitiveArray_NiPointer_NiAVObject_vftable;
        return static_cast<NiObject*>(static_cast<void*>(result));
    }
    return 0;
}
}   // namespace ns_BSPSysArrayEmitter_CreateObject

// @f4 0x141cc1a40  bsmain/BSPSysArrayEmitter.cpp:595
namespace ns_BSPSysArrayEmitter_SetEmitterObj {
class NiAVObject;
struct BSPSysArrayEmitter
{
    unsigned __int64 field00, field08, m_kName, field18, m_pkTarget, field28, field30, field38, field40, field48, field50, field58, field60, field68;
    void* m_pkEmitterObj;
};
extern void BSPSysArrayEmitter_SetupArray(BSPSysArrayEmitter* record);

void BSPSysArrayEmitter_SetEmitterObj(BSPSysArrayEmitter* record, NiAVObject* apEmitter)
{
    record->m_pkEmitterObj = apEmitter;
    BSPSysArrayEmitter_SetupArray(record);
}
}   // namespace ns_BSPSysArrayEmitter_SetEmitterObj

// @f4 0x141cc1c20  bsmain/BSPSysArrayEmitter.cpp:356
namespace ns_BSPSysArrayEmitter_SetupArray {

struct NiRefObject
{
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;

    long m_uiRefCount;
};

struct Node
{
    char unk00[0x128];
    NiAVObject** items;
    char unk130[2];
    uint16_t count;
};

struct NiObject
{
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unk18() = 0;
    virtual Node* IsNode() = 0;
};

struct NiUpdateData
{
    float fTime;
    char unk04[4];
    uint64_t pCamera;
    uint64_t unk10;
    uint32_t FadeNodeDepth;
};

struct BSPSysArrayEmitter
{
    char unk00[0x70];
    NiObject* m_pkEmitterObj;
    char unk78[0x10];
    NiRefObject** aObjects_m_pBase;
    char unk90[2];
    uint16_t aObjects_m_usSize;
    uint16_t aObjects_m_usESize;
    void SetupArray();
};

extern "C" void NiAVObject_Update(Node* node, NiUpdateData* context);
extern "C" Node* BSPSysArrayEmitter_Add(BSPSysArrayEmitter* owner, NiAVObject* item);
extern "C" void BSPSysArrayEmitter_SetObjectPointers(BSPSysArrayEmitter* owner, NiAVObject* item);

// src: PC_PDB_2019 0x141cc1c20
void BSPSysArrayEmitter::SetupArray()
{
    uint16_t i = 0;
    while (i < aObjects_m_usSize) {
        NiRefObject* ref = aObjects_m_pBase[i];
        if (ref != 0) {
            aObjects_m_pBase[i] = 0;
            long count0 = _InterlockedDecrement(&ref->m_uiRefCount);
            if (count0 == 0)
                ref->DeleteThis();
        }
        ++i;
    }
    (&aObjects_m_usSize)[0] = 0;
    aObjects_m_usESize = 0;

    NiObject* source = m_pkEmitterObj;
    if (source == 0)
        return;

    Node* node = source->IsNode();
    if (node == 0)
        return;

    NiUpdateData UpdateData;
    UpdateData.fTime = 0.0f;
    UpdateData.pCamera = 0;
    UpdateData.unk10 = 0;
    UpdateData.FadeNodeDepth = 0;
    NiAVObject_Update(node, &UpdateData);

    unsigned int outer = node->count;
    while (outer != 0) {
        --outer;
        NiAVObject* item = node->items[outer];
        Node* child = BSPSysArrayEmitter_Add(this, item);
        if (child != 0) {
            unsigned int inner = child->count;
            while (inner != 0) {
                --inner;
                BSPSysArrayEmitter_SetObjectPointers(this, child->items[inner]);
            }
        }
    }
}
}   // namespace ns_BSPSysArrayEmitter_SetupArray

// @f4 0x141cc1d40  bsmain/BSPSysArrayEmitter.cpp:389
namespace ns_BSPSysArrayEmitter_Add {
template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T>
class NiTMallocInterface {
};

template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();
    // Q14: declared throw() so the caller keeps no unwind frame for its NiPointer
    void SetSize(unsigned int uiMaxSize) throw();
    void SetAt(unsigned int uiIndex, const T& element) throw();

    __forceinline unsigned int Add(const T& element) {
        unsigned int uiIndex = m_usSize;
        if (uiIndex >= m_usMaxSize)
            SetSize(uiIndex + m_usGrowBy);
        SetAt(uiIndex, element);
        return uiIndex;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
};


class NiObject : public NiRefObject {
public:
    virtual void* GetRTTI() const;
    virtual void* IsFadeNode();
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsLeafAnimNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsParticlesGeom();
};

class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

class NiAVObject : public NiObjectNET {
};

extern BSFixedString PArrayPoint_TagS;

class BSPSysArrayEmitter {
public:
    enum PARTICLEARRAYTYPE { kNode = 2 };

    NiNode* Add(NiAVObject* apObject);

    void* vtbl00;
    uint64_t unk08; uint64_t m_kName; uint64_t unk18; uint64_t m_pkTarget; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68;
    NiAVObject* m_pkEmitterObj;
    PARTICLEARRAYTYPE eType;
    NiTPrimitiveArray<NiPointer<NiAVObject> > aObjects;
};

// src: PC_PDB_2019 0x141cc1d40
NiNode* BSPSysArrayEmitter::Add(NiAVObject* apObject) {
    NiNode* pnode = 0;
    if (apObject) {
        pnode = apObject->IsNode();
        if (apObject == m_pkEmitterObj)
            return 0;
        bool bValid;
        switch (eType) {
        case ::BSPSysArrayEmitter::PAT_VERTICES:
            bValid = apObject->IsGeometry() || apObject->IsParticlesGeom();
            break;
        case ::BSPSysArrayEmitter::PAT_SPECIFICOBJS:
            bValid = apObject->GetExtraData(PArrayPoint_TagS) != 0;
            break;
        default:
            bValid = pnode != 0;
            break;
        }
        if (bValid) {
            {
                NiPointer<NiAVObject> spObject = { apObject };
                apObject->IncRefCount();
                aObjects.Add(spObject);
            }
            apObject->DecRefCount();
        }
    }
    return pnode;
}
}   // namespace ns_BSPSysArrayEmitter_Add

// @f4 0x141cc1e40  bsmain/BSPSysArrayEmitter.cpp:380
struct ItemObject
{
    virtual void unk00() = 0;
    virtual void Release() = 0;
    long m_uiRefCount;
};

struct ItemArray
{
    uint8_t unk00[0x88];
    ItemObject** aObjects_m_pBase;
    uint16_t aObjects_m_usMaxSize;
    uint16_t aObjects_m_usSize;
    uint16_t aObjects_m_usESize;
};

void BSPSysArrayEmitter_ClearAll(ItemArray* array)
{
    uint16_t index = 0;
    while (index < array->aObjects_m_usSize)
    {
        ItemObject** slot = &array->aObjects_m_pBase[index];
        ItemObject* item = *slot;
        if (item != 0)
        {
            *slot = 0;
            long count0 = _InterlockedDecrement(&item->m_uiRefCount);
            if (count0 == 0)
                item->Release();
        }
        ++index;
    }
    array->aObjects_m_usSize = 0;
    array->aObjects_m_usESize = 0;
}

// @f4 0x141cc1eb0  bsmain/BSPSysArrayEmitter.cpp:102
namespace ns_BSPSysArrayEmitter_ctor {
struct BSPSysArrayEmitter
{
	void** pVtable;
	char pad08[0x70];
	volatile unsigned int u78;
	char pad7c[0x4];
	void** pVtable80;
	volatile unsigned __int64 aObjects_m_pBase;
	volatile unsigned int u90;
	volatile unsigned int u94;
};
void NiPSysVolumeEmitter_ctor(BSPSysArrayEmitter* apThis);
extern void* BSPSysArrayEmitter_vftable[];
extern void* NiTPrimitiveArray_NiPointer_NiAVObject_vftable[];

BSPSysArrayEmitter* BSPSysArrayEmitter_ctor(BSPSysArrayEmitter* apThis)
{
	NiPSysVolumeEmitter_ctor(apThis);
	apThis->u78 = 2;
	apThis->pVtable = BSPSysArrayEmitter_vftable;
	apThis->u90 = 0;
	apThis->pVtable80 = NiTPrimitiveArray_NiPointer_NiAVObject_vftable;
	apThis->u94 = 0x10000;
	apThis->aObjects_m_pBase = 0;
	return apThis;
}
}   // namespace ns_BSPSysArrayEmitter_ctor

// @f4 0x141cc1f10  bsmain/BSPSysArrayEmitter.cpp:114
void BSPSysArrayEmitter_GetAPoint(void*, void*, void*, void*);

void BSPSysArrayEmitter_ComputeVolumeInitialPositionAndVelocity(void* apArg1, void* apArg2, void* arPosition, void* arVelocity)
{
    BSPSysArrayEmitter_GetAPoint(apArg1, arPosition, arVelocity, arVelocity);
}

// @f4 0x141cc1f30  bsmain/BSPSysArrayEmitter.cpp:260
namespace ns_BSPSysArrayEmitter_PostLinkObject {
class BSPSysArrayEmitter;
void NiObject_PostLinkObject(void*, void*);
void BSPSysArrayEmitter_SetupArray(void*, void*);

void BSPSysArrayEmitter_PostLinkObject(BSPSysArrayEmitter* apArg1, void* arStream)
{
    BSPSysArrayEmitter_SetupArray(apArg1, arStream);
    NiObject_PostLinkObject(apArg1, arStream);
}
}   // namespace ns_BSPSysArrayEmitter_PostLinkObject

// @f4 0x141cc1f60  bsmain/BSPSysArrayEmitter.cpp:431
namespace ns_BSPSysArrayEmitter_SetObjectPointers {
extern "C" void* BSPSysArrayEmitter_Add(void* self);

struct NiNode {
    uint8_t unk00[0x128];
    void** m_kChildren_m_pBase;
    uint8_t unk130[2];
    uint16_t m_kChildren_m_usSize;
};

extern "C" void BSPSysArrayEmitter_SetObjectPointers(void* self, void* apObject)
{
    NiNode* pnode = static_cast<NiNode*>(BSPSysArrayEmitter_Add(self));
    if (pnode != nullptr) {
        uint32_t I = pnode->m_kChildren_m_usSize;
        if (I != 0) {
            do {
                void** array = pnode->m_kChildren_m_pBase;
                --I;
                BSPSysArrayEmitter_SetObjectPointers(self, array[I]);
            } while (I != 0);
        }
    }
}
}   // namespace ns_BSPSysArrayEmitter_SetObjectPointers

// @f4 0x141cc1fc0  bsmain/BSPSysArrayEmitter.cpp:451
namespace ns_BSPSysArrayEmitter_GetAPoint {
extern "C" {
float BSRandom_Float0To1(void);
void BSPSysArrayEmitter_GetPointFromObject(void* self, void* item, NiPoint3* out, void* arg3);
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
}

// src: RTTI vtable ??_7?$CombatPathT@... at 0x142d7e468 (cover-path request object)
struct BSPSysArrayEmitter {
    uint64_t unk00, unk08, m_kName, unk18;
    uint64_t m_pkTarget, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, m_pkEmitterObj;
    uint32_t eType;
    uint32_t unk7C;
    uint64_t unk80;
    void** aObjects_m_pBase;
    uint16_t aObjects_m_usMaxSize;
    uint16_t aObjects_m_usSize;
    void GetAPoint(NiPoint3* out, void* arVel);
};

void BSPSysArrayEmitter::GetAPoint(NiPoint3* arPos, void* arVel)
{
    uint32_t uitotal = aObjects_m_usSize;
    void* pobj;
    if (uitotal != 0) {
        float fraction = BSRandom_Float0To1();
        uint32_t uirandIndex = (uint32_t)(fraction * (float)uitotal);
        if (uirandIndex == uitotal)
            --uirandIndex;
        pobj = aObjects_m_pBase[uirandIndex];
    } else {
        pobj = nullptr;
    }

    if (eType != ::BSPSysArrayEmitter::PAT_VERTICES) {
        BSPSysArrayEmitter_GetPointFromObject(this, pobj, arPos, arVel);
    } else {
        arPos->x = NiPoint3_ZERO;
        arPos->y = NiPoint3_ZERO_y;
        arPos->z = NiPoint3_ZERO_z;
    }
}
}   // namespace ns_BSPSysArrayEmitter_GetAPoint

// @f4 0x141cc22c0  bsmain/BSPSysArrayEmitter.cpp:233
// Same code as 0x14019c020 (matched). Original: CreateNS_BSPSysArrayEmitter::Create
void BSPSysArrayEmitter_CreateObject();

void CreateNS_BSPSysArrayEmitter_Create(void)
{
    BSPSysArrayEmitter_CreateObject();
    return;
}

// @f4 0x141cc22d0  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_ctor_NiPointer_NiAVObject {
// NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>> (Gamebryo array of 8-byte NiPointer<NiAVObject> elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>> (src: RTTI)
extern const void* const NiTArray_vftable_NiPointer_NiAVObject[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>(maxSize, growBy)
NiTArray* ConstructNiTArray_NiPointer_NiAVObject(NiTArray* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_vftable_NiPointer_NiAVObject;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_ctor_NiPointer_NiAVObject

// @f4 0x141cc2320  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_NiPointer_NiAVObject_ctor {
// NiTPrimitiveArray<NiPointer<NiAVObject>>, a NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_NiPointer_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>> base and of NiTPrimitiveArray<NiPointer<NiAVObject>> (src: RTTI)
extern const void* const NiTArray_vftable_NiPointer_NiAVObject[];
extern const void* const NiTPrimitiveArray_NiPointer_NiAVObject_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<NiPointer<NiAVObject>>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_NiPointer_NiAVObject* ConstructNiTPrimitiveArray_NiPointer_NiAVObject(NiTPrimitiveArray_NiPointer_NiAVObject* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_vftable_NiPointer_NiAVObject;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_NiPointer_NiAVObject_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_NiPointer_NiAVObject_ctor

// @f4 0x141cc2380  bsmain/BSPSysArrayEmitter.h:50
namespace ns_PArrayPoint_ctor {
struct PArrayPoint;

struct PArrayPoint
{
	void** pVtable;
};

extern char PArrayPoint_TagS[];
extern void* PArrayPoint_vftable[];
void NiExtraData_ctor_BSFixedString(PArrayPoint*, void*);

PArrayPoint* PArrayPoint_ctor(PArrayPoint* apThis)
{
	NiExtraData_ctor_BSFixedString(apThis, PArrayPoint_TagS);
	apThis->pVtable = PArrayPoint_vftable;
	return apThis;
}
}   // namespace ns_PArrayPoint_ctor

// @f4 0x141cc23f0
namespace ns_BSPSysArrayEmitter_dtor {
uint64_t NiFree_NiMemoryDefines(uint64_t);
uint64_t NiPSysModifier_dtor(uint64_t);

extern unsigned char NiTArray_vftable_NiPointer_NiAVObject[];

uint64_t BSPSysArrayEmitter_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self + 0x80) = reinterpret_cast<uintptr_t>(NiTArray_vftable_NiPointer_NiAVObject);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x88);
    NiFree_NiMemoryDefines(value2);
    return NiPSysModifier_dtor(self);
}
}   // namespace ns_BSPSysArrayEmitter_dtor

// @f4 0x141cc2430
namespace ns_NiTArray_scalar_deleting_dtor_NiPointer_NiAVObject {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_vftable_NiPointer_NiAVObject[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTArray_scalar_deleting_dtor_NiPointer_NiAVObject(void** self, uint32_t flags) {
    self[0] = NiTArray_vftable_NiPointer_NiAVObject;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_NiPointer_NiAVObject

// @f4 0x141cc24a0
namespace ns_NiTPrimitiveArray_NiPointer_NiAVObject_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_vftable_NiPointer_NiAVObject[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTPrimitiveArray_NiPointer_NiAVObject_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_vftable_NiPointer_NiAVObject;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTPrimitiveArray_NiPointer_NiAVObject_scalar_deleting_dtor

// @f4 0x141cc2510
namespace ns_BSPSysArrayEmitter_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}


void NiFree_NiMemoryDefines(void* block) throw(); // NiFree

// src: RTTI
template <class T, class Alloc>
class NiTArray
{
public:
    virtual ~NiTArray() { NiFree_NiMemoryDefines(m_pBase); }

    T* m_pBase; // 0x08
};

class BSPSysArrayEmitter;
void NiPSysModifier_dtor(BSPSysArrayEmitter* emitter) throw(); // base class destructor (NiPSysEmitter)

// src: RTTI
class BSPSysArrayEmitter
{
public:
    BSPSysArrayEmitter* BSPSysArrayEmitter_scalar_deleting_dtor(uint32_t flags);

    uint8_t                                                                     unk00[0x80];
    NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > > objects; // 0x80
};

// Virtual slot 0, the scalar deleting destructor: frees the object array, destroys the base part and frees the
// block when asked.
BSPSysArrayEmitter* BSPSysArrayEmitter::BSPSysArrayEmitter_scalar_deleting_dtor(uint32_t flags)
{
    objects.NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > >::~NiTArray();
    NiPSysModifier_dtor(this);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_BSPSysArrayEmitter_scalar_deleting_dtor

// @f4 0x141cc2590
namespace ns_PArrayPoint_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraData_dtor(void*, int);

void* PArrayPoint_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiExtraData_dtor(apArg1, apArg2);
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
}   // namespace ns_PArrayPoint_scalar_deleting_dtor

// @f4 0x141cc25f0  gamebryo/corelibs/nimain/NiTArray.inl:203
namespace ns_NiTArray_Add_NiAVObject {
struct NiTArray
{
    virtual ~NiTArray();
    char** m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    void NiTArray_SetSize_NiAVObject_NiTMallocInterface(unsigned int capacity);
    void NiTArray_SetAt_NiPointer_NiAVObject(unsigned int index, char*& element);
    unsigned int NiTArray_Add_NiAVObject(char*& element);
};

// src: New Vegas growable array reference.
unsigned int NiTArray::NiTArray_Add_NiAVObject(char*& element)
{
    unsigned int index = m_usSize;
    if (index >= m_usMaxSize)
        NiTArray_SetSize_NiAVObject_NiTMallocInterface(index + m_usGrowBy);
    NiTArray_SetAt_NiPointer_NiAVObject(index, element);
    return index;
}
}   // namespace ns_NiTArray_Add_NiAVObject

// @f4 0x141cc2650  gamebryo/corelibs/nimain/NiTArray.inl:400
namespace ns_NiTArray_Compact_NiPointer_NiAVObject {
void* NiMalloc(size_t size);
void NiFree(void* pMemory);


template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int uiCount) { return static_cast<T*>(NiMalloc(sizeof(T) * uiCount)); }
    static void Deallocate(T* pArray) { NiFree(pArray); }
};

template <class T, class TAlloc>
class NiTArray
{
public:
    virtual ~NiTArray();

    void Compact();

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 0x141cc2650
template <class T, class TAlloc>
void NiTArray<T, TAlloc>::Compact()
{
    if (m_usESize == m_usSize)
        return;

    // Move the non-null entries to the front.
    if (m_usESize)
    {
        for (unsigned short i = 0, j = 0; i < m_usSize; i++)
        {
            if (m_pBase[i] != T(0))
            {
                if (m_pBase[j] != m_pBase[i])
                    m_pBase[j] = m_pBase[i];
                j++;
            }
        }
    }

    // Shrink the storage to the used size.
    T* pSaveBase = m_pBase;
    m_usSize = m_usESize;
    m_usMaxSize = m_usSize;
    if (m_usMaxSize > 0)
    {
        m_pBase = TAlloc::Allocate(m_usMaxSize);
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = pSaveBase[i];
    }
    else
    {
        m_pBase = 0;
    }
    TAlloc::Deallocate(pSaveBase);
}

template void NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > >::Compact();
}   // namespace ns_NiTArray_Compact_NiPointer_NiAVObject

// @f4 0x141cc27d0  bsmain/BSPSysArrayEmitter.h:72
namespace ns_BSPSysArrayEmitter_GetRTTI {
extern const NiRTTI BSPSysArrayEmitter_ms_RTTI;

class BSPSysArrayEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysArrayEmitter::GetRTTI() const
{
    return &BSPSysArrayEmitter_ms_RTTI;
}
}   // namespace ns_BSPSysArrayEmitter_GetRTTI

// @f4 0x141cc27e0  bsmain/BSPSysArrayEmitter.h:47
namespace ns_PArrayPoint_GetRTTI {
struct NiRTTI;
extern const NiRTTI PArrayPoint_ms_RTTI;

class PArrayPoint {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* PArrayPoint::GetRTTI() const
{
    return &PArrayPoint_ms_RTTI;
}
}   // namespace ns_PArrayPoint_GetRTTI

// @f4 0x141cc27f0  gamebryo/corelibs/nimain/NiTArray.inl:53
// Stand-in for the object layout this getter reads: a 16-bit field at offset 0x12.
struct S {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint16_t unk0C;
    uint16_t unk0E;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};

static_assert(offsetof(S, m_usSize) == 0x12, "");

// Reads the 16-bit field at offset 0x12 and returns it zero-extended to 32 bits.
int NiTArray_GetSize_NiAVObject_NiTMallocInterface(S *obj) {
    return obj->m_usSize;
}

// @f4 0x141cc2800  gamebryo/corelibs/nimain/NiTArray.inl:362
// Reference-counted base object; slot 1 of its vtable is the self-delete entry.
struct UnkRefObject {
    virtual void Unk00();
    virtual void DeleteThis();
    long m_uiRefCount;      // 0x08

    bool DecRefCount() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        return count == 0;
    }
};

// Pointer array with a 16-bit element count.
struct UnkPointerArray {
    uint64_t unk00;         // 0x00
    UnkRefObject** m_pBase;    // 0x08
    uint16_t m_usMaxSize;      // 0x10
    uint16_t m_usSize;          // 0x12
    uint16_t m_usESize;        // 0x14
};

// NiTArray_RemoveAll_NiTMallocInterface: releases every element, then marks the array empty.
void NiTArray_RemoveAll_NiTMallocInterface(UnkPointerArray* self) {
    for (uint16_t i = 0; i < self->m_usSize; ++i) {
        UnkRefObject* item = self->m_pBase[i];
        if (item) {
            self->m_pBase[i] = 0;
            if (item->DecRefCount())
                item->DeleteThis();
        }
    }
    self->m_usSize = 0;
    self->m_usESize = 0;
}

// @f4 0x141cc2860  gamebryo/corelibs/nimain/NiTArray.inl:298
namespace ns_NiTArray_RemoveAt_NiTMallocInterface {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        unsigned int newRefCount = (unsigned int)_InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    long refCount; // 0x08
};

class NiAVObject : public NiRefObject
{
};

class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}

    NiPointer(NiAVObject* p) throw() : m_pObject(p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }

    NiPointer(const NiPointer& other) throw()
    {
        m_pObject = other.m_pObject;
        NiAVObject* p = other.m_pObject;
        if (p)
            _InterlockedIncrement(&p->refCount);
        m_pObject = p;
    }

    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other) throw()
    {
        m_pObject = other.m_pObject;
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->refCount);
        return *this;
    }

    void Reset() throw()
    {
        NiAVObject* p = m_pObject;
        if (p)
        {
            m_pObject = 0;
            p->DecRefCount();
        }
    }

    NiAVObject* m_pObject;
};

class NiTArray
{
public:
    NiPointer NiTArray_RemoveAt_NiTMallocInterface(uint32_t index) throw();

    void* vtable;        // 0x00
    NiPointer* m_pBase;     // 0x08
    uint16_t m_usMaxSize;    // 0x10
    uint16_t m_usSize;       // 0x12
    uint16_t m_usESize;   // 0x14
    uint16_t m_usGrowBy;     // 0x16
};

NiPointer NiTArray::NiTArray_RemoveAt_NiTMallocInterface(uint32_t uiIndex) throw()
{
    if (uiIndex >= m_usSize)
        return NiPointer();

    NiPointer element = m_pBase[uiIndex];
    m_pBase[uiIndex].Reset();
    if (element.m_pObject)
        --m_usESize;

    uint32_t last = (uint16_t)(m_usSize - 1);
    if (uiIndex == last)
        m_usSize = (uint16_t)last;

    return element;
}
}   // namespace ns_NiTArray_RemoveAt_NiTMallocInterface

// @f4 0x141cc2930  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_SetAt_NiPointer_NiAVObject {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class NiAVObject : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int NiTArray_local_static_guard_NiTMallocInterface;
    extern NiPointer<NiAVObject> NiTArray_tcmp_NiTMallocInterface;
    void atexit_NiTArray_tcmp_NiTMallocInterface();
    int atexit_atonexit(void (*)());
}

template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > >
{
public:
    virtual ~NiTArray();
    NiPointer<NiAVObject>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<NiAVObject>& element);
};

// src: PC_PDB_2019 0x141cc2930
void NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > >::SetAt(unsigned int uiIndex, const NiPointer<NiAVObject>& element)
{
    if (!(NiTArray_local_static_guard_NiTMallocInterface & 1)) {
        NiTArray_local_static_guard_NiTMallocInterface |= 1;
        NiTArray_tcmp_NiTMallocInterface.m_pObject = 0;
        atexit_atonexit(atexit_NiTArray_tcmp_NiTMallocInterface);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != NiTArray_tcmp_NiTMallocInterface)
            ++m_usESize;
    } else if (element != NiTArray_tcmp_NiTMallocInterface) {
        if (m_pBase[uiIndex] == NiTArray_tcmp_NiTMallocInterface)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != NiTArray_tcmp_NiTMallocInterface) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace ns_NiTArray_SetAt_NiPointer_NiAVObject

// @f4 0x141cc2a00  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_SetAtGrow_NiAVObject_NiTMallocInterface {
struct NiTArray
{
    virtual ~NiTArray();
    char** m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    void NiTArray_SetSize_NiAVObject_NiTMallocInterface(unsigned int capacity);
    void NiTArray_SetAt_NiPointer_NiAVObject(unsigned int index, char* const& element);
    unsigned int NiTArray_SetAtGrow_NiAVObject_NiTMallocInterface(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int NiTArray::NiTArray_SetAtGrow_NiAVObject_NiTMallocInterface(unsigned int uiIndex, char* const& element)
{
    if (uiIndex >= m_usMaxSize)
        NiTArray_SetSize_NiAVObject_NiTMallocInterface(uiIndex + m_usGrowBy);
    NiTArray_SetAt_NiPointer_NiAVObject(uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_SetAtGrow_NiAVObject_NiTMallocInterface

// @f4 0x142af48f0  bsmain/BSPSysArrayEmitter.cpp:34
namespace ns_init_PArrayPoint_TagS {
class BSFixedString;

extern BSFixedString PArrayPoint_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PArrayPoint_TagS();

// src: The initializer's string literal supplies the name.
void InitializePAPFixedString()
{
    BSFixedString_ctor_char(&PArrayPoint_TagS, "PAP");
    atexit_atonexit(atexit_PArrayPoint_TagS);
}
}   // namespace ns_init_PArrayPoint_TagS

// @f4 0x142af4920  bsmain/BSPSysArrayEmitter.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysArrayEmitter_ms_RTTI;
extern TypeInfo NiPSysVolumeEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysArrayEmitter type by name.  src: STRING "BSPSysArrayEmitter"
void init_BSPSysArrayEmitter_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysArrayEmitter_ms_RTTI, "BSPSysArrayEmitter", &NiPSysVolumeEmitter_ms_RTTI);
}

// @f4 0x142af4940  bsmain/BSPSysArrayEmitter.cpp:25
namespace ns_init_PArrayPoint_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration PArrayPoint_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the PArrayPoint type by name.  src: STRING "PArrayPoint"
void init_PArrayPoint_ms_RTTI()
{
    NiRTTI_ctor(&PArrayPoint_ms_RTTI, "PArrayPoint", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_PArrayPoint_ms_RTTI

// @f4 0x142bfe530
namespace ns_atexit_PArrayPoint_TagS {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PArrayPoint::TagS'

extern char PArrayPoint_TagS;
void BSFixedString_dtor(void *object);

void atexit_PArrayPoint_TagS() { BSFixedString_dtor(&PArrayPoint_TagS); }
}   // namespace ns_atexit_PArrayPoint_TagS

// @f4 0x142bfe540
namespace ns_atexit_NiTArray_tcmp_NiTMallocInterface {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* NiTArray_tcmp_NiTMallocInterface;

void atexit_NiTArray_tcmp_NiTMallocInterface()
{
    NiRefObject* object = NiTArray_tcmp_NiTMallocInterface;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiTArray_tcmp_NiTMallocInterface
