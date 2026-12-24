// Functions of shared/tesforms/world/TESObjectREFR_Sync in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140488030
namespace ns_lambda_73c503c4_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_73c503c4_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_73c503c4_helper_func_cdecl

// @f4 0x1404880b0
namespace ns_lambda_ffa5d329_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_ffa5d329_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_ffa5d329_operator_call

// @f4 0x1404880d0
namespace ns_lambda_ffa5d329_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_ffa5d329_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_ffa5d329_helper_func_cdecl

// @f4 0x140488100
namespace ns_BSVisit_TraverseScenegraphAVObjects_NiAVObject_BSVisit_BSVisitControl_NiAVObject {
// src: PC_PDB_2019 class layout and scene graph type names
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
struct NiRTTI;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiAVObject* IsAVObject();
    virtual NiNode* IsNode();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtra;
};

class NiMatrix3
{
public:
    float m_aafEntry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

// src: RTTI for the child array type, Gamebryo array layout
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usEffectiveSize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

namespace BSVisit
{
    // src: PC_PDB_2019 enum name, reasoned enumerator names
    enum BSVisitControl
    {
        Continue,
        Stop,
        SkipChildren
    };

    template <class Visitor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apAVObject, Visitor& visitor);

    // src: PC_PDB_2019 0x140488100
    template <>
    BSVisitControl TraverseScenegraphAVObjects<BSVisitControl(NiAVObject*)>(
        NiAVObject* apAVObject, BSVisitControl (&visitor)(NiAVObject*))
    {
        BSVisitControl result = Continue;
        unsigned int index = 0;
        if (apAVObject) {
            result = visitor(apAVObject);
            if (result == SkipChildren) {
                result = Continue;
            } else if (NiNode* node = apAVObject->IsNode()) {
                const unsigned int childCount = node->m_kChildren.m_usSize;
                for (; index < childCount; ++index) {
                    if (result == Stop)
                        break;

                    NiAVObject* child = node->m_kChildren.m_pBase[index].m_pObject;
                    result = TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
        return result;
    }
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_NiAVObject_BSVisit_BSVisitControl_NiAVObject

// @f4 0x1404881c0
namespace ns_TESObjectREFRSync_REFRSyncController_ctor_void {
struct NiMatrix3
{
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
};

struct NiTransform
{
    NiPoint3 m_Translate;
    NiMatrix3 m_Rotate;
    float m_fScale;
};

struct REFRSyncController
{
    void* vftable;
    uint64_t base0;
    uint64_t base1;
    uint64_t base2;
    uint64_t base3;
    uint64_t base4;
    uint64_t base5;
    uint64_t base6;
    uint64_t base7;
    uint32_t hTarget;
    uint32_t hSource;
    void* spSourceObject;
    void* spSource;
    NiTransform ExtraTrans;
    bool bSyncTranslation;
};

extern "C" unsigned char TESObjectREFRSync_REFRSyncController_vftable[];
extern "C" void NiTimeController_ctor(void*);

void* TESObjectREFRSync_REFRSyncController_ctor(REFRSyncController* obj)
{
    NiTimeController_ctor(obj);
    obj->vftable = TESObjectREFRSync_REFRSyncController_vftable;
    obj->hTarget = 0;
    obj->hSource = 0;
    (&obj->spSourceObject)[0] = 0;
    obj->spSource = 0;
    obj->ExtraTrans.m_fScale = 1.0f;
    return obj;
}
}   // namespace ns_TESObjectREFRSync_REFRSyncController_ctor_void

// @f4 0x140488200
namespace ns_TESObjectREFRSync_REFRSyncController_ctor_TESObjectREFR_Sync {
// addr: 0x140488200
// src: PC_PDB_2019 0x140488200
// src: public symbol name, reasoned constructor sequence
// TESObjectREFRSync::REFRSyncController::REFRSyncController: keeps the source and target handles,
// the counted source objects and the offset transform, then attaches to the target object.

struct NiObjectNET;
struct NiTimeControllerBase;

// NiTimeController::NiTimeController
extern void NiTimeController_ctor(NiTimeControllerBase* self) throw();
// NiTimeController::SetTarget
extern void NiTimeController_SetTarget(NiTimeControllerBase* self, NiObjectNET* apTarget) throw();
// TESObjectREFRSync::REFRSyncController vftable
extern void* TESObjectREFRSync_REFRSyncController_vftable[];

// The NiTimeController part, built by its own constructor and then given the controller's table.
struct NiTimeControllerBase
{
    NiTimeControllerBase()
    {
        NiTimeController_ctor(this);
        vtable = TESObjectREFRSync_REFRSyncController_vftable;
    }

    void* vtable;
    uint8_t unk08[0x48 - 0x08];
};

struct Handle
{
    Handle(const Handle& rhs) : iHandle(rhs.iHandle) {}

    uint32_t iHandle;
};

struct NiRefObject_140488200
{
    void* vtable;
    long m_uiRefCount;
};

struct NiPointer
{
    NiPointer(NiRefObject_140488200* p) : m_pObject(p)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }

    NiRefObject_140488200* m_pObject;
};

// Rotation rows, then translation with the scale in the last lane.
struct NiTransform
{
    NiTransform(const NiTransform& o)
    {
        _mm_store_ps((float*)&m_Rotate[0], _mm_load_ps((const float*)&o.m_Rotate[0]));
        _mm_store_ps((float*)&m_Rotate[1], _mm_load_ps((const float*)&o.m_Rotate[1]));
        _mm_store_ps((float*)&m_Rotate[2], _mm_load_ps((const float*)&o.m_Rotate[2]));
        m_Translate.m128_f32[3] = 1.0f;
        _mm_store_ps((float*)&m_Translate, _mm_load_ps((const float*)&o.m_Translate));
    }

    __m128 m_Rotate[3];
    __m128 m_Translate;
};

struct REFRSyncController_140488200
{
    REFRSyncController_140488200(Handle ahSource, NiRefObject_140488200* apSourceObject,
                                 NiRefObject_140488200* apSource, Handle ahTarget,
                                 NiObjectNET* apTarget, const NiTransform& arTrans,
                                 bool abSyncTranslation);

    NiTimeControllerBase kController;
    Handle hTarget;
    Handle hSource;
    NiPointer spSourceObject;
    NiPointer spSource;
    NiTransform ExtraTrans;
    bool bSyncTranslation;
};

REFRSyncController_140488200::REFRSyncController_140488200(Handle ahSource,
                                                           NiRefObject_140488200* apSourceObject,
                                                           NiRefObject_140488200* apSource,
                                                           Handle ahTarget,
                                                           NiObjectNET* apTarget,
                                                           const NiTransform& arTrans,
                                                           bool abSyncTranslation)
    : hTarget(ahTarget), hSource(ahSource), spSourceObject(apSourceObject), spSource(apSource),
      ExtraTrans(arTrans)
{
    bSyncTranslation = abSyncTranslation;
    NiTimeController_SetTarget(&kController, apTarget);
}
}   // namespace ns_TESObjectREFRSync_REFRSyncController_ctor_TESObjectREFR_Sync

// @f4 0x1404882c0
namespace ns_TESObjectREFRSync_REFRSyncController_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    Object3* m50; // +0x50
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char TESObjectREFRSync_REFRSyncController_vftable[];
void NiTimeController_dtor(void*);

void TESObjectREFRSync_REFRSyncController_dtor(Object* apArg1)
{
    apArg1->m0 = TESObjectREFRSync_REFRSyncController_vftable;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        long count0 = _InterlockedDecrement((long*)&apArg1->m58->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value3 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m8) == 0)
        {
            value3->vf1();
        }
    }
    NiTimeController_dtor(apArg1);
}
}   // namespace ns_TESObjectREFRSync_REFRSyncController_dtor

