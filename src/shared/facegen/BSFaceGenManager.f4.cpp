// Functions of shared/facegen/BSFaceGenManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "NiExtraData.h"
#include "Setting.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x140678580
namespace ns_BSFaceGenManager_ctor {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern unsigned BSFaceGenUtils_QCustomizationBufferSize();
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};
class PendingCustomizationPool {
    char recordsAndQueues[0x3000];
public:
    PendingCustomizationPool();
};
template<class T, unsigned Capacity> struct BSTCommonStaticMessageQueue {
    virtual ~BSTCommonStaticMessageQueue();
    __declspec(align(128)) char poolStorage[sizeof(PendingCustomizationPool)];
    PendingCustomizationPool *pool;
    BSTCommonStaticMessageQueue() {
        PendingCustomizationPool *storage = reinterpret_cast<PendingCustomizationPool*>(poolStorage);
        pool = storage ? (new (storage) PendingCustomizationPool, storage) : 0;
    }
};
struct PendingArena {
    void *head;
    void **tail;
    void *currentPage, *end, *nextFree, *current;
    unsigned count;
    PendingArena() : head(0), tail(&head), currentPage(0), end(0), nextFree(0), current(0), count(0) {}
};
namespace BSFaceGenUtils {
class FaceGenData {
public:
    long refCount;
    char faceState[564];
    FaceGenData();
};
}
class BSFaceGenModelMap {
    char modelCache[64];
public:
    BSFaceGenModelMap();
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct NPCArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
    NPCArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};
extern bool BSFaceGenManager_bDisableCustomFaceGeneration_uValue_str;
extern unsigned BSFaceGenManager_uiNumActorsAllowedToMorph_uValue_str;
class BSFaceGenManager;
extern BSFaceGenManager *BSTSingletonSDMBase_pinstanceS_24;
class FaceGenSingleton {
    char singletonState;
protected:
    FaceGenSingleton(BSFaceGenManager *manager) { BSTSingletonSDMBase_pinstanceS_24 = manager; }
};
struct BSNonReentrantSpinLock {
    unsigned lock;
    BSNonReentrantSpinLock() : lock(0) {}
};
struct TextureUpdateLock : BSSpinLock {
    TextureUpdateLock() { owningThread = 0; lockCount = 0; }
};
class BSFaceGenManager : FaceGenSingleton {
public:
    struct PendingCustomizationData {
        void *pNPC, *spGeom, *spPendingHeadData, *pOnFinish, *pOnFinishData;
        bool bUpdateBodyTint, bInitialize, bBlocking;
        BSFaceGenUtils::FaceGenData *spFaceGenData;
        PendingCustomizationData() : pNPC(0), spGeom(0), spPendingHeadData(0),
            pOnFinish(0), pOnFinishData(0), bUpdateBodyTint(false), bInitialize(false),
            bBlocking(false), spFaceGenData(0) {}
    };
private:
    bool bCustomFaceGenerationDisabled;
    unsigned uiNumActorsToMorph;
    BSNonReentrantSpinLock PendingCustomizationOverflowLock;
    BSTCommonStaticMessageQueue<PendingCustomizationData, 128> PendingCustomizationQueue;
    PendingArena PendingCustomizationOverflowA;
    PendingCustomizationData CurrentPendingCustomization, NextPendingCustomization;
    TextureUpdateLock PendingCustomizationTextureUpdateLock;
    void *pCustomizationBuffer;
    BSFaceGenUtils::FaceGenData OwnCustomizationData;
    void *pCachedNPC;
    BSFaceGenUtils::FaceGenData *spCachedFaceGenData;
    NPCArray CachedNPCsA;
    unsigned uiCurrentPresetPreloading, uiPresetPreloadingPivot, ePendingState;
    bool bEmotions;
    void *pWorldCamera;
    BSFaceGenModelMap ModelMap;
    bool bUseProceduralEyeBlinking;
    unsigned iCycleCtrlID;
    bool bCyclePositive, bPlayerIsGeneratingTextures;
public:
    BSFaceGenManager();
};

// src: PC_PDB_2019 0x140678580
BSFaceGenManager::BSFaceGenManager()
    : FaceGenSingleton(this), bCustomFaceGenerationDisabled(BSFaceGenManager_bDisableCustomFaceGeneration_uValue_str),
      uiNumActorsToMorph(BSFaceGenManager_uiNumActorsAllowedToMorph_uValue_str), PendingCustomizationTextureUpdateLock(),
      spCachedFaceGenData(0), uiCurrentPresetPreloading(-1), uiPresetPreloadingPivot(0),
      ePendingState(0), bEmotions(true), pWorldCamera(0), bUseProceduralEyeBlinking(true),
      iCycleCtrlID(0), bCyclePositive(false), bPlayerIsGeneratingTextures(false)
{
    _InterlockedIncrement(&OwnCustomizationData.refCount);
    MemoryContext context(77);
    size_t size = BSFaceGenUtils_QCustomizationBufferSize();
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    pCustomizationBuffer = MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 16, true);
}
}   // namespace ns_BSFaceGenManager_ctor

// @f4 0x1406788d0
namespace ns_BSFaceGenManager_GetFaceGenModel {
enum MEM_CONTEXT
{
};
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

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

    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BSNonReentrantSpinLock
{
    long uiUnknown00; // meaning unknown
};

class BSFaceGenModelMeshData;
class BSFaceGenModel;
void NiPointer_BSFaceGenModel_operator_assign_BSFaceGenModel(NiPointer<BSFaceGenModel>*, BSFaceGenModel*);
void* AllocateDefaultAlignedBytes(size_t size);

class BSFaceGenModel : public NiRefObject
{
public:
    BSFaceGenModel();
    BSFaceGenModel(const BSFaceGenModel&);
    virtual ~BSFaceGenModel();
    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    bool LoadModel(const char*, const char*, bool, bool, const char*);

    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
    BSNonReentrantSpinLock MeshProtect;
};

class BSFaceGenModelMap
{
public:
    char pad[0x40];
    bool GetAt(const char*, NiPointer<BSFaceGenModel>&);
    void SetAt(const char*, BSFaceGenModel*);
};

class BSFaceGenManager
{
public:
    void GetFaceGenModel(const char*, const char*, NiPointer<BSFaceGenModel>&,
                         bool, bool, bool, const char*);
    char pad0[0x34b0];
    BSFaceGenModelMap ModelMap;
};

// src: PC_PDB_2019 0x1406788d0
void BSFaceGenManager::GetFaceGenModel(const char* apNIFFilename, const char* apTRIFilename,
    NiPointer<BSFaceGenModel>& aspModel, bool abAllowCreate, bool abHair,
    bool abHasWrinkleData, const char* apWrinkleMapPath)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(77), false, 0, 0);
    if (!apNIFFilename)
        return;

    if (ModelMap.GetAt(apNIFFilename, aspModel)) {
        if (aspModel.m_pObject && !aspModel.m_pObject->spMeshData.pPtr && abAllowCreate)
            aspModel.m_pObject->LoadModel(apNIFFilename, apTRIFilename, abHair,
                                         abHasWrinkleData, apWrinkleMapPath);
    } else if (abAllowCreate) {
        BSFaceGenModel model;
        if (model.LoadModel(apNIFFilename, apTRIFilename, abHair, abHasWrinkleData, apWrinkleMapPath)) {
            NiPointer_BSFaceGenModel_operator_assign_BSFaceGenModel(&aspModel, new BSFaceGenModel(model));
            if (apTRIFilename && *apTRIFilename)
                ModelMap.SetAt(apNIFFilename, aspModel.m_pObject);
        } else {
            aspModel = 0;
        }
    }
}
}   // namespace ns_BSFaceGenManager_GetFaceGenModel

