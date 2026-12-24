// Functions of shared/facegen/BSFaceGenModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x14067e8b0
namespace ns_BSFaceGenModelMeshData_dtor {
// src: PC_PDB_2019 0x14067e8b0
// BSFaceGenModelMeshData::~BSFaceGenModelMeshData (Shared/FaceGen/BSFaceGenModel.cpp)
//
// The destructor has no body of its own: it is the member destructors, run in
// reverse order of declaration (spCharGenMorphs, hTri, spModel, spModelRoot).

// Reference-counted pointer to a NiRefObject-derived object.
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;   // 0x0
};

struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;   // 0x0
};

namespace BSResource
{
    struct EntryBase;

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// One of the queues the TRI entry database parks released entries in.
struct TriEntryQueue
{
    void* pHead;   // 0x00
    void* pTail;   // 0x08
    void* pLock;   // 0x10
};

void BSResource_EntryQueue_Push_ModelLoader_4(TriEntryQueue* apQueue, BSResource::EntryBase* apEntry);   // BSResource::EntryQueue<...>::Push

// The database's ring of release queues and the index of the one in use.
struct TriEntryQueueRing
{
    enum { QUEUE_COUNT = 32 };

    // A released entry goes on the queue before the current one.
    void PushReleased(BSResource::EntryBase* apEntry)
    {
        // Q14: the un-wrapped index is given a second use (the range hint), which
        // keeps the add and the wrap as two separate steps.
        unsigned int uiIndex = uiCurrentQueue + (QUEUE_COUNT - 1);
        __assume(uiIndex < 2 * QUEUE_COUNT);
        BSResource_EntryQueue_Push_ModelLoader_4(&aQueues[uiIndex % QUEUE_COUNT], apEntry);
    }

    TriEntryQueue aQueues[QUEUE_COUNT];   // 0x000
    unsigned int  uiCurrentQueue;         // 0x300
};

// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, as far as this function uses it.
struct TriEntryDB
{
    unsigned char     pad_00000[0x11700];
    TriEntryQueueRing kReleaseQueues;     // 0x11700
};

extern TriEntryDB* BSTSingletonSDMBase_pinstanceS_27;   // BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> instance pointer

// BSResource::RHandleType<Entry<TriData>, EntryDB<TRI::DBTraits>>: a counted
// reference to a TRI database entry.
class TriHandle
{
public:
    ~TriHandle()
    {
        if (pEntry)
            Release(pEntry);
    }

    static void Release(BSResource::EntryBase* apEntry)
    {
        TriEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_27;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            pDB->kReleaseQueues.PushReleased(apEntry);
    }

    BSResource::EntryBase* pEntry;   // 0x0
};

class BSFaceGenModelMeshData : public BSIntrusiveRefCounted
{
public:
    ~BSFaceGenModelMeshData();

    NiPointer<NiRefObject> spModelRoot;       // 0x08 NiPointer<NiNode>
    NiPointer<NiRefObject> spModel;           // 0x10 NiPointer<BSTriShape>
    TriHandle              hTri;              // 0x18
    NiPointer<NiRefObject> spCharGenMorphs;   // 0x20 NiPointer<BSFaceGenMorphData>
};

BSFaceGenModelMeshData::~BSFaceGenModelMeshData()
{
}
}   // namespace ns_BSFaceGenModelMeshData_dtor

// @f4 0x14067e9b0
namespace ns_BSFaceGenModel_dtor {
// src: PC_PDB_2019 0x14067e9b0 (Shared/FaceGen/BSFaceGenModel.cpp)
// BSFaceGenModel::~BSFaceGenModel: drops the mesh data, then the NiRefObject base.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence (uiinitFence)
extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject::ms_uiObjects

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis();

    unsigned int m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0)
            delete pObj;
    }

    void Reset()
    {
        T* pObj = pObject;
        if (pObj) {
            pObject = 0;
            if (_InterlockedDecrement(&pObj->uiRefCount) == 0)
                delete pObj;
        }
    }

    T* pObject;
};

