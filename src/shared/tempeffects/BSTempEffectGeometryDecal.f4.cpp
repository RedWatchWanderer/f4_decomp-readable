// Functions of shared/tempeffects/BSTempEffectGeometryDecal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"

// @f4 0x140730ab0
namespace ns_BSTempEffectGeometryDecal_dtor {
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *apEntry);
extern void BSResource_EntryQueue_Push_NiTexture(void *self, void *apEntry);

template<class T> class NiPointer;
class NiTexture;
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
    template<class T, class Args> class Entry;
    template<class Traits> class EntryDB {
    public:
        struct ReleaseQueue { size_t lock; void* head; void** tail; };
        struct EntryBucketQueue {
            ReleaseQueue buckets[64];
            volatile unsigned step;
            template<class T> void enqueue(T* entry, unsigned bucket) {
                BSResource_EntryQueue_Push_NiTexture(&buckets[bucket % 64], entry);
            }
            template<class T> void release(T* entry) { enqueue(entry, step + 63); }
        };
        unsigned char state[0x22700];
        EntryBucketQueue releaseQueue;
    };
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class T, class DB> class RHandleType {
    public:
        T* entry;
        ~RHandleType();
    };
}
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;
extern TextureDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

template<> inline TextureHandle::~RHandleType() {
    if (entry) {
        TextureDB* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        TextureEntry* released = entry;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
            db->releaseQueue.release(released);
    }
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (!newRefCount) DeleteThis();
    }
};

class NiTexture : public NiRefObject {};
template<class T> class NiPointer {
public:
    T* m_pObject;
    explicit NiPointer(T *value) : m_pObject(value) { if (value) _InterlockedIncrement(&value->m_uiRefCount); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void reset() {
        T* old = m_pObject;
        if (old) {
            m_pObject = 0;
            old->DecRefCount();
        }
    }
};

class NiNode;
class NiAVObject : public NiRefObject {
public:
    char objectState[0x18];
    NiNode *parent;
    NiNode *GetParent() const { return parent; }
};
class BSGeometry : public NiAVObject {};
class BSTriShape : public BSGeometry {};
class NiNode : public NiAVObject {
public:
    void RemoveChild(NiAVObject *child) {
        struct Dispatch {
            void *beforeRemove[0x3d];
            void (*RemoveChild)(NiNode *, NiAVObject *);
        };
        (*reinterpret_cast<Dispatch **>(this))->RemoveChild(this, child);
    }
};
class BSFadeNode : public NiNode {
public:
    char nodeState[0xd8];
    unsigned __int64 flags;
};
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    char effectState[0x28];
};
class BSTempEffectGeometryDecal : public BSTempEffect {
public:
    virtual ~BSTempEffectGeometryDecal();
    class SkinnedDecalCSData *pCSData;
    TextureHandle hBaseTexture;
    NiPointer<BSGeometry> spDecalGeometry;
    NiPointer<BSTriShape> spGeometry;
    unsigned short *pOldIndex;
    NiPointer<NiNode> spParent, spDecalParent;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 0x3b; }
    ~MemoryContext() { etMemContextS = previous; }
};
class MemoryManager;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern BSFadeNode *BSFadeNode_FindParentFadeNode(NiAVObject *apObject);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x140730ab0
BSTempEffectGeometryDecal::~BSTempEffectGeometryDecal()
{
    MemoryContext context;
    if (spDecalGeometry.m_pObject) {
        if (spDecalGeometry.m_pObject->parent) {
            spDecalGeometry.m_pObject->parent->RemoveChild(spDecalGeometry.m_pObject);
            NiNode *parentAfterDetach = spDecalGeometry.m_pObject->parent;
            NiPointer<BSFadeNode> fade(BSFadeNode_FindParentFadeNode(parentAfterDetach));
            if (fade.m_pObject)
                fade.m_pObject->flags &= ~(1ull << 30);
        }
        spDecalGeometry.reset();
    }
    unsigned short *indices = pOldIndex;
    if (indices) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), indices, false);
    }
    spGeometry.reset();
    spParent.reset();
}
}   // namespace ns_BSTempEffectGeometryDecal_dtor