// @f4 0x140678e40
namespace ns_BSFaceGenManager_RefreshMeshFromBaseMorphExtraData {
class BSFixedString;
class NiPoint3;
class BSDynamicTriShape;
class ScrapHeap
{
public:
    void* Allocate(size_t bytes, size_t alignment);
    void Deallocate(void* block);
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class CompactingStore
{
public:
    class Accessor
    {
    public:
        Accessor();
        ~Accessor();

    private:
        CompactingStore* store;
        void* block;
    };
};

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* IsNode();
    virtual const void* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsBSTriShape();
    virtual BSDynamicTriShape* IsBSDynamicTriShape();
};

class BSGeometry : public NiObjectNET
{
public:
    uint64_t GetVertexDesc() const;
};

class BSTriShape : public BSGeometry
{
private:
    unsigned char geometryState[0x15c];

public:
    unsigned short vertexCount;
};

class BSDynamicTriShape : public BSTriShape
{
public:
    void UpdateDynamicPositions(NiPoint3* positions, bool updateBounds);
    void UpdateDynamicPositionsEyeData(NiPoint3* positions, float* eyeData, bool updateBounds);
};

class BSFaceGenBaseMorphExtraData : public NiExtraData
{
public:
    NiPoint3* AccessBaseVerts(CompactingStore::Accessor& access) const;
};

extern "C" BSFixedString BSFaceGenBaseMorphExtraData_sTag;  // src: face morph extra-data key

class BSFaceGenManager
{
public:
    void RefreshMeshFromBaseMorphExtraData(BSTriShape* shape);
};

// src: PC_PDB_2019 0x140678e40
void BSFaceGenManager::RefreshMeshFromBaseMorphExtraData(BSTriShape* shape)
{
    BSDynamicTriShape* dynamicShape = shape->IsBSDynamicTriShape();
    const BSFaceGenBaseMorphExtraData* morph =
        static_cast<const BSFaceGenBaseMorphExtraData*>(shape->GetExtraData(BSFaceGenBaseMorphExtraData_sTag));
    if (dynamicShape && morph) {
        CompactingStore::Accessor access;
        NiPoint3* positions = morph->AccessBaseVerts(access);
        const uint64_t eyeDataFlags = 0x4010000000000000ULL;
        if (dynamicShape->GetVertexDesc() & eyeDataFlags) {
            const unsigned int vertexCount = shape->vertexCount;
            float* eyeData = static_cast<float*>(
                MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(vertexCount * sizeof(float), 8));
            memset(eyeData, 0, shape->vertexCount * sizeof(float));
            dynamicShape->UpdateDynamicPositionsEyeData(positions, eyeData, false);
            MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(eyeData);
        } else {
            dynamicShape->UpdateDynamicPositions(positions, false);
        }
    }
}
}   // namespace ns_BSFaceGenManager_RefreshMeshFromBaseMorphExtraData

// @f4 0x14067adc0
namespace ns_BSFaceGenPendingHeadData_Attach_TESObjectREFR {
class TESObjectREFR; class TESNPC; class TESRace; class TESBoundObject; class Actor;
class NiNode; class BSFaceGenNiNode; class NiCamera; class NiTimeController;
class NiExtraDataContainer; class AIProcess; class QueuedFile; class BSFaceGenPendingHeadData;
namespace BSStringPool { class Entry; }
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy> class BSTSmartPointer { public: T *pObject; };
template<class T> class BSTAtomicValue { public: T value; };

// src: PC_PDB_2019 NiRefObject, BSHandleRefObject. Used reference operations inferred from native call sites.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) == 0) DeleteThis();
    }
    unsigned int m_uiRefCount;
};
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        unsigned int count = static_cast<unsigned int>(_InterlockedExchangeAdd(
            reinterpret_cast<long *>(&m_uiRefCount),-1)) - 1;
        if (!(count & 0x3ff)) DeleteThis();
    }
};
// src: PC_PDB_2019 NiPointer<T>, 8B; this function only default constructs borrowed output wrappers.
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer &operator=(T *next)
    {
        T *old=m_pObject;
        if (old != next)
        {
            if (next) next->IncRefCount();
            m_pObject=next;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    T *operator->() const { return m_pObject; }
    operator T *() const { return m_pObject; }
    T *m_pObject;
};
// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>, BSPointerHandle<TESObjectREFR,...>.
template<unsigned int IndexBits,unsigned int AgeBits> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    unsigned int iBits;
};
template<class T,class Base=BSUntypedPointerHandle<21,5> > class BSPointerHandle : public Base
{
public:
    BSPointerHandle() : Base() {}
    BSPointerHandle(const BSPointerHandle &rhs) : Base(rhs) {}
};
// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry.
template<class Handle> class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21,5> > {};
extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template<class T,class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T,BSUntypedPointerHandle<21,5> > &,NiPointer<T> &);
    static void Destroy(const BSPointerHandle<T,BSUntypedPointerHandle<21,5> > &);
};

// src: PC_PDB_2019 IOTask/QueuedFile. Attach only uses the derived fields beyond this prefix.
enum BS_TASK_STATE : int {};
enum MEM_CONTEXT : int {};
class IOTask
{
public:
    virtual ~IOTask();
    void DecRefCount();
    unsigned __int64 iKey;
    IOTask *pLeft,*pRight,**ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};
class QueuedChildren;
class QueuedFile : public IOTask
{
public:
    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren *pChildren;
    volatile unsigned int uiState;
};