// src: PC_PDB_2019 (BSFaceGenModelMeshData; refcount first, from BSIntrusiveRefCounted)
class BSFaceGenModelMeshData
{
public:
    ~BSFaceGenModelMeshData();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    volatile long uiRefCount;   // 00
};

// src: PC_PDB_2019 (BSNonReentrantSpinLock)
class BSNonReentrantSpinLock
{
public:
    volatile unsigned int uiLock;
};

// src: PC_PDB_2019 (BSFaceGenModel)
class BSFaceGenModel : public NiRefObject
{
public:
    virtual ~BSFaceGenModel();

    BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount> spMeshData;   // 10
    BSNonReentrantSpinLock MeshProtect;                                                    // 18
};

BSFaceGenModel::~BSFaceGenModel()
{
    spMeshData.Reset();
}
}   // namespace ns_BSFaceGenModel_dtor

// @f4 0x14067ecc0
namespace ns_BSFaceGenModel_CreateNewMesh {
class BSShaderMaterial;
class BSShaderProperty;
class MemoryManager;
class NiExtraData;
class NiObject;
class NiObjectNET;
bool BSFaceGenModel_CreateNewMesh(uint8_t *self,uint8_t *a1);
class BSShaderProperty {
public:
    void SetMaterial(BSShaderMaterial *, bool);
};
class MemoryManager {
    friend bool BSFaceGenModel_CreateNewMesh(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiObject {
public:
    NiObject * Clone();
};
class NiObjectNET {
public:
    bool AddExtraData(NiExtraData *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;
uint64_t BSFaceGenModelExtraData_ctor(uint8_t *, uint8_t *);
uint64_t BSFaceGenBaseMorphExtraData_ctor_BSGeometry_FffTriFileDataS(uint8_t *, uint8_t *, uint8_t *);
uint64_t BSFaceGenBaseMorphExtraData_ctor_BSGeometry(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_17(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

bool BSFaceGenModel_CreateNewMesh(uint8_t *self,uint8_t *a1)
{
    int64_t *v1;
    int64_t *v3;
    uint8_t *v4;
    uint8_t *this_00;
    bool v5;
    uint8_t *v6;
    uint8_t *v7;
    uint8_t *v8;
    uint8_t *this_01;
    uint8_t *v9;

    v9 = (uint8_t *)0x0;
    MemoryContextScope ctx0(0x4f);
    v3 = *(int64_t **)a1;
    if (v3 != (int64_t *)0x0) {
        *(uint64_t *)a1 = 0;
        v1 = v3 + 1;
        decref_17(v1, v3);
    }
    if ((*(int64_t *)(self + 0x10) == 0) || (v4 = *(uint8_t **)(*(int64_t *)(self + 0x10) + 0x10), v4 == (uint8_t *)0x0)) {
        v5 = false;
        goto LAB_14067ee87;
    }
    v6 = ((uint8_t *)(((NiObject *)(v4))->Clone()));
    v4 = *(uint8_t **)a1;
    if (v4 != v6) {
        if (v6 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v6 + 8));
        }
        *(uint8_t **)a1 = v6;
        if (v4 != (uint8_t *)0x0) {
            v6 = v4 + 8;
            if (_InterlockedDecrement((long *)&*(int *)v6) == 0) {
                (*(void (**)(uint8_t *))(*(int64_t *)v4 + 8))(v4);
            }
        }
    }
    this_00 = *(uint8_t **)(*(int64_t *)a1 + 0x138);
    if (this_00 != (uint8_t *)0x0) {
        ((BSShaderProperty *)(this_00))->SetMaterial((BSShaderMaterial *)(*(uint8_t **)(this_00 + 0x58)), true);
    }
    if (*(int64_t *)(*(int64_t *)(self + 0x10) + 0x18) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        v7 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x28, 0, false)));
        if (v7 != (uint8_t *)0x0) {
            v8 = (uint8_t *) BSFaceGenBaseMorphExtraData_ctor_BSGeometry_FffTriFileDataS (v7,*(uint8_t **)a1, (uint8_t *)(*(int64_t *)(*(int64_t *)(*(int64_t *)(self + 0x10) + 0x18) + 0x20) + 0x10));
LAB_14067ee20:
            if (v8 != (uint8_t *)0x0) {
                ((NiObjectNET *)(*(uint8_t **)a1))->AddExtraData((NiExtraData *)(v8));
            }
        }
    }
    else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        v7 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x28, 0, false)));
        if (v7 != (uint8_t *)0x0) {
            v8 = (uint8_t *)BSFaceGenBaseMorphExtraData_ctor_BSGeometry(v7,*(uint8_t **)a1);
            goto LAB_14067ee20;
        }
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    this_01 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x420, 0, false)));
    if (this_01 != (uint8_t *)0x0) {
        v9 = (uint8_t *)BSFaceGenModelExtraData_ctor(this_01,self);
    }
    ((NiObjectNET *)(*(uint8_t **)a1))->AddExtraData((NiExtraData *)(v9));
    v5 = true;
