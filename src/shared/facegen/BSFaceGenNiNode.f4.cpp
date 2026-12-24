// Functions of shared/facegen/BSFaceGenNiNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSFaceGenAnimationData.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x1406851f0
namespace ns_BSFaceGenNiNode_CreateClone {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
// src: PC_PDB_2019 0x1406851f0
class NiCloningProcess;class NiObject{public:virtual ~NiObject();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual void slot6();virtual void slot7();virtual void slot8();virtual void slot9();virtual void slot10();virtual void slot11();virtual void slot12();virtual void slot13();virtual void slot14();virtual void slot15();virtual void slot16();virtual void slot17();virtual void slot18();virtual void slot19();virtual void slot20();virtual void slot21();virtual void slot22();virtual void slot23();virtual void slot24();virtual void slot25();virtual void slot26();virtual void slot27();virtual void slot28();virtual void slot29();virtual void slot30();virtual void slot31();virtual void ProcessClone(NiCloningProcess&);long refs;unsigned fC;};class __declspec(align(16)) NiNode:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;};class __declspec(align(16)) NiMatrix3{public:float rows[3][4];};class BSFaceGenNiNode:public NiNode{public:NiMatrix3 BaseRotation;void*spAnimationData;float fLastTime;unsigned short usFlags;void*SourceModel;BSFaceGenNiNode();void CopyMembers(BSFaceGenNiNode*,NiCloningProcess&);virtual NiObject*CreateClone(NiCloningProcess&);};
NiObject* BSFaceGenNiNode::CreateClone(NiCloningProcess&arCloneData){Tag tag(0x4d);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(BSFaceGenNiNode),0x10,true);BSFaceGenNiNode*result=memory?new(memory)BSFaceGenNiNode:0;CopyMembers(result,arCloneData);ProcessClone(arCloneData);return result;}
}   // namespace ns_BSFaceGenNiNode_CreateClone

// @f4 0x140685720
namespace ns_BSFaceGenNiNode_FixSkinInstances {
class BSFixedString;
class BSTriShape;
class NiAVObject;

class ScrapHeap
{
public:
    void* Allocate(size_t bytes, size_t alignment);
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

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;

template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
    // Key and mapped value are constructed only for occupied buckets.
    uintptr_t storage[2];
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinimumCapacity>
struct BSTScatterTableTraits { typedef Allocator AllocatorType; };

template <class Entry> class BSTScatterTableScrapAllocator
{
public:
    ScrapHeap* heap;
    Entry* entries;
};

template <class Traits> class BSTScatterTableBase
{
protected:
    ~BSTScatterTableBase();

    unsigned int bookkeeping;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const void* sentinel;
    typename Traits::AllocatorType allocator;
};

extern "C" const uint32_t BSTScatterTableKernel_deadbeef_NiAVObject_BSTScatterTableScrapAllocator;

template <class Key, class Value> class BSTScrapHashMap
{
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<Entry>, 8> Traits;

    class Table : public BSTScatterTableBase<Traits>
    {
    public:
        explicit Table(unsigned int minimumCapacity)
        {
            const unsigned int bucketCount = RoundCapacity(minimumCapacity);
            this->capacity = bucketCount;
            this->sentinel = &BSTScatterTableKernel_deadbeef_NiAVObject_BSTScatterTableScrapAllocator;
            this->freeCount = bucketCount;
            this->freeIndex = bucketCount;
        }

        void Allocate(ScrapHeap* heap)
        {
            this->allocator.heap = heap;
            Entry* entries = static_cast<Entry*>(heap->Allocate(this->capacity * sizeof(Entry), 16));
            this->allocator.entries = entries;
            if (entries)
                ClearLinks(entries, this->capacity);
        }

    private:
        static unsigned int RoundCapacity(unsigned int minimumCapacity)
        {
            unsigned int bucketCount = 1;
            unsigned int bits = 31;
            while (bucketCount < minimumCapacity && bits--)
                bucketCount *= 2;
            return bucketCount;
        }

        static void ClearLinks(Entry* entries, unsigned int count)
        {
            for (; count; --count, ++entries)
                entries->next = 0;
        }
    };

    uintptr_t hashMapState;
    Table table;

public:
    explicit BSTScrapHashMap(unsigned int minimumCapacity) : table(minimumCapacity) {}
    void Allocate(ScrapHeap* heap) { table.Allocate(heap); }
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* IsNode();
    virtual const void* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriShape();
    virtual void* IsSegmentedTriShape();
    virtual BSTriShape* IsBSTriShape();
};

class NiNode : public NiAVObject
{
private:
    unsigned char sceneState[0x120];

protected:
    NiAVObject** children;
    unsigned short childCapacity;
    unsigned short childCount;
};

class BSFaceGenNiNode : public NiNode
{
public:
    virtual void FixSkinInstances(NiNode* skeleton, bool update);
    void FixSkinInstances(NiNode* skeleton, BSTriShape* shape, BSTScrapHashMap<BSFixedString, NiAVObject*>& bones, bool update);
};

// src: PC_PDB_2019 0x140685720
void BSFaceGenNiNode::FixSkinInstances(NiNode* skeleton, bool update)
{
    if (skeleton) {
        BSTScrapHashMap<BSFixedString, NiAVObject*> bones(128);
        bones.Allocate(MemoryManager::GetSingleton().GetThreadScrapHeap());
        for (unsigned int i = 0; i < childCount; ++i) {
            NiAVObject* child = children[i];
            if (child) {
                BSTriShape* shape = child->IsBSTriShape();
                if (shape)
                    FixSkinInstances(skeleton, shape, bones, update);
            }
        }
    }
}
}   // namespace ns_BSFaceGenNiNode_FixSkinInstances

// @f4 0x140686040
namespace ns_BSFaceGenNiNode_UpdateMorphing {
class BSGeometry;
class BSShaderProperty;
class BSTriShape;
class NiCamera;
class NiNode;
class NiRTTI;
class NiSwitchNode;
class NiTriStrips;
class BSMultiBoundNode;
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};
class NiObject : public NiRefObject
{
protected:
    NiObject(const NiObject&);
    NiObject();
public:
    NiObject& operator=(const NiObject&);
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual class BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    static const NiRTTI ms_RTTI;
};
class NiObjectNET : public NiObject
{
public:
    enum CopyType;
protected:
    NiObjectNET();
public:
    virtual ~NiObjectNET();
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;
    BSFixedString m_kName;
    NiPointer<class NiTimeController> m_spControllers;
    class NiExtraDataContainer* pExtra;
};
class NiBound
{
public:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};
class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();
public:
    virtual ~NiAVObject();
    bool GetAppCulled() const { return (m_uFlags & APP_CULLED_MASK) != 0; }
    bool GetSelectiveUpdate() const { return ((m_uFlags >> 1) & 1) != 0; }
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }
    static const NiRTTI ms_RTTI;
    static const unsigned __int64 APP_CULLED_MASK = 1;
    static const unsigned __int64 SELECTIVE_UPDATE_MASK = 2;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<class NiCollisionObject> m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};