// src: PC_PDB_2019 scene graph prefixes. Unused transform ranges retain their observed extent.
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer *pExtra;
};
class NiBound
{
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};
class NiUpdateData
{
public:
    NiUpdateData(float time=0.0f) : fTime(time),pCamera(0),Flags(0),RenderObjects(0),FadeNodeDepth(0) {}
    float fTime;
    NiCamera *pCamera;
    unsigned int Flags,RenderObjects,FadeNodeDepth;
};
template<class T,class Owner> class NiTFlags
{
public:
    T value;
};
class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData &);
    NiNode *m_pkParent;
    unsigned char unusedLocalAndWorldTransforms[128];
    NiBound m_kWorldBound;
    unsigned char unusedPreviousWorldAndCollision[72];
    NiTFlags<unsigned __int64,NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType,cMeshLODFadingLevel,ucCurrentMeshLODLevel,ucPreviousMeshLODLevel;
};
template<class T> class NiTNewInterface;
template<class T,class Allocator> class NiTArray
{
public:
    virtual ~NiTArray();
    T &operator[](unsigned int i) { return m_pBase[i]; }
    T *m_pBase;
    unsigned short m_usMaxSize,m_usSize,m_usESize,m_usGrowBy;
};
template<class T> class NiTObjectArray : public NiTArray<T,NiTNewInterface<T> > {};
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    BSTAtomicValue<unsigned int> DirtyState;
    float fMeshLODFadeAmount;
};
// Only the used NiNode prefix is declared; no BSFaceGenNiNode allocation occurs here.
class BSFaceGenNiNode : public NiNode {};