// @f4 0x140488320
namespace ns_TESObjectREFRSync_REFRSyncController_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    Object3* m50; // +0x50
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESObjectREFRSync_REFRSyncController_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiTimeController_dtor(void*);

void* TESObjectREFRSync_REFRSyncController_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = TESObjectREFRSync_REFRSyncController_vftable;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        long count0 = _InterlockedDecrement((long*)&apArg1->m58->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value3 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m8) == 0)
        {
            value3->vf1();
        }
    }
    NiTimeController_dtor(apArg1);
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
}   // namespace ns_TESObjectREFRSync_REFRSyncController_scalar_deleting_dtor

// @f4 0x1404883d0
namespace ns_TESObjectREFRSync_REFRSyncController_GetRTTI {
// src: reasoned name

extern unsigned char TESObjectREFRSync_REFRSyncController_ms_RTTI[];

void* TESObjectREFRSync_REFRSyncController_GetRTTI()
{
    return TESObjectREFRSync_REFRSyncController_ms_RTTI;
}
}   // namespace ns_TESObjectREFRSync_REFRSyncController_GetRTTI

// @f4 0x1404883e0
namespace ns_TESObjectREFRSync_REFRSyncController_TargetIsRequiredType {
class NiTimeController;

// src: RTTI slot 0x31. The REFRSyncController override accepts every target type.
extern "C" bool TESObjectREFRSync_REFRSyncController_TargetIsRequiredType(const NiTimeController*)
{
    return true;
}
}   // namespace ns_TESObjectREFRSync_REFRSyncController_TargetIsRequiredType