template <class T>
class NiTObjectArray
{
public:
    unsigned char unknown000[0x8];
    T* m_pBase;
    unsigned char unknown010[0x2];
    unsigned short m_usSize;
    unsigned char unknown014[0x4];
};
class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiNumChildren);
    unsigned int GetChildCount() const { return m_kChildren.m_usSize; }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.m_pBase[uiIndex].m_pObject; }
    static const NiRTTI ms_RTTI;
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};
class BSGeometry : public NiAVObject
{
public:
    BSShaderProperty* QShaderProperty() const;
    NiBound kModelBound;
    NiPointer<class NiProperty> spProperties[2];
    NiPointer<class BSSkinInstance> spSkinInstance;
    void* pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
    unsigned char unknown15a[0x6];
};
class NiUpdateData
{
public:
    bool GetFlag(unsigned int aFlags) const { return (Flags & aFlags) != 0; }
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};
class BSTimer
{
public:
    float QDeltaSeconds() const { return fDelta; }
    __int64 iHighPrecisionInitTime;
    float fClamp;
    float fClampRemainder;
    float fDelta;
    float fRealTimeDelta;
    unsigned __int64 uiLastTime;
    unsigned __int64 uiFirstTime;
    unsigned __int64 uiDisabledLastTime;
    unsigned __int64 uiDisabledFirstTime;
    unsigned int uiDisableCounter;
    bool bUseGlobalTimeMultiplierTarget;
    unsigned char unknown03d[0x3];
};
extern BSTimer appTimer;
enum MEM_CONTEXT
{
    MC_FG_ANIM = 0x50
};
extern __declspec(thread) MEM_CONTEXT etMemContextS;
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }
    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }
private:
    MEM_CONTEXT iOldMemContext;
};
class BSFaceGenNiNode : public NiNode
{
public:
    enum eFaceNodeFlags
    {
        FNF_FORCE_BASE_MORPH = 0x1,
        FNF_FIXED_NORMALS = 0x2,
        FNF_ANIMATION_UPDATE = 0x4,
        FNF_ROTATED_LAST_UPDATE = 0x8,
        FNF_APPLY_ROTATION_TO_PARENT = 0x10,
        FNF_PLAYER_CHARACTER = 0x20,
        FNF_IN_DIALOGUE = 0x40,
        FNF_DISABLE_MORPH_UPDATES = 0x80,
        FNF_FORCE_MORPH_UPDATES = 0x100,
        FNF_HAS_CURR_HEAD_TARGET = 0x400,
        FNF_ACTOR_IS_IN_RANGE = 0x800,
        FNF_IN_DIALOGUE_WITH_PLAYER = 0x1000,
        FNF_FEMALE = 0x2000
    };
private:
    void UpdateMorphing(class NiUpdateData& UpdateData);
public:
    void UpdateAllChildrenMorphData(bool abChanged);
    void ApplyFacialMorphs(struct FaceGenUpdateData& arData);
    bool GetFlag(unsigned short ausMask) const { return (usFlags & ausMask) != 0; }
    bool GetForceBaseMorphs() const { return ((usFlags >> 0) & 1) != 0; }
    bool GetAnimationUpdate() const { return ((usFlags >> 2) & 1) != 0; }
    bool GetDisableMorphUpdates() const { return ((usFlags >> 7) & 1) != 0; }
    bool GetForceMorphUpdates() const { return ((usFlags >> 8) & 1) != 0; }
    SEX GetSex() const { return GetFlag(FNF_FEMALE) ? SEX_FEMALE : SEX_MALE; }
    void SetFlag(eFaceNodeFlags aeFlag, bool abValue)
    {
        if (abValue)
            usFlags |= aeFlag;
        else
            usFlags &= ~aeFlag;
    }
    static const NiRTTI ms_RTTI;
    NiMatrix3 BaseRotation;
    NiPointer<BSFaceGenAnimationData> spAnimationData;
    float fLastTime;
    unsigned short usFlags;
    unsigned char unknown17e[0x2];
    unsigned char unknown180[0x10];
};
class BSFadeNode : public NiNode
{
public:
    bool IsVisible() const;
    unsigned char unknown140[0x80];
};
class NiProperty : public NiObjectNET
{
};
class NiShadeProperty : public NiProperty
{
};
class BSShaderProperty : public NiShadeProperty
{
public:
    BSFadeNode* QFadeNode() const { return pFadeNode; }
    unsigned char unknown028[0x20];
    BSFadeNode* pFadeNode;
    unsigned char unknown050[0x20];
};
inline BSShaderProperty* BSGeometry::QShaderProperty() const { return static_cast<BSShaderProperty*>(spProperties[1].m_pObject); }

// src: PC_PDB_2019 0x140686040
void BSFaceGenNiNode::UpdateMorphing(NiUpdateData& UpdateData)
{
    AutoMemContext memContext(MC_FG_ANIM, false, __FILE__, __LINE__);
    if (GetAppCulled())
        return;
    if (!spAnimationData)
        return;
    if (!UpdateData.GetFlag(1) && !spAnimationData->GetMustUpdate())
        return;
    fLastTime = UpdateData.fTime;
    bool bChanged;
    if (GetAnimationUpdate())
    {
        spAnimationData->SetMustUpdate(false);
        spAnimationData->SetSex(GetSex());
        bChanged = spAnimationData->Update(appTimer.QDeltaSeconds(), true);
    }
    else
    {
        bChanged = spAnimationData->GetChangedLastUpdate();
    }
    bool bForceMorphUpdates = GetForceMorphUpdates();
    if (!bChanged && !bForceMorphUpdates)
        return;
    BSFadeNode* pFadeNode = 0;
    unsigned short usChildCount = GetChildCount();
    if (usChildCount != 0)
    {
        NiAVObject* pkChild = 0;
        unsigned int uiIndex = 0;
        while (!pkChild && uiIndex < usChildCount)
            pkChild = GetAt(uiIndex++);

        // Q14: A single conditional keeps all three missing links on the same null path.
        BSGeometry* pkGeometry;
        BSShaderProperty* pkShaderProperty;
        pFadeNode = pkChild && (pkGeometry = pkChild->IsGeometry()) &&
                    (pkShaderProperty = pkGeometry->QShaderProperty())
            ? pkShaderProperty->QFadeNode() : nullptr;
    }
    if (pFadeNode && pFadeNode->IsVisible() && GetSelectiveUpdate())
    {
        if (bForceMorphUpdates || spAnimationData->GetDead() ||
            (usFlags & (FNF_PLAYER_CHARACTER | FNF_ACTOR_IS_IN_RANGE | FNF_IN_DIALOGUE_WITH_PLAYER)))
            UpdateAllChildrenMorphData(bChanged);
    }
    else if (bForceMorphUpdates)
    {
        UpdateAllChildrenMorphData(bChanged);
    }
}
}   // namespace ns_BSFaceGenNiNode_UpdateMorphing

// @f4 0x142a54200
namespace ns_init_bFacegenDisableMorphs {
// src: PC_PDB_2019 0x142a54200: bFacegenDisableMorphs. One definition, two functions: its dynamic initializer 0x142a54200 and its atexit
// destructor 0x142bb7520.
SettingT<INISettingCollection> bFacegenDisableMorphs("bFacegenDisableMorphs:General", false);
}   // namespace ns_init_bFacegenDisableMorphs

// @f4 0x142bb7520
namespace ns_atexit_bFacegenDisableMorphs {
// src: PC_PDB_2019 0x142a54200: bFacegenDisableMorphs. One definition, two functions: its dynamic initializer 0x142a54200 and its atexit
// destructor 0x142bb7520.
SettingT<INISettingCollection> bFacegenDisableMorphs("bFacegenDisableMorphs:General", false);
}   // namespace ns_atexit_bFacegenDisableMorphs
