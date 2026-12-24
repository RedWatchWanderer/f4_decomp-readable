// Functions of shared/speedtree/BSTreeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdexcept>
#include <vector>
#include "MemoryManager.h"
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140694e90
namespace ns_BSTreeManager_ctor {
// addr: 0x140694e90
// src: reasoned; PC_PDB_2019 0x140694e90 (BSTreeManager constructor)

extern __declspec(thread) uint32_t etMemContextS_2;

struct MemContextScope
{
    uint32_t saved;
    MemContextScope(uint32_t ctx) throw() : saved(etMemContextS_2) { etMemContextS_2 = ctx; }
    ~MemContextScope() throw() { etMemContextS_2 = saved; }
};

struct Settings
{
    char pad00[0x328];
    float value;
};

extern class BSTreeManager_140694e90* BSTSingletonSDMBase_pinstanceS_25;
extern bool BSTreeManager_bForceFullDetail_uValue_str;
extern bool BSTreeManager_bEnableTrees_uValue_str;
extern bool BSTreeManager_bEnableTreeAnimations_uValue_str;
extern Settings* BSShaderManager_St;

extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayHeapAllocator_ctor(void*);

struct BSTArray_140694e90
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArray_140694e90() throw() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};

struct NiPoint2
{
    float x;
    float y;
};

template <class T>
struct BSTSingletonExplicit
{
    BSTSingletonExplicit() throw() { BSTSingletonSDMBase_pinstanceS_25 = static_cast<T*>(this); }
};

struct SpinLock
{
    BSSpinLock lock;
    SpinLock() throw() { lock.owningThread = 0; lock.lockCount = 0; (void)lock; }
};

class BSTreeManager_140694e90 : public BSTSingletonExplicit<BSTreeManager_140694e90>
{
public:
    BSTreeManager_140694e90();

    char pad00;
    bool bTreesEnabled;
    bool bTreeAnimationsEnabled;
    bool m_bForceFullDetail;
    void* pICamera;
    SpinLock kSkinnedLock;
    SpinLock kTreeLock;
    BSTArray_140694e90 skinned;
    BSTArray_140694e90 sorted;
    BSTArray_140694e90 tree;
    char pad68[8];
    NiPoint2 kWindDir;
    float fWindStrength;
    float fLastUpdateTime;
    float fLodDistSqr;
};

BSTreeManager_140694e90::BSTreeManager_140694e90() : pICamera(0)
{
    kWindDir.x = 0.0f;
    kWindDir.y = 1.0f;
    MemContextScope scope(0x47);
    m_bForceFullDetail = BSTreeManager_bForceFullDetail_uValue_str;
    fWindStrength = 0.0300000012f;
    BSShaderManager_St->value = 3.0f;
    bTreesEnabled = BSTreeManager_bEnableTrees_uValue_str;
    bTreeAnimationsEnabled = BSTreeManager_bEnableTreeAnimations_uValue_str;
    fLodDistSqr = 3.402823466e+38F;
}
}   // namespace ns_BSTreeManager_ctor