LAB_14067ee87:
    ;
    return v5;
}
}   // namespace ns_BSFaceGenModel_CreateNewMesh

// @f4 0x14067ef30
namespace ns_BSFaceGenModel_ApplyMorphToExistingMesh {
template<class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            T* old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && !_InterlockedDecrement(&p->iRefCount))
            delete p;
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* pPtr;
};

void BSFixedString_ctor_char(BSFixedString* apThis, const char* apString);
void BSFixedString_dtor(BSFixedString* apThis);

class BSTriShape
{
public:
    char pad[0x164];
    uint16_t uiNumVertices;
};

class BSFaceGenMorphDataHead : public NiRefObject
{
public:
    bool ApplyDynamicMorph(const BSFixedString& arMorphName, BSTriShape* apTriShape, float afAmount, bool abApplyToBase) const;
};

namespace BSResource { enum ErrorCode { kNone = 0 }; }

namespace BSFaceGenDB {
    namespace TRI {
        class TriData
        {
        public:
            ~TriData();
            static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

            long iRefCount;
            char pad04[0x54];
            NiPointer<BSFaceGenMorphDataHead> spMorphData;
        };
        struct DBTraits {
            struct ArgsType {
                ArgsType() {}
                ArgsType(uint32_t auiNumVertices) { BSFixedString_ctor_char(&strName, 0); uiNumVertices = auiNumVertices; ucFlag0 = 0; ucFlag1 = 0; bFlag = false; }
                BSFixedString strName;
                uint32_t uiNumVertices;
                uint8_t ucFlag0;
                uint8_t ucFlag1;
                bool bFlag;
            };
        };
        BSResource::ErrorCode Demand(const char* apName, BSTSmartPointer<TriData>& arspData, const DBTraits::ArgsType& arArgs);
    }
}

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual const char* GetModel();
};
class TESModel : public BaseFormComponent {};
class TESModelTri : public TESModel {};

class BSFaceGenModelMeshData
{
public:
    char pad[0x20];
    NiPointer<BSFaceGenMorphDataHead> spMorphData;
};

class BSNonReentrantSpinLock
{
    long uiUnknown00;
};

class BSFaceGenModel : public NiRefObject
{
public:
    bool ApplyMorphToExistingMesh(const BSFixedString& arMorphName, TESModelTri* apMorphs, NiPointer<BSTriShape>& aspReturnMesh, float afAmount, bool abApplyToBase);

    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
    BSNonReentrantSpinLock MeshProtect;
};