class TESFileArray;
class TESFileContainer { public: const TESFileArray *pArray; };
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESForm : public BaseFormComponent
{
public:
    void SetTemporary();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags,iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
// src: PC_PDB_2019 TESObjectREFR. Used primary vslots confirmed against the owned Actor vtable.
class TESObjectREFR : public TESForm,public BSHandleRefObject
{
public:
    static void *operator new(size_t);
    BSPointerHandle<TESObjectREFR> GetHandle();
    virtual void UnusedPrimarySlot001();
    virtual void UnusedPrimarySlot002();
    virtual void UnusedPrimarySlot003();
    virtual void UnusedPrimarySlot004();
    virtual void UnusedPrimarySlot005();
    virtual void UnusedPrimarySlot006();
    virtual void UnusedPrimarySlot007();
    virtual void UnusedPrimarySlot008();
    virtual void UnusedPrimarySlot009();
    virtual void UnusedPrimarySlot010();
    virtual void UnusedPrimarySlot011();
    virtual void UnusedPrimarySlot012();
    virtual void UnusedPrimarySlot013();
    virtual void UnusedPrimarySlot014();
    virtual void UnusedPrimarySlot015();
    virtual void UnusedPrimarySlot016();
    virtual void UnusedPrimarySlot017();
    virtual void UnusedPrimarySlot018();
    virtual void UnusedPrimarySlot019();
    virtual void UnusedPrimarySlot020();
    virtual void UnusedPrimarySlot021();
    virtual void UnusedPrimarySlot022();
    virtual void UnusedPrimarySlot023();
    virtual void UnusedPrimarySlot024();
    virtual void UnusedPrimarySlot025();
    virtual void UnusedPrimarySlot026();
    virtual void UnusedPrimarySlot027();
    virtual void UnusedPrimarySlot028();
    virtual void UnusedPrimarySlot029();
    virtual void UnusedPrimarySlot030();
    virtual void UnusedPrimarySlot031();
    virtual void UnusedPrimarySlot032();
    virtual void UnusedPrimarySlot033();
    virtual void UnusedPrimarySlot034();
    virtual void UnusedPrimarySlot035();
    virtual void UnusedPrimarySlot036();
    virtual void UnusedPrimarySlot037();
    virtual void UnusedPrimarySlot038();
    virtual void UnusedPrimarySlot039();
    virtual void UnusedPrimarySlot040();
    virtual void UnusedPrimarySlot041();
    virtual void UnusedPrimarySlot042();
    virtual void UnusedPrimarySlot043();
    virtual void UnusedPrimarySlot044();
    virtual void UnusedPrimarySlot045();
    virtual void UnusedPrimarySlot046();
    virtual void UnusedPrimarySlot047();
    virtual void UnusedPrimarySlot048();
    virtual void UnusedPrimarySlot049();
    virtual void UnusedPrimarySlot050();
    virtual void UnusedPrimarySlot051();
    virtual void UnusedPrimarySlot052();
    virtual void UnusedPrimarySlot053();
    virtual void UnusedPrimarySlot054();
    virtual void UnusedPrimarySlot055();
    virtual void UnusedPrimarySlot056();
    virtual void UnusedPrimarySlot057();
    virtual void UnusedPrimarySlot058();
    virtual void UnusedPrimarySlot059();
    virtual void UnusedPrimarySlot060();
    virtual void UnusedPrimarySlot061();
    virtual void UnusedPrimarySlot062();
    virtual void UnusedPrimarySlot063();
    virtual void UnusedPrimarySlot064();
    virtual void UnusedPrimarySlot065();
    virtual void UnusedPrimarySlot066();
    virtual void UnusedPrimarySlot067();
    virtual void UnusedPrimarySlot068();
    virtual void UnusedPrimarySlot069();
    virtual void UnusedPrimarySlot070();
    virtual void UnusedPrimarySlot071();
    virtual void UnusedPrimarySlot072();
    virtual void UnusedPrimarySlot073();
    virtual void UnusedPrimarySlot074();
    virtual void UnusedPrimarySlot075();
    virtual void UnusedPrimarySlot076();
    virtual void UnusedPrimarySlot077();
    virtual void UnusedPrimarySlot078();
    virtual void UnusedPrimarySlot079();
    virtual void UnusedPrimarySlot080();
    virtual void UnusedPrimarySlot081();
    virtual void UnusedPrimarySlot082();
    virtual void UnusedPrimarySlot083();
    virtual void UnusedPrimarySlot084();
    virtual void UnusedPrimarySlot085();
    virtual void UnusedPrimarySlot086();
    virtual void UnusedPrimarySlot087();
    virtual void UnusedPrimarySlot088();
    virtual void UnusedPrimarySlot089();
    virtual void UnusedPrimarySlot090();
    virtual void UnusedPrimarySlot091();
    virtual void UnusedPrimarySlot092();
    virtual void UnusedPrimarySlot093();
    virtual void UnusedPrimarySlot094();
    virtual void UnusedPrimarySlot095();
    virtual void UnusedPrimarySlot096();
    virtual void UnusedPrimarySlot097();
    virtual void UnusedPrimarySlot098();
    virtual void UnusedPrimarySlot099();
    virtual void UnusedPrimarySlot100();
    virtual void UnusedPrimarySlot101();
    virtual void UnusedPrimarySlot102();
    virtual void UnusedPrimarySlot103();
    virtual void UnusedPrimarySlot104();
    virtual void UnusedPrimarySlot105();
    virtual void UnusedPrimarySlot106();
    virtual void UnusedPrimarySlot107();
    virtual void UnusedPrimarySlot108();
    virtual void UnusedPrimarySlot109();
    virtual void UnusedPrimarySlot110();
    virtual void UnusedPrimarySlot111();
    virtual void UnusedPrimarySlot112();
    virtual void UnusedPrimarySlot113();
    virtual void UnusedPrimarySlot114();
    virtual void UnusedPrimarySlot115();
    virtual void UnusedPrimarySlot116();
    virtual void UnusedPrimarySlot117();
    virtual void UnusedPrimarySlot118();
    virtual void UnusedPrimarySlot119();
    virtual void UnusedPrimarySlot120();
    virtual void UnusedPrimarySlot121();
    virtual void UnusedPrimarySlot122();
    virtual void UnusedPrimarySlot123();
    virtual void UnusedPrimarySlot124();
    virtual void UnusedPrimarySlot125();
    virtual void UnusedPrimarySlot126();
    virtual void UnusedPrimarySlot127();
    virtual void UnusedPrimarySlot128();
    virtual void UnusedPrimarySlot129();
    virtual void UnusedPrimarySlot130();
    virtual void UnusedPrimarySlot131();
    virtual void UnusedPrimarySlot132();
    virtual void UnusedPrimarySlot133();
    virtual NiAVObject *Load3D(bool);
    virtual void UnusedPrimarySlot135();
    virtual void Set3D(NiAVObject *,bool);
    virtual void UnusedPrimarySlot137();
    virtual void UnusedPrimarySlot138();
    virtual NiAVObject *Get3D() const;
    virtual NiAVObject *Get3D(bool) const;
    virtual void UnusedPrimarySlot141();
    virtual void UnusedPrimarySlot142();
    virtual void UnusedPrimarySlot143();
    virtual void UnusedPrimarySlot144();
    virtual void UnusedPrimarySlot145();
    virtual void UnusedPrimarySlot146();
    virtual void UnusedPrimarySlot147();
    virtual void UnusedPrimarySlot148();
    virtual void UnusedPrimarySlot149();
    virtual void UnusedPrimarySlot150();
    virtual void UnusedPrimarySlot151();
    virtual void OnHeadInitialized();
    virtual void UnusedPrimarySlot153();
    virtual void UnusedPrimarySlot154();
    virtual void UnusedPrimarySlot155();
    virtual void UnusedPrimarySlot156();
    virtual void UnusedPrimarySlot157();
    virtual void UnusedPrimarySlot158();
    virtual void UnusedPrimarySlot159();
    virtual void UnusedPrimarySlot160();
    virtual void UnusedPrimarySlot161();
    virtual void UnusedPrimarySlot162();
    virtual void UnusedPrimarySlot163();
    virtual void UnusedPrimarySlot164();
    virtual void UnusedPrimarySlot165();
    virtual void UnusedPrimarySlot166();
    virtual void UnusedPrimarySlot167();
    virtual void UnusedPrimarySlot168();
    virtual void UnusedPrimarySlot169();
    virtual void SetObjectReference(TESBoundObject *);
    // Remaining event sinks/components and fields are unused; the reference prefix is 272B.
    unsigned char unusedReferenceTail[224];
};

// src: PC_PDB_2019 TESActorBase/TESNPC used prefixes. Unused components retain their measured byte ranges.
class TESBoundObject : public TESForm {};
struct ACTOR_BASE_DATA
{
    int iActorBaseFlags;
    short sXPValueOffset;
    unsigned short sLevel,usCalcLevelMin,usCalcLevelMax,usBaseDisposition,sTemplateUseFlags;
    short sBleedoutOverride;
};
class TESActorBase : public TESBoundObject
{
public:
    unsigned char unusedBoundObjectAndComponentPrefix[80];
    ACTOR_BASE_DATA actorData;
    unsigned char unusedActorBaseComponents[300];
    bool TestActorBaseFlag(unsigned int bit) const
    { return ((static_cast<unsigned int>(actorData.iActorBaseFlags) >> bit) & 1) != 0; }
};
struct RACE_DATA
{
    unsigned char unusedRacePrefix[88];
    unsigned int uiFlags2;
    unsigned char unusedRaceTail[164];
    bool TestFlag2(unsigned int bit) const { return ((uiFlags2 >> bit) & 1) != 0; }
};
class TESRace : public TESForm
{
public:
    unsigned char unusedRaceComponents[352];
    RACE_DATA Data;
};
class TESRaceForm : public BaseFormComponent { public: TESRace *pFormRace; };
struct BSTDefaultScatterTable;
template<class K,class V,class Traits> class BSTHashMap;
class TESNPC : public TESActorBase,public TESRaceForm
{
public:
    void ScaleFaceBones(NiAVObject *,bool) const;
    void ScaleSkinBones(BSPointerHandle<TESObjectREFR>,NiAVObject *,const NiPoint3 *) const;
    void BakeChargenMorphs(NiNode *,NiNode *,const BSTHashMap<BSFixedString,NiPoint3,BSTDefaultScatterTable> *);
    const TESNPC *GetRootFaceNPC() const; // Proper PDB name currently absent from shared bindings.
    unsigned char unusedNPCComponentsAndTail[328];
};
class AIProcess { public: void ClearAll3DUpdateFlags(); };
// src: PC_PDB_2019 resource entry/queue/handle layouts. Stream smart-pointer representation only is used.
namespace BSModelDB { struct DBTraits; }
class BSNonReentrantSpinLock { public: unsigned int uiLock; };
namespace BSResource
{
    class Stream;
    struct FileID { unsigned int uiFile,uiExt; };
    struct ID : public FileID { unsigned int uiDir; };
    struct EntryBase
    {
        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        BSTSmartPointer<Stream,BSTSmartPointerIntrusiveRefCount> pStream;
    };
    struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase *); };
    template<class Traits> class EntryDB;
    template<class Traits,class Database> struct EntryDBTraits { struct CArgs; };
    template<class Resource,class Args> class Entry : public EntryBase
    {
    public:
        Entry *pNext;
        Resource Data;
        unsigned int UserFlags;
    };
    template<class EntryType> struct EntryQueue
    {
        void Push(EntryType *);
        BSNonReentrantSpinLock Lock;
        EntryType *pHead,**ppTail;
    };
    template<class EntryType,unsigned int N> struct EntryBucketQueue
    {
        EntryQueue<EntryType> Buckets[N];
        volatile unsigned int uiStep;
        void Push(EntryType *apEntry,unsigned int auiStepDelay)
        {
            auiStepDelay += uiStep;
            auiStepDelay %= N;
            Buckets[auiStepDelay].Push(apEntry);
        }
    };
    template<class Traits> class EntryDB
    {
    public:
        typedef Entry<NiPointer<NiNode>,typename EntryDBTraits<Traits,EntryDB<Traits> >::CArgs> EntryType;
        static EntryDB *GetSingleton();
        // IEntryDB + EntryDBBase's cache/streamer prefix, not otherwise accessed by Attach.
        unsigned char unusedDatabaseBeforeReleaseQueue[0x88700];
        EntryBucketQueue<EntryType,512> ReleaseQueue;
    };
    template<class EntryType,class Database> class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        ~RHandleType()
        {
            EntryType *entry=pEntry;
            if (entry)
            {
                Database *db=Database::GetSingleton();
                if (EntryDBBaseUtil::ReleaseEntryAction(entry)) db->ReleaseQueue.Push(entry,511);
            }
        }
        EntryType *pEntry;
    };
}
typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::EntryDBTraits<BSModelDB::DBTraits,ModelDB>::CArgs ModelCArgs;
typedef BSResource::Entry<NiPointer<NiNode>,ModelCArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry,ModelDB> FaceGeomHandle;
extern ModelDB *BSTSingletonSDMBase_pinstanceS_4;
namespace BSResource
{
    template<> inline ModelDB *EntryDB<BSModelDB::DBTraits>::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_4; }
}