// @f4 0x140694ff0
namespace ns_BSTreeManager_SetCullingCamera {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void BSTreeManager_SetCullingCamera(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace ns_BSTreeManager_SetCullingCamera

// @f4 0x140695940
namespace ns_BSTreeManager_RemoveAllTrees {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() throw() {
    if (_InterlockedDecrement(&m_uiRefCount) == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
  void Remove(unsigned aiIndex, unsigned aiHowMany) throw();
  void DestructItems(unsigned aiStartIndex, unsigned aiCount) throw() {
    T *next = static_cast<T *>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
      next->~T();
  }
  void Clear() throw() {
    if (this->data) {
      DestructItems(0, size);
      this->Deallocate();
      size = 0;
    }
  }
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

class BaseTreeData {
public:
  long refCount;
  ~BaseTreeData() throw();
  static void operator delete(void *apMem) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer)->Deallocate(apMem, false);
  }
};
class TESBoundObject {
public:
  char boundModelNameAndProduce[0x108];
};
class TESObjectTREE : public TESBoundObject {
public:
  BaseTreeData *pBaseData;
};
class TESObjectREFR {
public:
  char referenceState[0xe0];
  TESBoundObject *objectReference;
  TESBoundObject *GetObjectReference() const { return objectReference; }
};
class NiAVObject : public NiRefObject {
public:
  char objectData[0x110 - 0x10];
  TESObjectREFR *uiUserData;
};
class BSTreeNode : public NiAVObject {};
class BSLeafAnimNode : public NiAVObject {};

class BSTreeManager {
public:
  struct IQueryCullingCamera;
  char singleton;
  bool bTreesEnabled;
  bool bTreeAnimationsEnabled;
  bool m_bForceFullDetail;
  IQueryCullingCamera *pICamera;
  BSSpinLock kSkinnedLock;
  BSSpinLock kTreeLock;
  BSTArray<NiPointer<BSTreeNode> > kSkinnedTreeList;
  BSTArray<BSTreeNode *> kSortedVisibleTreeA;
  BSTArray<NiPointer<BSLeafAnimNode> > kTreeList;
  void RemoveAllTrees();
};

// src: PC_PDB_2019 0x140695940
void BSTreeManager::RemoveAllTrees() {
  {
    BSAutoLock<BSSpinLock> lock(kSkinnedLock);
    for (int i = kSkinnedTreeList.size - 1; i >= 0; --i) {
      BSTreeNode *node = kSkinnedTreeList[i];
      kSkinnedTreeList.Remove(i, 1);
      TESObjectTREE *tree =
          node->uiUserData
              ? static_cast<TESObjectTREE *>(node->uiUserData->GetObjectReference())
              : 0;
      if (tree) {
        BaseTreeData *data = tree->pBaseData;
        if (data) {
          unsigned uiCount = _InterlockedDecrement(&data->refCount);
          if (uiCount == 0) {
            tree->pBaseData = 0;
            delete data;
          }
        }
      }
    }
  }
  unsigned thread = GetCurrentThreadId();
  long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&kTreeLock.lockCount));
  if (kTreeLock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    unsigned spins = 0;
    while (_InterlockedCompareExchange(count, 1, 0)) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else {
        Sleep(1);
      }
    }
    kTreeLock.owningThread = thread;
    _mm_mfence();
  }
  kTreeList.Clear();
  kTreeLock.Unlock();
}
}   // namespace ns_BSTreeManager_RemoveAllTrees

// @f4 0x140695b20
namespace ns_BSTreeManager_SortBranches {
class NiAVObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98;
    NiPoint3 worldPosition;   // 0xa0
};

// src: reasoned name (sorts the array of NiAVObject pointers in BSTreeManager::AddSkinnedTree)
// Orders the objects by rising height in the world.
int CompareHeight(const NiAVObject* left, const NiAVObject* right)
{
    const float difference = left->worldPosition.z - right->worldPosition.z;
    if (!(difference >= 0.0f))
        return -1;
    return difference > 0.0f;
}
}   // namespace ns_BSTreeManager_SortBranches

// @f4 0x140696110
namespace ns_BSTreeManager_SetTreesEnabled {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[1];
    bool value;
};

// Stores the incoming value into the object's field.
void BSTreeManager_SetTreesEnabled(Owner* p, bool value) { p->value = value; }
}   // namespace ns_BSTreeManager_SetTreesEnabled

// @f4 0x140696120
namespace ns_BSTreeManager_UpdateBranchAnimations {
extern "C" void UpdateBranchAnimations_Impl_BSTreeNode_OBJ_TREE_BoneData_NiMatrix3_float(void* self, void* a2, void* a3, void* a4, float a5);

extern "C" void BSTreeManager_UpdateBranchAnimations(void* self, void* a2, void* a3, void* a4)
{
    float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x78);
    void* r10 = a4;
    void* p20 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a4) + 0x20);
    void* p8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r10) + 8);
    UpdateBranchAnimations_Impl_BSTreeNode_OBJ_TREE_BoneData_NiMatrix3_float(a2, reinterpret_cast<uint8_t*>(a3) + 0xD8, p8, p20, value);
}
}   // namespace ns_BSTreeManager_UpdateBranchAnimations

// @f4 0x1406961c0
namespace ns_BSTreeManager_SetTreeFlexibility {
// src: PC_PDB_2019 0x1406961c0
struct TESObjectTREE;  // src: PDB 1.10.155

struct BSTreeManager  // src: PDB 1.10.155
{
    enum etTreePart  // src: PDB 1.10.155
    {
        TREE_PART_TRUNK,
        TREE_PART_BRANCH,
        TREE_PART_LEAF,
    };