bool BSFaceGenModel::ApplyMorphToExistingMesh(const BSFixedString& arMorphName, TESModelTri* apMorphs, NiPointer<BSTriShape>& aspReturnMesh, float afAmount, bool abApplyToBase)
{
    BSTSmartPointer<BSFaceGenDB::TRI::TriData> sptri; bool bResult = false;
    BSFaceGenDB::TRI::DBTraits::ArgsType args(aspReturnMesh.m_pObject->uiNumVertices);
    if (BSFaceGenDB::TRI::Demand(apMorphs->GetModel(), sptri, args) == BSResource::kNone) {
        spMeshData->spMorphData = sptri->spMorphData.m_pObject;
         bResult = sptri->spMorphData->ApplyDynamicMorph(arMorphName, aspReturnMesh.m_pObject, afAmount, abApplyToBase);
    }
    BSFixedString_dtor(&args.strName);
    return bResult;
}
}   // namespace ns_BSFaceGenModel_ApplyMorphToExistingMesh

// @f4 0x14067f540
namespace ns_BSFaceGenModelExtraData_KillSDM {
// src: Bethesda's BSFixedString (constructor and destructor are imports)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

extern uint8_t BSFaceGenModelExtraData_sTag[];

void BSFixedString_operator_assign_BSFixedString_2(void* target, const BSFixedString& value);

// Sets the global string to the empty string.
void BSFaceGenModelExtraData_KillSDM()
{
    BSFixedString_operator_assign_BSFixedString_2(BSFaceGenModelExtraData_sTag, BSFixedString(NULL));
}
}   // namespace ns_BSFaceGenModelExtraData_KillSDM

// @f4 0x14067f7b0
namespace ns_BSFaceGenModelExtraData_ctor {
// src: PC_PDB_2019 (Shared/FaceGen/BSFaceGenModel.cpp)
// Types used by BSFaceGenModelExtraData::BSFaceGenModelExtraData, with the layouts the
// 2019-10-20 PC development build reports. None of them is in include/ yet.

class BSFixedString {
public:
    BSFixedString();                                // 0x141b41ca0
    BSFixedString(const char* apsz);                // 0x141b41d40
    BSFixedString(const BSFixedString& rOther);     // 0x141b41d70

    const char* m_psz;                              // +0x0
};

class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long m_uiRefCnt;                       // +0x8
};

class NiExtraData {
public:
    virtual ~NiExtraData();                         // 0x141b96670
    NiExtraData();                                  // 0x141b965e0
    NiExtraData(const BSFixedString& rName);        // 0x141b96610

    BSFixedString m_Name;                           // +0x8
    NiExtraData* m_pNext;                           // +0x10
};

// The intrusive reference count is taken on construction, after the pointer is stored.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject != NULL) {
            _InterlockedIncrement(&m_pObject->m_uiRefCnt);
        }
    }

    T* m_pObject;                                   // +0x0
};

class BSFaceGenModelMeshData : public NiRefObject {};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Ref>
class BSTSmartPointer {
public:
    T* m_pObject;                                   // +0x0
};

struct BSNonReentrantSpinLock {
    volatile long lLocked;                          // +0x0
};

class BSFaceGenModel : public NiRefObject {
public:
    BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount> spMeshData;   // +0x10
    BSNonReentrantSpinLock MeshProtect;                                                     // +0x18
};

class BSFaceGenModelExtraData : public NiExtraData {
public:
    BSFaceGenModelExtraData(BSFaceGenModel* apModel);

    NiPointer<BSFaceGenModel> spModel;              // +0x18
    BSFixedString sBoneNames[128];                  // +0x20
};

extern const BSFixedString BSFaceGenModelExtraData_sTag;

// src: PC_PDB_2019 0x14067f7b0
BSFaceGenModelExtraData::BSFaceGenModelExtraData(BSFaceGenModel* apModel) : NiExtraData(BSFaceGenModelExtraData_sTag), spModel(apModel)
{
}
}   // namespace ns_BSFaceGenModelExtraData_ctor