// src: PC_PDB_2019 Actor, full allocation extent with only the two accessed fields declared.
class Actor : public TESObjectREFR
{
public:
    explicit Actor(bool);
    virtual NiAVObject *Load3D(bool);
    virtual void Set3D(NiAVObject *,bool);
    virtual void OnHeadInitialized();
    virtual void SetObjectReference(TESBoundObject *);
    void SetHasChargenSkeleton(bool,bool);
    void SetFaceGenGeomHandle(FaceGeomHandle &);
    unsigned char unusedActorBasesAndFields[496];
    AIProcess *pCurrentProcess;
    unsigned char unusedActorFieldsToMoreFlags[312];
    unsigned int uiMoreFlags;
    unsigned char unusedActorTail[76];
    bool TestMoreFlag(unsigned int bit) const { return ((uiMoreFlags >> bit) & 1) != 0; }
};

// src: PC_PDB_2019 BSFaceGenPendingHeadData.
class BSFaceGenPendingHeadData : public QueuedFile
{
public:
    void Attach(TESObjectREFR *);
    TESNPC *pNPC;
    BSPointerHandle<TESObjectREFR> hActor;
    FaceGeomHandle hFaceGenGeom;
    NiPointer<BSFaceGenNiNode> spFaceNode;
    bool bChargen,bPrepareForShaders,bCreated,bCustomizationPending,bForceBake,bUpdateBodyTint;
};

// Original anonymous-namespace/helper names and signatures are recorded in library-reference.json.
void CreateHeadHelper(TESNPC *,NiPointer<BSFaceGenNiNode> &,FaceGeomHandle &,bool,bool,BSFaceGenPendingHeadData *);
void UpdateBodyTintHelper(TESNPC *,NiAVObject *);
// PDB helper_func_cdecl metadata identifies a captureless closure; no fields are read by the visitor.
struct EmptyAttachVisitor {};
namespace BSVisit { enum BSVisitControl : int {}; }
BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects_lambda_b137e7bb(NiAVObject *,const EmptyAttachVisitor &);
const TESNPC *TESNPC_GetRootFaceNPC_TESNPC(const TESNPC *); // TESNPC::GetRootFaceNPC, proper binding absent.
void BSShaderUtil_ClearRenderPasses(NiAVObject *); // BSShaderUtil::ClearRenderPasses, proper binding absent.
extern bool BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;
namespace BSFaceGenUtils
{
    void AttachHeadHelper(const TESNPC *,BSFaceGenNiNode *,TESObjectREFR *,Actor *);
}

static_assert(sizeof(NiRefObject)==16,"reference base");
static_assert(sizeof(BSHandleRefObject)==16,"handle reference base");
static_assert(sizeof(NiPointer<BSFaceGenNiNode>)==8,"scene pointer");
static_assert(sizeof(BSPointerHandle<TESObjectREFR>)==4,"actor handle");
static_assert(sizeof(IOTask)==64,"task prefix");
static_assert(sizeof(QueuedFile)==96,"queued file");
static_assert(sizeof(BSFaceGenPendingHeadData)==136,"pending head");
static_assert(offsetof(BSFaceGenPendingHeadData,pNPC)==96,"npc");
static_assert(offsetof(BSFaceGenPendingHeadData,hActor)==104,"actor handle");
static_assert(offsetof(BSFaceGenPendingHeadData,hFaceGenGeom)==112,"geometry handle");
static_assert(offsetof(BSFaceGenPendingHeadData,spFaceNode)==120,"face pointer");
static_assert(offsetof(BSFaceGenPendingHeadData,bForceBake)==132,"force bake");
static_assert(offsetof(BSFaceGenPendingHeadData,bUpdateBodyTint)==133,"body tint");
static_assert(sizeof(TESForm)==32,"form prefix");
static_assert(sizeof(TESObjectREFR)==272,"reference prefix");
static_assert(sizeof(Actor)==1168,"actor allocation size");
static_assert(offsetof(Actor,pCurrentProcess)==768,"process");
static_assert(offsetof(Actor,uiMoreFlags)==1088,"more flags");
static_assert(sizeof(TESActorBase)==432,"actor base prefix");
static_assert(sizeof(TESNPC)==776,"npc layout extent");
static_assert(offsetof(TESActorBase,actorData)==112,"actor base flags");
static_assert(offsetof(TESNPC,pFormRace)==440,"race pointer");
static_assert(offsetof(TESRace,Data)==384,"race data");
static_assert(offsetof(RACE_DATA,uiFlags2)==88,"race secondary flags");
static_assert(sizeof(NiObjectNET)==40,"scene named object");
static_assert(sizeof(NiAVObject)==288,"scene object");
static_assert(sizeof(NiNode)==320,"scene node");
static_assert(offsetof(NiNode,m_kChildren)==288,"child array");
static_assert(offsetof(NiAVObject,m_kWorldBound)==176,"world bound");
static_assert(offsetof(NiAVObject,m_uFlags)==264,"object flags");
static_assert(sizeof(NiUpdateData)==32,"update data");
static_assert(sizeof(BSResource::EntryBase)==24,"entry base");
static_assert(sizeof(ModelEntry)==48,"model entry");
static_assert(sizeof(BSResource::EntryQueue<ModelEntry>)==24,"release queue");
static_assert(offsetof(ModelDB,ReleaseQueue)==0x88700,"release bucket array");
static_assert(sizeof(FaceGeomHandle)==8,"resource handle");