    void SetTreeFlexibility(TESObjectTREE* apBaseTree, float afValue, etTreePart aeTreePart);
};

struct OBJ_TREE  // src: PDB 1.10.155
{
    float fTrunkFlexibility;
    float fBranchFlexibility;
    float fTrunkAmplitude;
    float fFrontAmplitude;
    float fBackAmplitude;
    float fSideAmplitude;
    float fFrontFrequency;
    float fBackFrequency;
    float fSideFrequency;
    float fUnused;
    float fLeafAmplitude;
    float fLeafFrequency;
};

struct TESObjectTREE  // src: PDB 1.10.155
{
    char base[216];
    OBJ_TREE Data;
};

void BSTreeManager::SetTreeFlexibility(TESObjectTREE* apBaseTree, float afValue, etTreePart aeTreePart)  // src: PC_PDB_2019 0x1406961c0
{
    switch (aeTreePart)
    {
    case TREE_PART_TRUNK:
        apBaseTree->Data.fTrunkFlexibility = afValue;
        apBaseTree->Data.fTrunkAmplitude = afValue * 0.1f * 0.4f;
        break;

    case TREE_PART_BRANCH:
    {
        float amplitude = 0.4f;
        apBaseTree->Data.fBranchFlexibility = afValue;
        float value = afValue * 0.1f;
        float frequency = 0.0f;
        float scaled = value * 0.4f;
        if (!(scaled > 0.4f))
        {
            amplitude = scaled;
            if (!(scaled >= 0.0f))
                amplitude = 0.0f;
        }
        apBaseTree->Data.fBackAmplitude = amplitude;
        apBaseTree->Data.fFrontAmplitude = amplitude * 0.75f;
        apBaseTree->Data.fSideAmplitude = amplitude * 0.85f;
        float chosen = 5.0f;
        float frequencyScaled = value * chosen;
        if (frequencyScaled > chosen || (chosen = frequencyScaled, frequencyScaled >= 0.0f))
            frequency = chosen;
        apBaseTree->Data.fFrontFrequency = frequency;
        apBaseTree->Data.fBackFrequency = frequency;
        apBaseTree->Data.fSideFrequency = frequency * 0.8f;
        break;
    }

    case TREE_PART_LEAF:
    {
        float amplitude = 10.0f;
        float value = afValue * 0.1f;
        float frequency = 0.0f;
        float scaled = value * 10.0f;
        if (!(scaled > 10.0f))
        {
            amplitude = scaled;
            if (!(scaled >= 0.0f))
                amplitude = 0.0f;
        }
        float chosen = 5.0f;
        float frequencyScaled = value * chosen;
        if (frequencyScaled > chosen || (chosen = frequencyScaled, frequencyScaled >= 0.0f))
            frequency = chosen;
        apBaseTree->Data.fLeafAmplitude = amplitude;
        apBaseTree->Data.fLeafFrequency = frequency;
        break;
    }
    }
}
}   // namespace ns_BSTreeManager_SetTreeFlexibility

// @f4 0x140696fd0
namespace ns_lambda_e669d7a9_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e669d7a9_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_e669d7a9_operator_call

// @f4 0x142a54700
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager

// @f4 0x142a54710
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager_2

// @f4 0x142a54720
namespace ns_init_BSTreeManager_bEnableTreeAnimations {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSTreeManager_bEnableTreeAnimations;   // INISetting "bEnableTreeAnimations:Trees"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSTreeManager_bEnableTreeAnimations();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableTreeAnimations:Trees": registers it with the INISettingCollection.
// src: STRING "bEnableTreeAnimations:Trees" (the key of the setting at BSTreeManager_bEnableTreeAnimations)
void InitINISetting_bEnableTreeAnimations_Trees()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSTreeManager_bEnableTreeAnimations);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSTreeManager_bEnableTreeAnimations);
}
}   // namespace ns_init_BSTreeManager_bEnableTreeAnimations