// @f4 0x140730c90
namespace ns_BSTempEffectGeometryDecal_SkinningCS {
template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  void reset() {
    T *old = m_pObject;
    if (old) {
      m_pObject = 0;
      old->DecRefCount();
    }
  }
};

class NiAVObject : public NiRefObject {
public:
  char objectState[0x30];
};
class BSGeometrySegmentData {
public:
  char pad00[0x34];
  unsigned int uiCount;
};
class BSSkinInstance;
class BSGeometry : public NiRefObject {
public:
  virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58();
  virtual BSGeometrySegmentData *GetSegmentData() const;
  char pad10[0x140 - 0x10];
  NiPointer<BSSkinInstance> spSkinInstance;
  char pad148[0x160 - 0x148];
};
class BSTriShape : public BSGeometry {
public:
  unsigned int uiRequiredCount;
};
class NiNode : public NiAVObject {};

class BSTempEffect {
public:
  virtual ~BSTempEffect();
  char pad08[0x1c];
  bool bInitialized;
  char pad25[0x0b];
};
class SkinnedDecalCSData;
class BSTempEffectGeometryDecal : public BSTempEffect {
public:
  virtual bool SkinningCS();
  SkinnedDecalCSData *pCSData;
  void *hBaseTexture;
  NiPointer<BSGeometry> spDecalGeometry;
  NiPointer<BSTriShape> spGeometry;
  unsigned short *pOldIndex;
  NiPointer<NiNode> spParent, spDecalParent;
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x3b; }
  ~MemoryContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x140730c90
bool BSTempEffectGeometryDecal::SkinningCS() {
  MemoryContext context;
  bool bResult = false;
  if (spParent.m_pObject && spGeometry.m_pObject &&
      spGeometry->spSkinInstance.m_pObject && spGeometry->GetSegmentData()) {
    BSGeometrySegmentData *pSegmentData = spGeometry->GetSegmentData();
    if (pSegmentData->uiCount <= spGeometry->uiRequiredCount) {
      if (!pCSData && spParent->GetRefCount() > 1) {
        if (spGeometry->GetRefCount() > 1)
          bResult = true;
      }
      bInitialized = true;
    } else {
      spParent.reset();
      spDecalGeometry.reset();
      spDecalParent.reset();
      spGeometry.reset();
    }
  }
  return bResult;
}
}   // namespace ns_BSTempEffectGeometryDecal_SkinningCS

// @f4 0x140731fc0
namespace ns_BSTempEffectGeometryDecal_Attach {
// src: PC_PDB_2019 0x140731fc0

extern __declspec(thread) int32_t etMemContextS;
extern uint64_t appTimer_uiLastTime;

class NiUpdateData
{
public:
    NiUpdateData(float afTime = 0.0f) : fTime(afTime), pCamera(0), uiFlags(0), uiUpdateMode(0) {}

    float fTime;
    void* pCamera;
    uint64_t uiFlags;
    uint32_t uiUpdateMode;
};

class NiNode;

class NiObject : public NiRefObject
{
};

class NiAVObject : public NiObject
{
public:
    void Update(NiUpdateData& arData);

    char pad10[0x28 - 0x10];
    NiNode* m_pParent;
    NiNode* GetParent() const { return m_pParent; }
    char pad30[0x108 - 0x30];
    uint64_t uiFlags;
};

class NiNode : public NiAVObject
{
public:
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
    virtual void V59(); virtual void V60();
    virtual void DetachChild(NiAVObject* apChild);
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObject);
};

class BSGeometry : public NiAVObject
{
};

class BSTriShape : public BSGeometry
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (apObject)
                apObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSTempEffect : public NiObject
{
public:
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40();
    virtual void Attach();
    virtual void V42(); virtual void V43();
    virtual NiAVObject* Get3D();

    char pad10[0x30 - 0x10];
};