// src: PC_PDB_2019 0x14000ab60; template behavior reconstructed from the native helper.
template<class T,class Manager> inline bool BSPointerHandleManagerInterface<T,Manager>::GetSmartPointer(
    BSPointerHandle<T,BSUntypedPointerHandle<21,5> > &aHandle,NiPointer<T> &spSmartPointerOut)
{
    const unsigned int bits=aHandle.iBits;
    if (bits)
    {
        const unsigned int index=bits & 0x1fffff;
        const unsigned int age=bits & 0x3e00000;
        const HandleManager::Entry &entry=BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut=static_cast<T *>(entry.spPointer.m_pObject);
        const unsigned int entryBits=entry.iHandleEntryBits;
        if (!((entryBits >> 26) & 1) || (entryBits & 0x3e00000) != age ||
            (spSmartPointerOut->m_uiRefCount >> 11) != index)
        {
            aHandle.iBits=0;
            spSmartPointerOut=0;
        }
    }
    else spSmartPointerOut=0;
    return spSmartPointerOut.m_pObject != 0;
}

// src: PC_PDB_2019 0x14067adc0
void BSFaceGenPendingHeadData::Attach(TESObjectREFR *apRef)
{
    if (!pNPC || !spFaceNode) return;
    Actor *actor=apRef->cFormType==65 ? static_cast<Actor *>(apRef) : 0;
    if (!actor->TestMoreFlag(5) && (bForceBake || !BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str) &&
        pNPC->pFormRace && pNPC->pFormRace->Data.TestFlag2(18))
    {
        Actor *temp=new Actor(false);
        temp->SetObjectReference(const_cast<TESNPC *>(TESNPC_GetRootFaceNPC_TESNPC(pNPC)));
        temp->SetHasChargenSkeleton(true,true);
        temp->pCurrentProcess->ClearAll3DUpdateFlags();
        temp->SetTemporary();
        temp->Load3D(false);
        NiPointer<BSFaceGenNiNode> spfaceNode;
        FaceGeomHandle hgeom;
        CreateHeadHelper(pNPC,spfaceNode,hgeom,true,false,0);
        const unsigned int childCount=spfaceNode->m_kChildren.m_usESize;
        for (unsigned int i=0;i<childCount;++i)
        {
            NiAVObject *child=spfaceNode->m_kChildren[i];
            if (child)
            {
                child->m_uFlags.value |= 0x2000;
                child->m_kWorldBound.m_fRadius=0.1f;
            }
        }
        BSFaceGenUtils::AttachHeadHelper(pNPC,spfaceNode,temp,temp);
        if (spfaceNode->m_pkParent)
        {
            pNPC->ScaleFaceBones(temp->Get3D(),true);
            NiUpdateData kupdate;
            temp->Get3D()->Update(kupdate);
            pNPC->BakeChargenMorphs(spFaceNode,spfaceNode,0);
        }
        temp->Set3D(0,true);
        BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::Destroy(temp->GetHandle());
    }
    BSFaceGenUtils::AttachHeadHelper(pNPC,spFaceNode,apRef,actor);
    BSVisit_TraverseScenegraphAVObjects_lambda_b137e7bb(apRef->Get3D(),EmptyAttachVisitor());
    pNPC->ScaleSkinBones(apRef->GetHandle(),apRef->TESObjectREFR::Get3D(),0);
    if (actor->TestMoreFlag(5)) pNPC->ScaleFaceBones(apRef->Get3D(false),true);
    if (!pNPC->TestActorBaseFlag(5)) actor->SetFaceGenGeomHandle(hFaceGenGeom);
    apRef->OnHeadInitialized();
    if (bUpdateBodyTint)
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(hActor,spref);
        UpdateBodyTintHelper(pNPC,spref->Get3D());
    }
    else BSShaderUtil_ClearRenderPasses(spFaceNode);
}
}   // namespace ns_BSFaceGenPendingHeadData_Attach_TESObjectREFR

// @f4 0x14067b260
namespace ns_BSFaceGenPendingHeadData_PostProcess {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing, and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class TESNPC;
class BSFaceGenNiNode;

// A task of the IO manager.  src: PC_PDB_2019 IOTask (layout)
class IOTask {
public:
    virtual ~IOTask();

    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int32_t iRefCount;
    uint32_t eState;
    bool bPausable;
};

// A file queued for loading.  src: PC_PDB_2019 QueuedFile (layout)
class QueuedFile : public IOTask {
public:
    virtual void PostProcess();

    uint32_t eContext;
    QueuedFile* spParent;
    void* pChildren;
    uint32_t uiState;
};

// A model resource handle.  src: PC_PDB_2019 BSResource::RHandleType (one pointer)
struct Unknown_ModelHandle {
    void* pEntry;
};

// Head data waiting for its face model to load.  src: PC_PDB_2019 BSFaceGenPendingHeadData (layout)
class BSFaceGenPendingHeadData : public QueuedFile {
public:
    virtual void PostProcess();

    // src: f4decomp_symbols.json (BSFaceGenPendingHeadData::Attach)
    void Attach(TESObjectREFR* apActor);

    TESNPC* pNPC;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;
    Unknown_ModelHandle hFaceGenGeom;
    NiPointer<BSFaceGenNiNode> spFaceNode;
    bool bChargen;
    bool bPrepareForShaders;
    bool bCreated;
    bool bCustomizationPending;
    bool bForceBake;
    bool bUpdateBodyTint;
};

// Attaches the loaded head to the actor the handle points at.
// src: PC_PDB_2019 0x14067b260
void BSFaceGenPendingHeadData::PostProcess()
{
    NiPointer<TESObjectREFR> spactor;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActor, spactor);
    Attach(spactor);
}
}   // namespace ns_BSFaceGenPendingHeadData_PostProcess