// @f4 0x142a54780
namespace ns_init_BSTreeManager_bEnableTrees {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSTreeManager_bEnableTrees;   // INISetting "bEnableTrees:Trees"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSTreeManager_bEnableTrees();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableTrees:Trees": registers it with the INISettingCollection.
// src: STRING "bEnableTrees:Trees" (the key of the setting at BSTreeManager_bEnableTrees)
void InitINISetting_bEnableTrees_Trees()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSTreeManager_bEnableTrees);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSTreeManager_bEnableTrees);
}
}   // namespace ns_init_BSTreeManager_bEnableTrees

// @f4 0x142a547e0
namespace ns_init_BSTreeManager_bForceFullDetail {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSTreeManager_bForceFullDetail;   // INISetting "bForceFullDetail:Trees"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSTreeManager_bForceFullDetail();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceFullDetail:Trees": registers it with the INISettingCollection.
// src: STRING "bForceFullDetail:Trees" (the key of the setting at BSTreeManager_bForceFullDetail)
void InitINISetting_bForceFullDetail_Trees()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSTreeManager_bForceFullDetail);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSTreeManager_bForceFullDetail);
}
}   // namespace ns_init_BSTreeManager_bForceFullDetail

// @f4 0x142a54840
namespace ns_init_BSTreeManager_bPickSkinnedTrees {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSTreeManager_bPickSkinnedTrees;   // INISetting "bPickSkinnedTrees:Trees"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSTreeManager_bPickSkinnedTrees();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPickSkinnedTrees:Trees": registers it with the INISettingCollection.
// src: STRING "bPickSkinnedTrees:Trees" (the key of the setting at BSTreeManager_bPickSkinnedTrees)
void InitINISetting_bPickSkinnedTrees_Trees()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSTreeManager_bPickSkinnedTrees);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSTreeManager_bPickSkinnedTrees);
}
}   // namespace ns_init_BSTreeManager_bPickSkinnedTrees

// @f4 0x142a548a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSTreeManager {
extern unsigned char EmptyIdentifierSC_BSTreeManager[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSTreeManager()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSTreeManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSTreeManager

// @f4 0x142bb77b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager

// @f4 0x142bb77c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTreeManager_2

// @f4 0x142bb77d0
namespace ns_atexit_BSTreeManager_bEnableTreeAnimations {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bEnableTreeAnimations:Trees".
extern SettingT<INISettingCollection> BSTreeManager_bEnableTreeAnimations;

// Exit-time destructor of the INI setting "bEnableTreeAnimations:Trees".  src: STRING "bEnableTreeAnimations:Trees" (the setting's key)
void DestroyINISetting_bEnableTreeAnimations_Trees()
{
    BSTreeManager_bEnableTreeAnimations.~SettingT();
}
}   // namespace ns_atexit_BSTreeManager_bEnableTreeAnimations

// @f4 0x142bb7810
namespace ns_atexit_BSTreeManager_bEnableTrees {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bEnableTrees:Trees".
extern SettingT<INISettingCollection> BSTreeManager_bEnableTrees;

// Exit-time destructor of the INI setting "bEnableTrees:Trees".  src: STRING "bEnableTrees:Trees" (the setting's key)
void DestroyINISetting_bEnableTrees_Trees()
{
    BSTreeManager_bEnableTrees.~SettingT();
}
}   // namespace ns_atexit_BSTreeManager_bEnableTrees

// @f4 0x142bb7850
namespace ns_atexit_BSTreeManager_bForceFullDetail {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bForceFullDetail:Trees".
extern SettingT<INISettingCollection> BSTreeManager_bForceFullDetail;

// Exit-time destructor of the INI setting "bForceFullDetail:Trees".  src: STRING "bForceFullDetail:Trees" (the setting's key)
void DestroyINISetting_bForceFullDetail_Trees()
{
    BSTreeManager_bForceFullDetail.~SettingT();
}
}   // namespace ns_atexit_BSTreeManager_bForceFullDetail

// @f4 0x142bb7890
namespace ns_atexit_BSTreeManager_bPickSkinnedTrees {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPickSkinnedTrees:Trees".
extern SettingT<INISettingCollection> BSTreeManager_bPickSkinnedTrees;

// Exit-time destructor of the INI setting "bPickSkinnedTrees:Trees".  src: STRING "bPickSkinnedTrees:Trees" (the setting's key)
void DestroyINISetting_bPickSkinnedTrees_Trees()
{
    BSTreeManager_bPickSkinnedTrees.~SettingT();
}
}   // namespace ns_atexit_BSTreeManager_bPickSkinnedTrees