class BGSDecalNode : public NiNode
{
public:
    void AddDecal(BSTempEffect* apDecal);
};

class ProcessLists
{
public:
    void AddTempEffect(BSTempEffect* apEffect);
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

class SkinnedDecalCSData;

class BSTempEffectGeometryDecal : public BSTempEffect
{
public:
    virtual void Attach();

    SkinnedDecalCSData* pCSData;
    void* hBaseTexture;
    NiPointer<BSGeometry> spDecalGeometry;
    NiPointer<BSTriShape> spGeometry;
    unsigned short* pOldIndex;
    NiPointer<NiNode> spParent;
    NiPointer<NiNode> spDecalParent;
    char pad68[0xbc - 0x68];
    int iNumVerts;
    unsigned int iBodyParts;
    float fDecalRotation;
    unsigned char SubTex;
    bool bDecalLoaded;
    bool bFading;
};

struct MemoryContextScope
{
    MemoryContextScope(int32_t aiContext) : iPrevious(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iPrevious; }
    int32_t iPrevious;
};

void BSTempEffectGeometryDecal::Attach()
{
    if (!spParent)
        return;

    MemoryContextScope context(0x21);

    if (spParent->GetRefCount() == 1 || !spParent->m_pParent || !iNumVerts
        || (spDecalParent && !spDecalParent->m_pParent))
    {
        if (spDecalParent && spDecalParent->GetRefCount() == 2 && spDecalParent->m_pParent)
        {
            spDecalParent->m_pParent->DetachChild(spDecalParent);
            BSFadeNode* pFade = BSFadeNode::FindParentFadeNode(spDecalParent->GetParent());
            NiPointer<BSFadeNode> spFadeNode(pFade);
            if (pFade)
                pFade->uiFlags &= ~0x40000000ull;
        }
        spDecalParent = 0;
        spGeometry = 0;
        spParent = 0;
    }
    else if (spDecalParent)
    {
        BGSDecalNode* pDecalNode = static_cast<BGSDecalNode*>(spDecalParent->m_pParent);
        NiAVObject* p3D = Get3D();
        spDecalParent->AttachChild(p3D, true);
        pDecalNode->AddDecal(this);
        NiUpdateData UpdateData;
        pDecalNode->Update(UpdateData);
        if (!bDecalLoaded)
            BSTSingletonSDMBase_pinstanceS_ProcessLists->AddTempEffect(this);
        spParent = 0;
    }
    else
    {
        spParent->AttachChild(spDecalGeometry, true);
        NiUpdateData kData(appTimer_uiLastTime * 0.001f);
        spDecalGeometry->Update(kData);
        spParent = 0;
    }
}
}   // namespace ns_BSTempEffectGeometryDecal_Attach

// @f4 0x142a63f90
namespace ns_init_bBackgroundInitializeGeometryDecals {
// src: PC_PDB_2019 0x142a63f90: bBackgroundInitializeGeometryDecals. One definition, two functions: its dynamic initializer 0x142a63f90 and its atexit
// destructor 0x142bbd430.
SettingT<INISettingCollection> bBackgroundInitializeGeometryDecals("bBackgroundInitializeGeometryDecals:Decals", true);
}   // namespace ns_init_bBackgroundInitializeGeometryDecals

// @f4 0x142bbd430
namespace ns_atexit_bBackgroundInitializeGeometryDecals {
// src: PC_PDB_2019 0x142a63f90: bBackgroundInitializeGeometryDecals. One definition, two functions: its dynamic initializer 0x142a63f90 and its atexit
// destructor 0x142bbd430.
SettingT<INISettingCollection> bBackgroundInitializeGeometryDecals("bBackgroundInitializeGeometryDecals:Decals", true);
}   // namespace ns_atexit_bBackgroundInitializeGeometryDecals