// @f4 0x14067b2d0
namespace ns_BSFaceGenPendingHeadData_UpdateLoadState {
struct Inner {
    void** vtbl;
    long refCount;

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
        {
            ((void(*)(Inner*))vtbl[1])(this);
        }
    }
};

struct RefObj {
    uint8_t pad00[0x20];
    Inner inner;
};

struct SmartPtr {
    RefObj* ptr;

    SmartPtr() : ptr(nullptr) {}
    ~SmartPtr()
    {
        if (ptr != nullptr)
        {
            ptr->inner.DecRef();
        }
    }
};

struct SubObj {
    uint8_t pad0[0x1a0];
    uint32_t flags;

    bool GetFlag1() const { return ((flags >> 1) & 1) != 0; }
};

struct Obj60 {
    uint8_t pad0[0x1b8];
    SubObj* sub;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* a, SmartPtr* b);
void CreateHeadHelper(Obj60* a, void* b, void* c, uint8_t d, uint8_t e, void* f);

struct Target {
    uint8_t pad0[0x60];
    Obj60* unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint8_t unk80;
    uint8_t unk81;
    uint8_t unk82;
    uint8_t unk83;

    bool BSFaceGenPendingHeadData_UpdateLoadState();
};

bool Target::BSFaceGenPendingHeadData_UpdateLoadState()
{
    if (unk82 == 0)
    {
        if (unk60->sub->GetFlag1())
        {
            SmartPtr out;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&unk68, &out);
            CreateHeadHelper(unk60, &unk78, &unk70, unk80, unk81, this);
        }
        unk82 = 1;
    }
    return unk83 == 0;
}
}   // namespace ns_BSFaceGenPendingHeadData_UpdateLoadState

// @f4 0x14067b3a0
namespace ns_BSFaceGenPendingHeadData_DoOnQueueMe {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
		{
			DeleteThis();
		}
	}

	volatile long m_uiRefCount;
};

class TESForm
{
public:
	virtual ~TESForm();

	unsigned char pad08[0x20 - 8];
};

class TESNPC : public TESForm
{
public:
	bool GetFaceGenGeomFileName(char* apFileName) const;
};

class TESObjectREFR : public TESForm, public NiRefObject
{
public:
	unsigned char pad30[0xe0 - 0x30];
	TESForm* pObjectReference;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) {}
	NiPointer(NiPointer&& arPointer) : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
	~NiPointer()
	{
		if (m_pObject)
		{
			m_pObject->DecRefCount();
		}
	}
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	HANDLE Handle;
};

class HandleManager;

template <class T, class MANAGER>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// Looks up a reference handle into a smart pointer (empty if the handle is stale).
struct RefLookup
{
	explicit RefLookup(BSPointerHandle<TESObjectREFR>& arHandle)
	{
		BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
	}

	NiPointer<TESObjectREFR> spRef;
};

struct RefPointer
{
	RefPointer(RefLookup&& arLookup) : spRef(static_cast<NiPointer<TESObjectREFR>&&>(arLookup.spRef)) {}

	TESObjectREFR* operator->() const { return spRef.m_pObject; }

	NiPointer<TESObjectREFR> spRef;
};

enum IO_TASK_PRIORITY
{
};

class QueuedFile
{
public:
	virtual ~QueuedFile();
	virtual void DoOnQueueMe();

	unsigned char pad08[0xf - 8];
	unsigned char ePriority;
	unsigned char pad10[0x60 - 0x10];
};

namespace BSResource
{
	enum ErrorCode
	{
	};

	template <class EntryT, class DB>
	class RHandleType
	{
	public:
		EntryT* pEntry;
	};

	template <class T, class CArgs>
	class Entry;

	template <class Traits>
	class EntryDB;

	template <class Traits, class DB>
	struct EntryDBTraits
	{
		struct CArgs;
	};
}

class NiNode;

namespace BSModelDB
{
	struct DBTraits
	{
		struct ArgsType
		{
			ArgsType() : uiUnk00(0), uiUnk04(3), bUnk08(false), bUnk09(true), bUnk0A(false), bUnk0B(true), bUnk0C(false), bUnk0D(true) {}

			unsigned int uiUnk00;
			unsigned int uiUnk04;
			bool bUnk08 : 1;
			bool bUnk09 : 1;
			bool bUnk0A : 1;
			bool bUnk0B : 1;
			bool bUnk0C : 1;
			bool bUnk0D : 1;
		};
	};

	typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > HandleType;

	BSResource::ErrorCode Request(const char* apFileName, HandleType& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}

class BSFaceGenManager
{
public:
	void QueueHeadParts(TESNPC* apNPC, IO_TASK_PRIORITY aePriority, QueuedFile* apQueuedFile);
	static bool CheckNPCUsesPreCalcFace(TESNPC* apNPC);
};

// The face-gen manager singleton and the "use precalculated faces" setting (no symbols yet).
extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_24;
extern bool BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;

class BSFaceGenNiNode;

class BSFaceGenPendingHeadData : public QueuedFile
{
public:
	virtual void DoOnQueueMe();

	TESNPC* pNPC;
	BSPointerHandle<TESObjectREFR> hActor;
	BSModelDB::HandleType hFaceGenGeom;
	NiPointer<BSFaceGenNiNode> spFaceNode;
	bool bChargen;
	bool bPrepareForShaders;
	bool bCreated;
	bool bCustomizationPending;
	bool bForceBake;
	bool bUpdateBodyTint;
};

// src: PC_PDB_2019 0x14067b3a0
void BSFaceGenPendingHeadData::DoOnQueueMe()
{
	RefPointer spref((RefLookup(hActor)));
	if (!pNPC)
	{
		pNPC = static_cast<TESNPC*>(spref->pObjectReference);
	}
	if (pNPC)
	{
		BSTSingletonSDMBase_pinstanceS_24->QueueHeadParts(pNPC, static_cast<IO_TASK_PRIORITY>(ePriority), this);
		char filename[260];
		if (BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str && BSFaceGenManager::CheckNPCUsesPreCalcFace(pNPC) && pNPC->GetFaceGenGeomFileName(filename))
		{
			BSModelDB::DBTraits::ArgsType args;
			BSModelDB::Request(filename, hFaceGenGeom, args, ePriority);
		}
		else
		{
			bForceBake = true;
		}
	}
}
}   // namespace ns_BSFaceGenPendingHeadData_DoOnQueueMe

// @f4 0x14067d160
namespace ns_BSFaceGenUtils_FaceGenData_dtor {
class NiTexture;

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTexture)
class NiTexture : public NiRefObject
{
};

namespace BSTextureDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
    };

    // src: PC_PDB_2019 (BSResource::EntryDBBaseUtil::ReleaseEntryAction)
    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs;
    };

    // src: PC_PDB_2019 (BSResource::Entry<T, Args>)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    };

    // src: PC_PDB_2019 (BSResource::EntryQueue<E>::Push)
    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        char cQueueData[0x18];
    };

    typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;

    // The texture database: entries released while in use wait in one of 64 queues.
    // src: PC_PDB_2019 (BSResource::EntryDB<BSTextureDB::DBTraits>); queue offsets from the game code
    template <>
    class EntryDB<BSTextureDB::DBTraits>
    {
    public:
        char cDBData[0x22700];
        EntryQueue<TextureEntry> kReleaseQueues[64];   // 0x22700
        volatile unsigned int uiCurrentQueue;                   // 0x22d00
    };
}

extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_23;   // the texture database

// A counted handle to a texture database entry.
class TextureDBHandle
{
public:
    ~TextureDBHandle()
    {
        BSResource::TextureEntry* pEntry = pTextureEntry;
        if (pEntry)
        {
            BSResource::EntryDB<BSTextureDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_23;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
                { unsigned int uiQueue = pDB->uiCurrentQueue + 63; pDB->kReleaseQueues[uiQueue & 63].Push(pEntry); }
        }
    }

    BSResource::TextureEntry* pTextureEntry;
};

namespace BSFaceGenUtils
{
    // src: PC_PDB_2019 (BSFaceGenUtils::FaceGenData)
    class FaceGenData
    {
    public:
        ~FaceGenData();

        void* pUnknown00;
        NiPointer<NiTexture> spTextures[4];   // 0x08
        TextureDBHandle kTextureHandle;       // 0x28
    };

    // src: PC_PDB_2019 (BSFaceGenUtils::FaceGenData::~FaceGenData)
    FaceGenData::~FaceGenData()
    {
    }
}
}   // namespace ns_BSFaceGenUtils_FaceGenData_dtor

// @f4 0x14067dbc0
namespace ns_BSTArray_Clear_BSFaceGenManager {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer { public: T* pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSFaceGenDB { namespace TRI { struct DBTraits {}; class TriData; } }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSFaceGenDB::TRI::DBTraits> > TargetHandle;
template <>
class EntryDB<BSFaceGenDB::TRI::DBTraits> {
public:
    uint8_t unk00[0x11700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* BSTSingletonSDMBase_pinstanceS_27;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_27;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? static_cast<void*>(aLocal) : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x14067dbc0
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<48> >::Clear(bool abDeallocate) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abDeallocate) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSFaceGenManager

// @f4 0x14067de70
namespace ns_BSTArray_DestructItems_BSFaceGenManager {
namespace BSFaceGenDB { namespace TRI { struct DBTraits; }}
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct FaceGenTRIReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push_ModelLoader_4(FaceGenTRIReleaseQueue* queue, BSResource::EntryBase* entry);
struct FaceGenTRIReleaseState {
    unsigned char precedingState[0x11700];
    struct {
        FaceGenTRIReleaseQueue Buckets[32];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 31;
            BSResource_EntryQueue_Push_ModelLoader_4(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern FaceGenTRIReleaseState* BSTSingletonSDMBase_pinstanceS_27;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection;

template <unsigned int Count>
class BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, Count> {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    FaceGenTRIReleaseState* state = BSTSingletonSDMBase_pinstanceS_27;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                        state->ReleaseQueueData.Push(released, 31);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry FaceGenTRIHandleEntry;

template <>
// src: PC_PDB_2019 0x14067de70
void BSTArray<FaceGenTRIHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    FaceGenTRIHandleEntry* items = static_cast<FaceGenTRIHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    FaceGenTRIHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~FaceGenTRIHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_DestructItems_BSFaceGenManager

// @f4 0x142a53840
namespace ns_init_bDebugFaceGenCriticalSection {
// src: PC_PDB_2019 0x142a53840: bDebugFaceGenCriticalSection. One definition, two functions: its dynamic initializer 0x142a53840 and its atexit
// destructor 0x142bb7330.
SettingT<INISettingCollection> bDebugFaceGenCriticalSection("bDebugFaceGenCriticalSection:Debug", false);
}   // namespace ns_init_bDebugFaceGenCriticalSection

// @f4 0x142a538a0
namespace ns_init_bDebugFaceGenMultithreading {
// src: PC_PDB_2019 0x142a538a0: bDebugFaceGenMultithreading. One definition, two functions: its dynamic initializer 0x142a538a0 and its atexit
// destructor 0x142bb7370.
SettingT<INISettingCollection> bDebugFaceGenMultithreading("bDebugFaceGenMultithreading:Debug", false);
}   // namespace ns_init_bDebugFaceGenMultithreading

// @f4 0x142a53900
namespace ns_init_bFaceGenWarnings {
// src: PC_PDB_2019 0x142a53900: bFaceGenWarnings. One definition, two functions: its dynamic initializer 0x142a53900 and its atexit
// destructor 0x142bb73b0.
SettingT<INISettingCollection> bFaceGenWarnings("bFaceGenWarnings:MESSAGES", false);
}   // namespace ns_init_bFaceGenWarnings

// @f4 0x142bb7330
namespace ns_atexit_bDebugFaceGenCriticalSection {
// src: PC_PDB_2019 0x142a53840: bDebugFaceGenCriticalSection. One definition, two functions: its dynamic initializer 0x142a53840 and its atexit
// destructor 0x142bb7330.
SettingT<INISettingCollection> bDebugFaceGenCriticalSection("bDebugFaceGenCriticalSection:Debug", false);
}   // namespace ns_atexit_bDebugFaceGenCriticalSection

// @f4 0x142bb7370
namespace ns_atexit_bDebugFaceGenMultithreading {
// src: PC_PDB_2019 0x142a538a0: bDebugFaceGenMultithreading. One definition, two functions: its dynamic initializer 0x142a538a0 and its atexit
// destructor 0x142bb7370.
SettingT<INISettingCollection> bDebugFaceGenMultithreading("bDebugFaceGenMultithreading:Debug", false);
}   // namespace ns_atexit_bDebugFaceGenMultithreading

// @f4 0x142bb73b0
namespace ns_atexit_bFaceGenWarnings {
// src: PC_PDB_2019 0x142a53900: bFaceGenWarnings. One definition, two functions: its dynamic initializer 0x142a53900 and its atexit
// destructor 0x142bb73b0.
SettingT<INISettingCollection> bFaceGenWarnings("bFaceGenWarnings:MESSAGES", false);
}   // namespace ns_atexit_bFaceGenWarnings
